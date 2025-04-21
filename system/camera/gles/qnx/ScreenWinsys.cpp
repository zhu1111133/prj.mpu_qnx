#include "ScreenWinsys.hpp"
#include "logger.hpp"
#include "gles_debug.hpp"

ScreenWinsys::ScreenWinsys()
: glEGLImageTargetTexture2DOES(nullptr), m_egl_image_factory(), m_egl_display(EGL_NO_DISPLAY), m_egl_context(EGL_NO_CONTEXT), m_egl_extension_str_(), m_dummy_swapchain_image_num_(2)
{
    m_disp_fbos[0].reset(new FBO[m_dummy_swapchain_image_num_]());
    m_disp_fbos[1].reset(new FBO[m_dummy_swapchain_image_num_]());
}
ScreenWinsys::~ScreenWinsys(){
    for (int32_t buf_index = 0; buf_index < m_dummy_swapchain_image_num_; ++buf_index)
    {
        hb_mem_free_buf(m_disp_gbufs[0][buf_index].fd[0]);
        hb_mem_free_buf(m_disp_gbufs[1][buf_index].fd[0]);
    }
    deInit();
}

ScreenWinsys::Status ScreenWinsys::initIduBuf(){
    int32_t ret = 0;
    int64_t hb_alloc_flags = HB_MEM_USAGE_CPU_READ_OFTEN |
                             HB_MEM_USAGE_CPU_WRITE_OFTEN |
                             HB_MEM_USAGE_CACHED |
                             HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;

    ret = hb_mem_module_open();
    if (ret != 0)
    {
        loge("hb_mem_module_open failed, ret: %d", ret);
        return Status::EGL_INITIALIZATION_FAILED;
    }

    m_disp_gbufs[0] = new (std::nothrow) hb_mem_graphic_buf_t[m_dummy_swapchain_image_num_]();
    if (m_disp_gbufs[0] == nullptr)
    {
        loge("Alloc hb_mem_common_buf_t failed");
        return Status::EGL_INITIALIZATION_FAILED;
    }

    m_disp_gbufs[1] = new (std::nothrow) hb_mem_graphic_buf_t[m_dummy_swapchain_image_num_]();
    if (m_disp_gbufs[1] == nullptr)
    {
        loge("Alloc hb_mem_common_buf_t failed");
        return Status::EGL_INITIALIZATION_FAILED;
    }

    for(int32_t disp_index = 0; disp_index < 2; ++disp_index){
        for (int32_t buf_index = 0; buf_index < m_dummy_swapchain_image_num_; ++buf_index)
        {
            ret = hb_mem_alloc_graph_buf(m_image_info.width,
                                         m_image_info.height,
                                         m_image_info.hbmem_format(),
                                         hb_alloc_flags, 0, 0, &m_disp_gbufs[disp_index][buf_index]);
            if (ret != 0)
            {
                loge("hb_mem_alloc_graph_buf failed, ret: %d,"
                                 "width: %d, "
                                 "height: %d, "
                                 "hbmem_format: %d",
                                 ret, m_image_info.width,
                                 m_image_info.height,
                                 m_image_info.hbmem_format());
    
                return Status::EGL_INITIALIZATION_FAILED;
            }
        }
    }
    return Status::SUCCESS;
}

ScreenWinsys::Status ScreenWinsys::init()
{
    if (initImageInfo() != Status::SUCCESS)
    {
        loge("Initialize image info failed.");
        return Status::EGL_INITIALIZATION_FAILED;
    }

    if (initEGL() != Status::SUCCESS)
    {
        loge("Initialize EGL failed.");
        return Status::EGL_INITIALIZATION_FAILED;
    }

    if (initIduBuf() != Status::SUCCESS)
    {
        loge("Initialize image info failed.");
        return Status::EGL_INITIALIZATION_FAILED;
    }

    if (createFBO() != Status::SUCCESS)
    {
        loge("createFBO failed.");
        return Status::EGL_INITIALIZATION_FAILED;
    }


    return Status::SUCCESS;
}

void ScreenWinsys::deInit()
{
    int32_t ret = 0;

    if (eglMakeCurrent(m_egl_display, EGL_NO_SURFACE, EGL_NO_SURFACE, m_egl_context) != EGL_TRUE)
    {
        eglCheckError();
    }
    for(int32_t disp_index = 0; disp_index < 2; ++disp_index){
        for (uint32_t image_index = 0; image_index < m_dummy_swapchain_image_num_; ++image_index)
        {
            glDeleteFramebuffers(1, &m_disp_fbos[disp_index][image_index].gl_fbo);
            m_egl_image_factory.release(&m_disp_fbos[disp_index][image_index].image_create_info);
        }
    }

    if (m_egl_display != EGL_NO_DISPLAY)
    {
        if (EGL_TRUE != eglMakeCurrent(m_egl_display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT))
            loge("eglMakeCurrent failed.");
        eglCheckError();
    }

    if (m_egl_display != EGL_NO_DISPLAY && m_egl_context != EGL_NO_CONTEXT)
    {
        if (EGL_TRUE != eglDestroyContext(m_egl_display, m_egl_context))
            loge("eglDestroyContext failed.");
        eglCheckError();
    }

    if (m_egl_display != EGL_NO_DISPLAY)
    {
        if (EGL_TRUE != eglTerminate(m_egl_display))
            loge("eglTerminate failed.");
        eglCheckError();
    }

    if (m_screen_ctx)
    {
        screen_destroy_context(m_screen_ctx);
    }
    eglReleaseThread();
}

ScreenWinsys::Status ScreenWinsys::initImageInfo()
{

    m_image_info.width = 2560;
    m_image_info.height = 1310;
    m_image_info.screen_format = SCREEN_FORMAT_NV12;

    return Status::SUCCESS;
}

ScreenWinsys::Status ScreenWinsys::initEGL()
{
    const EGLint context_attribs[5] =
        {
            EGL_CONTEXT_CLIENT_VERSION, 3,
            EGL_CONTEXT_OPENGL_DEBUG, EGL_TRUE,
            EGL_NONE};
    int32_t flags;
    int32_t winsys_out_type;
    int32_t ret;

    m_egl_display = eglGetDisplay(EGL_DEFAULT_DISPLAY);

    if (m_egl_display == EGL_NO_DISPLAY)
    {
        eglCheckError();
        return Status::EGL_INITIALIZATION_FAILED;
    }

    if (eglInitialize(m_egl_display, nullptr, nullptr) != EGL_TRUE)
    {
        eglCheckError();
        return Status::EGL_INITIALIZATION_FAILED;
    }

    ret = screen_create_context(&m_screen_ctx, (SCREEN_APPLICATION_CONTEXT | SCREEN_BUFFER_PROVIDER_CONTEXT));
    if (ret)
    {
        loge("screen_create_context failed, ret: %d.", ret);
        return Status::EGL_INITIALIZATION_FAILED;
    }
    
    m_egl_extension_str_ = std::string(eglQueryString(m_egl_display, EGL_EXTENSIONS));

    if (m_egl_extension_str_.find("EGL_KHR_no_config_context") == std::string::npos)
    {
        loge("EGL_KHR_no_config_context not supported");
        return Status::EGL_INITIALIZATION_FAILED;
    }

    if (m_egl_extension_str_.find("EGL_KHR_image") == std::string::npos)
    {
        loge("EGL_KHR_image not supported");
        return Status::EGL_INITIALIZATION_FAILED;
    }

    eglBindAPI(EGL_OPENGL_ES_API);

    m_egl_context = eglCreateContext(m_egl_display, EGL_NO_CONFIG_KHR, EGL_NO_CONTEXT, context_attribs);
    if (m_egl_context == EGL_NO_CONTEXT)
    {
        eglCheckError();
        return Status::EGL_INITIALIZATION_FAILED;
    }

    if (eglMakeCurrent(m_egl_display, EGL_NO_SURFACE, EGL_NO_SURFACE, m_egl_context) != EGL_TRUE)
    {
        eglCheckError();
        return Status::EGL_INITIALIZATION_FAILED;
    }

    m_gl_extension_str_ = std::string((char *)glGetString(GL_EXTENSIONS));
    if (m_gl_extension_str_.find("GL_OES_EGL_image") == std::string::npos)
    {
        loge("GL_OES_EGL_image not supported");
        return Status::EGL_INITIALIZATION_FAILED;
    }

    glEGLImageTargetTexture2DOES = (PFNGLEGLIMAGETARGETTEXTURE2DOESPROC)eglGetProcAddress("glEGLImageTargetTexture2DOES");
    if (glEGLImageTargetTexture2DOES == nullptr)
    {
        loge("Failed to get glEGLImageTargetTexture2DOES function ptr");
        return Status::EGL_INITIALIZATION_FAILED;
    }


    // glGetIntegerv(GL_CONTEXT_FLAGS, &flags);
    // if (flags & GL_CONTEXT_FLAG_DEBUG_BIT)
    // {
    //     glEnable(GL_DEBUG_OUTPUT);
    //     glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    //     glDebugMessageCallback(glDebugContexOutput, nullptr);
    //     glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);
    // }
    // else
    // {
    //     loge("Failed to set gles debug context!");

    //     return Status::EGL_INITIALIZATION_FAILED;
    // }


    m_egl_image_factory.m_egl_display = m_egl_display;
    m_egl_image_factory.m_screen_ctx = m_screen_ctx;
    m_egl_image_factory.glEGLImageTargetTexture2DOES = glEGLImageTargetTexture2DOES;

    return Status::SUCCESS;
}

ScreenWinsys::Status ScreenWinsys::createFBO()
{
    int32_t ret;

    for(int32_t disp_index = 0; disp_index < 2; ++disp_index){
        for (int32_t image_index = 0; image_index < m_dummy_swapchain_image_num_; ++image_index)
        {
            m_disp_fbos[disp_index][image_index].image_create_info.image_info = m_image_info;
            m_disp_fbos[disp_index][image_index].image_create_info.virt_addr = m_disp_gbufs[disp_index][image_index].virt_addr[0];

            if (m_egl_image_factory.create(&m_disp_fbos[disp_index][image_index].image_create_info) != EGLIMAGEFactory::Status::SUCCESS)
            {
                loge("EGL image create failed.");
                return Status::EGL_INITIALIZATION_FAILED;
            }
            glGenFramebuffers(1, &m_disp_fbos[disp_index][image_index].gl_fbo);
            eglCheckError();

            glBindFramebuffer(GL_FRAMEBUFFER, m_disp_fbos[disp_index][image_index].gl_fbo);
            eglCheckError();

            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_EXTERNAL_OES, m_disp_fbos[disp_index][image_index].image_create_info.gl_tex, 0);
            eglCheckError();

            if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
            {
                loge("FBO create failed.");
                return Status::EGL_INITIALIZATION_FAILED;
            }
        }
    }

    glViewport(0, 0, 2560, 1310);
    eglCheckError();

    return Status::SUCCESS;
}

void ScreenWinsys::pBufferToFBO(GLuint fbo)
{
    // Bind the Pbuffer Surface to the read framebuffer and the FBO to the draw framebuffer
    glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo);

    // Perform the blit operation
    glBlitFramebuffer(0, 0, m_image_info.width, m_image_info.height, 0, 0, m_image_info.width, m_image_info.height, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    glFinish();
}
