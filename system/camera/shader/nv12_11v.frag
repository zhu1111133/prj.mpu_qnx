#version 320 es

#extension GL_OES_EGL_image_external_essl3 : enable
#extension GL_EXT_YUV_target : require

precision mediump float;
in vec3 v_texCoord;
out vec4 outColor;

uniform __samplerExternal2DY2YEXT m_texture0;
uniform __samplerExternal2DY2YEXT m_texture1;
uniform __samplerExternal2DY2YEXT m_texture2;
uniform __samplerExternal2DY2YEXT m_texture3;
uniform __samplerExternal2DY2YEXT m_texture4;
uniform __samplerExternal2DY2YEXT m_texture5;
uniform __samplerExternal2DY2YEXT m_texture6;
uniform __samplerExternal2DY2YEXT m_texture7;
uniform __samplerExternal2DY2YEXT m_texture8;
uniform __samplerExternal2DY2YEXT m_texture9;
uniform __samplerExternal2DY2YEXT m_texture10;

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
	} else if (v_texCoord.z < 5.5) {
		outColor = texture(m_texture5, v_texCoord.xy);
	} else if (v_texCoord.z < 6.5) {
		outColor = texture(m_texture6, v_texCoord.xy);
	} else if (v_texCoord.z < 7.5) {
		outColor = texture(m_texture7, v_texCoord.xy);
	} else if (v_texCoord.z < 8.5) {
		outColor = texture(m_texture8, v_texCoord.xy);
	} else if (v_texCoord.z < 9.5) {
		outColor = texture(m_texture9, v_texCoord.xy);
	} else if (v_texCoord.z < 10.5) {
		outColor = texture(m_texture10, v_texCoord.xy);
	} else {
		outColor = vec4(0.8, 0.5, 0.2, 1.0);
	}
}