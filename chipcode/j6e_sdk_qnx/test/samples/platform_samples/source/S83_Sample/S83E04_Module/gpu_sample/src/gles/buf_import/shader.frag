#version 320 es

precision mediump float;

in vec2 v_texCoord;
out vec4 outColor;
uniform sampler2D m_texture;

void main() {
	outColor = texture(m_texture, v_texCoord);
}