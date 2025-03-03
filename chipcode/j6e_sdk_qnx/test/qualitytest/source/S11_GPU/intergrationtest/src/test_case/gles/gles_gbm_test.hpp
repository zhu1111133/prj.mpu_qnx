/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <gbm/gbm.h>
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl32.h>
#include <GLES2/gl2ext.h>
#include <hb_mem_mgr.h>

#define DMA_BUF_SYNC_READ (1 << 0)
#define DMA_BUF_SYNC_WRITE (2 << 0)
#define DMA_BUF_SYNC_RW (DMA_BUF_SYNC_READ | DMA_BUF_SYNC_WRITE)
#define DMA_BUF_SYNC_START (0 << 2)
#define DMA_BUF_SYNC_END (1 << 2)

class egl_gbm_init {
public:
	//ERROR NUM used by egl_gbm_init
	enum {
		INIT_SUCCESS,
		DUMP_SUCCESS = 0,
		DRM_ERROR,
		INIT_FAILED,
		DUMP_FILE_FAILED
	};

	egl_gbm_init(int32_t win_w, int32_t win_h);
	~egl_gbm_init(void);
	int32_t init(bool rgba_winsys = false);
	void de_init(void);
	int32_t gbm_device_create(void);
	int32_t egl_create_window(void);
	int32_t flush_and_dump_gbm_buf(void);

	int32_t win_w;
	int32_t win_h;
	struct gbm_device *gbm_device;
	EGLDisplay egl_display;
	EGLConfig egl_config;
	EGLNativeWindowType egl_window;
	EGLContext egl_context;
	EGLSurface egl_surface;
	int32_t drm_fd;
};