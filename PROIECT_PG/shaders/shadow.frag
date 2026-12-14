#version 410 core

in vec2 fTexCoords;

uniform sampler2D diffuseTexture;
uniform int hasDiffuseTexture;

// nu calculam nicio culoare: OpenGL scrie singur adancimea fiecarui pixel in harta de umbre
// exceptie: partile transparente ale frunzelor nu arunca umbra
void main()
{
    if (hasDiffuseTexture == 1 && texture(diffuseTexture, fTexCoords).a < 0.5f)
        discard;
}
