#version 320 es

#extension GL_EXT_YUV_target : enable
#extension GL_OES_EGL_image_external_essl3 : enable

precision mediump float;

in vec2 v_texCoord;
out vec4 outColor;
uniform samplerExternalOES m_texture;

void main() {
	outColor = texture(m_texture, v_texCoord);
}