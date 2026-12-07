#version 440 core

in vec3 a_fragColor;
out vec4 a_outColor;

void main()
{
        a_outColor = vec4(a_fragColor, 1.0);
}
