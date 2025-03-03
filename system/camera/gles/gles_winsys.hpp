#ifndef GLES_WINSYS_HPP
#define GLES_WINSYS_HPP

#include <stdint.h>
#include <string>
#include <vector>
#include <gbm/gbm.h>
#include <GLES3/gl32.h>
#include <GLES2/gl2ext.h>
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <wayland-client.h>
#include <wayland-egl.h>
#include "xdg-shell-client-protocol.h"
#include "drm_utils.hpp"

class egl_winsys
{
public:
    enum {
        INIT_SUCCESS,
        DUMP_SUCCESS = 0,
        RUN_SUCCESS = 0,
        INIT_FAILED,
        DUMP_FAILED,
        RUN_FAILED
    };
    EGLint pbuffer_attribs[5] =
    {
        EGL_WIDTH, 2,
        EGL_HEIGHT, 2,
        EGL_NONE
    };
    const EGLint context_attribs[5] =
    {
        EGL_CONTEXT_CLIENT_VERSION, 3,
        EGL_CONTEXT_OPENGL_DEBUG, EGL_TRUE,
        EGL_NONE
    };

    egl_winsys(int32_t width, int32_t height);
    virtual ~egl_winsys() { /* Do nothing */ };
    virtual int32_t init(void) = 0;
    virtual void de_init(void) = 0;
    virtual int32_t dump_one_image(void) = 0;
    virtual int32_t get_frame(void* buf, uint32_t& size) = 0;
    virtual int32_t flip() = 0;
    void make_draw_current(void);
    void swap(void);
    int32_t set_gles_debug_output_context(void);

    int32_t win_w;
    int32_t win_h;
    EGLConfig egl_config;
    EGLDisplay egl_display;
    EGLNativeWindowType egl_window;
    EGLContext egl_context;
    EGLSurface egl_surface;

    PFNGLEGLIMAGETARGETTEXTURE2DOESPROC glEGLImageTargetTexture2DOES;
};

class egl_gbm_drm_init : public egl_winsys
{
public:
    egl_gbm_drm_init(int32_t win_w, int32_t win_h, bool enableDrm = false);
    ~egl_gbm_drm_init(void);
    int32_t init(void) override;
    void de_init(void) override;
    int32_t dump_one_image(void) override;
    int32_t get_frame(void* buf, uint32_t& size) override;
    int32_t flip() override;

    struct gbm_device *gbm_device;
    int32_t drm_fd;

private:
    struct DRMFBState
    {
        int32_t fd;
        gbm_bo* bo;
        uint32_t fb_id;
    };

    /* For simplicity, we fix gpu's export image format to nv12, which contains 2 planes */
    enum DUMP_OUT_IMAGE_INFO {
        PLANE_INDEX0,
        PLANE_INDEX1,
        PLANE_NUM,
        DUMP_OUT_FILE_STR_MAX_LENGTH = 100,
    };

    int32_t init_drm();
    int32_t gbm_device_create(void);
    int32_t egl_create_window(void);
    DRMFBState* fb_get_from_bo(gbm_bo* bo);
    int32_t check_for_page_flip(int32_t timeout_ms);
    static void fb_destroy_callback(gbm_bo* bo, void* data);
    static void page_flip_handler(int32_t fd, uint32_t frame, uint32_t sec,
                                      uint32_t usec, void* data);

    bool enable_drm_;
    bool crtc_set_;
    uint32_t plane_id_;
    drmModeRes* resources_;
    drmModeConnector* connector_;
    drmModeEncoder* encoder_;
    drmModeCrtcPtr crtc_;
    drmModeModeInfo* mode_;
    drmModeAtomicReq *req_;
    gbm_bo* pending_bo_;
    gbm_bo* flipped_bo_;
    gbm_bo* presented_bo_;
    static void * user_data_;
};

class egl_wayland_init : public egl_winsys
{
public:
    egl_wayland_init(int32_t screen_width, int32_t screen_height);
    ~egl_wayland_init();
    int32_t init(void) override;
    void de_init(void) override;
    int32_t dump_one_image(void) override;
    int32_t get_frame(void* buf, uint32_t& size) override;
    int32_t flip() override;

    static struct wl_compositor *compositor;
    static struct xdg_wm_base *xdg_shell;

    struct xdg_surface_listener surface_listener;
    struct wl_registry_listener registry_listener;
    struct wl_region *region;
    struct wl_surface *surface;
    struct wl_display *display;
    struct wl_registry *registry;
    struct xdg_surface *shell_surface;
    struct xdg_toplevel *toplevel;
    struct wl_list output_list;

private:
    using configure = void(*)(void *data, struct xdg_surface *xdg_surface, uint32_t serial);
    using global = void (*)(void *data, struct wl_registry *wl_registry, uint32_t name, const char *interface, uint32_t version);
    using global_remove = void (*)(void *data, struct wl_registry *wl_registry, uint32_t name);

    static void handle_configure(void *data, struct xdg_surface *surface, uint32_t serial);
    static void global_registry_handler(void *data, struct wl_registry *registry, uint32_t id,
                                        const char *interface, uint32_t version);
    static void global_registry_remover(void *data, struct wl_registry *registry, uint32_t id);

    enum DUMP_OUT_IMAGE_INFO {
        SLEEP_TIME = 2,
    };
};

#endif