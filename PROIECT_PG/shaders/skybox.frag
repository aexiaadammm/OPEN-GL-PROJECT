#version 410 core

in vec3 texDir;
out vec4 fColor;

uniform samplerCube skybox;   // cele 6 poze ale cerului

// ceata: spre orizont cerul se amesteca cu culoarea cetii
uniform int fogOn;
uniform vec3 fogColor;

void main()
{
    vec3 color = texture(skybox, texDir).rgb; //citesc culoare skybox 

    if (fogOn == 1) {
        float height = normalize(texDir).y;  //directia in care se uita pixelul                 
        float f = clamp(height / 0.35f, 0.0f, 1.0f);          // pana la ~20 de grade deasupra orizontului
        color = mix(fogColor, color, f);
    }

    fColor = vec4(color, 1.0f);
}