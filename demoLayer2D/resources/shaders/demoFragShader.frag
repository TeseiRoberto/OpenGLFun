#version 440 core

in vec2 a_uv;
uniform sampler2D u_sampler;

out vec4 a_outColor;

void main()
{
        a_outColor = texture(u_sampler, a_uv);
}
