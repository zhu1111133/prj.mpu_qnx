#include "TextureRender.hpp"
#include "logger.hpp"
#if defined(__QNX__)
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl32.h>
#include <GLES2/gl2ext.h>

#include "gles_helper.hpp"
#include "ScreenWinsys.hpp"
#include "file_utils.hpp"
#else
#include <libdrm/drm_fourcc.h>
#endif

#if defined(__QNX__)
TextureRender::TextureRender( GLuint program_id, uint32_t image_index)
    : m_program_id(program_id)
    , m_image_index(image_index)
    , m_counter(0)
    {
    }
#else
TextureRender::TextureRender(egl_winsys* winsys, GLuint program_id,
            GLfloat* vertices)
    : m_program_id(program_id)
    , shared_winsys(winsys)
{
    memcpy(m_vertices, vertices, sizeof(m_vertices));
    // genetate vao & vbo
    glGenVertexArrays(1, &m_vao_id);
    glGenBuffers(1, &m_vbo_id);
    glBindVertexArray(m_vao_id);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo_id);
    glBufferData(GL_ARRAY_BUFFER, sizeof(m_vertices), m_vertices, GL_STATIC_DRAW);

    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), (void*)0);
    glEnableVertexAttribArray(0);
    // texture coord attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), (void*)(3 * sizeof(GLfloat)));
    glEnableVertexAttribArray(1);
}
#endif



#if defined (__QNX__)

TextureRender::~TextureRender()
{
}

void TextureRender::update(FrameBufferDescriptor* graph_buf) {
    gpus::glesc::EGLIMAGEFactory::ImageCreateInfo image_create_info = {
        .image_info = {
            .width = graph_buf->pym_v3_buf.ds_out[0].width,
            .height = graph_buf->pym_v3_buf.ds_out[0].height,
            .screen_format = SCREEN_FORMAT_NV12,
        },
        .virt_addr = reinterpret_cast<uint8_t *>(graph_buf->pym_v3_buf.ds_out[0].addr[0])};
    m_counter++;
    // std::string dump_name = "src_image_pipe_" + std::to_string(m_image_index) + "_" + std::to_string(m_counter) + ".raw";
    // if(dumpToFile(dump_name.c_str(), image_create_info.virt_addr, graph_buf->pym_v3_buf.ds_out[0].width*graph_buf->pym_v3_buf.ds_out[0].height*3/2) != 0){
    //     loge("dump failed. %s", dump_name.c_str());
    // }
    glActiveTexture(GL_TEXTURE0 + m_image_index);
    eglCheckError();

    glBindTexture(GL_TEXTURE_EXTERNAL_OES, ScreenWinsys::getInstance().m_egl_image_factory.getGLtex(image_create_info));
    eglCheckError();

}
#else

TextureRender::~TextureRender()
{
    eglDestroyImage(shared_winsys->egl_display, m_image);
}

void TextureRender::update(hb_mem_graphic_buf_t &graph_buf) {

    // generate texture
    EGLAttrib image_attribs[] = {
        EGL_WIDTH,                      graph_buf.width, //TODO need to verify
        EGL_HEIGHT,                     graph_buf.height,
        EGL_LINUX_DRM_FOURCC_EXT,       DRM_FORMAT_NV12,
        EGL_GL_COLORSPACE_KHR,          EGL_GL_COLORSPACE_DEFAULT_EXT,
        EGL_DMA_BUF_PLANE0_FD_EXT,      graph_buf.fd[0],
        EGL_DMA_BUF_PLANE0_OFFSET_EXT,  0,
        EGL_DMA_BUF_PLANE0_PITCH_EXT,   graph_buf.width,
        EGL_DMA_BUF_PLANE1_FD_EXT,      graph_buf.fd[0],
        EGL_DMA_BUF_PLANE1_OFFSET_EXT,  graph_buf.width * graph_buf.height,
        EGL_DMA_BUF_PLANE1_PITCH_EXT,   graph_buf.width,
        EGL_NONE
    };

    m_image = eglCreateImage(shared_winsys->egl_display,
                     EGL_NO_CONTEXT, EGL_LINUX_DMA_BUF_EXT,
                     NULL, image_attribs);
    if (m_image == EGL_NO_IMAGE) {
        eglCheckError();
        throw std::runtime_error("create egl image failed");
    }

    glGenTextures(1, &m_texture_id);
    glBindTexture(GL_TEXTURE_EXTERNAL_OES, m_texture_id);
    glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    shared_winsys->glEGLImageTargetTexture2DOES(GL_TEXTURE_EXTERNAL_OES, m_image);

    // render texture
    glActiveTexture(GL_TEXTURE0);
    glUseProgram(m_program_id);
    glUniform1i(glGetUniformLocation(m_program_id, "m_texture"), 0);

    const GLushort indices[] = {0, 1, 2, 0, 2, 3};

    glBindTexture(GL_TEXTURE_EXTERNAL_OES, m_texture_id);
    glBindVertexArray(m_vao_id);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, indices); //TODO indices could be 0

    // release texture //TODO must destroy each time???
    glDeleteTextures(1, &m_texture_id);
    eglDestroyImage(shared_winsys->egl_display, m_image);
}

void TextureRender::update(FrameBufferDescriptor* graph_buf) {
    auto it = textureIdMap.find(graph_buf->pym_v3_buf.ds_out[0].fd[0]);
    if(it != textureIdMap.end()) {
        m_texture_id = it->second;
    } else {
        // generate texture
        EGLAttrib image_attribs[] = {
            EGL_WIDTH,                      graph_buf->pym_v3_buf.ds_out[0].width, //TODO need to verify
            EGL_HEIGHT,                     graph_buf->pym_v3_buf.ds_out[0].height,
            EGL_LINUX_DRM_FOURCC_EXT,       DRM_FORMAT_NV12,
            EGL_GL_COLORSPACE_KHR,          EGL_GL_COLORSPACE_DEFAULT_EXT,
            EGL_DMA_BUF_PLANE0_FD_EXT,      graph_buf->pym_v3_buf.ds_out[0].fd[0],
            EGL_DMA_BUF_PLANE0_OFFSET_EXT,  0,
            EGL_DMA_BUF_PLANE0_PITCH_EXT,   graph_buf->pym_v3_buf.ds_out[0].width,
            EGL_DMA_BUF_PLANE1_FD_EXT,      graph_buf->pym_v3_buf.ds_out[0].fd[0],
            EGL_DMA_BUF_PLANE1_OFFSET_EXT,  graph_buf->pym_v3_buf.ds_out[0].width * graph_buf->pym_v3_buf.ds_out[0].height,
            EGL_DMA_BUF_PLANE1_PITCH_EXT,   graph_buf->pym_v3_buf.ds_out[0].width,
            EGL_NONE
        };

        m_image = eglCreateImage(shared_winsys->egl_display,
                        EGL_NO_CONTEXT, EGL_LINUX_DMA_BUF_EXT,
                        NULL, image_attribs);
        if (m_image == EGL_NO_IMAGE) {
            eglCheckError();
            throw std::runtime_error("create egl image failed");
        }

        glGenTextures(1, &m_texture_id);
        glBindTexture(GL_TEXTURE_EXTERNAL_OES, m_texture_id);
        glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_EXTERNAL_OES, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        shared_winsys->glEGLImageTargetTexture2DOES(GL_TEXTURE_EXTERNAL_OES, m_image);

        textureIdMap[graph_buf->pym_v3_buf.ds_out[0].fd[0]] = m_texture_id;
    }
        // render texture
        glActiveTexture(GL_TEXTURE0);
        glUseProgram(m_program_id);
        glUniform1i(glGetUniformLocation(m_program_id, "m_texture"), 0);

        const GLushort indices[] = {0, 1, 2, 0, 2, 3};

        glBindTexture(GL_TEXTURE_EXTERNAL_OES, m_texture_id);
        glBindVertexArray(m_vao_id);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, indices); //TODO indices could be 0


    // release texture //TODO must destroy each time???
    // glDeleteTextures(1, &m_texture_id);
    // eglDestroyImage(shared_winsys->egl_display, m_image);
}
#endif

