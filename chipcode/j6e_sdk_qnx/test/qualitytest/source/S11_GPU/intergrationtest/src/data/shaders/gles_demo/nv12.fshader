#version 300 es
precision mediump float;
in vec2 v_texCoord;
layout(location = 0) out vec4 outColor;
uniform sampler2D y_texture;
uniform sampler2D u_texture;
uniform sampler2D v_texture;
void main()
{
    float r, g, b, y, u, v;

    y = texture(y_texture, v_texCoord).r;
    u = texture(u_texture, v_texCoord).r;
    v = texture(v_texture, v_texCoord).r;

    y = 1.1643 * (y - 0.0625);
    u = u - 0.5;
    v = v - 0.5;

    r = y + 1.5958 * v;
    g = y - 0.39173 * u - 0.81290 * v;
    b = y + 2.017 * u;

    outColor = vec4(r, g, b, 1.0);
}