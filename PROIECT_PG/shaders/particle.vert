#version 410 core
//decid unde se desenenaza fiecare particula a patratului
// fiecare particula e un patrat mic  
layout(location=0) in vec2 vCorner;      // colturile patratului 
// date diferite pentru fiecare particula  
layout(location=1) in vec4 iPosSize;     // xyz = pozitia particulei w = marimea
layout(location=2) in vec4 iColor;       // culoarea si transparenta

out vec2 fCorner;
out vec4 fColor;

uniform mat4 view;
uniform mat4 projection;

void main()
{
     
    vec3 camRight = vec3(view[0][0], view[1][0], view[2][0]);  //centru dreapta sus
    vec3 camUp    = vec3(view[0][1], view[1][1], view[2][1]);
    //construire colt 
    vec3 worldPos = iPosSize.xyz + (camRight * vCorner.x + camUp * vCorner.y) * iPosSize.w;

    gl_Position = projection * view * vec4(worldPos, 1.0f);

    //trimit la frag
    fCorner = vCorner * 2.0f;    
    fColor = iColor;
}
