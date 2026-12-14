#version 410 core

in vec3 fPosition;
in vec3 fNormal;
in vec2 fTexCoords;
in vec4 fragPosLightSpace;

out vec4 fColor;

// camera
uniform vec3 viewPos;

//  lumina globala 
uniform vec3 lightDir;        
uniform vec3 lightColor;
uniform vec3 ambientColor;    // lumina ambientala cer

//  lumini locale felinare si torte
#define MAX_POINT_LIGHTS 32
struct PointLight {
    vec3 position;
    vec3 color;
};

uniform PointLight pointLights[MAX_POINT_LIGHTS];
uniform int numPointLights;          // cate lumini sunt aprinse 

const float constantAtt = 1.0f;
const float linearAtt = 0.22f;
const float quadraticAtt = 0.20f;

// ---------------- lumina de tip spot: reflectorul de deasupra portii
uniform int spotOn;
uniform vec3 spotPosition;
uniform vec3 spotDirection;          // directia in care lumineaza
uniform vec3 spotColor;
uniform float spotInnerCos;          // cos(unghi interior): lumina maxima in interior
uniform float spotOuterCos;          // cos(unghi exterior): in afara lui nu mai lumineaza


uniform sampler2D diffuseTexture;
uniform int hasDiffuseTexture;
uniform vec3 materialDiffuse;
uniform vec3 materialSpecular;
uniform vec3 materialEmission;
uniform float emissionStrength;// noaptea felinarele si ferestrele lumineaza mai tare

// mod de vizualizare: 1 = poligonal (flat shading), 0 = smooth
uniform int flatShading;

// umbre
uniform sampler2D shadowMap;   // harta de adancimi vazuta din soare
uniform int shadowsOn;
// ---------------- ceata
uniform int fogOn;
uniform float fogDensity;   // cat de deasa e ceata
uniform vec3 fogColor;      // aceeasi culoare ca cerul, ca obiectele indepartate sa se "topeasca" in el

const float shininess = 32.0f;

// iluminare
//normala, directie spre camera, spre lumina, culoarea luminii si a obiectului

vec3 blinnPhong(vec3 N, vec3 V, vec3 L, vec3 color, vec3 albedo) {
    vec3 H = normalize(L + V);       // semi-vectorul (Lab 8)
    float diff = max(dot(N, L), 0.0f);
    float spec = (diff > 0.0f) ? pow(max(dot(N, H), 0.0f), shininess) : 0.0f; //daca normala e aproape de semi vector, vad reflexia luminii
    return diff * color * albedo + spec * color * materialSpecular;
}

// 0 = punctul e luminat de soare, 1 = e complet in umbra
//p.xy locul pixelului in harta
//p.z distanta pana la soare
float computeShadow(vec3 N, vec3 L) {
     
    vec3 p = fragPosLightSpace.xyz / fragPosLightSpace.w;
    p = p * 0.5f + 0.5f;
    if (p.z > 1.0f)                        
        return 0.0f; //inseamna ca e in afara zonei soarelui

    
    //toleranta pentru ca harta e limitata si ar iesi umbre false
    float bias = max(0.0015f * (1.0f - dot(N, L)), 0.0003f);

    float shadow = 0.0f;
    vec2 texelSize = 1.0f / textureSize(shadowMap, 0);
    for (int x = -1; x <= 1; x++) {
        for (int y = -1; y <= 1; y++) {
            float closestDepth = texture(shadowMap, p.xy + vec2(x, y) * texelSize).r;  //distanta primului obiect pe care il atinge soarele
            shadow += (p.z - bias > closestDepth) ? 1.0f : 0.0f;                     // e mai departe deci umbra
        }
    }
    return shadow / 9.0f;
}

void main()
{
//citire textura
    
    vec4 texColor = texture(diffuseTexture, fTexCoords);
 //daca sunt frunze ce e transparent las pe 0
    if (hasDiffuseTexture == 1 && texColor.a < 0.5f)
        discard;
//stabilesc culoarea proprie a obicetului
    vec3 albedo = (hasDiffuseTexture == 1) ? texColor.rgb : materialDiffuse;

        vec3 N;

    if (flatShading == 1) {
        //se primeste o singura normala
        N = normalize(cross(dFdx(fPosition), dFdy(fPosition)));
    } else {
        // smooth la 1
        N = normalize(fNormal);
        if (!gl_FrontFacing)         // fete vazute din spate (ex. steagurile): intoarcem normala
            N = -N;
    }
    vec3 V = normalize(viewPos - fPosition);

    vec3 L = normalize(lightDir);

    // lumina ambientala (cerul) 
    vec3 skyDir = normalize(vec3(-L.x, 1.0f, -L.z));
    float skyFactor = 0.4f + 0.8f * max(dot(N, skyDir), 0.0f);

    vec3 color = ambientColor * albedo * skyFactor; //pornesc de la lum ambientala

    // lumina globala (soarele / luna), atenuata de umbra
    float shadow = (shadowsOn == 1) ? computeShadow(N, L) : 0.0f;
    color += (1.0f - shadow) * blinnPhong(N, V, L, lightColor, albedo); //cat din lumina soarelui ajunge la umbra    
                                //lumina soare
    // luminile punctiforme, cu atenuare
    for (int i = 0; i < numPointLights; i++) {
        vec3 toLight = pointLights[i].position - fPosition;
        float d = length(toLight);
        float att = 1.0f / (constantAtt + linearAtt * d + quadraticAtt * d * d); //cu cat ma apropii mai tare, cu atat lumineaza mai tare 
        color += att * blinnPhong(N, V, toLight / d, pointLights[i].color, albedo);
    }

    // spotul: ca o lumina punctiforma, dar doar in interiorul unui con
    if (spotOn == 1) {
        vec3 toLight = spotPosition - fPosition;
        float d = length(toLight);
        vec3 L = toLight / d;
        float theta = dot(-L, normalize(spotDirection));    // cat de aproape e punctul de axa conului
        float cone = clamp((theta - spotOuterCos) / (spotInnerCos - spotOuterCos), 0.0f, 1.0f);
        float att = 1.0f / (1.0f + 0.045f * d + 0.0075f * d * d);  // spotul bate mai departe
        color += cone * att * blinnPhong(N, V, L, spotColor, albedo);
    }

    // 4) lumina proprie a materialului (sticla felinarelor, ferestre, flacari)
    color += materialEmission * emissionStrength;

        // ceata ,daca punctul e departe de camera, culoarea e inlocuita cu cea a cetii
    if (fogOn == 1) {
        float dist = length(viewPos - fPosition); //cat de departe e pixelul
        float fogFactor = exp(-pow(dist * fogDensity, 2.0f));   // cat se mai vede din obiect
        color = mix(fogColor, color, clamp(fogFactor, 0.0f, 1.0f)); //amestec obiect cu ceata
    }
    fColor = vec4(color, 1.0f);
}
