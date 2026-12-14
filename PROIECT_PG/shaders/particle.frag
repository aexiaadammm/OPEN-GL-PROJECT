#version 410 core

in vec2 fCorner;
in vec4 fColor;

out vec4 outColor;

void main()
{
    
    float d = length(fCorner);
    if (d > 1.0f)
        discard;
    float soft = 1.0f - smoothstep(0.0f, 1.0f, d);
    outColor = vec4(fColor.rgb, fColor.a * soft);
}
