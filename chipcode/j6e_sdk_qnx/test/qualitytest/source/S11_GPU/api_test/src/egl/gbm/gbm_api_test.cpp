/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <gtest/gtest.h>
#include <gbm/gbm.h>
#include <stdint.h>
#include <string.h>
#include <algorithm>
#include <libdrm/drm_fourcc.h>
#include <hb_mem_mgr.h>
#include <time.h>
#include <stdlib.h>
#include <fcntl.h>
#include <libdrm/drm_fourcc.h>

#include "api_test_common.hpp"
#include "gbm_api_common.hpp"

namespace gbm_api_test {
/* All drm format supported by gbm is listed here */
const static uint32_t drm_format_supported_by_gbm[] = {
	// RGB format
	DRM_FORMAT_R8,
	DRM_FORMAT_ARGB4444,
	DRM_FORMAT_ABGR4444,
	DRM_FORMAT_RGBA4444,
	DRM_FORMAT_BGRA4444,
	DRM_FORMAT_ARGB1555,
	DRM_FORMAT_ABGR1555,
	DRM_FORMAT_RGBA5551,
	DRM_FORMAT_BGRA5551,
	DRM_FORMAT_RGB565,
	DRM_FORMAT_BGR565,
	DRM_FORMAT_RGB888,
	DRM_FORMAT_BGR888,
	DRM_FORMAT_XRGB8888,
	DRM_FORMAT_XBGR8888,
	DRM_FORMAT_RGBX8888,
	DRM_FORMAT_BGRX8888,
	DRM_FORMAT_ARGB8888,
	DRM_FORMAT_ABGR8888,
	DRM_FORMAT_RGBA8888,
	DRM_FORMAT_BGRA8888,
	DRM_FORMAT_ABGR2101010,
	DRM_FORMAT_ABGR16161616F,
	DRM_FORMAT_GR1616,
	// YUV format
	DRM_FORMAT_YUYV,
	DRM_FORMAT_AYUV,
	DRM_FORMAT_Y410,
	DRM_FORMAT_Y0L2,
	DRM_FORMAT_Y210,
	DRM_FORMAT_NV12,
	DRM_FORMAT_NV21,
	DRM_FORMAT_NV16,
	DRM_FORMAT_P010,
	DRM_FORMAT_P016,
	DRM_FORMAT_P210,
	DRM_FORMAT_NV15,
	DRM_FORMAT_YUV420,
	DRM_FORMAT_YVU420,
	DRM_FORMAT_YUV444
};

/* Below are the test frameworks that will be reused by test cases */

class gbm_device_initialization {
	public:
	enum {
		INVALID_DRM_FD = -1,
		INIT_SUCCESS = 0,
		DRM_ERROR,
		GBM_ERROR
	};

	int32_t init(void) {
		valid_drm_fd = open(default_drm_device, O_RDWR);
		ASSERT_TRUE_WITH_RETURN_VAL(valid_drm_fd > INVALID_DRM_FD, -DRM_ERROR);

		gbm_device = gbm_create_device(valid_drm_fd);
		ASSERT_TRUE_WITH_RETURN_VAL(gbm_device != nullptr, -GBM_ERROR);

		return INIT_SUCCESS;
	}
	void de_init(void) {
		if (valid_drm_fd >= 0) {
			close(valid_drm_fd);
		}
		if (gbm_device != nullptr) {
			gbm_device_destroy(gbm_device);
			gbm_device = nullptr;
		}
	}

	gbm_device_initialization(void)
		: gbm_device(nullptr)
		, valid_drm_fd(INVALID_DRM_FD)
	{}

	struct gbm_device *gbm_device;
	int32_t valid_drm_fd;
};

class api_gbm_bo_initialization : public gbm_device_initialization {
	public:
	enum {
		SUCCESS,
		GBM_DEVICE_INITIALIZATION_FAILED,
		GBM_BO_CREATE_FAILED
	};
	const struct {
		uint32_t width = 10;
		uint32_t height = 10;
		uint32_t format = DRM_FORMAT_RGB565; // gbm_bo_map supports this format
		uint32_t flags = GBM_BO_USE_RENDERING;
		int32_t plane = 0; // DRM_FORMAT_R8 has only one plane, 0 is its plane index
		int32_t plane_cnt = 1;
		uint32_t bpp = 16; // DRM_FORMAT_RGB565 is 8 bit per pixel
	} valid_gbm_bo_info;

	api_gbm_bo_initialization(void)
		: gbm_device_initialization()
		, gbm_bo(nullptr)
	{}

	int32_t init(void) {
		ASSERT_TRUE_WITH_RETURN_VAL(gbm_device_initialization::init() ==
					    gbm_device_initialization::INIT_SUCCESS,
					    -GBM_DEVICE_INITIALIZATION_FAILED);

		gbm_bo = gbm_bo_create(gbm_device, valid_gbm_bo_info.width,
					valid_gbm_bo_info.height, valid_gbm_bo_info.format,
					valid_gbm_bo_info.flags);

		ASSERT_TRUE_WITH_RETURN_VAL(gbm_bo != nullptr, -GBM_BO_CREATE_FAILED);

		return SUCCESS;
	}
	void de_init(void) {
		if (gbm_bo != nullptr) {
			gbm_bo_destroy(gbm_bo);
		}
		gbm_device_initialization::de_init();
	}

	struct gbm_bo *gbm_bo;
};

class gbm_surface_initialization : public gbm_device_initialization{
	public:
	enum {
		SURFACE_INIT_SUCCESS,
		GBM_DEVICE_INIT_FAILED,
		SURFACE_CREATE_FAILD,
	};
	const struct {
		int32_t width = 10;
		int32_t height = 10;
		uint32_t gbm_format = GBM_FORMAT_RGB888;
		uint32_t flags = GBM_BO_USE_SCANOUT | GBM_BO_USE_RENDERING;
	} valid_gbm_surface_info;

	gbm_surface_initialization(void)
		: gbm_device_initialization()
		, gbm_surface(nullptr)
	{}

	int32_t init(void) {
		ASSERT_TRUE_WITH_RETURN_VAL(gbm_device_initialization::init() ==
					    gbm_device_initialization::INIT_SUCCESS, -GBM_DEVICE_INIT_FAILED);
		gbm_surface = gbm_surface_create(gbm_device, valid_gbm_surface_info.width,
						 valid_gbm_surface_info.height, valid_gbm_surface_info.gbm_format,
						 valid_gbm_surface_info.flags);
		ASSERT_TRUE_WITH_RETURN_VAL(gbm_surface != nullptr, -SURFACE_CREATE_FAILD);

		return SURFACE_INIT_SUCCESS;
	}

	void de_init(void) {
		if (gbm_surface != nullptr) {
			gbm_surface_destroy(gbm_surface);
		}
		gbm_device_initialization::de_init();
	}

	struct gbm_surface *gbm_surface;
};

class test_gbm_bo : public api_gbm_bo_initialization, public ::testing::Test {
	public:
	test_gbm_bo(void)
		: api_gbm_bo_initialization()
	{}

	private:
	void SetUp(void) override {
		ASSERT_TRUE(api_gbm_bo_initialization::init() == api_gbm_bo_initialization::SUCCESS);
	}
	void TearDown(void) override {
		api_gbm_bo_initialization::de_init();
	}
};

class api_gbm_egl_gles_init {
	public:
	enum {
		SUCCESS,
		DRM_ERROR,
		GBM_EGL_INIT_FAILED,
		GLES_RUN_FAILED
	};

	int32_t init(void) {
		int32_t ret = -1;

		gbm_egl_init_info.drm_fd = open(default_drm_device, O_RDWR);
		ASSERT_TRUE_WITH_RETURN_VAL(gbm_egl_init_info.drm_fd >= 0, -DRM_ERROR);
		gbm_egl_init_info.win_w = 10;
		gbm_egl_init_info.win_h = 10;

		gbm_egl_class = new egl_gbm_init(gbm_egl_init_info.win_w,
						 gbm_egl_init_info.win_h,
						 gbm_egl_init_info.drm_fd);
		ret = gbm_egl_class->init();
		ASSERT_TRUE_WITH_RETURN_VAL(ret == egl_gbm_init::INIT_SUCCESS, -GBM_EGL_INIT_FAILED);

		return SUCCESS;
	}
	void de_init(void) {
		if (gbm_egl_class != nullptr) {
			gbm_egl_class->de_init();
			delete gbm_egl_class;
			gbm_egl_class = nullptr;
		}

		if (gbm_egl_init_info.drm_fd >= 0) {
			close(gbm_egl_init_info.drm_fd);
			gbm_egl_init_info.drm_fd = -1;
		}
	}
	int32_t draw_one_then_swap(void) {
		int32_t ret = -1;

		ret = eglMakeCurrent(gbm_egl_class->egl_display, gbm_egl_class->egl_surface,
				     gbm_egl_class->egl_surface, gbm_egl_class->egl_context);
		ASSERT_TRUE_WITH_RETURN_VAL(ret == EGL_TRUE, -GLES_RUN_FAILED);

		glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -GLES_RUN_FAILED);
		glClear(GL_COLOR_BUFFER_BIT);
		ASSERT_TRUE_WITH_RETURN_VAL(glGetError() == GL_NO_ERROR, -GLES_RUN_FAILED);

		ret = eglSwapBuffers(gbm_egl_class->egl_display, gbm_egl_class->egl_surface);
		ASSERT_TRUE_WITH_RETURN_VAL(ret == EGL_TRUE, -GLES_RUN_FAILED);
		eglWaitNative(EGL_CORE_NATIVE_ENGINE);

		return SUCCESS;
	}

	egl_gbm_init *gbm_egl_class = nullptr;

	private:
	struct {
		int32_t drm_fd = -1;
		int32_t win_w = -1;
		int32_t win_h = -1;
	} gbm_egl_init_info;
};

class test_gbm_surface_create : public gbm_device_initialization, public ::testing::Test {
	public:
	const struct {
		int32_t width = 10;
		int32_t height = 10;
		uint32_t gbm_format = GBM_FORMAT_RGB888;
		uint32_t flags = GBM_BO_USE_SCANOUT | GBM_BO_USE_RENDERING;
		uint64_t modifier = DRM_FORMAT_MOD_LINEAR;
		uint32_t modifier_cnt = 1;
	} valid_gbm_surface_info;
	const uint32_t invalid_gbm_format = DRM_FORMAT_XRGB16161616;
	const uint64_t invalid_modifier = DRM_FORMAT_MOD_INVALID;

	struct gbm_surface *gbm_surface = nullptr;

	private:
	void SetUp(void) override {
		ASSERT_TRUE(gbm_device_initialization::init() == gbm_device_initialization::INIT_SUCCESS);
	}
	void TearDown(void) override {
		gbm_device_initialization::de_init();
	}
};

class test_gbm_surface_buffer : public gbm_surface_initialization, public ::testing::Test {
	public:
	test_gbm_surface_buffer(void)
		: gbm_surface_initialization()
	{}

	api_gbm_egl_gles_init gbm_egl_gles_class;

	private:
	void SetUp(void) override {
		ASSERT_TRUE(gbm_surface_initialization::init() == gbm_surface_initialization::SURFACE_INIT_SUCCESS);
		ASSERT_TRUE(gbm_egl_gles_class.init() == api_gbm_egl_gles_init::SUCCESS);
	}
	void TearDown(void) override {
		gbm_egl_gles_class.de_init();
		gbm_surface_initialization::de_init();
	}
};

/* The following are specific test cases */

class api_gbm_create_device : public ::testing::Test {
	public:
	api_gbm_create_device(void)
	: invalid_drm_fd(-1)
	, gbm_device1(nullptr)
	, gbm_device2(nullptr)
	, drm_class()
	{}

	int32_t invalid_drm_fd;
	struct gbm_device *gbm_device1;
	struct gbm_device *gbm_device2;
	gbm_device_initialization drm_class;

	private:
	void SetUp(void) override {
		ASSERT_TRUE(drm_class.init() == gbm_device_initialization::INIT_SUCCESS);
	}

	void TearDown(void) override {
		if (gbm_device1 != nullptr) {
			gbm_device_destroy(gbm_device1);
		}
		if (gbm_device2 != nullptr) {
			gbm_device_destroy(gbm_device2);
		}

		drm_class.de_init();
	}
};

TEST_F(api_gbm_create_device, valid_drm_fd) {
	/* As long as the SetUp func is successfully executed, this test case pass  */
}

TEST_F(api_gbm_create_device, repeat_call) {
	const uint32_t repeat_times = 10;
	struct gbm_device *gbm_device[10] = {nullptr};

	for (uint32_t i = 1; i < repeat_times; ++i) {
		gbm_device[i] = gbm_create_device(drm_class.valid_drm_fd);
		ASSERT_TRUE(gbm_device[i] != nullptr);
	}

	for (uint32_t i = 0; i < repeat_times; ++i) {
		gbm_device_destroy(gbm_device[i]);
	}
}

TEST_F(api_gbm_create_device, invalid_drm_fd) {
	gbm_device1 = gbm_create_device(invalid_drm_fd);
	ASSERT_TRUE(gbm_device1 == nullptr);
}

class api_gbm_device_get_fd : public gbm_device_initialization, public ::testing::Test {
	public:

	api_gbm_device_get_fd(void)
	: gbm_device_initialization()
	{}

	private:
	void SetUp(void) override {
		ASSERT_TRUE(gbm_device_initialization::init() == gbm_device_initialization::INIT_SUCCESS);
	}
	void TearDown(void) override {
		gbm_device_initialization::de_init();
	}
};

TEST_F(api_gbm_device_get_fd, valid_gbm_device) {
	int32_t ret_drm_fd = INVALID_DRM_FD;

	ret_drm_fd = gbm_device_get_fd(gbm_device);
	ASSERT_TRUE(ret_drm_fd != INVALID_DRM_FD);
}

TEST_F(api_gbm_device_get_fd, null_gbm_device) {
	int32_t ret_drm_fd = INVALID_DRM_FD;

	ret_drm_fd = gbm_device_get_fd(nullptr);
	ASSERT_TRUE(ret_drm_fd == INVALID_DRM_FD);
}

class api_gbm_device_get_backend_name : public gbm_device_initialization, public ::testing::Test {
	public:
	api_gbm_device_get_backend_name(void)
	: gbm_device_initialization()
	, valid_backend_name(nullptr)
	{}

	const char *valid_backend_name;

	private:
	void SetUp(void) override {
		ASSERT_TRUE(gbm_device_initialization::init() == gbm_device_initialization::INIT_SUCCESS);
		valid_backend_name = gbm_device_get_backend_name(gbm_device);
		ASSERT_TRUE(valid_backend_name != nullptr);
	}
	void TearDown(void) override {
		gbm_device_initialization::de_init();
	}
};

TEST_F(api_gbm_device_get_backend_name, valid_gbm_device) {
	const char *tmp_backend_name_ptr = nullptr;
	int32_t ret = -1;

	tmp_backend_name_ptr = gbm_device_get_backend_name(gbm_device);
	ASSERT_TRUE(tmp_backend_name_ptr != nullptr);
	ret = strncmp(tmp_backend_name_ptr, valid_backend_name,
		      std::min(strlen(tmp_backend_name_ptr), strlen(valid_backend_name)));
	ASSERT_TRUE(ret == 0);
}

TEST_F(api_gbm_device_get_backend_name, invalid_gbm_device) {
	const char *tmp_backend_name_ptr = nullptr;

	tmp_backend_name_ptr = gbm_device_get_backend_name(nullptr);
	ASSERT_TRUE(tmp_backend_name_ptr == nullptr);
}

class api_gbm_device_is_format_supported : public gbm_device_initialization, public ::testing::Test {
	public:
	api_gbm_device_is_format_supported(void)
		: gbm_device_initialization()
	{}

	private:
	void SetUp(void) override {
		ASSERT_TRUE(gbm_device_initialization::init() == gbm_device_initialization::INIT_SUCCESS);
	}
	void TearDown(void) override {
		gbm_device_initialization::de_init();
	}
};

TEST_F(api_gbm_device_is_format_supported, valid_gbm_device_with_supported_format) {
	uint32_t gbm_format = DRM_FORMAT_RGB565;
	int32_t ret = 0;

	ret = gbm_device_is_format_supported(gbm_device, gbm_format, 0);
	ASSERT_TRUE(ret == 1);
}

TEST_F(api_gbm_device_is_format_supported, null_gbm_device) {
	uint32_t gbm_format = DRM_FORMAT_RGB565;
	int32_t ret = 0;

	ret = gbm_device_is_format_supported(nullptr, gbm_format, 0);
	ASSERT_TRUE(ret == 0);
}

TEST_F(api_gbm_device_is_format_supported, valid_gbm_device_with_unsupported_format) {
	uint32_t gbm_format = DRM_FORMAT_ABGR16161616;
	int32_t ret = 0;

	ret = gbm_device_is_format_supported(gbm_device, gbm_format, 0);
	ASSERT_TRUE(ret == 0);
}

class api_gbm_device_get_format_modifier_plane_count : public gbm_device_initialization, public ::testing::Test {
	public:
	api_gbm_device_get_format_modifier_plane_count(void)
		: gbm_device_initialization()
	{}

	const struct {
		uint32_t gbm_format = DRM_FORMAT_YUV420;
		uint64_t modifier = DRM_FORMAT_MOD_LINEAR;
		int32_t plane_count = 3;
	} gbm_format_yuv420_plane_info;

	private:
	void SetUp(void) override {
		ASSERT_TRUE(gbm_device_initialization::init() == gbm_device_initialization::INIT_SUCCESS);
	}
	void TearDown(void) override {
		gbm_device_initialization::de_init();
	}
};

TEST_F(api_gbm_device_get_format_modifier_plane_count, all_param_valid) {
	int32_t ret = -1;

	ret = gbm_device_get_format_modifier_plane_count(gbm_device,
							 gbm_format_yuv420_plane_info.gbm_format,
							 gbm_format_yuv420_plane_info.modifier);
	EXPECT_TRUE(ret == gbm_format_yuv420_plane_info.plane_count);
}

TEST_F(api_gbm_device_get_format_modifier_plane_count, null_device) {
	int32_t ret = -1;

	ret = gbm_device_get_format_modifier_plane_count(nullptr,
							 gbm_format_yuv420_plane_info.gbm_format,
							 gbm_format_yuv420_plane_info.modifier);
	EXPECT_TRUE(ret == gbm_format_yuv420_plane_info.plane_count);
}

TEST_F(api_gbm_device_get_format_modifier_plane_count, unsupported_format) {
	int32_t ret = -1;
	const struct {
		uint32_t gbm_format = DRM_FORMAT_RGB565_A8;
		int32_t plane_count = 0;
	} unsupported_gbm_format_info;

	ret = gbm_device_get_format_modifier_plane_count(gbm_device,
							 unsupported_gbm_format_info.gbm_format,
							 gbm_format_yuv420_plane_info.modifier);
	EXPECT_TRUE(ret == unsupported_gbm_format_info.plane_count);
}

TEST_F(api_gbm_device_get_format_modifier_plane_count, unsupported_modifier) {
	int32_t ret = -1;
	const struct {
		uint64_t modifier = DRM_FORMAT_MOD_INVALID;
		int32_t plane_count = 3;
	} unsupported_gbm_modifier_info;

	ret = gbm_device_get_format_modifier_plane_count(gbm_device,
							 gbm_format_yuv420_plane_info.gbm_format,
							 unsupported_gbm_modifier_info.modifier);
	EXPECT_TRUE(ret == unsupported_gbm_modifier_info.plane_count);
}

class api_gbm_device_destroy : public gbm_device_initialization, public ::testing::Test {
	public:
	api_gbm_device_destroy(void)
		: gbm_device_initialization()
	{}

	private:
	void SetUp(void) override {
		ASSERT_TRUE(gbm_device_initialization::init() == gbm_device_initialization::INIT_SUCCESS);
	}
	void TearDown(void) override {
		gbm_device_initialization::de_init();
	}
};

TEST_F(api_gbm_device_destroy, valid_device) {
	gbm_device_destroy(gbm_device);
	gbm_device = nullptr;
}

TEST_F(api_gbm_device_destroy, null_device) {
	gbm_device_destroy(nullptr);
}

class api_gbm_bo_create : public gbm_device_initialization, public ::testing::Test {
	public:
	api_gbm_bo_create(void)
		: gbm_device_initialization()
		, ret_gbm_bo(nullptr)
	{}

	const struct {
		uint32_t width = 10;
		uint32_t height = 10;
		uint32_t format = DRM_FORMAT_RGB565;
		uint32_t flags = GBM_BO_USE_RENDERING;
	} valid_gbm_bo_info;
	struct gbm_bo *ret_gbm_bo;

	private:
	void SetUp(void) override {
		ASSERT_TRUE(gbm_device_initialization::init() == gbm_device_initialization::INIT_SUCCESS);
	}
	void TearDown(void) override {
		if (ret_gbm_bo != nullptr) {
			gbm_bo_destroy(ret_gbm_bo);
		}
		gbm_device_initialization::de_init();
	}
};

TEST_F(api_gbm_bo_create, valid_param) {
	ret_gbm_bo = gbm_bo_create(gbm_device, valid_gbm_bo_info.width,
				   valid_gbm_bo_info.height, valid_gbm_bo_info.format,
				   valid_gbm_bo_info.flags);
	ASSERT_TRUE(ret_gbm_bo != nullptr);
}

TEST_F(api_gbm_bo_create, null_gbm_device) {
	ret_gbm_bo = gbm_bo_create(nullptr, valid_gbm_bo_info.width,
				   valid_gbm_bo_info.height, valid_gbm_bo_info.format,
				   valid_gbm_bo_info.flags);
	ASSERT_TRUE(ret_gbm_bo == nullptr);
}

TEST_F(api_gbm_bo_create, invalid_format) {
	uint32_t invalid_drm_format = DRM_FORMAT_XRGB16161616;

	ret_gbm_bo = gbm_bo_create(gbm_device, valid_gbm_bo_info.width,
				   valid_gbm_bo_info.height, invalid_drm_format,
				   valid_gbm_bo_info.flags);
	ASSERT_TRUE(ret_gbm_bo == nullptr);
}

TEST_F(api_gbm_bo_create, invalid_width) {
	ret_gbm_bo = gbm_bo_create(gbm_device, 0U,
				   valid_gbm_bo_info.height, valid_gbm_bo_info.format,
				   valid_gbm_bo_info.flags);
	ASSERT_TRUE(ret_gbm_bo == nullptr);
}

TEST_F(api_gbm_bo_create, invalid_height) {
	ret_gbm_bo = gbm_bo_create(gbm_device, valid_gbm_bo_info.width,
				   0U, valid_gbm_bo_info.format,
				   valid_gbm_bo_info.flags);
	ASSERT_TRUE(ret_gbm_bo == nullptr);
}

TEST_F(api_gbm_bo_create, invalid_flag) {
	uint32_t invalid_flag = GBM_BO_USE_FRONT_RENDERING;

	ret_gbm_bo = gbm_bo_create(gbm_device, valid_gbm_bo_info.width,
				   valid_gbm_bo_info.height, valid_gbm_bo_info.format,
				   invalid_flag);
	ASSERT_TRUE(ret_gbm_bo == nullptr);
}

class api_gbm_bo_create_with_modifiers : public gbm_device_initialization, public ::testing::Test {
	public:
	api_gbm_bo_create_with_modifiers(void)
		: gbm_device_initialization()
		, ret_gbm_bo(nullptr)
	{}

	const struct {
		uint32_t width = 10;
		uint32_t height = 10;
		uint32_t format = DRM_FORMAT_RGB565;
		uint64_t modifier = DRM_FORMAT_MOD_LINEAR;
		uint32_t count = 1;
	} valid_gbm_bo_info;
	struct gbm_bo *ret_gbm_bo;

	private:
	void SetUp(void) override {
		ASSERT_TRUE(gbm_device_initialization::init() == gbm_device_initialization::INIT_SUCCESS);
	}
	void TearDown(void) override {
		if (ret_gbm_bo != nullptr) {
			gbm_bo_destroy(ret_gbm_bo);
		}
		gbm_device_initialization::de_init();
	}
};

TEST_F(api_gbm_bo_create_with_modifiers, valid_param) {
	ret_gbm_bo = gbm_bo_create_with_modifiers(gbm_device, valid_gbm_bo_info.width,
				   valid_gbm_bo_info.height, valid_gbm_bo_info.format,
				   &(valid_gbm_bo_info.modifier), valid_gbm_bo_info.count);
	ASSERT_TRUE(ret_gbm_bo != nullptr);
}

TEST_F(api_gbm_bo_create_with_modifiers, null_gbm_device) {
	ret_gbm_bo = gbm_bo_create_with_modifiers(nullptr, valid_gbm_bo_info.width,
				   valid_gbm_bo_info.height, valid_gbm_bo_info.format,
				   &(valid_gbm_bo_info.modifier), valid_gbm_bo_info.count);
	ASSERT_TRUE(ret_gbm_bo == nullptr);
}

TEST_F(api_gbm_bo_create_with_modifiers, invalid_width) {
	ret_gbm_bo = gbm_bo_create_with_modifiers(gbm_device, 0U,
				   valid_gbm_bo_info.height, valid_gbm_bo_info.format,
				   &(valid_gbm_bo_info.modifier), valid_gbm_bo_info.count);
	ASSERT_TRUE(ret_gbm_bo == nullptr);
}

TEST_F(api_gbm_bo_create_with_modifiers, invalid_height) {
	ret_gbm_bo = gbm_bo_create_with_modifiers(gbm_device, valid_gbm_bo_info.width,
				   0U, valid_gbm_bo_info.format,
				   &(valid_gbm_bo_info.modifier), valid_gbm_bo_info.count);
	ASSERT_TRUE(ret_gbm_bo == nullptr);
}

TEST_F(api_gbm_bo_create_with_modifiers, invalid_format) {
	const uint32_t invalid_drm_format = DRM_FORMAT_XRGB16161616;

	ret_gbm_bo = gbm_bo_create_with_modifiers(gbm_device, valid_gbm_bo_info.width,
				   valid_gbm_bo_info.height, invalid_drm_format,
				   &(valid_gbm_bo_info.modifier), valid_gbm_bo_info.count);
	ASSERT_TRUE(ret_gbm_bo == nullptr);
}

TEST_F(api_gbm_bo_create_with_modifiers, null_modifier) {
	ret_gbm_bo = gbm_bo_create_with_modifiers(gbm_device, valid_gbm_bo_info.width,
				   valid_gbm_bo_info.height, valid_gbm_bo_info.format,
				   nullptr, valid_gbm_bo_info.count);
	ASSERT_TRUE(ret_gbm_bo != nullptr);
}

TEST_F(api_gbm_bo_create_with_modifiers, invalid_modifier) {
	const uint64_t invalid_modifier = DRM_FORMAT_MOD_INVALID;

	ret_gbm_bo = gbm_bo_create_with_modifiers(gbm_device, valid_gbm_bo_info.width,
				   valid_gbm_bo_info.height, valid_gbm_bo_info.format,
				   &invalid_modifier, valid_gbm_bo_info.count);
	ASSERT_TRUE(ret_gbm_bo == nullptr);
}

TEST_F(api_gbm_bo_create_with_modifiers, wrong_conut) {
	const uint32_t wrong_conut = 0;

	ret_gbm_bo = gbm_bo_create_with_modifiers(gbm_device, valid_gbm_bo_info.width,
				   valid_gbm_bo_info.height, valid_gbm_bo_info.format,
				   &(valid_gbm_bo_info.modifier), wrong_conut);
	ASSERT_TRUE(ret_gbm_bo == nullptr);
}

class api_gbm_bo_import : public gbm_device_initialization, public ::testing::Test {
	public:
	const struct {
		uint64_t buffer_size = 4096;
		uint32_t width = 10;
		uint32_t height = 10;
		uint32_t stride = 11;
		uint32_t type = GBM_BO_IMPORT_HBMEM_COMMON;
		uint32_t format = DRM_FORMAT_RGB565;
		uint8_t buffer_content = 3;

	} imported_com_buf_info;

	const struct {
		uint32_t width = 10;
		uint32_t height = 10;
		uint32_t stride = 11;
		uint32_t type = GBM_BO_IMPORT_HBMEM_GRAPHIC;
		uint32_t format = DRM_FORMAT_YUV444;
		int32_t hb_format = MEM_PIX_FMT_YUV444P;
		uint32_t plane_cnt = 3;
		uint8_t buffer_content = 3;

	} imported_graph_buf_info;

	api_gbm_bo_import(void)
		: gbm_device_initialization()
		, ret_gbm_bo(nullptr)
	{
		com_buf = {0, };
		graph_buf = {0, };
		gbm_com_import_data = {0, };
		gbm_graph_import_data = {0, };
	}

	struct gbm_bo *ret_gbm_bo;
	hb_mem_common_buf_t com_buf;
	hb_mem_graphic_buf_t graph_buf;
	struct gbm_import_fd_data gbm_com_import_data;
	struct gbm_import_fd_modifier_data gbm_graph_import_data;

	private:
	void SetUp(void) override {
		const int64_t buffer_flags =
			HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
		const uint64_t buffer_offset = 0;

		ASSERT_TRUE(gbm_device_initialization::init() == gbm_device_initialization::INIT_SUCCESS);

		ASSERT_EQ(hb_mem_module_open(), 0);

		/* Alloc common buffer */
		ASSERT_EQ(hb_mem_alloc_com_buf(imported_com_buf_info.buffer_size, buffer_flags, &com_buf), 0);
		for (uint64_t i = 0; i < imported_com_buf_info.buffer_size; ++i) {
			com_buf.virt_addr[i] = imported_com_buf_info.buffer_content;
		}
		/* Alloc graphic buffer */
		ASSERT_EQ(hb_mem_alloc_graph_buf(imported_graph_buf_info.width, imported_graph_buf_info.height,
			  imported_graph_buf_info.hb_format, buffer_flags, imported_graph_buf_info.stride,
			  imported_graph_buf_info.height, &graph_buf), 0);

		ASSERT_EQ(hb_mem_invalidate_buf(com_buf.fd, buffer_offset, com_buf.size), (int32_t)0);
		for (uint64_t i = 0; i < imported_com_buf_info.buffer_size; ++i) {
			ASSERT_EQ(com_buf.virt_addr[i], imported_com_buf_info.buffer_content);
		}

		gbm_com_import_data = {
			.fd = com_buf.fd,
			.width = imported_com_buf_info.width,
			.height = imported_com_buf_info.height,
			.stride = imported_com_buf_info.stride,
			.format = imported_com_buf_info.format
		};

		gbm_graph_import_data.num_fds = imported_graph_buf_info.plane_cnt;
		gbm_graph_import_data.width = imported_graph_buf_info.width;
		gbm_graph_import_data.height = imported_graph_buf_info.height;
		gbm_graph_import_data.format = imported_graph_buf_info.format;
		for (uint32_t i = 0; i < gbm_graph_import_data.num_fds; ++i) {
			gbm_graph_import_data.fds[i] = graph_buf.fd[i];
			gbm_graph_import_data.strides[i] = imported_graph_buf_info.stride;
			gbm_graph_import_data.offsets[i] = 0;
		}

	}
	void TearDown(void) override {
		if (ret_gbm_bo != nullptr) {
			gbm_bo_destroy(ret_gbm_bo);
		}
		gbm_device_initialization::de_init();
		if (0 != com_buf.fd) {
			EXPECT_EQ(hb_mem_free_buf(com_buf.fd), 0);
		}
		if (0 != graph_buf.fd[0]) {
			EXPECT_EQ(hb_mem_free_buf(graph_buf.fd[0]), 0);
		}
		ASSERT_EQ(hb_mem_module_close(), 0);
	}
};

TEST_F(api_gbm_bo_import, valid_params_iterate_type) {
	/* 1, Import common buffer */
	ret_gbm_bo = gbm_bo_import(gbm_device, imported_com_buf_info.type, &gbm_com_import_data, 0);
	ASSERT_TRUE(ret_gbm_bo != nullptr);
	gbm_bo_destroy(ret_gbm_bo);
	ret_gbm_bo = nullptr;

	/* 2, Import graphic buffer */
	ret_gbm_bo = gbm_bo_import(gbm_device, imported_graph_buf_info.type, &gbm_graph_import_data, 0);
	ASSERT_TRUE(ret_gbm_bo != nullptr);
	gbm_bo_destroy(ret_gbm_bo);
	ret_gbm_bo = nullptr;
}

TEST_F(api_gbm_bo_import, valid_params_iterate_flag) {
	uint32_t random_value;
	const uint32_t repeat_times = 100;

	for (uint32_t i = 0; i < repeat_times; ++i) {
		srand((uint32_t)time(NULL));
		random_value = rand();

		ret_gbm_bo = gbm_bo_import(gbm_device, imported_com_buf_info.type, &gbm_com_import_data, random_value);
		ASSERT_TRUE(ret_gbm_bo != nullptr);
		gbm_bo_destroy(ret_gbm_bo);
		ret_gbm_bo = nullptr;
	}
}

TEST_F(api_gbm_bo_import, valid_params_iterate_format) {
	for (uint32_t i = 0; i < sizeof(drm_format_supported_by_gbm) / sizeof(uint32_t); ++i) {
		gbm_graph_import_data.format = drm_format_supported_by_gbm[i];
		gbm_graph_import_data.num_fds = drm_fourcc_format_get_num_planes(drm_format_supported_by_gbm[i]);
		ret_gbm_bo = gbm_bo_import(gbm_device, imported_graph_buf_info.type, &gbm_graph_import_data, 0);
		ASSERT_TRUE(ret_gbm_bo != nullptr);
		gbm_bo_destroy(ret_gbm_bo);
		ret_gbm_bo = nullptr;
	}
}

TEST_F(api_gbm_bo_import, null_device) {
	ret_gbm_bo = gbm_bo_import(nullptr, imported_com_buf_info.type, &gbm_com_import_data, 0);
	ASSERT_TRUE(ret_gbm_bo == nullptr);
}

TEST_F(api_gbm_bo_import, unsupported_type) {
	const uint32_t unsupported_type = DRM_FORMAT_RGB565;

	ret_gbm_bo = gbm_bo_import(gbm_device, unsupported_type, &gbm_com_import_data, 0);
	ASSERT_TRUE(ret_gbm_bo == nullptr);
}

TEST_F(api_gbm_bo_import, unwritable_hbmem) {
	hb_mem_common_buf_t cpu_unwritable_com_buf;
	const int64_t unwritable_buffer_flags =
		HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_NEVER | HB_MEM_USAGE_CACHED;

	EXPECT_EQ(hb_mem_alloc_com_buf(imported_com_buf_info.buffer_size,
					unwritable_buffer_flags, &cpu_unwritable_com_buf), 0);
	gbm_com_import_data.fd = cpu_unwritable_com_buf.fd;
	ret_gbm_bo = gbm_bo_import(gbm_device, imported_com_buf_info.type, &gbm_com_import_data, 0);
	EXPECT_TRUE(ret_gbm_bo != nullptr);

	if (0 != cpu_unwritable_com_buf.fd) {
		ASSERT_EQ(hb_mem_free_buf(cpu_unwritable_com_buf.fd), 0);
	}
}

TEST_F(api_gbm_bo_import, unsupported_flag) {
	uint32_t random_value;

	srand((unsigned)time(NULL));
	random_value = rand();
	printf("[INFO]: Flag is an unused param, "
	       "its specific value does not affect the execution of the function\n");

	ret_gbm_bo = gbm_bo_import(gbm_device, imported_com_buf_info.type, &gbm_com_import_data, random_value);
	ASSERT_TRUE(ret_gbm_bo != nullptr);
}

TEST_F(api_gbm_bo_import, one_buffer_repeat_import) {
	struct gbm_bo *ret_gbm_bo1 = nullptr;

	ret_gbm_bo = gbm_bo_import(gbm_device, imported_com_buf_info.type, &gbm_com_import_data, 0);
	ASSERT_TRUE(ret_gbm_bo != nullptr);

	ret_gbm_bo1 = gbm_bo_import(gbm_device, imported_com_buf_info.type, &gbm_com_import_data, 0);
	EXPECT_TRUE(ret_gbm_bo1 != nullptr);

	if (ret_gbm_bo1 != nullptr) {
		gbm_bo_destroy(ret_gbm_bo1);
	}
}

class api_gbm_bo_map: public api_gbm_bo_initialization, public ::testing::Test {
	public:
	api_gbm_bo_map(void)
		: api_gbm_bo_initialization()
		, map_addr(nullptr)
	{}

	struct {
		struct gbm_bo *bo = nullptr;
		uint32_t x = 0;
		uint32_t y = 0;
		uint32_t width = 0;
		uint32_t height = 0;
		uint32_t flags = 0;
		uint32_t stride = 0;
		void *map_data = nullptr;
	} ref_gbm_bo_map_info;

	uint8_t *map_addr;

	private:
	void SetUp(void) override {
		ASSERT_TRUE(api_gbm_bo_initialization::init() == api_gbm_bo_initialization::SUCCESS);

		/* Initialize struct ref_gbm_bo_map_info */
		ref_gbm_bo_map_info.bo = gbm_bo;
		ref_gbm_bo_map_info.x = 0;
		ref_gbm_bo_map_info.y = 0;
		ref_gbm_bo_map_info.width = valid_gbm_bo_info.width;
		ref_gbm_bo_map_info.height = valid_gbm_bo_info.height;
		ref_gbm_bo_map_info.flags = 0;
		ref_gbm_bo_map_info.stride = valid_gbm_bo_info.width;
	}
	void TearDown(void) override {
		if (map_addr != nullptr) {
			gbm_bo_unmap(ref_gbm_bo_map_info.bo, ref_gbm_bo_map_info.map_data);
			map_addr = nullptr;
		}
		api_gbm_bo_initialization::de_init();
	}
};

TEST_F(api_gbm_bo_map, valid_param) {
	map_addr = (uint8_t *)gbm_bo_map(ref_gbm_bo_map_info.bo, ref_gbm_bo_map_info.x, ref_gbm_bo_map_info.y,
					 ref_gbm_bo_map_info.width, ref_gbm_bo_map_info.height,
					 ref_gbm_bo_map_info.flags, &ref_gbm_bo_map_info.stride,
					 &ref_gbm_bo_map_info.map_data);
	ASSERT_TRUE(map_addr != nullptr);
}

TEST_F(api_gbm_bo_map, repeated_map) {
	const uint32_t repeat_times = 10;

	for (uint32_t i = 1; i < repeat_times; ++i) {
		map_addr = (uint8_t *)gbm_bo_map(ref_gbm_bo_map_info.bo, ref_gbm_bo_map_info.x, ref_gbm_bo_map_info.y,
						ref_gbm_bo_map_info.width, ref_gbm_bo_map_info.height,
						ref_gbm_bo_map_info.flags, &ref_gbm_bo_map_info.stride,
						&ref_gbm_bo_map_info.map_data);
		ASSERT_TRUE(map_addr != nullptr);
	}
}

TEST_F(api_gbm_bo_map, null_bo) {
	map_addr = (uint8_t *)gbm_bo_map(nullptr, ref_gbm_bo_map_info.x, ref_gbm_bo_map_info.y,
					 ref_gbm_bo_map_info.width, ref_gbm_bo_map_info.height,
					 ref_gbm_bo_map_info.flags, &ref_gbm_bo_map_info.stride,
					 &ref_gbm_bo_map_info.map_data);
	ASSERT_TRUE(map_addr == nullptr);
}

TEST_F(api_gbm_bo_map, width_equal_0) {
	map_addr = (uint8_t *)gbm_bo_map(nullptr, ref_gbm_bo_map_info.x, ref_gbm_bo_map_info.y,
					 0, ref_gbm_bo_map_info.height, ref_gbm_bo_map_info.flags,
					 &ref_gbm_bo_map_info.stride, &ref_gbm_bo_map_info.map_data);
	ASSERT_TRUE(map_addr == nullptr);
}

TEST_F(api_gbm_bo_map, height_equal_0) {
	map_addr = (uint8_t *)gbm_bo_map(nullptr, ref_gbm_bo_map_info.x, ref_gbm_bo_map_info.y,
					 ref_gbm_bo_map_info.width, 0, ref_gbm_bo_map_info.flags,
					 &ref_gbm_bo_map_info.stride, &ref_gbm_bo_map_info.map_data);
	ASSERT_TRUE(map_addr == nullptr);
}

TEST_F(api_gbm_bo_map, width_bigger_bowidth) {
	map_addr = (uint8_t *)gbm_bo_map(nullptr, ref_gbm_bo_map_info.x, ref_gbm_bo_map_info.y,
					 ref_gbm_bo_map_info.width + 1, ref_gbm_bo_map_info.height,
					 ref_gbm_bo_map_info.flags, &ref_gbm_bo_map_info.stride,
					 &ref_gbm_bo_map_info.map_data);
	ASSERT_TRUE(map_addr == nullptr);
}

TEST_F(api_gbm_bo_map, height_bigger_boheight) {
	map_addr = (uint8_t *)gbm_bo_map(nullptr, ref_gbm_bo_map_info.x, ref_gbm_bo_map_info.y,
					 ref_gbm_bo_map_info.width, ref_gbm_bo_map_info.height + 1,
					 ref_gbm_bo_map_info.flags, &ref_gbm_bo_map_info.stride,
					 &ref_gbm_bo_map_info.map_data);
	ASSERT_TRUE(map_addr == nullptr);
}

TEST_F(api_gbm_bo_map, valid_quad) {
	uint32_t offset = 3U;

	map_addr = (uint8_t *)gbm_bo_map(ref_gbm_bo_map_info.bo, ref_gbm_bo_map_info.x + offset, ref_gbm_bo_map_info.y + offset,
					 ref_gbm_bo_map_info.width - offset, ref_gbm_bo_map_info.height - offset,
					 ref_gbm_bo_map_info.flags, &ref_gbm_bo_map_info.stride,
					 &ref_gbm_bo_map_info.map_data);
	ASSERT_TRUE(map_addr != nullptr);
}

TEST_F(api_gbm_bo_map, stride_0) {
	map_addr = (uint8_t *)gbm_bo_map(nullptr, ref_gbm_bo_map_info.x, ref_gbm_bo_map_info.y,
					 ref_gbm_bo_map_info.width, ref_gbm_bo_map_info.height + 1,
					 ref_gbm_bo_map_info.flags, nullptr, &ref_gbm_bo_map_info.map_data);
	ASSERT_TRUE(map_addr == nullptr);
}

TEST_F(api_gbm_bo_map, null_map_data) {
	map_addr = (uint8_t *)gbm_bo_map(nullptr, ref_gbm_bo_map_info.x, ref_gbm_bo_map_info.y,
					 ref_gbm_bo_map_info.width, ref_gbm_bo_map_info.height + 1,
					 ref_gbm_bo_map_info.flags, &ref_gbm_bo_map_info.stride, nullptr);
	ASSERT_TRUE(map_addr == nullptr);
}

class api_gbm_bo_unmap : public api_gbm_bo_initialization, public ::testing::Test {
	public:
	api_gbm_bo_unmap(void)
		: api_gbm_bo_initialization()
		, map_addr(nullptr)
	{}

	struct {
		struct gbm_bo *bo = nullptr;
		uint32_t x = 0;
		uint32_t y = 0;
		uint32_t width = 0;
		uint32_t height = 0;
		uint32_t flags = 0;
		uint32_t stride = 0;
		void *map_data = nullptr;
	} ref_gbm_bo_map_info;

	uint8_t *map_addr;

	private:
	void SetUp(void) override {
		ASSERT_TRUE(api_gbm_bo_initialization::init() == api_gbm_bo_initialization::SUCCESS);

		/* Initialize struct ref_gbm_bo_map_info */
		ref_gbm_bo_map_info.bo = gbm_bo;
		ref_gbm_bo_map_info.x = 0;
		ref_gbm_bo_map_info.y = 0;
		ref_gbm_bo_map_info.width = valid_gbm_bo_info.width;
		ref_gbm_bo_map_info.height = valid_gbm_bo_info.height;
		ref_gbm_bo_map_info.flags = 0;
		ref_gbm_bo_map_info.stride = valid_gbm_bo_info.width;

		map_addr = (uint8_t *)gbm_bo_map(ref_gbm_bo_map_info.bo, ref_gbm_bo_map_info.x, ref_gbm_bo_map_info.y,
						ref_gbm_bo_map_info.width, ref_gbm_bo_map_info.height,
						ref_gbm_bo_map_info.flags, &ref_gbm_bo_map_info.stride,
						&ref_gbm_bo_map_info.map_data);
		ASSERT_TRUE(map_addr != nullptr);
	}
	void TearDown(void) override {
		if (map_addr != nullptr) {
			gbm_bo_unmap(ref_gbm_bo_map_info.bo, ref_gbm_bo_map_info.map_data);
			map_addr = nullptr;
		}
		api_gbm_bo_initialization::de_init();
	}
};

TEST_F(api_gbm_bo_unmap, valid_param) {
	/* As long as the Setup and TearDown func is executed without error, this test case is passed. */
}

TEST_F(api_gbm_bo_unmap, null_bo) {
	gbm_bo_unmap(nullptr, ref_gbm_bo_map_info.map_data);
}

TEST_F(api_gbm_bo_unmap, null_map_data) {
	gbm_bo_unmap(ref_gbm_bo_map_info.bo, nullptr);
}

/* The resources gbm_bo_write uses is almost the same as gbm_bo_unmap. So why not just reuses it?~ */
class api_gbm_bo_write: public api_gbm_bo_initialization, public ::testing::Test {
	public:
	const int32_t GBM_WRITE_SUCCESS = 0;

	api_gbm_bo_write(void)
		: api_gbm_bo_initialization()
	{}
	~api_gbm_bo_write(void)
	{
		delete gbm_bo_write_info.buf_ptr;
	}

	struct {
		struct gbm_bo *bo = nullptr;
		uint8_t *buf_ptr = nullptr;
		uint32_t buf_size = 0;
	} gbm_bo_write_info;

	private:
	void SetUp(void) override {
		ASSERT_TRUE(api_gbm_bo_initialization::init() == api_gbm_bo_initialization::SUCCESS);
		gbm_bo_write_info.bo = gbm_bo;
		gbm_bo_write_info.buf_size = valid_gbm_bo_info.width;
		gbm_bo_write_info.buf_ptr = new uint8_t[gbm_bo_write_info.buf_size];
		ASSERT_TRUE(gbm_bo_write_info.buf_ptr != nullptr);
	}
	void TearDown(void) override {
		api_gbm_bo_initialization::de_init();
	}
};

TEST_F(api_gbm_bo_write, valid_param) {
	ASSERT_EQ(gbm_bo_write(gbm_bo_write_info.bo,
			       gbm_bo_write_info.buf_ptr,
			       gbm_bo_write_info.buf_size), GBM_WRITE_SUCCESS);
}

TEST_F(api_gbm_bo_write, repeat_call) {
	ASSERT_EQ(gbm_bo_write(gbm_bo_write_info.bo,
			       gbm_bo_write_info.buf_ptr,
			       gbm_bo_write_info.buf_size), GBM_WRITE_SUCCESS);
	ASSERT_EQ(gbm_bo_write(gbm_bo_write_info.bo,
			       gbm_bo_write_info.buf_ptr,
			       gbm_bo_write_info.buf_size), GBM_WRITE_SUCCESS);
}

TEST_F(api_gbm_bo_write, null_bo) {
	ASSERT_NE(gbm_bo_write(nullptr,
			       gbm_bo_write_info.buf_ptr,
			       gbm_bo_write_info.buf_size), GBM_WRITE_SUCCESS);
}

TEST_F(api_gbm_bo_write, no_GBM_BO_USE_WRITE_flag) {
	printf("[INFO]: It's ok to write gbm bo, even if it is created without GBM_BO_USE_WRITE flag\n");
	ASSERT_EQ(gbm_bo_write(gbm_bo_write_info.bo,
			       gbm_bo_write_info.buf_ptr,
			       gbm_bo_write_info.buf_size), GBM_WRITE_SUCCESS);
}

TEST_F(api_gbm_bo_write, null_buf) {
	ASSERT_NE(gbm_bo_write(gbm_bo_write_info.bo,
			       nullptr,
			       gbm_bo_write_info.buf_size), GBM_WRITE_SUCCESS);
}

TEST_F(api_gbm_bo_write, not_picture_content_in_buf) {
	printf("[INFO]: gbm_bo_write don't care what's inside the buf\n");
	ASSERT_EQ(gbm_bo_write(gbm_bo_write_info.bo,
			       gbm_bo_write_info.buf_ptr,
			       gbm_bo_write_info.buf_size), GBM_WRITE_SUCCESS);
}

TEST_F(api_gbm_bo_write, count_equal_0) {
	ASSERT_NE(gbm_bo_write(gbm_bo_write_info.bo,
			       gbm_bo_write_info.buf_ptr,
			       0), GBM_WRITE_SUCCESS);
}

TEST_F(api_gbm_bo_write, count_exceed_bo_max) {
	ASSERT_EQ(gbm_bo_write(gbm_bo_write_info.bo,
			       gbm_bo_write_info.buf_ptr,
			       valid_gbm_bo_info.width * valid_gbm_bo_info.height + 1), GBM_WRITE_SUCCESS);
}

TEST_F(api_gbm_bo_write, count_exceed_buf_max) {
	const uint32_t multiple_times = 100;

	ASSERT_NE(gbm_bo_write(gbm_bo_write_info.bo,
			       gbm_bo_write_info.buf_ptr,
			       valid_gbm_bo_info.width * valid_gbm_bo_info.height * multiple_times), GBM_WRITE_SUCCESS);
}

class api_gbm_bo_get_width : public test_gbm_bo {};

TEST_F(api_gbm_bo_get_width, valid_param) {
	ASSERT_EQ(gbm_bo_get_width(gbm_bo), valid_gbm_bo_info.width);
}

TEST_F(api_gbm_bo_get_width, repeat_call) {
	const uint32_t repeat_times = 1000;

	for (uint32_t i = 0; i < repeat_times; ++i) {
		ASSERT_EQ(gbm_bo_get_width(gbm_bo), valid_gbm_bo_info.width);
	}
}

TEST_F(api_gbm_bo_get_width, null_gbm_bo) {
	const uint32_t return_value = 0;

	ASSERT_EQ(gbm_bo_get_width(nullptr), return_value);
}

class api_gbm_bo_get_height : public test_gbm_bo {};

TEST_F(api_gbm_bo_get_height, valid_param) {
	ASSERT_EQ(gbm_bo_get_height(gbm_bo), valid_gbm_bo_info.height);
}

TEST_F(api_gbm_bo_get_height, repeat_call) {
	const uint32_t repeat_times = 1000;

	for (uint32_t i = 0; i < repeat_times; ++i) {
		ASSERT_EQ(gbm_bo_get_height(gbm_bo), valid_gbm_bo_info.height);
	}
}

TEST_F(api_gbm_bo_get_height, null_gbm_bo) {
	const uint32_t return_value = 0;

	ASSERT_EQ(gbm_bo_get_height(nullptr), return_value);
}

class api_gbm_bo_get_stride : public test_gbm_bo {};

TEST_F(api_gbm_bo_get_stride, valid_param) {
	ASSERT_TRUE(gbm_bo_get_stride(gbm_bo) >= valid_gbm_bo_info.height);
}

TEST_F(api_gbm_bo_get_stride, null_bo) {
	ASSERT_TRUE(gbm_bo_get_stride(nullptr) == 0U);
}

TEST_F(api_gbm_bo_get_stride, repeat_call) {
	const uint32_t repeat_times = 1000;

	for (uint32_t i = 0; i < repeat_times; ++i) {
		ASSERT_TRUE(gbm_bo_get_stride(gbm_bo) >= valid_gbm_bo_info.height);
	}
}

class api_gbm_bo_get_stride_for_plane : public test_gbm_bo {};

TEST_F(api_gbm_bo_get_stride_for_plane, plane_exceed_gbm_bo) {
	ASSERT_EQ(gbm_bo_get_stride_for_plane(gbm_bo, valid_gbm_bo_info.plane + 3), 0U);
}

TEST_F(api_gbm_bo_get_stride_for_plane, valid_param) {
	ASSERT_TRUE(gbm_bo_get_stride_for_plane(gbm_bo, valid_gbm_bo_info.plane) >= valid_gbm_bo_info.height);
}

TEST_F(api_gbm_bo_get_stride_for_plane, repeat_call) {
	const uint32_t repeat_times = 1000;

	for (uint32_t i = 0; i < repeat_times; ++i) {
		ASSERT_TRUE(gbm_bo_get_stride_for_plane(gbm_bo, valid_gbm_bo_info.plane) >= valid_gbm_bo_info.height);
	}
}

TEST_F(api_gbm_bo_get_stride_for_plane, null_bgm_bo) {
	const uint32_t return_value = 0;

	ASSERT_EQ(gbm_bo_get_stride_for_plane(nullptr, valid_gbm_bo_info.plane), return_value);
}

TEST_F(api_gbm_bo_get_stride_for_plane, plane_0) {
	ASSERT_TRUE(gbm_bo_get_stride_for_plane(gbm_bo, 0) >= valid_gbm_bo_info.height);
}

class api_gbm_bo_get_format : public test_gbm_bo {};

TEST_F(api_gbm_bo_get_format, valid_param) {
	ASSERT_TRUE(gbm_bo_get_format(gbm_bo) == valid_gbm_bo_info.format);
}

TEST_F(api_gbm_bo_get_format, repeat_call) {
	const uint32_t repeat_times = 1000;

	for (uint32_t i = 0; i < repeat_times; ++i) {
		ASSERT_TRUE(gbm_bo_get_format(gbm_bo) == valid_gbm_bo_info.format);
	}
}

TEST_F(api_gbm_bo_get_format, null_gbm_bo) {
	ASSERT_TRUE(gbm_bo_get_format(nullptr) != valid_gbm_bo_info.format);
}

class api_gbm_bo_get_bpp : public test_gbm_bo {};

TEST_F(api_gbm_bo_get_bpp, valid_param) {
	ASSERT_TRUE(gbm_bo_get_bpp(gbm_bo) == valid_gbm_bo_info.bpp);
}

TEST_F(api_gbm_bo_get_bpp, repeat_call) {
	const uint32_t repeat_times = 1000;

	for (uint32_t i = 0; i < repeat_times; ++i) {
		ASSERT_TRUE(gbm_bo_get_bpp(gbm_bo) == valid_gbm_bo_info.bpp);
	}
}

TEST_F(api_gbm_bo_get_bpp, null_gbm_bo) {
	ASSERT_TRUE(gbm_bo_get_bpp(nullptr) != valid_gbm_bo_info.bpp);
}

class api_gbm_bo_get_offset : public test_gbm_bo {
	public:
	api_gbm_bo_get_offset(void)
		: test_gbm_bo()
	{
		valid_gbm_bo_offset = gbm_bo_get_offset(gbm_bo, valid_gbm_bo_info.plane);
	}

	uint32_t valid_gbm_bo_offset;
};

TEST_F(api_gbm_bo_get_offset, valid_param) {
	ASSERT_EQ(gbm_bo_get_offset(gbm_bo, valid_gbm_bo_info.plane), valid_gbm_bo_offset);
}

TEST_F(api_gbm_bo_get_offset, repeat_call) {
	const uint32_t repeat_times = 1000;

	for(uint32_t i = 0; i < repeat_times; ++i) {
		ASSERT_EQ(gbm_bo_get_offset(gbm_bo, valid_gbm_bo_info.plane), valid_gbm_bo_offset);
	}
}

TEST_F(api_gbm_bo_get_offset, null_gbm_bo) {
	ASSERT_EQ(gbm_bo_get_offset(nullptr, valid_gbm_bo_info.plane), 0U);
}

TEST_F(api_gbm_bo_get_offset, plane_count_too_big) {
	ASSERT_EQ(gbm_bo_get_offset(gbm_bo, valid_gbm_bo_info.plane + 3), 0U);
}

class api_gbm_bo_get_device : public test_gbm_bo {};

TEST_F(api_gbm_bo_get_device, valid_param) {
	ASSERT_EQ(gbm_bo_get_device(gbm_bo), gbm_device);
}

TEST_F(api_gbm_bo_get_device, repeat_call) {
	const uint32_t repeat_times = 1000;

	for(uint32_t i = 0; i < repeat_times; ++i) {
		ASSERT_EQ(gbm_bo_get_device(gbm_bo), gbm_device);
	}
}

TEST_F(api_gbm_bo_get_device, null_gbm_bo) {
	ASSERT_NE(gbm_bo_get_device(nullptr), gbm_device);
}

class api_gbm_bo_get_handle : public test_gbm_bo {};

TEST_F(api_gbm_bo_get_handle, valid_param) {
	union gbm_bo_handle ret;

	ret = gbm_bo_get_handle(gbm_bo);
	ASSERT_NE(ret.u32, 0U);
}

TEST_F(api_gbm_bo_get_handle, repeat_call) {
	union gbm_bo_handle ret;
	const uint32_t repeat_times = 1000;

	for (uint32_t i = 0; i < repeat_times; ++i) {
		ret = gbm_bo_get_handle(gbm_bo);
		ASSERT_NE(ret.u32, 0U);
	}
}

TEST_F(api_gbm_bo_get_handle, null_gbm_bo) {
	const uint32_t null_gbm_bo_func_ret = 0;
	ASSERT_EQ(gbm_bo_get_handle(nullptr).u32, null_gbm_bo_func_ret);
}

class api_gbm_bo_get_fd : public test_gbm_bo {
	public:
	const int32_t INVALID_DAM_BUF_FD = -1;
};

TEST_F(api_gbm_bo_get_fd, valid_param) {
	int32_t tmp_fd = INVALID_DAM_BUF_FD;

	tmp_fd = gbm_bo_get_fd(gbm_bo);
	EXPECT_GT(tmp_fd, INVALID_DAM_BUF_FD);

	if (tmp_fd > INVALID_DAM_BUF_FD) {
		hb_mem_free_buf(tmp_fd);
	}
}

TEST_F(api_gbm_bo_get_fd, repeat_call) {
	const uint32_t repeat_times = 1000;
	int32_t tmp_fd[repeat_times] = {INVALID_DAM_BUF_FD};

	for (uint32_t i = 0; i < repeat_times; ++i) {
		tmp_fd[i] = gbm_bo_get_fd(gbm_bo);
		ASSERT_GT(tmp_fd[i], INVALID_DAM_BUF_FD);
	}

	for (uint32_t i = 0; i < repeat_times; ++i) {
		if (tmp_fd[i] > INVALID_DAM_BUF_FD) {
			hb_mem_free_buf(tmp_fd[i]);
		}
	}
}

TEST_F(api_gbm_bo_get_fd, null_gbm_bo) {
	int32_t tmp_fd = INVALID_DAM_BUF_FD;

	tmp_fd = gbm_bo_get_fd(nullptr);
	EXPECT_EQ(tmp_fd, INVALID_DAM_BUF_FD);
}

class api_gbm_bo_get_modifier : public test_gbm_bo {
	public:
	const uint64_t valid_gbm_modifier = DRM_FORMAT_MOD_INVALID;
};

TEST_F(api_gbm_bo_get_modifier, valid_param) {
	EXPECT_EQ(gbm_bo_get_modifier(gbm_bo), valid_gbm_modifier);
}

TEST_F(api_gbm_bo_get_modifier, repeat_call) {
	const uint32_t repeat_times = 1000;

	for (uint32_t i = 0; i < repeat_times; ++i) {
		EXPECT_EQ(gbm_bo_get_modifier(gbm_bo), valid_gbm_modifier);
	}
}

TEST_F(api_gbm_bo_get_modifier, null_gbm_bo) {
	const uint64_t null_gbm_bo_modifier_ret = 0;

	EXPECT_EQ(gbm_bo_get_modifier(nullptr), null_gbm_bo_modifier_ret);
}

class api_gbm_bo_get_plane_count : public test_gbm_bo {};

TEST_F(api_gbm_bo_get_plane_count, valid_param) {
	ASSERT_EQ(gbm_bo_get_plane_count(gbm_bo), valid_gbm_bo_info.plane_cnt);
}

TEST_F(api_gbm_bo_get_plane_count, repeat_call) {
	const uint32_t repeat_times = 1000;

	for (uint32_t i = 0; i < repeat_times; ++i) {
		ASSERT_EQ(gbm_bo_get_plane_count(gbm_bo), valid_gbm_bo_info.plane_cnt);
	}
}

TEST_F(api_gbm_bo_get_plane_count, null_gbm_bo) {
	int32_t null_gbm_bo_plane_cnt_ret = 0;
	ASSERT_EQ(gbm_bo_get_plane_count(nullptr), null_gbm_bo_plane_cnt_ret);
}

class api_gbm_bo_get_handle_for_plane : public test_gbm_bo {
	public:
	const int32_t plane_cnt_for_test = 0;
};

TEST_F(api_gbm_bo_get_handle_for_plane, valid_param) {
	union gbm_bo_handle ret;

	ret = gbm_bo_get_handle_for_plane(gbm_bo, valid_gbm_bo_info.plane);
	ASSERT_NE(ret.u32, 0U);
}

TEST_F(api_gbm_bo_get_handle_for_plane, repeat_call) {
	union gbm_bo_handle ret;
	const uint32_t repeat_times = 1000;

	for (uint32_t i = 0; i < repeat_times; ++i) {
		ret = gbm_bo_get_handle_for_plane(gbm_bo, valid_gbm_bo_info.plane);
		ASSERT_NE(ret.u32, 0U);
	}
}

TEST_F(api_gbm_bo_get_handle_for_plane, null_gbm_bo) {
	union gbm_bo_handle ret;

	ret = gbm_bo_get_handle_for_plane(nullptr, valid_gbm_bo_info.plane);
	ASSERT_EQ(ret.u32, 0U);
}

TEST_F(api_gbm_bo_get_handle_for_plane, plane_index_overflow) {
	union gbm_bo_handle ret;

	ret = gbm_bo_get_handle_for_plane(nullptr, valid_gbm_bo_info.plane + 1);
	ASSERT_EQ(ret.u32, 0U);
}

class api_gbm_bo_get_fd_for_plane : public test_gbm_bo {
	public:
	const int32_t INVALID_DAM_BUF_FD = -1;
};

TEST_F(api_gbm_bo_get_fd_for_plane, valid_param) {
	int32_t tmp_fd = INVALID_DAM_BUF_FD;

	tmp_fd = gbm_bo_get_fd_for_plane(gbm_bo, valid_gbm_bo_info.plane);
	EXPECT_GT(tmp_fd, INVALID_DAM_BUF_FD);

	if (tmp_fd > INVALID_DAM_BUF_FD) {
		hb_mem_free_buf(tmp_fd);
	}
}

TEST_F(api_gbm_bo_get_fd_for_plane, repeat_call) {
	const uint32_t repeat_times = 1000;
	int32_t tmp_fd[repeat_times] = {INVALID_DAM_BUF_FD};

	for (uint32_t i = 0; i < repeat_times; ++i) {
		tmp_fd[i] = gbm_bo_get_fd_for_plane(gbm_bo, valid_gbm_bo_info.plane);
		ASSERT_GT(tmp_fd[i], INVALID_DAM_BUF_FD);
	}

	for (uint32_t i = 0; i < repeat_times; ++i) {
		if (tmp_fd[i] > INVALID_DAM_BUF_FD) {
			hb_mem_free_buf(tmp_fd[i]);
		}
	}
}

TEST_F(api_gbm_bo_get_fd_for_plane, null_gbm_bo) {
	int32_t tmp_fd = INVALID_DAM_BUF_FD;

	tmp_fd = gbm_bo_get_fd_for_plane(nullptr, valid_gbm_bo_info.plane);
	EXPECT_EQ(tmp_fd, INVALID_DAM_BUF_FD);
}

TEST_F(api_gbm_bo_get_fd_for_plane, plane_index_overflow) {
	int32_t tmp_fd = INVALID_DAM_BUF_FD;

	tmp_fd = gbm_bo_get_fd_for_plane(gbm_bo, valid_gbm_bo_info.plane + 1);
	EXPECT_EQ(tmp_fd, INVALID_DAM_BUF_FD);
}

class api_gbm_bo_set_user_data : public test_gbm_bo {
	public:
	static void self_destroy_func(struct gbm_bo *bo, void * data) {
		// Do nothing
	};

	int32_t tmp_data;
};

TEST_F(api_gbm_bo_set_user_data, valid_param) {
	gbm_bo_set_user_data(gbm_bo, (void *)&tmp_data, self_destroy_func);
}

TEST_F(api_gbm_bo_set_user_data, repeat_call) {
	const uint32_t repeat_times = 1000;

	for (uint32_t i = 0; i < repeat_times; ++i) {
		gbm_bo_set_user_data(gbm_bo, (void *)&tmp_data, self_destroy_func);
	}
}

TEST_F(api_gbm_bo_set_user_data, null_destory_func) {
	gbm_bo_set_user_data(gbm_bo, (void *)&tmp_data, nullptr);
}

TEST_F(api_gbm_bo_set_user_data, null_data) {
	gbm_bo_set_user_data(gbm_bo, nullptr, self_destroy_func);
}

class api_gbm_bo_get_user_data : public test_gbm_bo {
	public:
	api_gbm_bo_get_user_data(void)
		: test_gbm_bo()
		, tmp_data(0)
	{}

	void init(void) {
		gbm_bo_set_user_data(gbm_bo, (void *)&tmp_data, nullptr);
	}

	private:
	int32_t tmp_data;
};

TEST_F(api_gbm_bo_get_user_data, valid_param) {
	api_gbm_bo_get_user_data::init();

	EXPECT_NE(gbm_bo_get_user_data(gbm_bo), nullptr);
}

TEST_F(api_gbm_bo_get_user_data, repeat_call) {
	const uint32_t repeat_times = 1000;

	api_gbm_bo_get_user_data::init();

	for (uint32_t i = 0; i < repeat_times; ++i) {
		EXPECT_NE(gbm_bo_get_user_data(gbm_bo), nullptr);
	}
}

TEST_F(api_gbm_bo_get_user_data, null_gbm_bo) {
	const void *null_gbm_bo_ret = nullptr;

	api_gbm_bo_get_user_data::init();

	EXPECT_EQ(gbm_bo_get_user_data(nullptr), null_gbm_bo_ret);
}

class api_gbm_bo_destroy : public test_gbm_bo {
	public:
	enum {
		USER_DATA_INITIAL_VAL,
		USER_DATA_AFTER_VAL
	};

	static void self_destroy_func(struct gbm_bo *bo, void * data) {
		*(int32_t *)data = USER_DATA_AFTER_VAL;
	};
	int32_t tmp_data = USER_DATA_INITIAL_VAL;
};

TEST_F(api_gbm_bo_destroy, valid_param) {
	/* gbm_bo will be destroyed inside api_gbm_bo_initialization::de_init() */
}

TEST_F(api_gbm_bo_destroy, null_bo) {
	gbm_bo_destroy(nullptr);
}

TEST_F(api_gbm_bo_destroy, valid_user_data_without_destroy_func) {
	gbm_bo_set_user_data(gbm_bo, (void *)&tmp_data, nullptr);
	gbm_bo_destroy(gbm_bo);
	gbm_bo = nullptr;
	ASSERT_EQ(tmp_data, USER_DATA_INITIAL_VAL);
}

TEST_F(api_gbm_bo_destroy, valid_user_data_with_destroy_func) {
	gbm_bo_set_user_data(gbm_bo, (void *)&tmp_data, self_destroy_func);
	gbm_bo_destroy(gbm_bo);
	gbm_bo = nullptr;
	ASSERT_EQ(tmp_data, USER_DATA_AFTER_VAL);
}

class api_gbm_format_get_name : public ::testing::Test {
	public:
	const struct {
		uint32_t format = GBM_FORMAT_RGB332;
		const char *name = "RGB8";
	} valid_gbm_format_info;
};

TEST_F(api_gbm_format_get_name, valid_param) {
	struct gbm_format_name_desc desc;
	char *ret_name = nullptr;
	int32_t cmp_ret;

	ret_name = gbm_format_get_name(valid_gbm_format_info.format, &desc);
	EXPECT_EQ(ret_name, desc.name);
	cmp_ret = strncmp(valid_gbm_format_info.name, ret_name,
			  std::min(strlen(valid_gbm_format_info.name), strlen(ret_name)));
	EXPECT_EQ(cmp_ret, 0);
}

TEST_F(api_gbm_format_get_name, unsupported_format) {
	struct gbm_format_name_desc desc;
	char *ret_name = nullptr;

	ret_name = gbm_format_get_name(DRM_FORMAT_Q410, &desc);
	EXPECT_EQ(ret_name, desc.name);
}

class api_gbm_surface_create : public test_gbm_surface_create {};

TEST_F(api_gbm_surface_create, valid_param) {
	gbm_surface = gbm_surface_create(gbm_device, valid_gbm_surface_info.width,
					 valid_gbm_surface_info.height, valid_gbm_surface_info.gbm_format,
					 valid_gbm_surface_info.flags);
	EXPECT_NE(gbm_surface, nullptr);
	if (gbm_surface != nullptr) {
		gbm_surface_destroy(gbm_surface);
	}
}

TEST_F(api_gbm_surface_create, repeat_call) {
	const uint32_t repeat_times = 50;
	struct gbm_surface *gbm_surfaces[repeat_times] = {nullptr};

	for (uint32_t i = 0; i < repeat_times; ++i) {
		gbm_surfaces[i] = gbm_surface_create(gbm_device,
						    valid_gbm_surface_info.width,
						    valid_gbm_surface_info.height,
						    valid_gbm_surface_info.gbm_format,
						    valid_gbm_surface_info.flags);
		EXPECT_NE(gbm_surfaces[i], nullptr);
	}

	for (uint32_t i = 0; i < repeat_times; ++i) {
		if (gbm_surfaces[i] != nullptr) {
			gbm_surface_destroy(gbm_surfaces[i]);
		}
	}
}

TEST_F(api_gbm_surface_create, null_device) {
	gbm_surface = gbm_surface_create(nullptr, valid_gbm_surface_info.width,
					 valid_gbm_surface_info.height, valid_gbm_surface_info.gbm_format,
					 valid_gbm_surface_info.flags);
	EXPECT_EQ(gbm_surface, nullptr);
}

TEST_F(api_gbm_surface_create, width_equal_0) {
	gbm_surface = gbm_surface_create(gbm_device, 0,
					 valid_gbm_surface_info.height, valid_gbm_surface_info.gbm_format,
					 valid_gbm_surface_info.flags);
	EXPECT_EQ(gbm_surface, nullptr);
}

TEST_F(api_gbm_surface_create, height_equal_0) {
	gbm_surface = gbm_surface_create(gbm_device, valid_gbm_surface_info.width,
					 0, valid_gbm_surface_info.gbm_format,
					 valid_gbm_surface_info.flags);
	EXPECT_EQ(gbm_surface, nullptr);
}

TEST_F(api_gbm_surface_create, unsupported_format) {
	gbm_surface = gbm_surface_create(gbm_device, valid_gbm_surface_info.width,
					 valid_gbm_surface_info.height, 0,
					 valid_gbm_surface_info.flags);
	EXPECT_EQ(gbm_surface, nullptr);
}

TEST_F(api_gbm_surface_create, unsupported_flag) {
	gbm_surface = gbm_surface_create(gbm_device, valid_gbm_surface_info.width,
					 valid_gbm_surface_info.height, valid_gbm_surface_info.gbm_format,
					 valid_gbm_surface_info.flags | GBM_BO_USE_CURSOR);
	EXPECT_EQ(gbm_surface, nullptr);
}

class api_gbm_surface_create_with_modifiers : public test_gbm_surface_create {};

TEST_F(api_gbm_surface_create_with_modifiers, valid_param) {
	gbm_surface = gbm_surface_create_with_modifiers(gbm_device,
							valid_gbm_surface_info.width,
							valid_gbm_surface_info.height,
							valid_gbm_surface_info.gbm_format,
							&valid_gbm_surface_info.modifier,
							valid_gbm_surface_info.modifier_cnt);
	EXPECT_NE(gbm_surface, nullptr);
	if (gbm_surface != nullptr) {
		gbm_surface_destroy(gbm_surface);
	}
}

TEST_F(api_gbm_surface_create_with_modifiers, repeat_call) {
	const uint32_t repeat_times = 50;
	struct gbm_surface *gbm_surfaces[repeat_times] = {nullptr};

	for (uint32_t i = 0; i < repeat_times; ++i) {
		gbm_surfaces[i] = gbm_surface_create_with_modifiers(gbm_device,
								valid_gbm_surface_info.width,
								valid_gbm_surface_info.height,
								valid_gbm_surface_info.gbm_format,
								&valid_gbm_surface_info.modifier,
								valid_gbm_surface_info.modifier_cnt);
		EXPECT_NE(gbm_surfaces[i], nullptr);
	}

	for (uint32_t i = 0; i < repeat_times; ++i) {
		if (gbm_surfaces[i] != nullptr) {
			gbm_surface_destroy(gbm_surfaces[i]);
		}
	}
}

TEST_F(api_gbm_surface_create_with_modifiers, null_device) {
	gbm_surface = gbm_surface_create_with_modifiers(nullptr,
							valid_gbm_surface_info.width,
							valid_gbm_surface_info.height,
							valid_gbm_surface_info.gbm_format,
							&valid_gbm_surface_info.modifier,
							valid_gbm_surface_info.modifier_cnt);
	ASSERT_EQ(gbm_surface, nullptr);
}

TEST_F(api_gbm_surface_create_with_modifiers, width_equal_0) {
	gbm_surface = gbm_surface_create_with_modifiers(gbm_device,
							0,
							valid_gbm_surface_info.height,
							valid_gbm_surface_info.gbm_format,
							&valid_gbm_surface_info.modifier,
							valid_gbm_surface_info.modifier_cnt);
	ASSERT_EQ(gbm_surface, nullptr);
}

TEST_F(api_gbm_surface_create_with_modifiers, height_equal_0) {
	gbm_surface = gbm_surface_create_with_modifiers(gbm_device,
							valid_gbm_surface_info.width,
							0,
							valid_gbm_surface_info.gbm_format,
							&valid_gbm_surface_info.modifier,
							valid_gbm_surface_info.modifier_cnt);
	ASSERT_EQ(gbm_surface, nullptr);
}

TEST_F(api_gbm_surface_create_with_modifiers, unsupported_format) {
	gbm_surface = gbm_surface_create_with_modifiers(gbm_device,
							valid_gbm_surface_info.width,
							valid_gbm_surface_info.height,
							invalid_gbm_format,
							&valid_gbm_surface_info.modifier,
							valid_gbm_surface_info.modifier_cnt);
	ASSERT_EQ(gbm_surface, nullptr);
}

TEST_F(api_gbm_surface_create_with_modifiers, null_modifier) {
	gbm_surface = gbm_surface_create_with_modifiers(gbm_device,
							valid_gbm_surface_info.width,
							valid_gbm_surface_info.height,
							valid_gbm_surface_info.gbm_format,
							nullptr,
							valid_gbm_surface_info.modifier_cnt);
	EXPECT_NE(gbm_surface, nullptr);
	if (gbm_surface != nullptr) {
		gbm_surface_destroy(gbm_surface);
	}
}

TEST_F(api_gbm_surface_create_with_modifiers, unsupported_modifier) {
	gbm_surface = gbm_surface_create_with_modifiers(gbm_device,
							valid_gbm_surface_info.width,
							valid_gbm_surface_info.height,
							valid_gbm_surface_info.gbm_format,
							&invalid_modifier,
							valid_gbm_surface_info.modifier_cnt);
	ASSERT_EQ(gbm_surface, nullptr);
}

TEST_F(api_gbm_surface_create_with_modifiers, count_equal_0) {
	gbm_surface = gbm_surface_create_with_modifiers(gbm_device,
							valid_gbm_surface_info.width,
							valid_gbm_surface_info.height,
							valid_gbm_surface_info.gbm_format,
							&valid_gbm_surface_info.modifier,
							0);
	EXPECT_EQ(gbm_surface, nullptr);
	if (gbm_surface != nullptr) {
		gbm_surface_destroy(gbm_surface);
	}
}

class api_gbm_surface_lock_front_buffer : public test_gbm_surface_buffer {};

TEST_F(api_gbm_surface_lock_front_buffer, valid_param) {
	struct gbm_bo * ret_bo = nullptr;

	EXPECT_TRUE(gbm_egl_gles_class.draw_one_then_swap() == api_gbm_egl_gles_init::SUCCESS);
	ret_bo = gbm_surface_lock_front_buffer((struct gbm_surface *)(gbm_egl_gles_class.gbm_egl_class->egl_window));
	EXPECT_NE(ret_bo, nullptr);

	gbm_bo_destroy(ret_bo);
}

TEST_F(api_gbm_surface_lock_front_buffer, repeat_call) {
	const uint32_t repeat_times = 10;
	struct gbm_bo * ret_bo = nullptr;

	EXPECT_TRUE(gbm_egl_gles_class.draw_one_then_swap() == api_gbm_egl_gles_init::SUCCESS);
	ret_bo = gbm_surface_lock_front_buffer((struct gbm_surface *)(gbm_egl_gles_class.gbm_egl_class->egl_window));
	EXPECT_NE(ret_bo, nullptr);
	gbm_bo_destroy(ret_bo);
	for (uint32_t i = 0; i < repeat_times; ++i) {
		ret_bo = gbm_surface_lock_front_buffer((struct gbm_surface *)(gbm_egl_gles_class.gbm_egl_class->egl_window));
		EXPECT_EQ(ret_bo, nullptr);
	}
}

TEST_F(api_gbm_surface_lock_front_buffer, null_surface) {
	struct gbm_bo * ret_bo = nullptr;

	EXPECT_TRUE(gbm_egl_gles_class.draw_one_then_swap() == api_gbm_egl_gles_init::SUCCESS);
	ret_bo = gbm_surface_lock_front_buffer(nullptr);
	EXPECT_EQ(ret_bo, nullptr);
}

TEST_F(api_gbm_surface_lock_front_buffer, before_swap) {
	struct gbm_bo * ret_bo = nullptr;

	ret_bo = gbm_surface_lock_front_buffer((struct gbm_surface *)(gbm_egl_gles_class.gbm_egl_class->egl_window));
	EXPECT_EQ(ret_bo, nullptr);
}

TEST_F(api_gbm_surface_lock_front_buffer, destroy_bo_first) {
	struct gbm_bo * ret_bo = nullptr;

	EXPECT_TRUE(gbm_egl_gles_class.draw_one_then_swap() == api_gbm_egl_gles_init::SUCCESS);
	ret_bo = gbm_surface_lock_front_buffer((struct gbm_surface *)(gbm_egl_gles_class.gbm_egl_class->egl_window));
	EXPECT_NE(ret_bo, nullptr);
	gbm_surface_release_buffer((struct gbm_surface *)(gbm_egl_gles_class.gbm_egl_class->egl_window), ret_bo);
	ret_bo = gbm_surface_lock_front_buffer((struct gbm_surface *)(gbm_egl_gles_class.gbm_egl_class->egl_window));
	EXPECT_EQ(ret_bo, nullptr);
}

TEST_F(api_gbm_surface_lock_front_buffer, destroy_surface_bo_first) {
	struct gbm_bo * ret_bo = nullptr;

	EXPECT_TRUE(gbm_egl_gles_class.draw_one_then_swap() == api_gbm_egl_gles_init::SUCCESS);
	ret_bo = gbm_surface_lock_front_buffer((struct gbm_surface *)(gbm_egl_gles_class.gbm_egl_class->egl_window));
	EXPECT_NE(ret_bo, nullptr);
	gbm_surface_release_buffer((struct gbm_surface *)(gbm_egl_gles_class.gbm_egl_class->egl_window), ret_bo);
	ret_bo = gbm_surface_lock_front_buffer((struct gbm_surface *)(gbm_egl_gles_class.gbm_egl_class->egl_window));
	EXPECT_EQ(ret_bo, nullptr);
}

class api_gbm_surface_release_buffer : public test_gbm_surface_buffer {
	public:
	api_gbm_bo_initialization ext_gbm_bo;
};

TEST_F(api_gbm_surface_release_buffer, valid_param) {
	struct gbm_bo * ret_bo = nullptr;

	EXPECT_TRUE(gbm_egl_gles_class.draw_one_then_swap() == api_gbm_egl_gles_init::SUCCESS);
	ret_bo = gbm_surface_lock_front_buffer((struct gbm_surface *)(gbm_egl_gles_class.gbm_egl_class->egl_window));
	EXPECT_NE(ret_bo, nullptr);
	gbm_surface_release_buffer((struct gbm_surface *)(gbm_egl_gles_class.gbm_egl_class->egl_window), ret_bo);
}

TEST_F(api_gbm_surface_release_buffer, null_surface) {
	struct gbm_bo * ret_bo = nullptr;

	EXPECT_TRUE(gbm_egl_gles_class.draw_one_then_swap() == api_gbm_egl_gles_init::SUCCESS);
	ret_bo = gbm_surface_lock_front_buffer((struct gbm_surface *)(gbm_egl_gles_class.gbm_egl_class->egl_window));
	EXPECT_NE(ret_bo, nullptr);
	gbm_surface_release_buffer(nullptr, ret_bo);
}

TEST_F(api_gbm_surface_release_buffer, null_bo) {
	struct gbm_bo * ret_bo = nullptr;

	EXPECT_TRUE(gbm_egl_gles_class.draw_one_then_swap() == api_gbm_egl_gles_init::SUCCESS);
	ret_bo = gbm_surface_lock_front_buffer((struct gbm_surface *)(gbm_egl_gles_class.gbm_egl_class->egl_window));
	EXPECT_NE(ret_bo, nullptr);
	gbm_surface_release_buffer((struct gbm_surface *)(gbm_egl_gles_class.gbm_egl_class->egl_window), nullptr);
}

TEST_F(api_gbm_surface_release_buffer, mismatch_bo) {
	struct gbm_bo * ret_bo = nullptr;

	ASSERT_EQ(ext_gbm_bo.init(), api_gbm_bo_initialization::SUCCESS);
	EXPECT_TRUE(gbm_egl_gles_class.draw_one_then_swap() == api_gbm_egl_gles_init::SUCCESS);
	ret_bo = gbm_surface_lock_front_buffer((struct gbm_surface *)(gbm_egl_gles_class.gbm_egl_class->egl_window));
	EXPECT_NE(ret_bo, nullptr);
	gbm_surface_release_buffer((struct gbm_surface *)(gbm_egl_gles_class.gbm_egl_class->egl_window), ext_gbm_bo.gbm_bo);
	ext_gbm_bo.de_init();
}

class api_gbm_surface_has_free_buffers : public test_gbm_surface_buffer {
	public:
	const int32_t BUFFER_NUM_ZERO = 0;
};

TEST_F(api_gbm_surface_has_free_buffers, valid_param) {
	int32_t ret = -1;

	EXPECT_TRUE(gbm_egl_gles_class.draw_one_then_swap() == api_gbm_egl_gles_init::SUCCESS);
	ret = gbm_surface_has_free_buffers((struct gbm_surface *)(gbm_egl_gles_class.gbm_egl_class->egl_window));
	ASSERT_GT(ret, BUFFER_NUM_ZERO);
}

TEST_F(api_gbm_surface_has_free_buffers, repeat_call) {
	const uint32_t repeat_times = 1000;
	int32_t ret = -1;

	EXPECT_TRUE(gbm_egl_gles_class.draw_one_then_swap() == api_gbm_egl_gles_init::SUCCESS);
	for (uint32_t i = 0; i < repeat_times; ++i) {
		ret = gbm_surface_has_free_buffers((struct gbm_surface *)(gbm_egl_gles_class.gbm_egl_class->egl_window));
		ASSERT_GT(ret, BUFFER_NUM_ZERO);
	}
}

TEST_F(api_gbm_surface_has_free_buffers, null_surface) {
	int32_t ret = -1;

	EXPECT_TRUE(gbm_egl_gles_class.draw_one_then_swap() == api_gbm_egl_gles_init::SUCCESS);
	ret = gbm_surface_has_free_buffers(nullptr);
	ASSERT_EQ(ret, BUFFER_NUM_ZERO);
}

TEST_F(api_gbm_surface_has_free_buffers, judge_multi_free_buffer_inside) {
	const uint32_t repeat_times = 50;
	int32_t ret = -1;

	EXPECT_TRUE(gbm_egl_gles_class.draw_one_then_swap() == api_gbm_egl_gles_init::SUCCESS);
	for (uint32_t i = 0; i < repeat_times; ++i) {
		ASSERT_TRUE(gbm_egl_gles_class.draw_one_then_swap() == api_gbm_egl_gles_init::SUCCESS);
	}

	ret = gbm_surface_has_free_buffers((struct gbm_surface *)(gbm_egl_gles_class.gbm_egl_class->egl_window));
	ASSERT_GT(ret, BUFFER_NUM_ZERO);
}

TEST_F(api_gbm_surface_has_free_buffers, judge_no_free_buffer_inside) {
	int32_t ret = -1;

	ret = gbm_surface_has_free_buffers((struct gbm_surface *)(gbm_egl_gles_class.gbm_egl_class->egl_window));
	ASSERT_EQ(ret, BUFFER_NUM_ZERO);
}

class api_gbm_surface_destroy : public gbm_surface_initialization, public ::testing::Test {
	private:
	void SetUp(void) override {
		ASSERT_EQ(gbm_surface_initialization::init(), gbm_surface_initialization::SURFACE_INIT_SUCCESS);
	}
	void TearDown(void) override {
		gbm_surface_initialization::de_init();
	}
};

TEST_F(api_gbm_surface_destroy, valid_param) {
	/* gbm_surface_destroy is called inside gbm_surface_initialization::init() */
}

TEST_F(api_gbm_surface_destroy, null_surface) {
	gbm_surface_destroy(nullptr);
}

} // namespace gbm_api_test