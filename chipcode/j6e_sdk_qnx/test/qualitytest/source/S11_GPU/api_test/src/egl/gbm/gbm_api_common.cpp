/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <stdio.h>

#include "gbm_api_common.hpp"
#include "api_test_common.hpp"

egl_gbm_init::egl_gbm_init(int32_t win_w, int32_t win_h, int32_t drm_fd)
	: win_w			(win_w)
	, win_h			(win_h)
	, gbm_device		(nullptr)
	, egl_display		(EGL_NO_DISPLAY)
	, egl_config		(NULL)
	, egl_window		(NULL)
	, egl_context		(EGL_NO_CONTEXT)
	, egl_surface		(nullptr)
	, drm_fd		(drm_fd)
{
}

egl_gbm_init::~egl_gbm_init(void)
{
}

int32_t egl_gbm_init::init()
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
		EGL_YUV_ORDER_EXT,             EGL_YUV_ORDER_YVU_EXT,
		EGL_YUV_DEPTH_RANGE_EXT,       EGL_YUV_DEPTH_RANGE_FULL_EXT,
		EGL_YUV_PLANE_BPP_EXT,         EGL_YUV_PLANE_BPP_8_EXT,
		EGL_YUV_CSC_STANDARD_EXT,      EGL_YUV_CSC_STANDARD_709_EXT,
		EGL_NONE
	};

	const EGLint context_attribs[] =
	{
		EGL_CONTEXT_CLIENT_VERSION, 2,
		EGL_NONE
	};

	ret = gbm_device_create();
	ASSERT_TRUE_WITH_RETURN_VAL(ret == INIT_SUCCESS, -INIT_FAILED);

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

	return INIT_SUCCESS;
}

void egl_gbm_init::de_init()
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
	}
}

int32_t egl_gbm_init::gbm_device_create(void)
{
	gbm_device = gbm_create_device(drm_fd);
	ASSERT_TRUE_WITH_RETURN_VAL(gbm_device != nullptr, -INIT_FAILED);
	return INIT_SUCCESS;
}

int32_t egl_gbm_init::egl_create_window(void)
{
	EGLBoolean egl_res;
	EGLint egl_native_id;

	egl_res = eglGetConfigAttrib(egl_display, egl_config,
			EGL_NATIVE_VISUAL_ID, &egl_native_id);
	ASSERT_TRUE_WITH_RETURN_VAL(egl_res == EGL_TRUE, -INIT_FAILED);

	egl_window = (EGLNativeWindowType)gbm_surface_create
		(gbm_device, win_w, win_h, (uint32_t)egl_native_id,
				GBM_BO_USE_SCANOUT | GBM_BO_USE_RENDERING);
	ASSERT_TRUE_WITH_RETURN_VAL(egl_window != NULL, -INIT_FAILED);

	return INIT_SUCCESS;
}