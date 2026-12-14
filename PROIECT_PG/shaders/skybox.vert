#version 410 core
//calcueaza pentru fiecare colt al cubului si pune ka adancine max xyzw ca sa am cerul mereu in spate 


layout(location=0) in vec3 vPosition;    
out vec3 texDir;   // directia in care ne uitam coordonata in cubemap

uniform mat4 view;         // FARA translatie 
uniform mat4 projection;

void main()
{
    texDir = vPosition;
    vec4 pos = projection * view * vec4(vPosition, 1.0f);
     
    gl_Position = pos.xyww;
}