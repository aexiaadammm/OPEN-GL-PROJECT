#version 410 core

layout(location=0) in vec3 vPosition;
layout(location=2) in vec2 vTexCoords;

out vec2 fTexCoords;

uniform mat4 model;
uniform mat4 lightSpaceTrMatrix;   // proiectie * view, dar din punctul de vedere al SOARELUI

void main()
{
    fTexCoords = vTexCoords;
    gl_Position = lightSpaceTrMatrix * model * vec4(vPosition, 1.0f);
}
