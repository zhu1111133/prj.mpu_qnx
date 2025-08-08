#version 320 es

#extension GL_OES_EGL_image_external_essl3 : enable

precision mediump float;
in vec3 v_texCoord;
out vec4 outColor;

uniform samplerExternalOES m_texture0;
uniform samplerExternalOES m_texture1;
uniform samplerExternalOES m_texture2;
uniform samplerExternalOES m_texture3;
uniform samplerExternalOES m_texture4;

void main() {
	if (v_texCoord.z < 0.5) {
		outColor = texture(m_texture0, v_texCoord.xy);
	} else if (v_texCoord.z < 1.5) {
		outColor = texture(m_texture1, v_texCoord.xy);
	} else if (v_texCoord.z < 2.5) {
		outColor = texture(m_texture2, v_texCoord.xy);
	} else if (v_texCoord.z < 3.5) {
		outColor = texture(m_texture3, v_texCoord.xy);
	} else if (v_texCoord.z < 4.5) {
		outColor = texture(m_texture4, v_texCoord.xy);
	} else {
		outColor = vec4(0.8, 0.5, 0.2, 1.0);
	}
}