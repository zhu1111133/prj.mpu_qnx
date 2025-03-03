#include <algorithm>
#include <errno.h>
#include <fcntl.h>
#include <iostream>
#include <istream>
#include <sstream>
#include <unistd.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include "gles_winsys.hpp"
#include "gles_debug.hpp"
#include "file_utils.hpp"
#include "xdg-shell-client-protocol.h"
#include "logger.hpp"
#include "hb_vio_interface.h"
typedef struct dma_buf_sync_s
{
    uint64_t flags;
} dma_buf_sync_t;

#define DMA_BUF_BASE 'b'
#define DMA_BUF_IOCTL_SYNC _IOW(DMA_BUF_BASE, 0, struct dma_buf_sync_s)
#define DMA_BUF_SYNC_READ (1 << 0)
#define DMA_BUF_SYNC_WRITE (2 << 0)
#define DMA_BUF_SYNC_RW (DMA_BUF_SYNC_READ | DMA_BUF_SYNC_WRITE)
#define DMA_BUF_SYNC_START (0 << 2)
#define DMA_BUF_SYNC_END (1 << 2)

const char *default_drm_device = "/dev/dri/card0";

egl_winsys::egl_winsys(int32_t width, int32_t height)
    : win_w				(width)
    , win_h				(height)
    , egl_config			(NULL)
    , egl_display			(EGL_NO_DISPLAY)
    , egl_window			(NULL)
    , egl_context			(EGL_NO_CONTEXT)
    , egl_surface			(EGL_NO_SURFACE)
    , glEGLImageTargetTexture2DOES	(nullptr)
{
}

void egl_winsys::make_draw_current(void)
{
    eglMakeCurrent(egl_display, egl_surface, egl_surface, egl_context);
    eglSwapInterval(egl_display, 1);
}

void egl_winsys::swap(void)
{
    int32_t ret = RUN_SUCCESS;
    eglSwapBuffers(egl_display, egl_surface);
}

int32_t egl_winsys::set_gles_debug_output_context(void)
{
    int32_t flags;

    make_draw_current();
    glGetIntegerv(GL_CONTEXT_FLAGS, &flags);
    if (flags & GL_CONTEXT_FLAG_DEBUG_BIT) {
        glEnable(GL_DEBUG_OUTPUT);
        glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
        glDebugMessageCallback(glDebugContexOutput, nullptr);
        glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);
    } else {
        std::cout << "Failed to set gles debug context!" << std::endl;
        return -INIT_FAILED;
    }

    return INIT_SUCCESS;
}

void *egl_gbm_drm_init::user_data_ = nullptr;

egl_gbm_drm_init::egl_gbm_drm_init(int32_t win_w, int32_t win_h, bool enableDrm)
    : egl_winsys(win_w, win_h)
    , enable_drm_		(enableDrm)
    , gbm_device		(nullptr)
    , drm_fd		(-1)
    , crtc_set_		(false)
    , resources_		(nullptr)
    , connector_		(nullptr)
    , encoder_		(nullptr)
    , crtc_			(NULL)
    , mode_			(nullptr)
    , pending_bo_		(nullptr)
    , flipped_bo_		(nullptr)
    , presented_bo_		(nullptr)
{
    user_data_ = (void *)this;
}

egl_gbm_drm_init::~egl_gbm_drm_init(void)
{
}

int32_t egl_gbm_drm_init::init()
{
    int32_t ret = INIT_SUCCESS;
    EGLBoolean res;
    EGLint num_configs;

    const EGLint window_config_attribs[] =
    {
        EGL_SURFACE_TYPE,              EGL_WINDOW_BIT,
        EGL_RENDERABLE_TYPE,           EGL_OPENGL_ES2_BIT,
        EGL_COLOR_BUFFER_TYPE,         EGL_YUV_BUFFER_EXT,
        EGL_YUV_SUBSAMPLE_EXT,         EGL_YUV_SUBSAMPLE_4_2_0_EXT,
        EGL_YUV_NUMBER_OF_PLANES_EXT,  2,
        EGL_YUV_ORDER_EXT,             EGL_YUV_ORDER_YUV_EXT,
        EGL_YUV_DEPTH_RANGE_EXT,       EGL_YUV_DEPTH_RANGE_FULL_EXT,
        EGL_YUV_PLANE_BPP_EXT,         EGL_YUV_PLANE_BPP_8_EXT,
        EGL_YUV_CSC_STANDARD_EXT,      EGL_YUV_CSC_STANDARD_709_EXT,
        EGL_NONE
    };

    drm_fd = open(default_drm_device, O_RDWR);
    ASSERT_TRUE_WITH_RETURN_VAL(drm_fd >= 0, -INIT_FAILED);

    ret = gbm_device_create();
    ASSERT_TRUE_WITH_RETURN_VAL(ret == INIT_SUCCESS, -INIT_FAILED);

    if (enable_drm_) {
        ret = init_drm();
        ASSERT_TRUE_WITH_RETURN_VAL(ret == 0, -INIT_FAILED);
    }

    egl_display = eglGetPlatformDisplay(EGL_PLATFORM_GBM_KHR, (EGLNativeDisplayType)gbm_device, nullptr);
    ASSERT_TRUE_WITH_RETURN_VAL(egl_display != EGL_NO_DISPLAY, -INIT_FAILED);

    res = eglInitialize(egl_display, NULL, NULL);
    ASSERT_TRUE_WITH_RETURN_VAL(res == EGL_TRUE, -INIT_FAILED);

    res = eglChooseConfig(egl_display, window_config_attribs,
            &egl_config, 1, &num_configs);
    ASSERT_TRUE_WITH_RETURN_VAL(res == EGL_TRUE, -INIT_FAILED);
    ASSERT_TRUE_WITH_RETURN_VAL(num_configs == 1, -INIT_FAILED);

    ret = egl_create_window();
    ASSERT_TRUE_WITH_RETURN_VAL(ret == INIT_SUCCESS, -INIT_FAILED);

    eglBindAPI(EGL_OPENGL_ES_API);
    ASSERT_TRUE_WITH_RETURN_VAL(eglGetError() == EGL_SUCCESS, -INIT_FAILED);
    egl_context = eglCreateContext(egl_display, egl_config,
        EGL_NO_CONTEXT, context_attribs);
    ASSERT_TRUE_WITH_RETURN_VAL(egl_context != EGL_NO_CONTEXT, -INIT_FAILED);

    egl_surface = eglCreateWindowSurface(egl_display,
            egl_config, egl_window, NULL);
    ASSERT_TRUE_WITH_RETURN_VAL(egl_surface != EGL_NO_SURFACE, -INIT_FAILED);
    glEGLImageTargetTexture2DOES = (PFNGLEGLIMAGETARGETTEXTURE2DOESPROC)eglGetProcAddress("glEGLImageTargetTexture2DOES");

    return INIT_SUCCESS;
}

void egl_gbm_drm_init::de_init()
{
    EGLBoolean res;

    if (egl_display != EGL_NO_DISPLAY) {
        res = eglMakeCurrent(egl_display, EGL_NO_SURFACE,
                    EGL_NO_SURFACE, EGL_NO_CONTEXT);
        CHECK(res == EGL_TRUE);
    }

    if (egl_display != EGL_NO_DISPLAY && egl_context != EGL_NO_CONTEXT) {
        res = eglDestroyContext(egl_display, egl_context);
        CHECK(res == EGL_TRUE);
    }

    if (egl_display != EGL_NO_DISPLAY && egl_surface != EGL_NO_SURFACE) {
        res = eglDestroySurface(egl_display, egl_surface);
        CHECK(res == EGL_TRUE);
    }

    if (egl_display != EGL_NO_DISPLAY) {
        res = eglTerminate(egl_display);
        CHECK(res == EGL_TRUE);
    }

    if (egl_window != NULL)
        gbm_surface_destroy((struct gbm_surface *)egl_window);

    res = eglReleaseThread();
    CHECK(res == EGL_TRUE);

    if (gbm_device) {
        gbm_device_destroy(gbm_device);
        gbm_device = nullptr;
    }

    if (connector_) {
        drmModeFreeCrtc(crtc_);
        crtc_ = nullptr;
    }

    if (connector_) {
        drmModeFreeConnector(connector_);
        connector_ = nullptr;
    }
    if (encoder_) {
        drmModeFreeEncoder(encoder_);
        encoder_ = nullptr;
    }
    if (resources_) {
        drmModeFreeResources(resources_);
        resources_ = nullptr;
    }

    if (drm_fd >= 0) {
        close(drm_fd);
        drm_fd = -1;
    }
}

int32_t egl_gbm_drm_init::gbm_device_create(void)
{
    gbm_device = gbm_create_device(drm_fd);
    ASSERT_TRUE_WITH_RETURN_VAL(gbm_device != nullptr, -INIT_FAILED);
    return INIT_SUCCESS;
}

int32_t egl_gbm_drm_init::egl_create_window(void)
{
    EGLBoolean egl_res;
    EGLint egl_native_id;

    egl_res = eglGetConfigAttrib(egl_display, egl_config,
            EGL_NATIVE_VISUAL_ID, &egl_native_id);
    ASSERT_TRUE_WITH_RETURN_VAL(egl_res == EGL_TRUE, -INIT_FAILED);

    egl_window = (EGLNativeWindowType)gbm_surface_create(gbm_device, win_w, win_h, egl_native_id,
                                 GBM_BO_USE_SCANOUT | GBM_BO_USE_RENDERING);
    ASSERT_TRUE_WITH_RETURN_VAL(egl_window != NULL, -INIT_FAILED);

    return INIT_SUCCESS;
}

int32_t egl_gbm_drm_init::dump_one_image()
{
    struct gbm_bo *front_bo;
    int32_t ret;
    char nv12_y_plane_filename[DUMP_OUT_FILE_STR_MAX_LENGTH] = {'\0'};
    uint64_t nv12_file_size[PLANE_NUM] = {
        ((uint64_t)win_w * (uint64_t)win_h),
        ((uint64_t)win_w * (uint64_t)win_h / 2),
    };
    uint8_t *buf[PLANE_NUM];
    uint32_t image_fd[PLANE_NUM];
    uint32_t offset;
    off_t page_offset;
    int32_t page_size;
    uint32_t height;
    uint32_t stride;
    uint32_t size;
    dma_buf_sync_t start_args = { DMA_BUF_SYNC_START | DMA_BUF_SYNC_RW };
    dma_buf_sync_t end_args = { DMA_BUF_SYNC_END | DMA_BUF_SYNC_RW };

    snprintf(nv12_y_plane_filename, DUMP_OUT_FILE_STR_MAX_LENGTH, "dump_out_raw_image_nv12_%dx%d.yuv", win_w, win_h);

    eglWaitNative(EGL_CORE_NATIVE_ENGINE);

    front_bo = gbm_surface_lock_front_buffer((struct gbm_surface *)egl_window);
    ASSERT_TRUE_WITH_RETURN_VAL(front_bo != nullptr, -DUMP_FAILED);

    for (uint32_t plane = PLANE_INDEX0; plane < PLANE_NUM; ++plane)
    {
        image_fd[plane] = gbm_bo_get_fd_for_plane(front_bo, plane);
    }

    page_size = sysconf(_SC_PAGE_SIZE);
    for (uint32_t plane = PLANE_INDEX0; plane < PLANE_NUM; ++plane)
    {
        offset = gbm_bo_get_offset(front_bo, plane);
        page_offset = offset / page_size * page_size;
        offset -= page_offset;

        height = gbm_bo_get_height(front_bo);

        stride = gbm_bo_get_stride_for_plane(front_bo, plane);
        size = stride * height / (plane + 1) + offset;
        LogW << "size: " << size << "height" << height << "stride" << stride << "offset" << offset << "page_offset" << page_offset << "page_size" << page_size;
        buf[plane] = (uint8_t *)mmap(NULL, size, PROT_READ, MAP_SHARED, image_fd[plane], page_offset);
        buf[plane] = buf[plane] + offset;
        if (buf[plane] == ((uint8_t *) MAP_FAILED)) {
            printf("MAP_FAILED, "
                   "errno: %d\n, size: %d, "
                   "image_fd: %d, offset: %d, "
                   "page_size: %d, page_offset: %ld\n",
                   errno, size, image_fd[plane], offset, page_size, page_offset);
            return -DUMP_FAILED;
        }
    }

    for (uint32_t plane = PLANE_INDEX0; plane < PLANE_NUM; ++plane)
    {
        ret = ioctl(image_fd[plane], DMA_BUF_IOCTL_SYNC, &start_args.flags);
    }

    ret = disp_save_file(nv12_y_plane_filename, buf, nv12_file_size, 2);
    ASSERT_TRUE_WITH_RETURN_VAL(ret == 0, -DUMP_FAILED);

    for (uint32_t plane = 0; plane < 2; ++plane)
    {
        ret = ioctl(image_fd[plane], DMA_BUF_IOCTL_SYNC, &end_args.flags);
        close(image_fd[plane]);
    }

    gbm_surface_release_buffer((struct gbm_surface *)egl_window, front_bo);

    return DUMP_SUCCESS;
}

int32_t egl_gbm_drm_init::get_frame(void* data, uint32_t& size)
{
    if(data == nullptr) {
        return -DUMP_FAILED;
    }

    struct gbm_bo *front_bo;
    int32_t ret;
    char nv12_y_plane_filename[DUMP_OUT_FILE_STR_MAX_LENGTH] = {'\0'};
    uint64_t nv12_file_size[PLANE_NUM] = {
        ((uint64_t)win_w * (uint64_t)win_h),
        ((uint64_t)win_w * (uint64_t)win_h / 2),
    };
    // uint8_t *buf[PLANE_NUM];
    hb_vio_buffer_t* buf = static_cast<hb_vio_buffer_t*>(data);
    uint32_t image_fd[PLANE_NUM];
    uint32_t offset;
    off_t page_offset;
    int32_t page_size;
    uint32_t height;
    uint32_t stride;
    // uint32_t size;
    dma_buf_sync_t start_args = { DMA_BUF_SYNC_START | DMA_BUF_SYNC_RW };
    dma_buf_sync_t end_args = { DMA_BUF_SYNC_END | DMA_BUF_SYNC_RW };

    snprintf(nv12_y_plane_filename, DUMP_OUT_FILE_STR_MAX_LENGTH, "dump_out_raw_image_nv12_%dx%d.yuv", win_w, win_h);

    eglWaitNative(EGL_CORE_NATIVE_ENGINE);

    front_bo = gbm_surface_lock_front_buffer((struct gbm_surface *)egl_window);
    ASSERT_TRUE_WITH_RETURN_VAL(front_bo != nullptr, -DUMP_FAILED);

    for (uint32_t plane = PLANE_INDEX0; plane < PLANE_NUM; ++plane)
    {
        image_fd[plane] = gbm_bo_get_fd_for_plane(front_bo, plane);
    }

    page_size = sysconf(_SC_PAGE_SIZE);
    for (uint32_t plane = PLANE_INDEX0; plane < PLANE_NUM; ++plane)
    {
        offset = gbm_bo_get_offset(front_bo, plane);
        page_offset = offset / page_size * page_size;
        offset -= page_offset;

        height = gbm_bo_get_height(front_bo);

        stride = gbm_bo_get_stride_for_plane(front_bo, plane);
        size = stride * height / (plane + 1) + offset;
        LogW << "size: " << size;
        buf->img_addr.addr[plane] = (char *)mmap(NULL, size, PROT_READ, MAP_SHARED, image_fd[plane], page_offset);
        buf->img_addr.addr[plane] = buf->img_addr.addr[plane]+ offset;
        if (buf->img_addr.addr[plane] == ((char *) MAP_FAILED)) {
            printf("MAP_FAILED, "
                   "errno: %d\n, size: %d, "
                   "image_fd: %d, offset: %d, "
                   "page_size: %d, page_offset: %ld\n",
                   errno, size, image_fd[plane], offset, page_size, page_offset);
            return -DUMP_FAILED;
        }
    }

    for (uint32_t plane = PLANE_INDEX0; plane < PLANE_NUM; ++plane)
    {
        ret = ioctl(image_fd[plane], DMA_BUF_IOCTL_SYNC, &start_args.flags);
    }

    // ret = disp_save_file(nv12_y_plane_filename, buf, nv12_file_size, 2);
    // ASSERT_TRUE_WITH_RETURN_VAL(ret == 0, -DUMP_FAILED);

    for (uint32_t plane = 0; plane < 2; ++plane)
    {
        ret = ioctl(image_fd[plane], DMA_BUF_IOCTL_SYNC, &end_args.flags);
        close(image_fd[plane]);
    }

    gbm_surface_release_buffer((struct gbm_surface *)egl_window, front_bo);

    return DUMP_SUCCESS;
}

int32_t egl_gbm_drm_init::init_drm()
{
    uint32_t bestArea(0);
    drmModeModeInfo* curMode;

    resources_ = drmModeGetResources(drm_fd);
    if (!resources_) {
        std::cout << "Failed to get drm resources" << std::endl;
        return -INIT_FAILED;
    }

    for (int32_t c = 0; c < resources_->count_connectors; c++) {
        connector_ = drmModeGetConnector(drm_fd, resources_->connectors[c]);
        if (DRM_MODE_CONNECTED == connector_->connection) {
            break;
        }
        drmModeFreeConnector(connector_);
        connector_ = 0;
    }

    if (!connector_) {
        std::cout << "Failed to get drm connector" << std::endl;
        return -INIT_FAILED;
    }

    for (int32_t m = 0; m < connector_->count_modes; m++) {
        curMode = &connector_->modes[m];
        uint32_t curArea = curMode->hdisplay * curMode->vdisplay;
        if (curArea > bestArea) {
            bestArea = curArea;

            if (curMode->hdisplay >= win_w && curMode->vdisplay >= win_h) {
                mode_ = curMode;
                break;
            }
        }
    }

    if (!mode_) {
        std::cout << "Failed to find a suitable mode" << std::endl;
        return -INIT_FAILED;
    }

    for (int32_t e = 0; e < resources_->count_encoders; e++) {
        bool found = false;
        encoder_ = drmModeGetEncoder(drm_fd, resources_->encoders[e]);
        for (int32_t ce = 0; ce < connector_->count_encoders; ce++) {
            if (encoder_ && encoder_->encoder_id == connector_->encoders[ce]) {
                found = true;
                break;
            }
        }
        if (found) {
            break;
        }
        drmModeFreeEncoder(encoder_);
        encoder_ = 0;
    }

    if (!encoder_) {
        for (int32_t e = 0; e < connector_->count_encoders; e++) {
            encoder_ = drmModeGetEncoder(drm_fd, connector_->encoders[e]);
            for (int32_t c = 0; c < resources_->count_crtcs; c++) {
                if (encoder_->possible_crtcs & (1 << c)) {
                    encoder_->crtc_id = resources_->crtcs[c];
                    break;
                }
            }
            if (encoder_->crtc_id) {
                break;
            }

            drmModeFreeEncoder(encoder_);
            encoder_ = 0;
        }
    }

    if (!encoder_) {
        std::cout << "Failed to find a suitable encoder" << std::endl;
        return -INIT_FAILED;
    }

    crtc_ = drmModeGetCrtc(drm_fd, encoder_->crtc_id);
    if (!crtc_) {
        for (int32_t c = 0; c < resources_->count_crtcs; c++) {
            if (encoder_->possible_crtcs & (1 << c)) {
                encoder_->crtc_id = resources_->crtcs[c];
                break;
            }
        }
    }

    drmSetClientCap(drm_fd, DRM_CLIENT_CAP_UNIVERSAL_PLANES, 1);
    drmSetClientCap(drm_fd, DRM_CLIENT_CAP_ATOMIC, 1);

    return INIT_SUCCESS;
}

egl_gbm_drm_init::DRMFBState* egl_gbm_drm_init::fb_get_from_bo(gbm_bo* bo)
{
    DRMFBState* fb = reinterpret_cast<DRMFBState*>(gbm_bo_get_user_data(bo));
    uint32_t width = gbm_bo_get_width(bo);
    uint32_t height = gbm_bo_get_height(bo);
    uint32_t handles[4] = { 0, }, strides[4] = { 0, }, offsets[4] = { 0, };
    uint32_t format = gbm_bo_get_format(bo);
    uint32_t fb_id(0);
    int32_t status;
    int32_t i;

    if (!bo) {
        return NULL;
    }

    if (fb) {
        return fb;
    }

    for (i = 0; i < gbm_bo_get_plane_count(bo); i++) {
        handles[i] = gbm_bo_get_handle_for_plane(bo, i).u32;
        strides[i] = gbm_bo_get_stride_for_plane(bo, i);
        offsets[i] = gbm_bo_get_offset(bo, i);
    }

    status = drmModeAddFB2(drm_fd, width, height, format, handles,
                           strides, offsets, &fb_id, 0);
    if (status < 0) {
        std::cout << "Failed to create FB" << std::endl;
        return nullptr;
    }

    fb = new DRMFBState();
    fb->fd = drm_fd;
    fb->bo = bo;
    fb->fb_id = fb_id;

    gbm_bo_set_user_data(bo, fb, fb_destroy_callback);
    return fb;
}

int32_t egl_gbm_drm_init::flip()
{
    int32_t ret = RUN_SUCCESS;
    DRMFBState* pending_fb = nullptr;
    int32_t status;

    if (enable_drm_ != true) {
        return RUN_SUCCESS;
    }

    if (drmSetMaster(drm_fd) < 0) {
        std::cout << "Failed to become DRM master" << std::endl;
        return -RUN_FAILED;
    }

    if (pending_bo_)
        gbm_surface_release_buffer((struct gbm_surface *)egl_window, pending_bo_);
    pending_bo_ = gbm_surface_lock_front_buffer((struct gbm_surface *)egl_window);

        pending_fb = fb_get_from_bo(pending_bo_);

    if (!pending_bo_ || !pending_fb) {
        std::cout << "Failed to get gbm front buffer" << std::endl;
        return -RUN_FAILED;
    }

        check_for_page_flip(0);

    /* If a flip is not in progress we can schedule another one. */
    if (!flipped_bo_) {
        if (!crtc_set_) {
            drmModePlaneRes *plane_res = drmModeGetPlaneResources(drm_fd);
            uint32_t property_active_id, property_mode_id, property_crtc_id;
            uint32_t blob_id;
            drmModeObjectProperties *props;
            drmModeAtomicReq *req;

            // plane 0 supports yuv format
            plane_id_ = plane_res->planes[0];
            drmModeFreePlaneResources(plane_res);

            props = drmModeObjectGetProperties(drm_fd, connector_->connector_id, DRM_MODE_OBJECT_CONNECTOR);
            property_crtc_id = get_drm_property_id(drm_fd, props, "CRTC_ID");
            drmModeFreeObjectProperties(props);

            props = drmModeObjectGetProperties(drm_fd, encoder_->crtc_id, DRM_MODE_OBJECT_CRTC);
            property_active_id = get_drm_property_id(drm_fd, props, "ACTIVE");
            property_mode_id  = get_drm_property_id(drm_fd, props, "MODE_ID");
            drmModeFreeObjectProperties(props);

            drmModeCreatePropertyBlob(drm_fd, mode_, sizeof(*mode_), &blob_id);

            req = drmModeAtomicAlloc();
            if (req == nullptr) {
                std::cout << "drmModeAtomicAlloc failed, exiting..." << std::endl;
                exit(EXIT_FAILURE);
            }
            drmModeAtomicAddProperty(req, encoder_->crtc_id, property_active_id, 1);
            drmModeAtomicAddProperty(req, encoder_->crtc_id, property_mode_id, blob_id);
            drmModeAtomicAddProperty(req, connector_->connector_id, property_crtc_id, encoder_->crtc_id);
            status = drmModeAtomicCommit(drm_fd, req, DRM_MODE_ATOMIC_ALLOW_MODESET, NULL);
            drmModeAtomicFree(req);

            if (status >= 0) {
                crtc_set_ = true;

                status = drmModeSetPlane(drm_fd, plane_id_, encoder_->crtc_id, pending_fb->fb_id, 0,
                             0, 0, win_w, win_h,
                             0, 0, uint32_t(win_w) << 16, uint32_t(win_h) << 16);
                if (status < 0) {
                    std::cout << "Failed to set plane_id_: " << status << std::endl;
                    return -RUN_FAILED;
                }

                if (presented_bo_) {
                    gbm_surface_release_buffer((struct gbm_surface *)egl_window, presented_bo_);
                }

                presented_bo_ = pending_bo_;
                flipped_bo_ = nullptr;
                pending_bo_ = nullptr;
            } else {
                std::cout << "Failed to set crtc: " << status << std::endl;
                return -RUN_FAILED;
            }

            return RUN_SUCCESS;
        }

        status = drmModeSetPlane(drm_fd, plane_id_, encoder_->crtc_id, pending_fb->fb_id, DRM_MODE_PAGE_FLIP_EVENT,
                         0, 0, win_w, win_h,
                         0, 0, uint32_t(win_w) << 16, uint32_t(win_h) << 16);
        if (status < 0) {
            std::cout << "Failed to enqueue page flip, status: " << status << std::endl;
            return -RUN_FAILED;
        }

        flipped_bo_ = pending_bo_;
        pending_bo_ = nullptr;
    }

    while (!gbm_surface_has_free_buffers((struct gbm_surface *)egl_window) && check_for_page_flip(-1) >= 0) {
        continue;
    }

       return RUN_SUCCESS;
}

int32_t egl_gbm_drm_init::check_for_page_flip(int32_t timeout_ms)
{
    fd_set fds;
    drmEventContext evCtx;
    int32_t status;
    struct timeval timeout = {0, timeout_ms * 1000};

    FD_ZERO(&fds);
    FD_SET(drm_fd, &fds);

    memset(&evCtx, 0, sizeof(evCtx));
    evCtx.version = 2;
    evCtx.page_flip_handler = page_flip_handler;

    status = select(drm_fd + 1, &fds, 0, 0, timeout_ms < 0 ? nullptr : &timeout);
    if (status == 1)
        drmHandleEvent(drm_fd, &evCtx);

    return status;
}

void egl_gbm_drm_init::fb_destroy_callback(gbm_bo* bo, void* data)
{
    DRMFBState* fb = reinterpret_cast<DRMFBState*>(data);

    if (fb && fb->fb_id) {
        drmModeRmFB(fb->fd, fb->fb_id);
    }
    delete fb;
}

void egl_gbm_drm_init::page_flip_handler(int32_t/*  fd */, uint32_t /* frame */, uint32_t /* sec */, uint32_t /* usec */, void* data)
{
    egl_gbm_drm_init* state = reinterpret_cast<egl_gbm_drm_init*>(user_data_);

    if (state->presented_bo_) {
        gbm_surface_release_buffer((struct gbm_surface *)state->egl_window, state->presented_bo_);
    }
    state->presented_bo_ = state->flipped_bo_;
    state->flipped_bo_ = nullptr;
}

struct wl_compositor *egl_wayland_init::compositor = NULL;
struct xdg_wm_base *egl_wayland_init::xdg_shell = NULL;

egl_wayland_init::egl_wayland_init(int32_t screen_width, int32_t screen_height)
    : egl_winsys(screen_width, screen_height)
    , surface_listener		()
    , registry_listener		()
    , region				(nullptr)
    , surface				(nullptr)
    , display				(nullptr)
    , registry				(nullptr)
    , shell_surface			(nullptr)
    , toplevel				(nullptr)
{
}

egl_wayland_init::~egl_wayland_init(void)
{
}

int32_t egl_wayland_init::init()
{
    surface_listener = {
        .configure = configure(&handle_configure)
    };
    registry_listener = {
        global(&global_registry_handler),
        global_remove(&global_registry_remover),
    };

    display = wl_display_connect(NULL);
    if (display == NULL)
    {
        std::cout << "Can't connect to display" << std::endl;
        return -INIT_FAILED;
    }

    struct wl_registry *registry = wl_display_get_registry(display);
    if (!registry)
    {
        std::cout << "Cannot get registry" << std::endl;
    }

    wl_registry_add_listener(registry, &registry_listener, &display);

    wl_display_roundtrip(display);

    if (compositor == NULL)
    {
        std::cout << "Can't find compositor" << std::endl;
        return -INIT_FAILED;
    }

    surface = wl_compositor_create_surface(compositor);
    if (surface == NULL)
    {
        std::cout << "Can't create surface" << std::endl;
        return -INIT_FAILED;
    }

    if (!xdg_shell)
    {
        std::cout << "Cannot bind to shell" << std::endl;
        return -INIT_FAILED;
    }
    shell_surface = xdg_wm_base_get_xdg_surface(xdg_shell, surface);
    if (shell_surface == NULL)
    {
        std::cout << "Can't create shell surface" << std::endl;
        return -INIT_FAILED;
    }
    xdg_surface_add_listener(shell_surface, &surface_listener, NULL);
    toplevel = xdg_surface_get_toplevel(shell_surface);
    wl_surface_commit(surface);
    wl_display_dispatch(display);

    region = wl_compositor_create_region(compositor);
    wl_region_add(region, 0, 0, win_w, win_h);
    wl_surface_set_opaque_region(surface, region);

    EGLint major, minor, config_count, tmp_n;
    EGLint config_attribs[] = {
        EGL_SURFACE_TYPE,              EGL_WINDOW_BIT,
        EGL_RENDERABLE_TYPE,           EGL_OPENGL_ES2_BIT,
        EGL_COLOR_BUFFER_TYPE,         EGL_YUV_BUFFER_EXT,
        EGL_YUV_SUBSAMPLE_EXT,         EGL_YUV_SUBSAMPLE_4_2_0_EXT,
        EGL_YUV_NUMBER_OF_PLANES_EXT,  2,
        EGL_YUV_ORDER_EXT,             EGL_YUV_ORDER_YUV_EXT,
        EGL_YUV_DEPTH_RANGE_EXT,       EGL_YUV_DEPTH_RANGE_FULL_EXT,
        EGL_YUV_PLANE_BPP_EXT,         EGL_YUV_PLANE_BPP_8_EXT,
        EGL_YUV_CSC_STANDARD_EXT,      EGL_YUV_CSC_STANDARD_709_EXT,
        EGL_NONE
        };

    egl_display = eglGetPlatformDisplay(EGL_PLATFORM_WAYLAND_KHR, (EGLNativeDisplayType)display, nullptr);
    eglInitialize(egl_display, &major, &minor);
    eglChooseConfig(egl_display, config_attribs, &egl_config, 1, &tmp_n);
    egl_context = eglCreateContext(egl_display, egl_config, EGL_NO_CONTEXT, context_attribs);

    egl_window = (EGLNativeWindowType)wl_egl_window_create(surface, win_w, win_h);
    egl_surface = eglCreateWindowSurface(egl_display, egl_config, egl_window, 0);
    glEGLImageTargetTexture2DOES = (PFNGLEGLIMAGETARGETTEXTURE2DOESPROC)eglGetProcAddress("glEGLImageTargetTexture2DOES");

    return INIT_SUCCESS;
}

void egl_wayland_init::de_init()
{
    if (egl_display != EGL_NO_DISPLAY)
        eglMakeCurrent(egl_display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    if (egl_display != EGL_NO_DISPLAY && egl_context != EGL_NO_CONTEXT)
        CHECK(eglDestroyContext(egl_display, egl_context) == EGL_TRUE);
    if (egl_window != nullptr)
        wl_egl_window_destroy((struct wl_egl_window *)egl_window);
    if (toplevel != nullptr)
        xdg_toplevel_destroy(toplevel);
    if (shell_surface != nullptr)
        xdg_surface_destroy(shell_surface);
    if (surface != nullptr)
        wl_surface_destroy(surface);
    if (xdg_shell != nullptr)
        xdg_wm_base_destroy(xdg_shell);
    if (compositor != nullptr)
        wl_compositor_destroy(compositor);
    if (display != nullptr)
        wl_display_disconnect(display);
}

int32_t egl_wayland_init::dump_one_image()
{
    sleep(SLEEP_TIME);
    return DUMP_SUCCESS;
};

int32_t egl_wayland_init::get_frame(void* buf, uint32_t& size)
{
    sleep(SLEEP_TIME);
    return DUMP_SUCCESS;
}

int32_t egl_wayland_init::flip()
{
    // TODO
    wl_display_dispatch_pending(display);
    return RUN_SUCCESS;
};

void egl_wayland_init::handle_configure(void *data, struct xdg_surface *surface, uint32_t serial)
{
    xdg_surface_ack_configure(surface, serial);
}

void egl_wayland_init::global_registry_handler(void *data, struct wl_registry *registry,
                                               uint32_t id, const char *interface, uint32_t version)
{
    if (strcmp(interface, "wl_compositor") == 0)
    {
        logw("Got wl_compositor");
        compositor = (wl_compositor *)wl_registry_bind(registry, id, &wl_compositor_interface, version);
    }
    else if (strcmp(interface, "xdg_wm_base") == 0)
    {
        logw("Got xdg_wm_base");
        xdg_shell = (xdg_wm_base *)wl_registry_bind(registry, id, &xdg_wm_base_interface, version);
    }
    else if (strcmp(interface, "wl_seat") == 0)
    {
        logw("Got wl_seat");
        xdg_shell = (xdg_wm_base *)wl_registry_bind(registry, id, &wl_seat_interface, version);
    }else if (strcmp(interface, "wl_output") == 0 && version >= 2) {
        logw("Got wl_output");
        wl_registry_bind(registry, id, &wl_output_interface, version);
        // wl_list_insert(output_list.prev, &output->link); //TODO
        // wl_output_add_listener(output->wl_output, &output_listener, output);
    }
}

void egl_wayland_init::global_registry_remover(void *data, struct wl_registry *registry, uint32_t id)
{
}
