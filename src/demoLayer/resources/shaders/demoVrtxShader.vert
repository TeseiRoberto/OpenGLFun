#version 440 core

layout (location = 0) in vec2 a_inPos;
layout (location = 1) in vec2 a_inUV;

out vec2 a_uv;

void main()
{
        gl_Position = vec4(a_inPos, 0.0f, 1.0f);
        a_uv = a_inUV;
}
