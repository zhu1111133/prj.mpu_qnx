#include <gtest/gtest.h>
#include <drm_buffers.h>
#include <stdint.h>
#include <type_traits>
#include <xf86drm.h>
#include <xf86drmMode.h>
#include <sys/mman.h>
#include <drm/drm_fourcc.h>
#include <drm_modetest.h>
#include <fcntl.h>
#include <common.h>
#include <pattern.h>
#include "test_log_utils.h"
#include "idu_interface.h"
#include "display_drm_test.h"

using namespace ::testing;

// from drivers/gpu/drm/hobot/hb_ide_drv.c, these value here must be consistent with the driver

class DispDrmWHapiTest_C : public testing::TestWithParam< testing::tuple<int32_t, int32_t> > {
	protected:
		virtual void SetUp()
		{
			pthread_mutex_init(&vnode_lock, NULL);
		}

		virtual void TearDown()
		{
			pthread_mutex_destroy(&vnode_lock);
		}

		bool check_width_height_valid(uint32_t width, uint32_t height)
		{
			/*
			 * J6X width is (0, 2880], height is (0, 2160]
			 */
			if ((width <= MAX_FRAME_WIDTH && width > 0) && (height <= MAX_FRAME_HEIGHT && height > 0)) {
				return true;
			}

			return false;
		}

		// bool check_layer(int32_t )
		// {

		// 	if ((layer < IDU_ICHN_NUM && layer >= 0)) {
		// 		return true;
		// 	}

		// 	return false;
		// }

		// bool check_id(int32_t id)
		// {

		// 	if ((id < MAX_DISP_NUM && id >= 0)) {
		// 		return true;
		// 	}

		// 	return false;
		// }
	public:
		pthread_mutex_t vnode_lock;
};

INSTANTIATE_TEST_SUITE_P(DispDrmDapiRange_C, DispDrmWHapiTest_C, \
testing::Combine(::testing::Values(-1, 0, 1280, 1920, MAX_FRAME_WIDTH, MAX_FRAME_WIDTH + 1), \
::testing::Values(-1, 0, 720, 1080, MAX_FRAME_HEIGHT, MAX_FRAME_HEIGHT + 1)));

TEST_P(DispDrmWHapiTest_C, idu_drm_drmModeAddFB_Combine_W_H)
{
	disp_test_params_t params;
	uint32_t i;
	int32_t fd;
	bool valid;
	struct drm_mode_create_dumb create = {};
	struct drm_mode_destroy_dumb destroy = {};
	struct bo bo = {0};
	struct drm_mode_map_dumb arg;

	create.width = testing::get<0>(GetParam());
	create.height = testing::get<1>(GetParam());
	valid = check_width_height_valid(create.width, create.height);
	if (!valid) {
		return;
	}

	disp_gtest_info("------- Test cases DispDrmWHapiTest_C idu_drm_drmModeAddFB_Combine_W_H, widthxheight is %dx%d -----\n",
						create.width, create.height);
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		create.bpp = 32;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &create), 0);
		bo.pitch = create.pitch;
		bo.size = create.size;
		bo.handle = create.handle;
		/* get framebuffer id */
		EXPECT_EQ(drmModeAddFB(fd, create.width, create.height, 24, 32, bo.pitch,
				bo.handle, &bo.fd), 0);
		arg.handle = bo.handle;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_MAP_DUMB, &arg), 0);

		bo.ptr = drm_mmap(0, bo.size, PROT_READ | PROT_WRITE, MAP_SHARED,
			fd, arg.offset);
		EXPECT_FALSE(bo.ptr == MAP_FAILED);
		EXPECT_TRUE(bo.ptr != NULL);
		memset(bo.ptr, 0xdd, bo.size);

		/* release buffer object */
		EXPECT_EQ(drmModeRmFB(fd, bo.fd), 0);
		munmap(bo.ptr, bo.size);
		destroy.handle = bo.handle;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_DESTROY_DUMB, &destroy), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_P(DispDrmWHapiTest_C, invalid_idu_drm_drmModeAddFB_Combine_W_H)
{
	disp_test_params_t params;
	uint32_t i;
	int32_t fd;
	bool valid;
	struct drm_mode_create_dumb create = {};
	struct drm_mode_destroy_dumb destroy = {};
	struct bo bo = {0};

	create.width = testing::get<0>(GetParam());
	create.height = testing::get<1>(GetParam());
	valid = check_width_height_valid(create.width, create.height);
	if (valid) {
		return;
	}

	disp_gtest_info("------- Test cases DispDrmWHapiTest_C idu_drm_drmModeAddFB_Combine_W_H_invalid, widthxheight is %dx%d -----\n",
						create.width, create.height);
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		create.bpp = 32;
		// DRM_IOCTL_MODE_CREATE_DUMB just care if width or height is zero
		if ((create.width <= MAX_FRAME_WIDTH && create.width > 0) && (create.height <= MAX_FRAME_HEIGHT && create.height > 0)) {
			EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &create), ERR_CODE);
		}
		bo.pitch = create.pitch;
		/* get framebuffer id
		 * here check the validation of width and height, expected result is ERR_CODE
		 */
		EXPECT_LT(drmModeAddFB(fd, create.width, create.height, 24, 32, bo.pitch,
				bo.handle, &bo.fd), ERR_CODE);

		if ((create.width <= MAX_FRAME_WIDTH && create.width > 0) && (create.height <= MAX_FRAME_HEIGHT && create.height > 0)) {
			destroy.handle = bo.handle;
			EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_DESTROY_DUMB, &destroy), ERR_CODE);
		}
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_P(DispDrmWHapiTest_C, idu_drm_drmModeAddFB2_Combine_W_H)
{
	disp_test_params_t params;
	uint32_t i;
	int32_t fd;
	bool valid;
	uint32_t handles[4] = {0}, pitches[4] = {0}, offsets[4] = {0};
	struct drm_mode_create_dumb create = {};
	struct drm_mode_destroy_dumb destroy = {};
	struct bo bo = {0};

	create.width = testing::get<0>(GetParam());
	create.height = testing::get<1>(GetParam());
	valid = check_width_height_valid(create.width, create.height);
	if (!valid) {
		return;
	}

	disp_gtest_info("------- Test cases DispDrmWHapiTest_C idu_drm_drmModeAddFB2_Combine_W_H, widthxheight is %dx%d -----\n",
										create.width, create.height);
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		create.bpp = 32;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &create), 0);
		bo.pitch = create.pitch;
		bo.size = create.size;
		bo.handle = create.handle;
		/* get framebuffer id */
		handles[0] = bo.handle;
		pitches[0] = create.width * 4;
		offsets[0] = 0;
		EXPECT_EQ(drmModeAddFB2(fd, create.width, create.height,
					DRM_FORMAT_XRGB8888, handles,
					pitches, offsets, &bo.fd, 0), 0);
		/* release buffer object
		 * reference: exynos/exynos_fimg2d_test.c
		 */
		EXPECT_EQ(drmModeRmFB(fd, bo.fd), 0);
		destroy.handle = bo.handle;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_DESTROY_DUMB, &destroy), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_P(DispDrmWHapiTest_C, invalid_idu_drm_drmModeAddFB2_Combine_W_H)
{
	disp_test_params_t params;
	uint32_t i;
	int32_t fd;
	bool valid;
	uint32_t handles[4] = {0}, pitches[4] = {0}, offsets[4] = {0};
	struct drm_mode_create_dumb create = {};
	struct drm_mode_destroy_dumb destroy = {};
	struct bo bo = {0};

	create.width = testing::get<0>(GetParam());
	create.height = testing::get<1>(GetParam());
	valid = check_width_height_valid(create.width, create.height);
	if (valid) {
		return;
	}

	disp_gtest_info("------- Test cases DispDrmWHapiTest_C idu_drm_drmModeAddFB2_Combine_W_H_invalid, widthxheight is %dx%d -----\n",
						create.width, create.height);
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		create.bpp = 32;
		// DRM_IOCTL_MODE_CREATE_DUMB just care if width or height is zero
		if (create.width == 0 || create.height == 0 || create.width == -1 || create.height == -1) {
			EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &create), ERR_CODE);
			EXPECT_EQ(drmClose(fd), 0);
			return;
		} else {
			/* but DRM_IOCTL_MODE_CREATE_DUMB do not check whether if width and height is valid
			 * so the return is successful
			 */
			EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &create), 0);
		}
		bo.pitch = create.pitch;
		bo.handle = create.handle;
		/* get framebuffer id
		 * here check the validation of width and height, expected result is ERR_CODE
		 */
		handles[0] = bo.handle;
		pitches[0] = create.width * 4;
		offsets[0] = 0;
		EXPECT_LT(drmModeAddFB2(fd, create.width, create.height,
					DRM_FORMAT_XRGB8888, handles,
					pitches, offsets, &bo.fd, 0), 0);

		if (create.width == 0 || create.height == 0 || create.width == -1 || create.height == -1) {
			;
		} else {
			destroy.handle = bo.handle;
			EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_DESTROY_DUMB, &destroy), 0);
		}
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_P(DispDrmWHapiTest_C, idu_drm_drmModeAddFB2WithModifiers_Combine_W_H)
{
	disp_test_params_t params;
	int32_t i, fd;
	bool valid;
	uint32_t handles[4] = {0}, pitches[4] = {0}, offsets[4] = {0};
	struct drm_mode_create_dumb create = {};
	struct drm_mode_destroy_dumb destroy = {};
	struct bo bo = {0};

	create.width = testing::get<0>(GetParam());
	create.height = testing::get<1>(GetParam());
	valid = check_width_height_valid(create.width, create.height);
	if (!valid) {
		return;
	}

	disp_gtest_info("------- Test cases DispDrmWHapiTest_C idu_drm_drmModeAddFB2WithModifiers_Combine_W_H, widthxheight is %dx%d -----\n",
										create.width, create.height);
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		create.bpp = 32;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &create), 0);
		bo.pitch = create.pitch;
		bo.size = create.size;
		bo.handle = create.handle;
		/* get framebuffer id */
		handles[0] = bo.handle;
		pitches[0] = create.width * 4;
		offsets[0] = 0;
		EXPECT_EQ(drmModeAddFB2WithModifiers(fd, create.width, create.height,
					DRM_FORMAT_XRGB8888, handles,
					pitches, offsets, NULL, &bo.fd, 0), 0);
		/* release buffer object
		 * reference: exynos/exynos_fimg2d_test.c
		 */
		EXPECT_EQ(drmModeRmFB(fd, bo.fd), 0);
		destroy.handle = bo.handle;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_DESTROY_DUMB, &destroy), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_P(DispDrmWHapiTest_C, invalid_idu_drm_drmModeAddFB2WithModifiers_Combine_W_H)
{
	disp_test_params_t params;
	int32_t i, fd;
	bool valid;
	uint32_t handles[4] = {0}, pitches[4] = {0}, offsets[4] = {0};
	struct drm_mode_create_dumb create = {};
	struct drm_mode_destroy_dumb destroy = {};
	struct bo bo = {0};

	create.width = testing::get<0>(GetParam());
	create.height = testing::get<1>(GetParam());
	valid = check_width_height_valid(create.width, create.height);
	if (valid) {
		return;
	}

	disp_gtest_info("------- Test cases DispDrmWHapiTest_C idu_drm_drmModeAddFB2WithModifiers_Combine_W_H_invalid,"
			" widthxheight is %dx%d -----\n", create.width, create.height);
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		create.bpp = 32;
		// DRM_IOCTL_MODE_CREATE_DUMB just care if width or height is zero
		if (create.width == 0 || create.height == 0 || create.width == -1 || create.height == -1) {
			EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &create), ERR_CODE);
			EXPECT_EQ(drmClose(fd), 0);
			return;
		} else {
			/* but DRM_IOCTL_MODE_CREATE_DUMB do not check whether if width and height is valid
			 * so the return is successful
			 */
			EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &create), 0);
		}
		bo.pitch = create.pitch;
		bo.handle = create.handle;
		/* get framebuffer id
		 * here check the validation of width and height, expected result is ERR_CODE
		 */
		handles[0] = bo.handle;
		pitches[0] = create.width * 4;
		offsets[0] = 0;
		EXPECT_LT(drmModeAddFB2WithModifiers(fd, create.width, create.height,
					DRM_FORMAT_XRGB8888, handles,
					pitches, offsets, NULL, &bo.fd, 0), 0);

		if (create.width == 0 || create.height == 0 || create.width == -1 || create.height == -1) {
			;
		} else {
			destroy.handle = bo.handle;
			EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_DESTROY_DUMB, &destroy), 0);
		}
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_P(DispDrmWHapiTest_C, drmModeGetFB2)
{
	disp_test_params_t params;
	int32_t i, fd;
	bool valid;
	struct drm_mode_create_dumb create = {};
	struct drm_mode_destroy_dumb destroy = {};
	struct bo bo = {0};
	drmModeFB2Ptr fb2;

	create.width = testing::get<0>(GetParam());
	create.height = testing::get<1>(GetParam());
	valid = check_width_height_valid(create.width, create.height);
	if (!valid) {
		return;
	}

	disp_gtest_info("------- Test cases DispDrmWHapiTest_C drmModeGetFB2, widthxheight is %dx%d -----\n",
						create.width, create.height);
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		create.bpp = 32;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &create), 0);
		bo.pitch = create.pitch;
		bo.size = create.size;
		bo.handle = create.handle;
		/* get framebuffer id */
		EXPECT_EQ(drmModeAddFB(fd, create.width, create.height, 24, 32, bo.pitch,
				bo.handle, &bo.fd), 0);
		EXPECT_TRUE((fb2 = drmModeGetFB2(fd, bo.fd)) != NULL);
		EXPECT_EQ(fb2->width, create.width);
		EXPECT_EQ(fb2->height, create.height);
		EXPECT_EQ(fb2->fb_id, bo.fd);
		EXPECT_EQ(fb2->fb_id, bo.fd);
		/* release buffer object */
		drmModeFreeFB2(fb2);
		destroy.handle = bo.handle;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_DESTROY_DUMB, &destroy), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_P(DispDrmWHapiTest_C, invalid_drmModeGetFB2)
{
	disp_test_params_t params;
	int32_t i, fd;
	bool valid;
	struct drm_mode_create_dumb create = {};
	struct drm_mode_destroy_dumb destroy = {};
	struct bo bo = {0};
	drmModeFB2Ptr fb2;

	create.width = testing::get<0>(GetParam());
	create.height = testing::get<1>(GetParam());
	valid = check_width_height_valid(create.width, create.height);
	if (!valid) {
		return;
	}

	disp_gtest_info("------- Test cases DispDrmWHapiTest_C drmModeGetFB2_invalid, widthxheight is %dx%d -----\n",
						create.width, create.height);
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		create.bpp = 32;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &create), 0);
		bo.pitch = create.pitch;
		bo.size = create.size;
		bo.handle = create.handle;
		/* get framebuffer id */
		EXPECT_EQ(drmModeAddFB(fd, create.width, create.height, 24, 32, bo.pitch,
				bo.handle, &bo.fd), 0);
		EXPECT_TRUE((fb2 = drmModeGetFB2(-1, bo.fd)) == NULL);
		EXPECT_TRUE((fb2 = drmModeGetFB2(fd, -1)) == NULL);
		drmModeFreeFB2(fb2);
		/* release buffer object */
		EXPECT_EQ(drmModeRmFB(fd, bo.fd), 0);
		destroy.handle = bo.handle;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_DESTROY_DUMB, &destroy), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_P(DispDrmWHapiTest_C, drmModeFreeFB2)
{
	disp_test_params_t params;
	int32_t i, fd;
	bool valid;
	struct drm_mode_create_dumb create = {};
	struct drm_mode_destroy_dumb destroy = {};
	struct bo bo = {0};
	drmModeFB2Ptr fb2;

	create.width = testing::get<0>(GetParam());
	create.height = testing::get<1>(GetParam());
	valid = check_width_height_valid(create.width, create.height);
	if (!valid) {
		return;
	}

	disp_gtest_info("------- Test cases DispDrmWHapiTest_C drmModeFreeFB2, widthxheight is %dx%d -----\n",
						create.width, create.height);
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		create.bpp = 32;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &create), 0);
		bo.pitch = create.pitch;
		bo.size = create.size;
		bo.handle = create.handle;
		/* get framebuffer id */
		EXPECT_EQ(drmModeAddFB(fd, create.width, create.height, 24, 32, bo.pitch,
				bo.handle, &bo.fd), 0);
		EXPECT_TRUE((fb2 = drmModeGetFB2(fd, bo.fd)) != NULL);
		drmModeFreeFB2(fb2);
		/* release buffer object */
		EXPECT_EQ(drmModeRmFB(fd, bo.fd), 0);
		destroy.handle = bo.handle;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_DESTROY_DUMB, &destroy), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_P(DispDrmWHapiTest_C, invalid_drmModeFreeFB2)
{
	disp_test_params_t params;
	int32_t i, fd;
	bool valid;
	struct drm_mode_create_dumb create = {};
	struct drm_mode_destroy_dumb destroy = {};
	struct bo bo = {0};
	drmModeFB2Ptr fb2;

	create.width = testing::get<0>(GetParam());
	create.height = testing::get<1>(GetParam());
	valid = check_width_height_valid(create.width, create.height);
	if (!valid) {
		return;
	}

	disp_gtest_info("------- Test cases DispDrmWHapiTest_C drmModeFreeFB2_invalid, widthxheight is %dx%d -----\n",
						create.width, create.height);
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		create.bpp = 32;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &create), 0);
		bo.pitch = create.pitch;
		bo.size = create.size;
		bo.handle = create.handle;
		/* get framebuffer id */
		EXPECT_EQ(drmModeAddFB(fd, create.width, create.height, 24, 32, bo.pitch,
				bo.handle, &bo.fd), 0);
		EXPECT_TRUE((fb2 = drmModeGetFB2(fd, bo.fd)) != NULL);
		drmModeFreeFB2(NULL);
		drmModeFreeFB2(fb2);
		/* release buffer object */
		EXPECT_EQ(drmModeRmFB(fd, bo.fd), 0);
		destroy.handle = bo.handle;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_DESTROY_DUMB, &destroy), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_P(DispDrmWHapiTest_C, drmModePageFlip)
{
	disp_test_params_t params = {0};
	drmModeAtomicReqPtr atomic_req_ptr;
	fd_set fds;
	struct resources *res;
	struct plane_arg plane_arg;
	struct plane *plane_obj;
	struct drm_mode_create_dumb create = {};
	struct timeval start, end;
	struct timeval timeout;
	uint32_t current_fb_id;
	uint32_t new_fb_id;
	uint32_t swap_count;
	uint32_t count = 0;
	uint32_t object_id;
	uint32_t crtc_id;
	uint32_t property_id;
	uint32_t added_property_num = 1;
	uint32_t i, j, k, m;
	int32_t fd;
	int32_t ret;
	double t;
	bool valid;

	create.width = testing::get<0>(GetParam());
	create.height = testing::get<1>(GetParam());
	valid = check_width_height_valid(create.width, create.height);
	if (!valid) {
		return;
	}

	disp_gtest_info("------- Test cases DispDrmWHapiTest_C drmModePageFlip, widthxheight is %dx%d -----\n",
						create.width, create.height);
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		/* get framebuffer id1 */
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_XRGB8888, create.width, create.height,
				UTIL_PATTERN_PLAIN, &plane_arg.bo, &plane_arg.fb_id), 0);
		if (ret < 0) {
			EXPECT_EQ(drmClose(fd), 0);
			return;
		}
		count++;
		/* get framebuffer id2 */
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_XRGB8888, create.width, create.height,
				UTIL_PATTERN_PLAIN, &plane_arg.old_bo, &plane_arg.old_fb_id), 0);
		if (ret < 0) {
			bo_fb_destroy(fd, &plane_arg, count);
			EXPECT_EQ(drmClose(fd), 0);
			return;
		}

		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
			res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		EXPECT_EQ(res->count_crtcs, MAX_IDU_NUM);
		if (res->count_crtcs > 0) {
			crtc_id = res->crtcs[0].crtc->crtc_id;
		}
		EXPECT_EQ(res->count_planes, MAX_IDU_PLANE_NUM);
		for (j = 0; j < res->count_planes; j++) {
			EXPECT_TRUE((plane_obj = &res->planes[j]) != NULL);
			object_id = plane_obj->plane->plane_id;
			// test all properties of each plane
			for (k = 0; k < plane_obj->props->count_props; k++) {
				property_id = plane_obj->props_info[k]->prop_id;
				/* just test "FB_ID"
				 */
				disp_gtest_dbg("property's name is %s.", plane_obj->props_info[k]->name);
				if (strcmp(plane_obj->props_info[k]->name, "FB_ID")) {
					continue;
				}
				for (m = 0; m < plane_obj->props_info[k]->count_values; m++) {
					EXPECT_TRUE((atomic_req_ptr = drmModeAtomicAlloc()) != NULL);
					EXPECT_EQ(drmModeAtomicAddProperty(atomic_req_ptr, object_id, property_id,
							plane_arg.old_fb_id), added_property_num);
					EXPECT_EQ(drmModeAtomicCommit(fd, atomic_req_ptr,
							DRM_MODE_ATOMIC_ALLOW_MODESET, NULL), 0);
					drmModeAtomicFree(atomic_req_ptr);
				}
			}
		}

		gettimeofday(&start, NULL);
		while (1) {
			timeout.tv_sec = 1;
			timeout.tv_usec = 0;
			FD_ZERO(&fds);
			FD_SET(0, &fds);
			FD_SET(fd, &fds);

			EXPECT_GT(ret = select(fd + 1, &fds, NULL, NULL, &timeout), 0);
			if (ret <= 0) {
				disp_gtest_err("select timed out or error (ret %d)\n", ret);
				break;
			} else if (FD_ISSET(0, &fds)) {
				break;
			}
			if (current_fb_id == plane_arg.old_fb_id)
				new_fb_id = plane_arg.fb_id;
			else
				new_fb_id = plane_arg.old_fb_id;
			EXPECT_EQ(drmModePageFlip(fd, crtc_id, new_fb_id, DRM_MODE_PAGE_FLIP_EVENT, NULL), 0);

			current_fb_id = new_fb_id;
			swap_count++;
			if (swap_count == 60) {
				gettimeofday(&end, NULL);
				t = end.tv_sec + end.tv_usec * 1e-6 -
					(start.tv_sec + start.tv_usec * 1e-6);
				fprintf(stderr, "freq: %.02fHz\n", swap_count / t);
				swap_count = 0;
				start = end;
				break;
			}
		}

		/* release buffer object */
		bo_fb_destroy(fd, &plane_arg, count);
		EXPECT_EQ(free_resources(res), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_P(DispDrmWHapiTest_C, invalid_drmModePageFlip)
{
	disp_test_params_t params = {0};
	drmModeAtomicReqPtr atomic_req_ptr;
	struct resources *res;
	struct plane_arg plane_arg;
	struct plane *plane_obj;
	struct drm_mode_create_dumb create = {};
	struct timeval start, end;
	// struct timeval timeout;
	uint32_t current_fb_id;
	uint32_t new_fb_id;
	uint32_t swap_count;
	uint32_t count = 0;
	uint32_t object_id;
	uint32_t crtc_id;
	uint32_t property_id;
	uint32_t added_property_num = 1;
	int32_t i, j = 0, k, m;
	int32_t fd;
	int32_t ret;
	double t;
	bool valid;

	create.width = testing::get<0>(GetParam());
	create.height = testing::get<1>(GetParam());
	valid = check_width_height_valid(create.width, create.height);
	if (!valid) {
		return;
	}

	disp_gtest_info("------- Test cases DispDrmWHapiTest_C drmModePageFlip_invalid, widthxheight is %dx%d -----\n",
						create.width, create.height);
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		/* get framebuffer id1 */
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_XRGB8888, create.width, create.height,
				UTIL_PATTERN_PLAIN, &plane_arg.bo, &plane_arg.fb_id), 0);
		if (ret < 0) {
			EXPECT_EQ(drmClose(fd), 0);
			return;
		}
		count++;
		/* get framebuffer id2 */
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_XRGB8888, create.width, create.height,
				UTIL_PATTERN_PLAIN, &plane_arg.old_bo, &plane_arg.old_fb_id), 0);
		if (ret < 0) {
			bo_fb_destroy(fd, &plane_arg, count);
			EXPECT_EQ(drmClose(fd), 0);
			return;
		}

		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
			res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		EXPECT_EQ(res->count_crtcs, MAX_IDU_NUM);
		if (res->count_crtcs > 0) {
			crtc_id = res->crtcs[j].crtc->crtc_id;
		}
		EXPECT_EQ(res->count_planes, MAX_IDU_PLANE_NUM);
		for (j = 0; j < res->count_planes; j++) {
			EXPECT_TRUE((plane_obj = &res->planes[j]) != NULL);
			object_id = plane_obj->plane->plane_id;
			// test all properties of each plane
			for (k = 0; k < plane_obj->props->count_props; k++) {
				property_id = plane_obj->props_info[k]->prop_id;
				/* just test "FB_ID"
				 */
				disp_gtest_dbg("property's name is %s.", plane_obj->props_info[k]->name);
				if (strcmp(plane_obj->props_info[k]->name, "FB_ID")) {
					continue;
				}
				for (m = 0; m < plane_obj->props_info[k]->count_values; m++) {
					EXPECT_TRUE((atomic_req_ptr = drmModeAtomicAlloc()) != NULL);
					EXPECT_EQ(drmModeAtomicAddProperty(atomic_req_ptr, object_id, property_id,
							plane_arg.old_fb_id), added_property_num);
					EXPECT_EQ(drmModeAtomicCommit(fd, atomic_req_ptr,
							DRM_MODE_ATOMIC_ALLOW_MODESET, NULL), 0);
					drmModeAtomicFree(atomic_req_ptr);
				}
			}
		}

		gettimeofday(&start, NULL);
		while (1) {
			if (current_fb_id == plane_arg.old_fb_id)
				new_fb_id = plane_arg.fb_id;
			else
				new_fb_id = plane_arg.old_fb_id;
			EXPECT_LT(drmModePageFlip(-1, crtc_id, new_fb_id, DRM_MODE_PAGE_FLIP_EVENT, NULL), 0);
			EXPECT_LT(drmModePageFlip(fd, -1, new_fb_id, DRM_MODE_PAGE_FLIP_EVENT, NULL), 0);
			EXPECT_LT(drmModePageFlip(fd, crtc_id, -1, DRM_MODE_PAGE_FLIP_EVENT, NULL), 0);
			EXPECT_LT(drmModePageFlip(fd, crtc_id, new_fb_id, 0, NULL), 0);

			current_fb_id = new_fb_id;
			swap_count++;
			if (swap_count == 60) {
				gettimeofday(&end, NULL);
				t = end.tv_sec + end.tv_usec * 1e-6 -
					(start.tv_sec + start.tv_usec * 1e-6);
				fprintf(stderr, "freq: %.02fHz\n", swap_count / t);
				swap_count = 0;
				start = end;
				break;
			}
		}

		/* release buffer object */
		bo_fb_destroy(fd, &plane_arg, count);
		EXPECT_EQ(free_resources(res), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_P(DispDrmWHapiTest_C, drmModePageFlip_target)
{
	disp_test_params_t params = {0};
	drmModeAtomicReqPtr atomic_req_ptr;
	struct resources *res;
	struct plane_arg plane_arg;
	struct plane *plane_obj;
	struct drm_mode_create_dumb create = {};
	struct timeval start, end;
	uint32_t current_fb_id;
	uint32_t new_fb_id;
	uint32_t swap_count;
	uint32_t count = 0;
	uint32_t object_id;
	uint32_t crtc_id;
	uint32_t property_id;
	uint32_t added_property_num = 1;
	uint32_t target_vblank = 0;
	int32_t i, j = 0, k, m;
	int32_t fd;
	int32_t ret;
	double t;
	bool valid;

	create.width = testing::get<0>(GetParam());
	create.height = testing::get<1>(GetParam());
	valid = check_width_height_valid(create.width, create.height);
	if (!valid) {
		return;
	}

	disp_gtest_info("------- Test cases DispDrmWHapiTest_C drmModePageFlip_target, widthxheight is %dx%d -----\n",
						create.width, create.height);
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		/* get framebuffer id1 */
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_XRGB8888, create.width, create.height,
				UTIL_PATTERN_PLAIN, &plane_arg.bo, &plane_arg.fb_id), 0);
		if (ret < 0) {
			EXPECT_EQ(drmClose(fd), 0);
			return;
		}
		count++;
		/* get framebuffer id2 */
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_XRGB8888, create.width, create.height,
				UTIL_PATTERN_PLAIN, &plane_arg.old_bo, &plane_arg.old_fb_id), 0);
		if (ret < 0) {
			bo_fb_destroy(fd, &plane_arg, count);
			EXPECT_EQ(drmClose(fd), 0);
			return;
		}

		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
			res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		EXPECT_EQ(res->count_crtcs, MAX_IDU_NUM);
		if (res->count_crtcs > 0) {
			crtc_id = res->crtcs[j].crtc->crtc_id;
		}
		EXPECT_EQ(res->count_planes, MAX_IDU_PLANE_NUM);
		for (j = 0; j < res->count_planes; j++) {
			EXPECT_TRUE((plane_obj = &res->planes[j]) != NULL);
			object_id = plane_obj->plane->plane_id;
			// test all properties of each plane
			for (k = 0; k < plane_obj->props->count_props; k++) {
				property_id = plane_obj->props_info[k]->prop_id;
				/* just test "FB_ID"
				 */
				disp_gtest_dbg("property's name is %s.", plane_obj->props_info[k]->name);
				if (strcmp(plane_obj->props_info[k]->name, "FB_ID")) {
					continue;
				}
				for (m = 0; m < plane_obj->props_info[k]->count_values; m++) {
					EXPECT_TRUE((atomic_req_ptr = drmModeAtomicAlloc()) != NULL);
					EXPECT_EQ(drmModeAtomicAddProperty(atomic_req_ptr, object_id, property_id,
							plane_arg.old_fb_id), added_property_num);
					EXPECT_EQ(drmModeAtomicCommit(fd, atomic_req_ptr,
							DRM_MODE_ATOMIC_ALLOW_MODESET, NULL), 0);
					drmModeAtomicFree(atomic_req_ptr);
				}
			}
		}

		gettimeofday(&start, NULL);
		while (1) {
			if (current_fb_id == plane_arg.old_fb_id)
				new_fb_id = plane_arg.fb_id;
			else
				new_fb_id = plane_arg.old_fb_id;
			EXPECT_EQ(drmModePageFlipTarget(fd, crtc_id, new_fb_id, DRM_MODE_PAGE_FLIP_TARGET_RELATIVE, NULL, target_vblank), 0);

			current_fb_id = new_fb_id;
			swap_count++;
			if (swap_count == 60) {
				gettimeofday(&end, NULL);
				t = end.tv_sec + end.tv_usec * 1e-6 -
					(start.tv_sec + start.tv_usec * 1e-6);
				fprintf(stderr, "freq: %.02fHz\n", swap_count / t);
				swap_count = 0;
				start = end;
				break;
			}
		}

		/* release buffer object */
		bo_fb_destroy(fd, &plane_arg, count);
		EXPECT_EQ(free_resources(res), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_P(DispDrmWHapiTest_C, invalid_drmModePageFlip_Target)
{
	disp_test_params_t params = {0};
	drmModeAtomicReqPtr atomic_req_ptr;
	fd_set fds;
	struct resources *res;
	struct plane_arg plane_arg;
	struct plane *plane_obj;
	struct drm_mode_create_dumb create = {};
	struct timeval start, end;
	struct timeval timeout;
	uint32_t current_fb_id;
	uint32_t new_fb_id;
	uint32_t swap_count;
	uint32_t count = 0;
	uint32_t object_id;
	uint32_t crtc_id;
	uint32_t property_id;
	uint32_t added_property_num = 1;
	uint32_t target_vblank = U32_MAX;
	int32_t i, j = 0, k, m;
	int32_t fd;
	int32_t ret;
	double t;
	bool valid;

	create.width = testing::get<0>(GetParam());
	create.height = testing::get<1>(GetParam());
	valid = check_width_height_valid(create.width, create.height);
	if (!valid) {
		return;
	}

	disp_gtest_info("------- Test cases DispDrmWHapiTest_C drmModePageFlipTarget_invalid, widthxheight is %dx%d -----\n",
						create.width, create.height);
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		/* get framebuffer id1 */
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_XRGB8888, create.width, create.height,
				UTIL_PATTERN_PLAIN, &plane_arg.bo, &plane_arg.fb_id), 0);
		if (ret < 0) {
			EXPECT_EQ(drmClose(fd), 0);
			return;
		}
		count++;
		/* get framebuffer id2 */
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_XRGB8888, create.width, create.height,
				UTIL_PATTERN_PLAIN, &plane_arg.old_bo, &plane_arg.old_fb_id), 0);
		if (ret < 0) {
			bo_fb_destroy(fd, &plane_arg, count);
			EXPECT_EQ(drmClose(fd), 0);
			return;
		}
		count++;

		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
			res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		EXPECT_EQ(res->count_crtcs, MAX_IDU_NUM);
		if (res->count_crtcs > 0) {
			crtc_id = res->crtcs[j].crtc->crtc_id;
		}
		EXPECT_EQ(res->count_planes, MAX_IDU_PLANE_NUM);
		for (j = 0; j < res->count_planes; j++) {
			EXPECT_TRUE((plane_obj = &res->planes[j]) != NULL);
			object_id = plane_obj->plane->plane_id;
			// test all properties of each plane
			for (k = 0; k < plane_obj->props->count_props; k++) {
				property_id = plane_obj->props_info[k]->prop_id;
				/* just test "FB_ID"
				 */
				disp_gtest_dbg("property's name is %s.", plane_obj->props_info[k]->name);
				if (strcmp(plane_obj->props_info[k]->name, "FB_ID")) {
					continue;
				}
				for (m = 0; m < plane_obj->props_info[k]->count_values; m++) {
					EXPECT_TRUE((atomic_req_ptr = drmModeAtomicAlloc()) != NULL);
					EXPECT_EQ(drmModeAtomicAddProperty(atomic_req_ptr, object_id, property_id,
							plane_arg.old_fb_id), added_property_num);
					EXPECT_EQ(drmModeAtomicCommit(fd, atomic_req_ptr,
							DRM_MODE_ATOMIC_ALLOW_MODESET, NULL), 0);
					drmModeAtomicFree(atomic_req_ptr);
				}
			}
		}

		gettimeofday(&start, NULL);
		while (1) {
			timeout.tv_sec = 1;
			timeout.tv_usec = 0;
			FD_ZERO(&fds);
			FD_SET(0, &fds);
			FD_SET(fd, &fds);

			EXPECT_GT(ret = select(fd + 1, &fds, NULL, NULL, &timeout), 0);
			if (ret <= 0) {
				disp_gtest_err("select timed out or error (ret %d)\n", ret);
				break;
			} else if (FD_ISSET(0, &fds)) {
				break;
			}
			if (current_fb_id == plane_arg.old_fb_id)
				new_fb_id = plane_arg.fb_id;
			else
				new_fb_id = plane_arg.old_fb_id;
			EXPECT_LT(drmModePageFlipTarget(-1, crtc_id, new_fb_id, DRM_MODE_PAGE_FLIP_EVENT, NULL, target_vblank), 0);
			EXPECT_LT(drmModePageFlipTarget(fd, -1, new_fb_id, DRM_MODE_PAGE_FLIP_EVENT, NULL, target_vblank), 0);
			EXPECT_LT(drmModePageFlipTarget(fd, crtc_id, -1, DRM_MODE_PAGE_FLIP_EVENT, NULL, target_vblank), 0);
			EXPECT_LT(drmModePageFlipTarget(fd, crtc_id, new_fb_id, 0, NULL, target_vblank), 0);
			EXPECT_LT(drmModePageFlipTarget(fd, crtc_id, new_fb_id, DRM_MODE_PAGE_FLIP_EVENT, NULL, U32_MAX), 0);

			current_fb_id = new_fb_id;
			swap_count++;
			if (swap_count == 60) {
				gettimeofday(&end, NULL);
				t = end.tv_sec + end.tv_usec * 1e-6 -
					(start.tv_sec + start.tv_usec * 1e-6);
				fprintf(stderr, "freq: %.02fHz\n", swap_count / t);
				swap_count = 0;
				start = end;
				break;
			}
		}

		/* release buffer object */
		bo_fb_destroy(fd, &plane_arg, count);
		EXPECT_EQ(free_resources(res), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_P(DispDrmWHapiTest_C, drmModeSetPlane)
{
	disp_test_params_t params = {0};
	drmModePlane *plane;
	struct resources *res;
	struct drm_mode_create_dumb create = {};
	struct plane_arg plane_arg[2];
	uint32_t plane_id;
	uint32_t count = 0;
	int32_t fd;
	int32_t x, y;
	int32_t ret;
	int32_t i, j = 0;
	bool valid;

	create.width = testing::get<0>(GetParam());
	create.height = testing::get<1>(GetParam());
	valid = check_width_height_valid(create.width, create.height);
	if (!valid) {
		return;
	}

	disp_gtest_info("------- Test cases DispDrmWHapiTest_C drmModeSetPlane, widthxheight is %dx%d -----\n",
						create.width, create.height);
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		EXPECT_GT(res->count_planes, 0);
		if (res->count_planes == 0) {
			disp_gtest_err("count_planes is zero, please create first");
			free_resources(res);
			EXPECT_EQ(drmClose(fd), 0);
			return;
		}
		plane_id = res->planes[0].plane->plane_id;
		x = res->planes[0].plane->x;
		y = res->planes[0].plane->y;
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_NV12, create.width, create.height,
				UTIL_PATTERN_PLAIN, &plane_arg[count].bo, &plane_arg[count].fb_id), 0);
		plane_arg[count].bo->fd = fd;
		EXPECT_TRUE((plane = drmModeGetPlane(fd, plane_id)) != NULL);
		if (!plane) {
			disp_gtest_err("get plane fail");
			bo_fb_destroy(fd, plane_arg, count);
			count = 0;
			free_resources(res);
			EXPECT_EQ(drmClose(fd), 0);
			return;
		}
		for (j = 0; j < res->count_crtcs; j++) {
			if (plane->possible_crtcs & (1 << j)) {
				plane->crtc_id = res->crtcs[j].crtc->crtc_id;
				break;
			}
		}
		drmModeFreePlane(plane);
		EXPECT_EQ(ret = drmModeSetPlane(fd, plane->plane_id, plane->crtc_id, plane_arg[count].fb_id,
					0, x, y, create.width, create.height, 0 << 16,
					0 << 16, create.width << 16, create.height << 16), 0);
		bo_fb_destroy(fd, plane_arg, count);
		count = 0;
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_P(DispDrmWHapiTest_C, invalid_drmModeSetPlane)
{
	disp_test_params_t params = {0};
	drmModePlane *plane;
	struct resources *res;
	struct drm_mode_create_dumb create = {};
	struct plane_arg plane_arg[2];
	uint32_t plane_id;
	uint32_t count = 0;
	int32_t fd;
	int32_t x, y;
	int32_t ret;
	int32_t i, j = 0;
	bool valid;

	create.width = testing::get<0>(GetParam());
	create.height = testing::get<1>(GetParam());
	valid = check_width_height_valid(create.width, create.height);
	if (!valid) {
		return;
	}

	disp_gtest_info("------- Test cases DispDrmWHapiTest_C drmModeSetPlane_invalid, widthxheight is %dx%d -----\n",
						create.width, create.height);
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		EXPECT_GT(res->count_planes, 0);
		if (res->count_planes == 0) {
			disp_gtest_err("count_planes is zero, please create first");
			free_resources(res);
			EXPECT_EQ(drmClose(fd), 0);
			return;
		}
		plane_id = res->planes[0].plane->plane_id;
		x = res->planes[0].plane->x;
		y = res->planes[0].plane->y;
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_NV12, create.width, create.height,
				UTIL_PATTERN_PLAIN, &plane_arg[count].bo, &plane_arg[count].fb_id), 0);
		plane_arg[count].bo->fd = fd;
		EXPECT_TRUE((plane = drmModeGetPlane(fd, plane_id)) != NULL);
		if (!plane) {
			disp_gtest_err("get plane fail");
			bo_fb_destroy(fd, plane_arg, count);
			count = 0;
			free_resources(res);
			EXPECT_EQ(drmClose(fd), 0);
			return;
		}
		for (j = 0; j < res->count_crtcs; j++) {
			if (plane->possible_crtcs & (1 << j)) {
				plane->crtc_id = res->crtcs[j].crtc->crtc_id;
				break;
			}
		}
		drmModeFreePlane(plane);
		EXPECT_LT(ret = drmModeSetPlane(-1, plane->plane_id, plane->crtc_id, plane_arg[count].fb_id,
					0, x, y, create.width, create.height, 0 << 16,
					0 << 16, create.width << 16, create.height << 16), 0);
		EXPECT_LT(ret = drmModeSetPlane(fd, U32_MAX, plane->crtc_id, plane_arg[count].fb_id,
					0, x, y, create.width, create.height, 0 << 16,
					0 << 16, create.width << 16, create.height << 16), 0);
		EXPECT_LT(ret = drmModeSetPlane(fd, plane->plane_id, U32_MAX, plane_arg[count].fb_id,
					0, x, y, create.width, create.height, 0 << 16,
					0 << 16, create.width << 16, create.height << 16), 0);
		EXPECT_LT(ret = drmModeSetPlane(fd, plane->plane_id, plane->crtc_id, U32_MAX,
					0, x, y, create.width, create.height, 0 << 16,
					0 << 16, create.width << 16, create.height << 16), 0);
		EXPECT_LT(ret = drmModeSetPlane(fd, plane->plane_id, plane->crtc_id, plane_arg[count].fb_id,
					0, INT_MAX, y, create.width, create.height, 0 << 16,
					0 << 16, create.width << 16, create.height << 16), 0);
		EXPECT_LT(ret = drmModeSetPlane(fd, plane->plane_id, plane->crtc_id, plane_arg[count].fb_id,
					0, x, INT_MAX, create.width, create.height, 0 << 16,
					0 << 16, create.width << 16, create.height << 16), 0);
		EXPECT_LT(ret = drmModeSetPlane(fd, plane->plane_id, plane->crtc_id, plane_arg[count].fb_id,
					0, x, y, INT_MAX, create.height, 0 << 16,
					0 << 16, create.width << 16, create.height << 16), 0);
		EXPECT_LT(ret = drmModeSetPlane(fd, plane->plane_id, plane->crtc_id, plane_arg[count].fb_id,
					0, x, y, create.width, INT_MAX, 0 << 16,
					0 << 16, create.width << 16, create.height << 16), 0);
		EXPECT_LT(ret = drmModeSetPlane(fd, plane->plane_id, plane->crtc_id, plane_arg[count].fb_id,
					0, x, y, create.width, create.height, create.width << 16,
					0 << 16, create.width << 16, create.height << 16), 0);
		EXPECT_LT(ret = drmModeSetPlane(fd, plane->plane_id, plane->crtc_id, plane_arg[count].fb_id,
					0, x, y, create.width, create.height, 0 << 16,
					create.height << 16, create.width << 16, create.height << 16), 0);
		EXPECT_LT(ret = drmModeSetPlane(fd, plane->plane_id, plane->crtc_id, plane_arg[count].fb_id,
					0, x, y, create.width, create.height, 0 << 16,
					0 << 16, (create.width + 1) << 16, create.height << 16), 0);
		EXPECT_LT(ret = drmModeSetPlane(fd, plane->plane_id, plane->crtc_id, plane_arg[count].fb_id,
					0, x, y, create.width, create.height, 0 << 16,
					0 << 16, create.width << 16, (create.height + 1) << 16), 0);
		bo_fb_destroy(fd, plane_arg, count);
		count = 0;
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_P(DispDrmWHapiTest_C, drmModePageFlip_Target)
{
	disp_test_params_t params = {0};
	drmModeAtomicReqPtr atomic_req_ptr;
	fd_set fds;
	struct resources *res;
	struct plane_arg plane_arg;
	struct plane *plane_obj;
	struct drm_mode_create_dumb create = {};
	struct timeval start, end;
	struct timeval timeout;
	uint32_t current_fb_id;
	uint32_t new_fb_id;
	uint32_t swap_count;
	uint32_t count = 0;
	uint32_t object_id;
	uint32_t crtc_id;
	uint32_t property_id;
	uint32_t added_property_num = 1;
	uint32_t target_vblank = U32_MAX;
	int32_t i, j = 0, k, m;
	int32_t fd;
	int32_t ret;
	double t;
	bool valid;

	create.width = testing::get<0>(GetParam());
	create.height = testing::get<1>(GetParam());
	valid = check_width_height_valid(create.width, create.height);
	if (!valid) {
		return;
	}

	disp_gtest_info("------- Test cases DispDrmWHapiTest_C drmModePageFlipTarget, widthxheight is %dx%d -----\n",
						create.width, create.height);
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		/* get framebuffer id1 */
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_XRGB8888, create.width, create.height,
				UTIL_PATTERN_PLAIN, &plane_arg.bo, &plane_arg.fb_id), 0);
		if (ret < 0) {
			EXPECT_EQ(drmClose(fd), 0);
			return;
		}
		count++;
		/* get framebuffer id2 */
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_XRGB8888, create.width, create.height,
				UTIL_PATTERN_PLAIN, &plane_arg.old_bo, &plane_arg.old_fb_id), 0);
		if (ret < 0) {
			bo_fb_destroy(fd, &plane_arg, count);
			EXPECT_EQ(drmClose(fd), 0);
			return;
		}
		count++;

		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
			res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		EXPECT_EQ(res->count_crtcs, MAX_IDU_NUM);
		if (res->count_crtcs > 0) {
			crtc_id = res->crtcs[j].crtc->crtc_id;
		}
		EXPECT_EQ(res->count_planes, MAX_IDU_PLANE_NUM);
		for (j = 0; j < res->count_planes; j++) {
			EXPECT_TRUE((plane_obj = &res->planes[j]) != NULL);
			object_id = plane_obj->plane->plane_id;
			// test all properties of each plane
			for (k = 0; k < plane_obj->props->count_props; k++) {
				property_id = plane_obj->props_info[k]->prop_id;
				/* just test "FB_ID"
				 */
				disp_gtest_dbg("property's name is %s.", plane_obj->props_info[k]->name);
				if (strcmp(plane_obj->props_info[k]->name, "FB_ID")) {
					continue;
				}
				for (m = 0; m < plane_obj->props_info[k]->count_values; m++) {
					EXPECT_TRUE((atomic_req_ptr = drmModeAtomicAlloc()) != NULL);
					EXPECT_EQ(drmModeAtomicAddProperty(atomic_req_ptr, object_id, property_id,
							plane_arg.old_fb_id), added_property_num);
					EXPECT_EQ(drmModeAtomicCommit(fd, atomic_req_ptr,
							DRM_MODE_ATOMIC_ALLOW_MODESET, NULL), 0);
					drmModeAtomicFree(atomic_req_ptr);
				}
			}
		}

		gettimeofday(&start, NULL);
		while (1) {
			timeout.tv_sec = 1;
			timeout.tv_usec = 0;
			FD_ZERO(&fds);
			FD_SET(0, &fds);
			FD_SET(fd, &fds);

			EXPECT_GT(ret = select(fd + 1, &fds, NULL, NULL, &timeout), 0);
			if (ret <= 0) {
				disp_gtest_err("select timed out or error (ret %d)\n", ret);
				break;
			} else if (FD_ISSET(0, &fds)) {
				break;
			}
			if (current_fb_id == plane_arg.old_fb_id)
				new_fb_id = plane_arg.fb_id;
			else
				new_fb_id = plane_arg.old_fb_id;
			EXPECT_EQ(drmModePageFlipTarget(fd, crtc_id, new_fb_id, DRM_MODE_PAGE_FLIP_TARGET_RELATIVE, NULL, target_vblank), 0);

			current_fb_id = new_fb_id;
			swap_count++;
			if (swap_count == 60) {
				gettimeofday(&end, NULL);
				t = end.tv_sec + end.tv_usec * 1e-6 -
					(start.tv_sec + start.tv_usec * 1e-6);
				fprintf(stderr, "freq: %.02fHz\n", swap_count / t);
				swap_count = 0;
				start = end;
				break;
			}
		}

		/* release buffer object */
		bo_fb_destroy(fd, &plane_arg, count);
		EXPECT_EQ(free_resources(res), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}
