/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <gbm/gbm.h>
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>

class egl_gbm_init {
public:
	//ERROR NUM used by egl_gbm_init
	enum {
		INIT_SUCCESS,
		DUMP_SUCCESS = 0,
		INIT_FAILED,
		DUMP_FILE_FAILED
	};

	egl_gbm_init(int32_t win_w, int32_t win_h, int32_t drm_fd);
	~egl_gbm_init(void);
	int32_t init(void);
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