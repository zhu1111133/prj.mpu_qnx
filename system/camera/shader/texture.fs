#version 320 es
#extension GL_EXT_YUV_target : require
precision mediump float;
in vec2 v_texCoord;
out vec4 outColor;
uniform __samplerExternal2DY2YEXT m_texture;

void main() {
    outColor = texture(m_texture, v_texCoord);
}