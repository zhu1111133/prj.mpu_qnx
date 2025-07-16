#version 320 es

#extension GL_EXT_YUV_target : enable
#extension GL_OES_EGL_image_external_essl3 : enable

precision mediump float;

in vec2 v_texCoord;
out vec4 outColor;
uniform samplerExternalOES m_texture_y;
uniform samplerExternalOES m_texture_uv;

void main() {
        vec4 rgba4444 = texture(m_texture_uv, v_texCoord);
        outColor = vec4(yuv_2_rgb(vec3(texture(m_texture_y, v_texCoord).x,
                                       (rgba4444.z * 240. + rgba4444.w * 15.) / 255.,
                                       (rgba4444.x * 240. + rgba4444.y * 15.) / 255.), itu_601_full_range).zyx,
                                  1.0);
}