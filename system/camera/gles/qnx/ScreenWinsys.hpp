#ifndef SCREEN_WINSYS_HPP
#define SCREEN_WINSYS_HPP
#include <cstdint>
#include <string>
#include <vector>
#include <queue>
#include <thread>
#include <condition_variable>
#include <mutex>
#include <memory>
#include <GLES3/gl32.h>
#include <GLES2/gl2ext.h>
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <sys/keycodes.h>
#include <screen/screen.h>

#include "gles_helper.hpp"
using namespace gpus::glesc;
class ScreenWinsys {
public:
    enum class WinSysOutType {
        WIN_OUT_NV12,
        WIN_OUT_RGBA8888,
        WIN_OUT_TYPE_NUM
    };

    class FBO
    {
    public:
        EGLIMAGEFactory::ImageCreateInfo image_create_info;
        GLuint gl_fbo;
        GLuint m_gl_tex_;
    };

    enum class Status
    {
        SUCCESS,
        EGL_INITIALIZATION_FAILED,
        DUMMY_SWAPCHAIN_INITIALIZATION_FAILED,
    };

    static ScreenWinsys& getInstance() {
        static ScreenWinsys instance;
        return instance;
    }

    ScreenWinsys(const ScreenWinsys&) = delete;
    ScreenWinsys& operator=(const ScreenWinsys&) = delete;
    Status init(void);
    void deInit(void);
    inline int32_t getSwapchainImageNum() { return m_dummy_swapchain_image_num_; }

    struct ImageInfo m_image_info;
    PFNGLEGLIMAGETARGETTEXTURE2DOESPROC glEGLImageTargetTexture2DOES;
    std::unique_ptr<FBO[]> m_disp_fbos[2];
    hb_mem_graphic_buf_t *m_disp_gbufs[2];
    EGLIMAGEFactory m_egl_image_factory;
    screen_context_t m_screen_ctx;
    EGLDisplay m_egl_display;
    EGLContext m_egl_context;
    const int32_t m_dummy_swapchain_image_num_;

    void pBufferToFBO(GLuint fbo);
private:
    ScreenWinsys();
    ~ScreenWinsys();

    Status initEGL();
    Status initImageInfo();
    Status createFBO();
    Status initIduBuf();

    std::string m_egl_extension_str_;
	std::string m_gl_extension_str_;

};

#endif // SCREEN_WINSYS_HPP