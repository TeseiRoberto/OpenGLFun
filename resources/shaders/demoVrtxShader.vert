#version 440 core

layout (location = 0) in vec2 a_inPos;
layout (location = 1) in vec3 a_inColor;

out vec3 a_fragColor;

void main()
{
        gl_Position = vec4(a_inPos, 0.0f, 1.0f);
        a_fragColor = a_inColor;
}
