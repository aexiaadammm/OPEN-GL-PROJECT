#version 410 core

layout(location=0) in vec3 vPosition;
layout(location=1) in vec3 vNormal;
layout(location=2) in vec2 vTexCoords;

out vec3 fPosition;   //trimit mai departe la frag
out vec3 fNormal;     // normala in coordonate de lume
out vec2 fTexCoords;
out vec4 fragPosLightSpace;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat3 normalMatrix;  // inversa transpusei matricei model (pentru normale)
uniform mat4 lightSpaceTrMatrix;

//   vant
uniform int windObject;      // 0 = obiect obisnuit, 1 = steag (flutura), 2 = copac (se leagana)
uniform float time;          // timpul in secunde, pentru animatie
uniform float windStrength;  // 0 = fara vant, 1 = vant puternic

void main()
{
    vec3 pos = vPosition;
    vec3 normal = vNormal;

    if (windObject == 1) {
        // STEAG 
        float d = pos.x;                                      // distanta fata de catarg  
        float phase = model[3].x * 0.7f + model[3].z * 1.3f;  // fiecare steag are alt ritm dupa pozitia lui
        float k = 2.5f;                                       // cat de dese sunt valurile
        float wave = d * k - time * 6.0f + phase;
        float amp = 0.25f * windStrength * (d / 2.4f);        // langa catarg nu se misca, la capat cel mai mult
        pos.z += amp * sin(wave);
        // daca panza s a curbat inclin si normala
        float slope = 0.25f * windStrength * (sin(wave) / 2.4f + (d / 2.4f) * k * cos(wave));
        normal = normalize(vec3(normal.x - slope * normal.z, normal.y, normal.z));
    }

    vec4 worldPos = model * vec4(pos, 1.0f);

    if (windObject == 2) {
        // COPAC se leagana doar vf 
        float h = max(worldPos.y, 0.0f);
        float sway = sin(time * 1.6f + worldPos.x * 0.15f + worldPos.z * 0.1f) * 0.6f
                   + sin(time * 3.7f + worldPos.x * 0.3f) * 0.25f;   // rafale neregulate
        worldPos.x += sway * windStrength * 0.004f * h * h;
    }

    fPosition = worldPos.xyz;
    fNormal = normalize(normalMatrix * normal);
    fTexCoords = vTexCoords;
    fragPosLightSpace = lightSpaceTrMatrix * worldPos;   // pozitia vazuta din soare (pentru umbre)
    gl_Position = projection * view * worldPos;
}