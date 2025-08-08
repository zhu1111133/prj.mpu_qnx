#version 320 es

#extension GL_OES_EGL_image_external_essl3 : enable
#extension GL_EXT_YUV_target : require

precision mediump float;
in vec3 v_texCoord;
out vec4 outColor;

uniform samplerExternalOES m_texture00;
uniform samplerExternalOES m_texture01;
uniform samplerExternalOES m_texture10;
uniform samplerExternalOES m_texture11;
uniform samplerExternalOES m_texture20;
uniform samplerExternalOES m_texture21;
uniform samplerExternalOES m_texture30;
uniform samplerExternalOES m_texture31;

void main() {

        vec4 output_color;
        vec4 uv4444;
        float y8;

	if (v_texCoord.z < 0.5) {
                y8 = texture(m_texture00, v_texCoord.xy).x,
		uv4444 = texture(m_texture01, v_texCoord.xy);
	} else if (v_texCoord.z < 1.5) {
                y8 = texture(m_texture10, v_texCoord.xy).x,
		uv4444 = texture(m_texture11, v_texCoord.xy);
	} else if (v_texCoord.z < 2.5) {
                y8 = texture(m_texture20, v_texCoord.xy).x,
		uv4444 = texture(m_texture21, v_texCoord.xy);
	} else if (v_texCoord.z < 3.5) {
                y8 = texture(m_texture30, v_texCoord.xy).x,
		uv4444 = texture(m_texture31, v_texCoord.xy);
	} else {
		outColor = vec4(0.8, 0.5, 0.2, 1.0);
	}

        outColor = vec4(yuv_2_rgb(vec3(y8,
                                       (uv4444.z * 240. + uv4444.w * 15.) / 255.,
                                       (uv4444.x * 240. + uv4444.y * 15.) / 255.), itu_601_full_range).zyx,
                                  1.0);
}