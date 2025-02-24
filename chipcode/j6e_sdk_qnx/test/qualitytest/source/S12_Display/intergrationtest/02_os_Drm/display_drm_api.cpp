
#include <stdint.h>

#include <gtest/gtest.h>
#include <drm_mode.h>
#include <xf86drm.h>
#include <xf86drmMode.h>
#include <drm/drm_fourcc.h>

#include "test_log_utils.h"
#include "drm_buffers.h"
#include "drm_modetest.h"
#include "common.h"
#include "display_drm_test.h"
#include "idu_interface.h"

using namespace ::testing;

class DispDrmTest : public testing::Test {
	protected:
		virtual void SetUp()
		{
			std::cout << "SetUp DispDrmTest case" << std::endl;
			pthread_mutex_init(&drm_lock, NULL);
		}

		virtual void TearDown()
		{
			std::cout << "TearDown DispDrmTest case" << std::endl;
			pthread_mutex_destroy(&drm_lock);
		}

	public:
		pthread_mutex_t drm_lock;

};

TEST_F(DispDrmTest, idu_drm_open_close_open_invalid_fd)
{
	disp_test_params_t params = {0};
	int32_t i;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_open_close_open_invalid_fd -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_LT(fd = drmOpen(NULL, NULL), 0);
		EXPECT_LT(fd = drmOpen(NULL, "errorbusid"), 0);
		EXPECT_LT(fd = drmOpen("errorname", NULL), 0);
		EXPECT_LT(fd = drmOpen("errorname", "errorbusid"), 0);

		/* just name is correct, busid is not correct */
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_EQ(drmClose(fd), 0);
		/* just name is correct, busid is correct, in fact is open by busid */
		EXPECT_GT(fd = drmOpen(DRV_NAME, "47010000.cam_sys:display-subsystem"), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_open_close_close_invalid_fd)
{
	disp_test_params_t params = {0};
	int32_t i;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_open_close_close_invalid_fd -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, "0"), 0);
		EXPECT_NE(drmClose(-1), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_open_close)
{
	disp_test_params_t params = {0};
	int32_t i;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_open_close -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_LT(fd = drmOpen(NULL, "0"), 0);
		EXPECT_GT(fd = drmOpen(DRV_NAME, "0"), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_get_version)
{
	disp_test_params_t params = {0};
	int32_t i;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_get_version -----");
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;
	drmVersionPtr version;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((version = drmGetVersion(fd)) != NULL);
		disp_gtest_dbg("%s version is %d.%d.%d, date is %s, desc is %s", version->name,
					version->version_major, version->version_minor, version->version_patchlevel,
					version->date, version->desc);
		EXPECT_EQ(strcmp(version->name, DRV_NAME), 0);
		EXPECT_EQ(strcmp(version->date, DRV_DATE), 0);
		EXPECT_EQ(strcmp(version->desc, DRV_DESC), 0);
		EXPECT_EQ(version->version_major, DRV_MAJOR);
		EXPECT_EQ(version->version_minor, DRV_MINOR);
		EXPECT_EQ(version->version_patchlevel, DRV_PATCHLEVEL);
		drmFreeVersion(version);

		// exception testing
		EXPECT_TRUE((version = drmGetVersion(-1)) == NULL);

		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_drmFreeVersion)
{
	disp_test_params_t params = {0};
	int32_t i;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmFreeVersion -----");
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;
	drmVersionPtr version;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((version = drmGetVersion(fd)) != NULL);
		disp_gtest_dbg("%s version is %d.%d.%d, date is %s, desc is %s", version->name,
					version->version_major, version->version_minor, version->version_patchlevel,
					version->date, version->desc);
		EXPECT_EQ(strcmp(version->name, DRV_NAME), 0);
		EXPECT_EQ(strcmp(version->date, DRV_DATE), 0);
		EXPECT_EQ(strcmp(version->desc, DRV_DESC), 0);
		EXPECT_EQ(version->version_major, DRV_MAJOR);
		EXPECT_EQ(version->version_minor, DRV_MINOR);
		EXPECT_EQ(version->version_patchlevel, DRV_PATCHLEVEL);
		drmFreeVersion(NULL);
		version->name = NULL;
		drmFreeVersion(version);
		// drmFreeVersion(version); // will have double free error

		// exception testing
		EXPECT_TRUE((version = drmGetVersion(-1)) == NULL);

		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_get_resources)
{
	disp_test_params_t params = {0};
	struct resources *res;
	drmModeRes *_res;
	int32_t i;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_get_resources -----");
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);

		res = (struct resources *)calloc(1, sizeof(struct resources));
		if (res == 0)
			return;

		drmSetClientCap(fd, DRM_CLIENT_CAP_UNIVERSAL_PLANES, 1);

		_res = drmModeGetResources(fd);
		if (!_res) {
			fprintf(stderr, "drmModeGetResources failed: %s\n",
				strerror(errno));
			free(res);
			return;
		}

		if (_res->count_fbs != 0) {
			EXPECT_TRUE(_res->fbs != NULL);
		}
		if (_res->count_crtcs != 0) {
			EXPECT_TRUE(_res->crtcs != NULL);
		}
		if (_res->count_connectors != 0) {
			EXPECT_TRUE(_res->connectors != NULL);
		}
		if (_res->count_encoders != 0) {
			EXPECT_TRUE(_res->encoders != NULL);
		}
		EXPECT_EQ(_res->min_width, 0);
		EXPECT_EQ(_res->max_width, MAX_FRAME_WIDTH);
		EXPECT_EQ(_res->min_height, 0);
		EXPECT_EQ(_res->max_height, MAX_FRAME_HEIGHT);

		free(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_set_cap_atomic)
{
	disp_test_params_t params = {0};
	int32_t i;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_set_cap_atomic -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, "0"), 0);
		EXPECT_EQ(drmSetClientCap(fd, DRM_CLIENT_CAP_ATOMIC, 1), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_create_dumb)
{
	disp_test_params_t params = {0};
	struct drm_mode_create_dumb arg;
	struct drm_mode_destroy_dumb destroy_arg;
	int32_t i;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_create_dumb -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	memset(&arg, 0, sizeof(arg));
	arg.bpp = 32;
	arg.width = 1920;
	arg.height = 1080;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, "0"), 0);
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &arg), 0);
		memset(&destroy_arg, 0, sizeof(destroy_arg));
		destroy_arg.handle = arg.handle;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_DESTROY_DUMB, &destroy_arg), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_create_dumb_invalid_bpp)
{
	disp_test_params_t params = {0};
	struct drm_mode_create_dumb arg;
	struct drm_mode_destroy_dumb destroy_arg;
	int32_t i;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_create_dumb_invalid_bpp -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	memset(&arg, 0, sizeof(arg));
	arg.bpp = 0;
	arg.width = 1920;
	arg.height = 1080;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, "0"), 0);
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &arg), ERR_CODE);
		memset(&destroy_arg, 0, sizeof(destroy_arg));
		destroy_arg.handle = arg.handle;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_DESTROY_DUMB, &arg), ERR_CODE);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_create_dumb_invalid_width)
{
	disp_test_params_t params = {0};
	struct drm_mode_create_dumb arg;
	int32_t i;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_create_dumb_invalid_width -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	memset(&arg, 0, sizeof(arg));
	arg.bpp = 32;
	arg.width = 0;
	arg.height = 1080;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, "0"), 0);
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &arg), ERR_CODE);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_create_dumb_invalid_height)
{
	disp_test_params_t params = {0};
	struct drm_mode_create_dumb arg;
	int32_t i;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_create_dumb_invalid_height -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	memset(&arg, 0, sizeof(arg));
	arg.bpp = 32;
	arg.width = 1920;
	arg.height = 0;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, "0"), 0);
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &arg), ERR_CODE);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_create_dumb_invalid_bpp_maximum)
{
	disp_test_params_t params = {0};
	struct drm_mode_create_dumb arg;
	struct drm_mode_destroy_dumb destroy_arg;
	int32_t i;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_create_dumb_invalid_bpp_maximum -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	memset(&arg, 0, sizeof(arg));
	arg.bpp = 32;
	arg.width = 1;
	arg.height = 1;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, "0"), 0);
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &arg), 0);
		memset(&destroy_arg, 0, sizeof(destroy_arg));
		destroy_arg.handle = arg.handle;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_DESTROY_DUMB, &arg), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_drmAvailable)
{
	disp_test_params_t params = {0};
	int32_t i;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmAvailable -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, "0"), 0);
		EXPECT_EQ(drmAvailable(), 1); // if open, drm driver is loaded
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_drmOpenWithType_DRM_NODE_PRIMARY)
{
	disp_test_params_t params = {0};
	int32_t i;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmOpenWithType_DRM_NODE_PRIMARY -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_LT(fd = drmOpenWithType(NULL, NULL, DRM_NODE_PRIMARY), 0);
		EXPECT_LT(fd = drmOpenWithType(NULL, "errorbusid", DRM_NODE_PRIMARY), 0);
		EXPECT_LT(fd = drmOpenWithType("errorname", NULL, DRM_NODE_PRIMARY), 0);
		EXPECT_LT(fd = drmOpenWithType("errorname", "errorbusid", DRM_NODE_PRIMARY), 0);

		/* just name is correct, busid is not correct */
		EXPECT_GT(fd = drmOpenWithType(DRV_NAME, NULL, DRM_NODE_PRIMARY), 0);
		EXPECT_EQ(drmClose(fd), 0);
		/* just name is correct, busid is correct, in fact is open by busid */
		EXPECT_GT(fd = drmOpenWithType(DRV_NAME, "47010000.cam_sys:display-subsystem", DRM_NODE_PRIMARY), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_drmOpenWithType_DRM_NODE_CONTROL)
{
	disp_test_params_t params = {0};
	int32_t i;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmOpenWithType_DRM_NODE_CONTROL -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_LT(fd = drmOpenWithType(NULL, NULL, DRM_NODE_CONTROL), 0);
		EXPECT_LT(fd = drmOpenWithType(NULL, "errorbusid", DRM_NODE_CONTROL), 0);
		EXPECT_LT(fd = drmOpenWithType("errorname", NULL, DRM_NODE_CONTROL), 0);
		EXPECT_LT(fd = drmOpenWithType("errorname", "errorbusid", DRM_NODE_CONTROL), 0);

		/* just name is correct, busid is not correct */
		EXPECT_LT(fd = drmOpenWithType(DRV_NAME, NULL, DRM_NODE_CONTROL), 0);
		EXPECT_LT(drmClose(fd), 0);
		/* just name is correct, busid is correct, in fact is open by busid */
		EXPECT_LT(fd = drmOpenWithType(DRV_NAME, "47010000.cam_sys:display-subsystem", DRM_NODE_CONTROL), 0);
		EXPECT_LT(drmClose(fd), 0);
		/* just busid is correct, name is not correct, in fact is open by busid */
		EXPECT_LT(fd = drmOpenWithType(NULL, "47010000.cam_sys:display-subsystem", DRM_NODE_CONTROL), 0);
		EXPECT_LT(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_drmOpenWithType_DRM_NODE_RENDER)
{
	disp_test_params_t params = {0};
	int32_t i;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmOpenWithType_DRM_NODE_RENDER -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_LT(fd = drmOpenWithType(NULL, NULL, DRM_NODE_RENDER), 0);
		EXPECT_LT(fd = drmOpenWithType(NULL, "errorbusid", DRM_NODE_RENDER), 0);
		EXPECT_LT(fd = drmOpenWithType("errorname", NULL, DRM_NODE_RENDER), 0);
		EXPECT_LT(fd = drmOpenWithType("errorname", "errorbusid", DRM_NODE_RENDER), 0);

		/* just name is correct, busid is not correct */
		EXPECT_GT(fd = drmOpenWithType(DRV_NAME, NULL, DRM_NODE_RENDER), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_drmGetLibVersion)
{
	disp_test_params_t params = {0};
	drmVersionPtr version;
	int32_t i;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmGetLibVersion -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		/* just name is correct, busid is not correct */
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		version = drmGetLibVersion(fd);
		EXPECT_EQ(version->version_major, LIB_VERSION_MAJOR);
		EXPECT_EQ(version->version_minor, LIB_VERSION_MINOR);
		EXPECT_EQ(version->version_patchlevel, LIB_VERSION_PATCHLEVEL);
		drmFreeVersion(version);
		EXPECT_EQ(drmClose(fd), 0);
		EXPECT_LT(drmClose(-1), 0);
		EXPECT_LT(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_drmGetCap)
{
	disp_test_params_t params = {0};
	int32_t i;
	int32_t fd;
	uint64_t cap = 0;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmGetCap -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_EQ(drmGetCap(fd, DRM_CAP_DUMB_BUFFER, &cap), 0);
		EXPECT_EQ(cap, 1);
		/* we have not cursor, so it is the default value 64 */
		EXPECT_EQ(drmGetCap(fd, DRM_CAP_CURSOR_WIDTH, &cap), 0);
		EXPECT_EQ(cap, 64);
		EXPECT_EQ(drmGetCap(fd, DRM_CAP_CURSOR_HEIGHT, &cap), 0);
		EXPECT_EQ(cap, 64);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_drmGetCap_invalid)
{
	disp_test_params_t params = {0};
	int32_t i;
	int32_t fd;
	uint64_t cap = 0;
	uint64_t capability = 0;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmGetCap_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);

		/* this capability is invalid */
		capability = 0xffff;
		EXPECT_EQ(drmGetCap(fd, capability, &cap), -1);

		/* will error and must be restart */
		// EXPECT_EQ(drmGetCap(fd, DRM_CAP_CURSOR_WIDTH, NULL), 0); // Segmentation fault (core dumped)

		EXPECT_EQ(drmClose(fd), 0);
		EXPECT_LT(drmClose(-1), 0);
		EXPECT_LT(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_drmGetMagic)
{
	disp_test_params_t params = {0};
	int32_t i;
	int32_t fd;
	unsigned magic;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmGetMagic -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_EQ(drmGetMagic(fd, &magic), 0);
		// EXPECT_EQ(drmGetMagic(fd, NULL), 0); // Segmentation fault (core dumped)
		EXPECT_GE(magic, 0);
		EXPECT_EQ(drmClose(fd), 0);
		EXPECT_LT(drmClose(-1), 0);
		EXPECT_LT(drmClose(fd), 0);
	}
}

/* KMS interface */
TEST_F(DispDrmTest, idu_drm_drmIsKMS)
{
	disp_test_params_t params = {0};
	int32_t i;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmIsKMS -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE(drmIsKMS(fd) == true);
		EXPECT_TRUE(drmIsKMS(-1) == false);
		EXPECT_EQ(drmClose(fd), 0);
		EXPECT_LT(drmClose(-1), 0);
		EXPECT_LT(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeRmFB_invalid)
{
	disp_test_params_t params = {0};
	int32_t i;
	int32_t fd;
	struct drm_mode_create_dumb create = {};
	struct drm_mode_destroy_dumb destroy = {};
	struct bo bo;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeRmFB_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		create.bpp = 32;
		create.width = 1920;
		create.height = 1080;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &create), 0);
		bo.pitch = create.pitch;
		bo.size = create.size;
		bo.handle = create.handle;
		/* get framebuffer id */
		EXPECT_EQ(drmModeAddFB(fd, create.width, create.height, 24, 32, bo.pitch,
				bo.handle, &bo.fd), 0);
		/* release buffer object */
		EXPECT_EQ(drmModeRmFB(fd, bo.fd), 0);
		EXPECT_LT(drmModeRmFB(fd, bo.fd), 0);
		EXPECT_LT(drmModeRmFB(fd, -1), 0);
		destroy.handle = bo.handle;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_DESTROY_DUMB, &destroy), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeGetFB_invalid)
{
	disp_test_params_t params = {0};
	int32_t i, j;
	int32_t fd;
	drmModeResPtr res;
	drmModeFBPtr fb;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeRmFB_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = drmModeGetResources(fd)) != NULL);
		for (j =0; j < res->count_fbs; j++) {
			EXPECT_TRUE((fb = drmModeGetFB(fd, res->fbs[i])) != NULL);
			drmModeFreeFB(fb);
			EXPECT_TRUE((fb = drmModeGetFB(fd, -1)) == NULL);
		}
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeDirtyFB)
{
	disp_test_params_t params = {0};
	int32_t i, j;
	int32_t fd;
	drmModeResPtr res;
	drmModeFBPtr fb;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeDirtyFB -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = drmModeGetResources(fd)) != NULL);
		for (j =0; j < res->count_fbs; j++) {
			EXPECT_TRUE((fb = drmModeGetFB(fd, res->fbs[i])) != NULL);
			EXPECT_EQ(drmModeDirtyFB(fd, res->fbs[i], NULL, 0), 0);
			drmModeFreeFB(fb);
		}
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeDirtyFB_invalid)
{
	disp_test_params_t params = {0};
	int32_t i, j;
	int32_t fd;
	drmModeResPtr res;
	drmModeFBPtr fb;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeDirtyFB_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = drmModeGetResources(fd)) != NULL);
		for (j =0; j < res->count_fbs; j++) {
			EXPECT_TRUE((fb = drmModeGetFB(fd, res->fbs[i])) != NULL);
			EXPECT_LT(drmModeDirtyFB(-1, res->fbs[i], NULL, 0), 0);
			EXPECT_LT(drmModeDirtyFB(fd, -1, NULL, 0), 0);
			EXPECT_EQ(drmModeDirtyFB(fd, res->fbs[i], NULL, 0), 0);
			drmModeFreeFB(fb);
		}
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeFreeModeInfo_invalid)
{
	disp_test_params_t params = {0};
	int32_t i;
	drmModeModeInfoPtr ptr = NULL;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeFreeModeInfo_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		drmModeFreeModeInfo(ptr);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeSetCrtc)
{
	disp_test_params_t params = {0};
	drmModeConnector *conn;
	drmModeRes *res;
	int32_t i;
	int32_t fd;
	uint32_t conn_id;
	uint32_t crtc_id;
	struct drm_mode_create_dumb create = {};
	struct drm_mode_destroy_dumb destroy = {};
	struct bo bo;
	struct drm_mode_map_dumb arg;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeGetCrtc -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		res = drmModeGetResources(fd);
		crtc_id = res->crtcs[0];
		conn_id = res->connectors[0];
		conn = drmModeGetConnector(fd, conn_id);
		create.width = conn->modes[0].hdisplay;
		create.height = conn->modes[0].vdisplay;

		create.bpp = 32;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &create), 0);
		bo.pitch = create.pitch;
		bo.size = create.size;
		bo.handle = create.handle;
		/* get framebuffer id */
		EXPECT_EQ(drmModeAddFB(fd, create.width, create.height, 24, 32, bo.pitch,
				bo.handle, &bo.fd), 0);

		/* map */
		arg.handle = bo.handle;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_MAP_DUMB, &arg), 0);
		bo.ptr = drm_mmap(0, bo.size, PROT_READ | PROT_WRITE, MAP_SHARED,
			fd, arg.offset);
		EXPECT_FALSE(bo.ptr == MAP_FAILED);
		EXPECT_TRUE(bo.ptr != NULL);
		memset(bo.ptr, 0xff, bo.size); /* the color is white */

		/* set to display */
		drmModeSetCrtc(fd, crtc_id, bo.fd,
			0, 0, &conn_id, 1, &conn->modes[0]);

		// sleep(5); /* display for 5s*/

		/* release buffer object */
		EXPECT_EQ(drmModeRmFB(fd, bo.fd), 0);
		munmap(bo.ptr, bo.size);
		destroy.handle = bo.handle;
		EXPECT_EQ(drmIoctl(fd, DRM_IOCTL_MODE_DESTROY_DUMB, &destroy), 0);
		drmModeFreeConnector(conn);
		drmModeFreeResources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeGetCrtc)
{
	disp_test_params_t params = {0};
	drmModeRes *res;
	drmModeCrtcPtr crtc;
	int32_t i, j;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeGetCrtc -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (j = 0; j < params.loop_cnt; j++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		res = drmModeGetResources(fd);
		for (i = 0; i < res->count_crtcs; i++) {
			EXPECT_TRUE((crtc = drmModeGetCrtc(fd, res->crtcs[i])) != NULL);
			EXPECT_GT(crtc->crtc_id, 0);
			drmModeFreeCrtc(crtc);
		}
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeGetCrtc_invalid)
{
	disp_test_params_t params = {0};
	drmModeRes *res;
	drmModeCrtcPtr crtc;
	int32_t i, j;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeGetCrtc_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (j = 0; j < params.loop_cnt; j++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		res = drmModeGetResources(fd);
		for (i = 0; i < res->count_crtcs; i++) {
			EXPECT_TRUE((crtc = drmModeGetCrtc(fd, -1)) == NULL);
		}
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeFreeCrtc)
{
	disp_test_params_t params = {0};
	drmModeRes *res;
	drmModeCrtcPtr crtc;
	int32_t i, j;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeFreeCrtc -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (j = 0; j < params.loop_cnt; j++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		res = drmModeGetResources(fd);
		for (i = 0; i < res->count_crtcs; i++) {
			EXPECT_TRUE((crtc = drmModeGetCrtc(fd, res->crtcs[i])) != NULL);
			EXPECT_GT(crtc->crtc_id, 0);
			drmModeFreeCrtc(crtc);
		}
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeFreeCrtc_invalid)
{
	disp_test_params_t params = {0};
	drmModeRes *res;
	drmModeCrtcPtr crtc;
	int32_t i, j;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeGetCrtc -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (j = 0; j < params.loop_cnt; j++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		res = drmModeGetResources(fd);
		for (i = 0; i < res->count_crtcs; i++) {
			EXPECT_TRUE((crtc = drmModeGetCrtc(fd, res->crtcs[i])) != NULL);
			EXPECT_GT(crtc->crtc_id, 0);
			drmModeFreeCrtc(NULL);
			drmModeFreeCrtc(crtc);
		}
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeFreeResources)
{
	disp_test_params_t params = {0};
	drmModeRes *res;
	int32_t i;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeFreeResources -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = drmModeGetResources(fd)) != NULL);
		drmModeFreeResources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

/*
 * atomic interfaces
 */
TEST_F(DispDrmTest, idu_drm_drmModeAtomicAlloc)
{
	disp_test_params_t params = {0};
	drmModeAtomicReqPtr atomic_ptr;
	uint32_t i;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeAtomicAlloc -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_TRUE((atomic_ptr = drmModeAtomicAlloc()) != NULL);
		drmModeAtomicFree(atomic_ptr);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeAtomicFree_invalid)
{
	disp_test_params_t params = {0};
	drmModeAtomicReqPtr atomic_ptr;
	uint32_t i;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeAtomicFree_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_TRUE((atomic_ptr = drmModeAtomicAlloc()) != NULL);
		drmModeAtomicFree(NULL);
		drmModeAtomicFree(atomic_ptr);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeAtomicDuplicate)
{
	disp_test_params_t params = {0};
	int32_t i;
	drmModeAtomicReqPtr atomic_ptr, sorted;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeAtomicDuplicate -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_TRUE((atomic_ptr = drmModeAtomicAlloc()) != NULL);
		EXPECT_TRUE((sorted = drmModeAtomicDuplicate(atomic_ptr)) != NULL);
		drmModeAtomicFree(atomic_ptr);
		drmModeAtomicFree(sorted);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeAtomicDuplicate_invalid)
{
	disp_test_params_t params = {0};
	int32_t i;
	drmModeAtomicReqPtr atomic_ptr, sorted;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeAtomicDuplicate -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_TRUE((atomic_ptr = drmModeAtomicAlloc()) != NULL);
		EXPECT_TRUE((sorted = drmModeAtomicDuplicate(NULL)) == NULL);
		drmModeAtomicFree(NULL);
		drmModeAtomicFree(atomic_ptr);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeAtomicMerge)
{
	disp_test_params_t params = {0};
	int32_t i;
	drmModeAtomicReqPtr atomic_req_ptr1, atomic_req_ptr2;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeAtomicMerge -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_TRUE((atomic_req_ptr1 = drmModeAtomicAlloc()) != NULL);
		EXPECT_TRUE((atomic_req_ptr2 = drmModeAtomicAlloc()) != NULL);
		EXPECT_EQ(drmModeAtomicMerge(atomic_req_ptr1, atomic_req_ptr2), 0);
		drmModeAtomicFree(atomic_req_ptr1);
		drmModeAtomicFree(atomic_req_ptr2);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeAtomicMerge_invalid)
{
	disp_test_params_t params = {0};
	int32_t i;
	drmModeAtomicReqPtr atomic_req_ptr1, atomic_req_ptr2;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeAtomicMerge -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_TRUE((atomic_req_ptr1 = drmModeAtomicAlloc()) != NULL);
		EXPECT_TRUE((atomic_req_ptr2 = drmModeAtomicAlloc()) != NULL);
		EXPECT_LT(drmModeAtomicMerge(NULL, NULL), 0);
		EXPECT_LT(drmModeAtomicMerge(NULL, atomic_req_ptr2), 0);
		EXPECT_EQ(drmModeAtomicMerge(atomic_req_ptr1, NULL), 0);
		drmModeAtomicFree(atomic_req_ptr1);
		drmModeAtomicFree(atomic_req_ptr2);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeAtomicGetCursor)
{
	disp_test_params_t params = {0};
	int32_t i;
	drmModeAtomicReqPtr atomic_req_ptr;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeAtomicGetCursor -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_TRUE((atomic_req_ptr = drmModeAtomicAlloc()) != NULL);
		EXPECT_EQ(drmModeAtomicGetCursor(atomic_req_ptr), 0);
		drmModeAtomicFree(atomic_req_ptr);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeAtomicGetCursor_invalid)
{
	disp_test_params_t params = {0};
	int32_t i;
	drmModeAtomicReqPtr atomic_req_ptr;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeAtomicGetCursor_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_TRUE((atomic_req_ptr = drmModeAtomicAlloc()) != NULL);
		EXPECT_EQ(drmModeAtomicGetCursor(atomic_req_ptr), 0);
		EXPECT_LT(drmModeAtomicGetCursor(NULL), 0);
		drmModeAtomicFree(atomic_req_ptr);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeAtomicSetCursor)
{
	disp_test_params_t params = {0};
	drmModeAtomicReqPtr atomic_req_ptr;
	int32_t i;
	int32_t cursor;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeAtomicSetCursor -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_TRUE((atomic_req_ptr = drmModeAtomicAlloc()) != NULL);
		EXPECT_EQ(cursor = drmModeAtomicGetCursor(atomic_req_ptr), 0);
		drmModeAtomicSetCursor(atomic_req_ptr, cursor);
		drmModeAtomicFree(atomic_req_ptr);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeAtomicSetCursor_invalid)
{
	disp_test_params_t params = {0};
	drmModeAtomicReqPtr atomic_req_ptr;
	int32_t i;
	int32_t cursor;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeAtomicSetCursor_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_TRUE((atomic_req_ptr = drmModeAtomicAlloc()) != NULL);
		EXPECT_EQ(cursor = drmModeAtomicGetCursor(atomic_req_ptr), 0);
		drmModeAtomicSetCursor(NULL, cursor);
		drmModeAtomicSetCursor(NULL, -1);
		drmModeAtomicSetCursor(atomic_req_ptr, !cursor);
		drmModeAtomicSetCursor(atomic_req_ptr, cursor);
		drmModeAtomicFree(atomic_req_ptr);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeAtomicAddProperty)
{
	disp_test_params_t params = {0};
	drmModeAtomicReqPtr atomic_req_ptr;
	struct crtc *crtc_obj;
	struct resources *res;
	int32_t i, j, k, m, n;
	int32_t fd;
	uint32_t object_id;
	uint32_t property_id;
	uint32_t added_property_num = 1;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeAtomicAddProperty -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
			res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		EXPECT_EQ(res->count_crtcs, MAX_IDU_NUM);
		EXPECT_EQ(res->count_planes, MAX_IDU_PLANE_NUM);
		EXPECT_EQ(drmSetClientCap(fd, DRM_CLIENT_CAP_ATOMIC, 1), 0);
		// test for each crtc
		for (j = 0; j < res->count_crtcs; j++) {
			EXPECT_TRUE((crtc_obj = &res->crtcs[j]) != NULL);
			object_id = crtc_obj->crtc->crtc_id;
			// test all properties of each crtc
			for (k = 0; k < crtc_obj->props->count_props; k++) {
				property_id = crtc_obj->props_info[k]->prop_id;
				/* the property has two cases, it is either enum or enum blob
				 */
				disp_gtest_dbg("property's name is %s.", crtc_obj->props_info[k]->name);
				disp_gtest_dbg("property's count_values is %d, count_enums is %d, "
								"count_blobs is %d.",
								crtc_obj->props_info[k]->count_values,
								crtc_obj->props_info[k]->count_enums,
								crtc_obj->props_info[k]->count_blobs);
				for (m = 0; m < crtc_obj->props_info[k]->count_values; m++) {
					/*
					 * one add with 1 commit.
					 */
					EXPECT_TRUE((atomic_req_ptr = drmModeAtomicAlloc()) != NULL);
					EXPECT_EQ(drmModeAtomicAddProperty(atomic_req_ptr, object_id, property_id,
							crtc_obj->props_info[k]->values[m]), added_property_num);
					if (crtc_obj->props_info[k]->flags & DRM_MODE_PROP_IMMUTABLE) {
						EXPECT_EQ(drmModeAtomicCommit(fd, atomic_req_ptr,
							DRM_MODE_ATOMIC_ALLOW_MODESET, NULL), -EINVAL);
					} else {
						EXPECT_EQ(drmModeAtomicCommit(fd, atomic_req_ptr,
							DRM_MODE_ATOMIC_ALLOW_MODESET, NULL), 0);
					}
					drmModeAtomicFree(atomic_req_ptr);
				}
				/*
				 * Will not be tested at this time
				 */
				for (n = 0; n < crtc_obj->props_info[k]->count_enums; n++) {
					EXPECT_TRUE((atomic_req_ptr = drmModeAtomicAlloc()) != NULL);
					EXPECT_EQ(drmModeAtomicAddProperty(atomic_req_ptr, object_id, property_id,
						crtc_obj->props_info[k]->enums[n].value), added_property_num);
					EXPECT_EQ(drmModeAtomicCommit(fd, atomic_req_ptr,
							DRM_MODE_ATOMIC_ALLOW_MODESET, NULL), 0);
					drmModeAtomicFree(atomic_req_ptr);
				}
			}
		}

		EXPECT_EQ(free_resources(res), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeAtomicAddProperty_invalid)
{
	disp_test_params_t params = {0};
	drmModeAtomicReqPtr atomic_req_ptr;
	struct crtc *crtc_obj;
	struct resources *res;
	int32_t i, j, k, m, n;
	int32_t fd;
	uint32_t object_id;
	uint32_t property_id;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeAtomicAddProperty_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
			res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		EXPECT_EQ(res->count_crtcs, MAX_IDU_NUM);
		EXPECT_EQ(res->count_planes, MAX_IDU_PLANE_NUM);
		EXPECT_EQ(drmSetClientCap(fd, DRM_CLIENT_CAP_ATOMIC, 1), 0);
		drmSetClientCap(fd, DRM_CLIENT_CAP_UNIVERSAL_PLANES, 1);
		// test for each crtc
		for (j = 0; j < res->count_crtcs; j++) {
			EXPECT_TRUE((crtc_obj = &res->crtcs[j]) != NULL);
			object_id = crtc_obj->crtc->crtc_id;
			// test all properties of each crtc
			for (k = 0; k < crtc_obj->props->count_props; k++) {
				property_id = crtc_obj->props_info[k]->prop_id;
				/* the property has two cases, it is either enum or enum blob
				 */
				disp_gtest_dbg("property's name is %s.", crtc_obj->props_info[k]->name);
				disp_gtest_dbg("property's count_values is %d, count_enums is %d, "
								"count_blobs is %d.",
								crtc_obj->props_info[k]->count_values,
								crtc_obj->props_info[k]->count_enums,
								crtc_obj->props_info[k]->count_blobs);
				for (m = 0; m < crtc_obj->props_info[k]->count_values; m++) {
					/*
					 * one add with 1 commit.
					 */
					EXPECT_TRUE((atomic_req_ptr = drmModeAtomicAlloc()) != NULL);
					EXPECT_LT(drmModeAtomicAddProperty(NULL, object_id, property_id,
							crtc_obj->props_info[k]->values[m]), 0);
					EXPECT_LT(drmModeAtomicAddProperty(atomic_req_ptr, 0, property_id,
							crtc_obj->props_info[k]->values[m]), 0);
					EXPECT_LT(drmModeAtomicAddProperty(atomic_req_ptr, object_id, 0,
							crtc_obj->props_info[k]->values[m]), 0);
					EXPECT_LT(drmModeAtomicAddProperty(atomic_req_ptr, object_id, 0,
							UINT64_MAX), 0);
					drmModeAtomicFree(atomic_req_ptr);
				}
				/*
				 * Will not be tested at this time
				 */
				for (n = 0; n < crtc_obj->props_info[k]->count_enums; n++) {
					EXPECT_TRUE((atomic_req_ptr = drmModeAtomicAlloc()) != NULL);
					EXPECT_LT(drmModeAtomicAddProperty(NULL, object_id, property_id,
						crtc_obj->props_info[k]->enums[n].value), 0);
					EXPECT_LT(drmModeAtomicAddProperty(NULL, 0, property_id,
						crtc_obj->props_info[k]->enums[n].value), 0);
					EXPECT_LT(drmModeAtomicAddProperty(NULL, object_id, 0,
						crtc_obj->props_info[k]->enums[n].value), 0);
					EXPECT_LT(drmModeAtomicAddProperty(NULL, object_id, property_id,
						UINT64_MAX), 0);
					drmModeAtomicFree(atomic_req_ptr);
				}
			}
		}

		EXPECT_EQ(free_resources(res), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, idu_drm_drmModeAtomicCommit)
{
	disp_test_params_t params = {0};
	drmModeAtomicReqPtr atomic_req_ptr;
	struct crtc *crtc_obj;
	struct resources *res;
	int32_t i, j, k, m, n;
	int32_t fd;
	uint32_t object_id;
	uint32_t property_id;
	uint32_t added_property_num = 1;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeAtomicCommit -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
			res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		EXPECT_EQ(res->count_crtcs, MAX_IDU_NUM);
		EXPECT_EQ(res->count_planes, MAX_IDU_PLANE_NUM);
		EXPECT_EQ(drmSetClientCap(fd, DRM_CLIENT_CAP_ATOMIC, 1), 0);
		// test for each crtc
		for (j = 0; j < res->count_crtcs; j++) {
			EXPECT_TRUE((crtc_obj = &res->crtcs[j]) != NULL);
			object_id = crtc_obj->crtc->crtc_id;
			// test all properties of each crtc
			for (k = 0; k < crtc_obj->props->count_props; k++) {
				property_id = crtc_obj->props_info[k]->prop_id;
				/* the property has two cases, it is either enum or enum blob
				 */
				disp_gtest_dbg("property's name is %s.", crtc_obj->props_info[k]->name);
				disp_gtest_dbg("property's count_values is %d, count_enums is %d, "
								"count_blobs is %d.",
								crtc_obj->props_info[k]->count_values,
								crtc_obj->props_info[k]->count_enums,
								crtc_obj->props_info[k]->count_blobs);
				for (m = 0; m < crtc_obj->props_info[k]->count_values; m++) {
					/*
					 * one add with 1 commit.
					 */
					EXPECT_TRUE((atomic_req_ptr = drmModeAtomicAlloc()) != NULL);
					EXPECT_EQ(drmModeAtomicAddProperty(atomic_req_ptr, object_id, property_id,
							crtc_obj->props_info[k]->values[m]), added_property_num);
					if (crtc_obj->props_info[k]->flags & DRM_MODE_PROP_IMMUTABLE) {
						EXPECT_EQ(drmModeAtomicCommit(fd, atomic_req_ptr,
							DRM_MODE_ATOMIC_ALLOW_MODESET, NULL), -EINVAL);
					} else {
						EXPECT_EQ(drmModeAtomicCommit(fd, atomic_req_ptr,
							DRM_MODE_ATOMIC_ALLOW_MODESET, NULL), 0);
					}
					drmModeAtomicFree(atomic_req_ptr);
				}
				/*
				 * Will not be tested at this time
				 */
				for (n = 0; n < crtc_obj->props_info[k]->count_enums; n++) {
					EXPECT_TRUE((atomic_req_ptr = drmModeAtomicAlloc()) != NULL);
					EXPECT_EQ(drmModeAtomicAddProperty(atomic_req_ptr, object_id, property_id,
						crtc_obj->props_info[k]->enums[n].value), added_property_num);
					EXPECT_EQ(drmModeAtomicCommit(fd, atomic_req_ptr,
							DRM_MODE_ATOMIC_ALLOW_MODESET, NULL), 0);
					drmModeAtomicFree(atomic_req_ptr);
				}
			}
		}

		EXPECT_EQ(free_resources(res), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}


TEST_F(DispDrmTest, idu_drm_drmModeAtomicCommit_invalid)
{
	disp_test_params_t params = {0};
	drmModeAtomicReqPtr atomic_req_ptr;
	struct crtc *crtc_obj;
	struct resources *res;
	char error_user_data[] = "0";
	int32_t i, j, k, m, n;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeAtomicCommit_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
			res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		EXPECT_EQ(res->count_crtcs, MAX_IDU_NUM);
		EXPECT_EQ(res->count_planes, MAX_IDU_PLANE_NUM);
		EXPECT_EQ(drmSetClientCap(fd, DRM_CLIENT_CAP_ATOMIC, 1), 0);
		drmSetClientCap(fd, DRM_CLIENT_CAP_UNIVERSAL_PLANES, 1);
		// test for each crtc
		for (j = 0; j < res->count_crtcs; j++) {
			EXPECT_TRUE((crtc_obj = &res->crtcs[j]) != NULL);
			// test all properties of each crtc
			for (k = 0; k < crtc_obj->props->count_props; k++) {
				/* the property has two cases, it is either enum or enum blob
				 */
				disp_gtest_dbg("property's name is %s.", crtc_obj->props_info[k]->name);
				disp_gtest_dbg("property's count_values is %d, count_enums is %d, "
								"count_blobs is %d.",
								crtc_obj->props_info[k]->count_values,
								crtc_obj->props_info[k]->count_enums,
								crtc_obj->props_info[k]->count_blobs);
				for (m = 0; m < crtc_obj->props_info[k]->count_values; m++) {
					/*
					 * one add with 1 commit.
					 */
					EXPECT_LT(drmModeAtomicCommit(fd, NULL,
							DRM_MODE_ATOMIC_ALLOW_MODESET, NULL), 0);
					EXPECT_TRUE((atomic_req_ptr = drmModeAtomicAlloc()) != NULL);
					EXPECT_LT(drmModeAtomicCommit(fd, NULL,
							DRM_MODE_ATOMIC_ALLOW_MODESET, NULL), 0);
					EXPECT_LT(drmModeAtomicCommit(fd, NULL,
							~DRM_MODE_ATOMIC_ALLOW_MODESET, NULL), 0);
					EXPECT_LT(drmModeAtomicCommit(fd, NULL,
							~DRM_MODE_ATOMIC_ALLOW_MODESET, error_user_data), 0);
				}
				/*
				 * Will not be tested at this time
				 */
				for (n = 0; n < crtc_obj->props_info[k]->count_enums; n++) {
					EXPECT_EQ(drmModeAtomicCommit(-1, atomic_req_ptr,
							DRM_MODE_ATOMIC_ALLOW_MODESET, NULL), 0);
					EXPECT_LT(drmModeAtomicCommit(-1, NULL,
							DRM_MODE_ATOMIC_ALLOW_MODESET, NULL), 0);
					EXPECT_TRUE((atomic_req_ptr = drmModeAtomicAlloc()) != NULL);
					EXPECT_LT(drmModeAtomicCommit(-1, NULL,
							DRM_MODE_ATOMIC_ALLOW_MODESET, NULL), 0);
					EXPECT_LT(drmModeAtomicCommit(-1, NULL,
							~DRM_MODE_ATOMIC_ALLOW_MODESET, NULL), 0);
					EXPECT_LT(drmModeAtomicCommit(-1, NULL,
							~DRM_MODE_ATOMIC_ALLOW_MODESET, error_user_data), 0);
				}
			}
		}

		EXPECT_EQ(free_resources(res), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeCreatePropertyBlob)
{
	disp_test_params_t params = {0};
	struct drm_color_lut gamma_lut[GAMMA_SIZE];
	int32_t i, j;
	int32_t fd;
	unsigned blob_id = 0;

	disp_gtest_info("------- Test case DispDrmTest drmModeCreatePropertyBlob -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
	for (i = 0; i < params.loop_cnt; i++) {
#define FILL_COLOR(idx, r, g, b) \
		gamma_lut[idx].red = (r) << 8; \
		gamma_lut[idx].green = (g) << 8; \
		gamma_lut[idx].blue = (b) << 8
		for (j = 0; j < GAMMA_SIZE; j++) {
			FILL_COLOR(j, j, j, j);
		}
#undef FILL_COLOR
		EXPECT_EQ(drmModeCreatePropertyBlob(fd, gamma_lut, sizeof(gamma_lut), &blob_id), 0);
		EXPECT_EQ(drmModeDestroyPropertyBlob(fd, blob_id), 0);
	}
	EXPECT_EQ(drmClose(fd), 0);
}

TEST_F(DispDrmTest, drmModeCreatePropertyBlob_invalid)
{
	disp_test_params_t params = {0};
	struct drm_color_lut gamma_lut[GAMMA_SIZE];
	int32_t i, j;
	int32_t fd;
	unsigned blob_id = 0;

	disp_gtest_info("------- Test case DispDrmTest drmModeCreatePropertyBlob_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
#define FILL_COLOR(idx, r, g, b) \
		gamma_lut[idx].red = (r) << 8; \
		gamma_lut[idx].green = (g) << 8; \
		gamma_lut[idx].blue = (b) << 8
		for (j = 0; j < GAMMA_SIZE; j++) {
			FILL_COLOR(j, j, j, j);
		}
#undef FILL_COLOR
		EXPECT_LT(drmModeCreatePropertyBlob(-1, gamma_lut, sizeof(gamma_lut), &blob_id), 0);
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_EQ(drmClose(fd), 0);
		EXPECT_LT(drmModeCreatePropertyBlob(fd, gamma_lut, sizeof(gamma_lut), &blob_id), 0);
		EXPECT_LT(drmModeCreatePropertyBlob(fd, gamma_lut, UINT32_MAX, &blob_id), 0);
		EXPECT_LT(drmModeCreatePropertyBlob(fd, gamma_lut, 0, &blob_id), 0);
		EXPECT_LT(drmModeCreatePropertyBlob(fd, NULL, 0, &blob_id), 0);
	}
}

#if 0
TEST_F(DispDrmTest, drmModeCreateLease)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeConnector *connector;
	drmModeObjectProperties *props;
	drmModePropertyPtr prop;
	uint32_t lessee_id = 0;
	uint32_t connectorid;
	uint32_t leaseId;
	uint32_t objects[2];
	int32_t i, j, k;
	int32_t fd;
	int32_t ret;

	disp_gtest_info("------- Test case DispDrmTest drmModeCreateLease -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
	for (i = 0; i < params.loop_cnt; i++) {
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get connector info
		for (j = 0; j < resources->count_connectors; j++) {
			EXPECT_TRUE((connector = drmModeGetConnector(fd, resources->connectors[j])) != NULL);
			if (connector->connector_type == DRM_MODE_CONNECTOR_VIRTUAL) {
				connectorid = connector->connector_id;
				break;
			}
			drmModeFreeConnector(connector);
		}
		//3 get connector properties
		EXPECT_TRUE((props = drmModeObjectGetProperties(fd, connectorid,
						DRM_MODE_OBJECT_CONNECTOR)) != NULL);
		//4 look for DRM_CLIENT_CAP_UNIVERSAL_PLANES property
		for (k = 0; k < props->count_props; k++) {
			EXPECT_TRUE((prop = drmModeGetProperty(fd, props->props[k])) != NULL);
			if (prop->flags & DRM_MODE_PROP_LEGACY_TYPE) {
				if (strcmp(prop->name, "DRM_CLIENT_CAP_UNIVERSAL_PLANES") == 0) {
					drmModeFreeProperty(prop);
					break;
				}
			}
			drmModeFreeProperty(prop);
		}
		//5 create lease, add connector object to lease, then revoke lease
		//5 notice, both crtc and connector are indispensable
		objects[0] = resources->crtcs[0];
		objects[1] = connectorid;
		EXPECT_GE(drmModeCreateLease(fd, objects, 2, O_CLOEXEC | O_NONBLOCK, &leaseId), 0);
		drmModeRevokeLease(fd, leaseId);
		//6 release resources
		drmModeFreeObjectProperties(props);
		drmModeFreeResources(resources);
	}
	EXPECT_EQ(drmClose(fd), 0);
}

TEST_F(DispDrmTest, drmModeCreateLease_invalid)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeConnector *connector;
	drmModeObjectProperties *props;
	drmModePropertyPtr prop;
	uint32_t connectorid;
	uint32_t leaseId;
	uint32_t objects[2];
	int32_t i;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest drmModeCreateLease_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
	for (i = 0; i < params.loop_cnt; i++) {
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get connector info
		for (int i = 0; i < resources->count_connectors; i++) {
			EXPECT_TRUE((connector = drmModeGetConnector(fd, resources->connectors[i])) != NULL);
			if (connector->connector_type == DRM_MODE_CONNECTOR_VIRTUAL) {
				connectorid = connector->connector_id;
				break;
			}
			drmModeFreeConnector(connector);
		}
		//3 get connector properties
		EXPECT_TRUE((props = drmModeObjectGetProperties(fd, connectorid,
						DRM_MODE_OBJECT_CONNECTOR)) != NULL);
		//4 look for DRM_CLIENT_CAP_UNIVERSAL_PLANES property
		for (int i = 0; i < props->count_props; i++) {
			EXPECT_TRUE((prop = drmModeGetProperty(fd, props->props[i])) != NULL);
			if (prop->flags & DRM_MODE_PROP_LEGACY_TYPE) {
				if (strcmp(prop->name, "DRM_CLIENT_CAP_UNIVERSAL_PLANES") == 0) {
					drmModeFreeProperty(prop);
					break;
				}
			}
			drmModeFreeProperty(prop);
		}
		//5 create lease, add connector object to lease, then revoke lease
		objects[0] = resources->crtcs[0];
		objects[1] = connectorid;
		EXPECT_LT(drmModeCreateLease(fd, objects, 1, O_CLOEXEC | O_NONBLOCK, &leaseId), 0);
		EXPECT_LT(drmModeCreateLease(fd, objects, 1, ~O_CLOEXEC, &leaseId), 0);
		EXPECT_LT(drmModeCreateLease(-1, objects, 1, ~O_CLOEXEC, &leaseId), 0);
		EXPECT_LT(drmModeCreateLease(-1, NULL, 1, ~O_CLOEXEC, &leaseId), 0);
		EXPECT_LT(drmModeCreateLease(-1, NULL, 0, ~O_CLOEXEC, &leaseId), 0);
		//6 release resources
		drmModeFreeObjectProperties(props);
		drmModeFreeResources(resources);
	}
	EXPECT_EQ(drmClose(fd), 0);
}
#endif

TEST_F(DispDrmTest, drmModeGetProperty)
{
	disp_test_params_t params = {0};
	drmModeRes *_res;
	struct resources *res;
	int32_t i, j;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest drmModeGetProperty -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
	EXPECT_TRUE((res = (struct resources *)calloc(1, sizeof(*res))) != NULL);

	EXPECT_EQ(drmSetClientCap(fd, DRM_CLIENT_CAP_UNIVERSAL_PLANES, 1), 0);

	EXPECT_TRUE((_res = drmModeGetResources(fd)) != NULL);

	res->count_crtcs = _res->count_crtcs;
	res->count_encoders = _res->count_encoders;
	res->count_connectors = _res->count_connectors;
	res->count_fbs = _res->count_fbs;

	EXPECT_TRUE((res->crtcs = (struct crtc *)calloc(res->count_crtcs, sizeof(*res->crtcs))) != NULL);
	EXPECT_TRUE((res->encoders = (struct encoder *)calloc(res->count_encoders, sizeof(*res->encoders))) != NULL);
	EXPECT_TRUE((res->connectors = (struct connector *)calloc(res->count_connectors, sizeof(*res->connectors))) != NULL);
	EXPECT_TRUE((res->fbs = (struct fb *)calloc(res->count_fbs, sizeof(*res->fbs))) != NULL);

#define get_resource(_res, __res, type, Type)					\
	do {									\
		for (i = 0; i < (int)(_res)->count_##type##s; ++i) {	\
			uint32_t type##id = (__res)->type##s[i];			\
			(_res)->type##s[i].type =							\
				drmModeGet##Type(fd, type##id);			\
			if (!(_res)->type##s[i].type)						\
				fprintf(stderr, "could not get %s %i: %s\n",	\
					#type, type##id,							\
					strerror(errno));			\
		}								\
	} while (0)
	get_resource(res, _res, crtc, Crtc);
	get_resource(res, _res, connector, Connector);
#undef get_resource

	for (j = 0; j < params.loop_cnt; j++) {
#define get_properties(_res, type, Type)					\
		do {									\
			for (i = 0; i < (int)(_res)->count_##type##s; ++i) {	\
				struct type *obj = &res->type##s[i];			\
				unsigned int j;						\
				obj->props =						\
					drmModeObjectGetProperties(fd, obj->type->type##_id, \
								DRM_MODE_OBJECT_##Type); \
				if (!obj->props) {					\
					fprintf(stderr,					\
						"could not get %s %i properties: %s\n", \
						#type, obj->type->type##_id,		\
						strerror(errno));			\
					continue;					\
				}							\
				obj->props_info = (drmModePropertyRes **)calloc(obj->props->count_props,	\
							sizeof(*obj->props_info));	\
				if (!obj->props_info)					\
					continue;					\
				for (j = 0; j < obj->props->count_props; ++j) {		\
					obj->props_info[j] =				\
						drmModeGetProperty(fd, obj->props->props[j]); \
					EXPECT_TRUE(obj->props_info[j] != NULL);		\
				}								\
			}								\
		} while (0)
		get_properties(_res, crtc, CRTC);
		get_properties(_res, connector, CONNECTOR);
#undef get_properties

#define free_properties(_res, type)					\
		do {									\
			for (i = 0; i < (int)(_res)->count_##type##s; ++i) {	\
				unsigned int j;										\
				for (j = 0; j < res->type##s[i].props->count_props; ++j)\
					drmModeFreeProperty(res->type##s[i].props_info[j]);\
				free(res->type##s[i].props_info);			\
				drmModeFreeObjectProperties(res->type##s[i].props);	\
			}								\
		} while (0)
		free_properties(_res, connector);
		free_properties(_res, crtc);
#undef free_properties
	} // end of for
	free(res);
	drmModeFreeResources(_res);
	EXPECT_EQ(drmClose(fd), 0);
}

TEST_F(DispDrmTest, drmModeGetProperty_invalid_fd)
{
	disp_test_params_t params = {0};
	drmModeRes *_res;
	struct resources *res;
	int32_t i, j;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest drmModeGetProperty_invalid_fd -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
	EXPECT_TRUE((res = (struct resources *)calloc(1, sizeof(*res))) != NULL);

	EXPECT_EQ(drmSetClientCap(fd, DRM_CLIENT_CAP_UNIVERSAL_PLANES, 1), 0);

	EXPECT_TRUE((_res = drmModeGetResources(fd)) != NULL);

	res->count_crtcs = _res->count_crtcs;
	res->count_encoders = _res->count_encoders;
	res->count_connectors = _res->count_connectors;
	res->count_fbs = _res->count_fbs;

	EXPECT_TRUE((res->crtcs = (struct crtc *)calloc(res->count_crtcs, sizeof(*res->crtcs))) != NULL);
	EXPECT_TRUE((res->encoders = (struct encoder *)calloc(res->count_encoders, sizeof(*res->encoders))) != NULL);
	EXPECT_TRUE((res->connectors = (struct connector *)calloc(res->count_connectors, sizeof(*res->connectors))) != NULL);
	EXPECT_TRUE((res->fbs = (struct fb *)calloc(res->count_fbs, sizeof(*res->fbs))) != NULL);

#define get_resource(_res, __res, type, Type)					\
	do {									\
		for (i = 0; i < (int)(_res)->count_##type##s; ++i) {	\
			uint32_t type##id = (__res)->type##s[i];			\
			(_res)->type##s[i].type =							\
				drmModeGet##Type(fd, type##id);			\
			if (!(_res)->type##s[i].type)						\
				fprintf(stderr, "could not get %s %i: %s\n",	\
					#type, type##id,							\
					strerror(errno));			\
		}								\
	} while (0)
	get_resource(res, _res, crtc, Crtc);
	get_resource(res, _res, connector, Connector);
#undef get_resource

	for (j = 0; j < params.loop_cnt; j++) {
		//1 get properties
#define get_properties(_res, type, Type)					\
		do {									\
			for (i = 0; i < (int)(_res)->count_##type##s; ++i) {	\
				struct type *obj = &res->type##s[i];			\
				unsigned int j;						\
				obj->props =						\
					drmModeObjectGetProperties(fd, obj->type->type##_id, \
								DRM_MODE_OBJECT_##Type); \
				if (!obj->props) {					\
					fprintf(stderr,					\
						"could not get %s %i properties: %s\n", \
						#type, obj->type->type##_id,		\
						strerror(errno));			\
					continue;					\
				}							\
				obj->props_info = (drmModePropertyRes **)calloc(obj->props->count_props,	\
							sizeof(*obj->props_info));	\
				if (!obj->props_info)					\
					continue;					\
				for (j = 0; j < obj->props->count_props; ++j) {		\
					obj->props_info[j] =				\
						drmModeGetProperty(-1, obj->props->props[j]); \
					EXPECT_TRUE(obj->props_info[j] == NULL);		\
			}	}							\
		} while (0)
		get_properties(_res, crtc, CRTC);
		get_properties(_res, connector, CONNECTOR);
#undef get_properties

#define free_properties(_res, type)					\
		do {									\
			for (i = 0; i < (int)(_res)->count_##type##s; ++i) {	\
				unsigned int j;										\
				for (j = 0; j < res->type##s[i].props->count_props; ++j)\
					drmModeFreeProperty(res->type##s[i].props_info[j]);\
				free(res->type##s[i].props_info);			\
				drmModeFreeObjectProperties(res->type##s[i].props);	\
			}								\
		} while (0)
		free_properties(_res, connector);
		free_properties(_res, crtc);
#undef free_properties
	} // end of for
	free(res);
	drmModeFreeResources(_res);
	EXPECT_EQ(drmClose(fd), 0);
}

TEST_F(DispDrmTest, drmModeGetProperty_invalid_object_id)
{
	disp_test_params_t params = {0};
	drmModeRes *_res;
	struct resources *res;
	int32_t i, j;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest drmModeGetProperty_invalid_object_id -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
	EXPECT_TRUE((res = (struct resources *)calloc(1, sizeof(*res))) != NULL);

	EXPECT_EQ(drmSetClientCap(fd, DRM_CLIENT_CAP_UNIVERSAL_PLANES, 1), 0);

	EXPECT_TRUE((_res = drmModeGetResources(fd)) != NULL);

	res->count_crtcs = _res->count_crtcs;
	res->count_encoders = _res->count_encoders;
	res->count_connectors = _res->count_connectors;
	res->count_fbs = _res->count_fbs;

	EXPECT_TRUE((res->crtcs = (struct crtc *)calloc(res->count_crtcs, sizeof(*res->crtcs))) != NULL);
	EXPECT_TRUE((res->encoders = (struct encoder *)calloc(res->count_encoders, sizeof(*res->encoders))) != NULL);
	EXPECT_TRUE((res->connectors = (struct connector *)calloc(res->count_connectors, sizeof(*res->connectors))) != NULL);
	EXPECT_TRUE((res->fbs = (struct fb *)calloc(res->count_fbs, sizeof(*res->fbs))) != NULL);

#define get_resource(_res, __res, type, Type)					\
	do {									\
		for (i = 0; i < (int)(_res)->count_##type##s; ++i) {	\
			uint32_t type##id = (__res)->type##s[i];			\
			(_res)->type##s[i].type =							\
				drmModeGet##Type(fd, type##id);			\
			if (!(_res)->type##s[i].type)						\
				fprintf(stderr, "could not get %s %i: %s\n",	\
					#type, type##id,							\
					strerror(errno));			\
		}								\
	} while (0)
	get_resource(res, _res, crtc, Crtc);
	get_resource(res, _res, connector, Connector);
#undef get_resource

	for (j = 0; j < params.loop_cnt; j++) {
		//1 get properties
#define get_properties(_res, type, Type)					\
		do {									\
			for (i = 0; i < (int)(_res)->count_##type##s; ++i) {	\
				struct type *obj = &res->type##s[i];			\
				unsigned int j;						\
				obj->props =						\
					drmModeObjectGetProperties(fd, obj->type->type##_id, \
								DRM_MODE_OBJECT_##Type); \
				if (!obj->props) {					\
					fprintf(stderr,					\
						"could not get %s %i properties: %s\n", \
						#type, obj->type->type##_id,		\
						strerror(errno));			\
					continue;					\
				}							\
				obj->props_info = (drmModePropertyRes **)calloc(obj->props->count_props,	\
							sizeof(*obj->props_info));	\
				if (!obj->props_info)					\
					continue;					\
				for (j = 0; j < obj->props->count_props; ++j) {		\
					obj->props_info[j] =				\
						drmModeGetProperty(fd, -1);		\
					EXPECT_TRUE(obj->props_info[j] == NULL);	\
				}							\
			}								\
		} while (0)
		get_properties(_res, crtc, CRTC);
		get_properties(_res, connector, CONNECTOR);
#undef get_properties

#define free_properties(_res, type)					\
		do {									\
			for (i = 0; i < (int)(_res)->count_##type##s; ++i) {	\
				unsigned int j;										\
				for (j = 0; j < res->type##s[i].props->count_props; ++j)\
					drmModeFreeProperty(res->type##s[i].props_info[j]);\
				free(res->type##s[i].props_info);			\
				drmModeFreeObjectProperties(res->type##s[i].props);	\
			}								\
		} while (0)
		free_properties(_res, connector);
		free_properties(_res, crtc);
#undef free_properties
	} // end of for
	free(res);
	drmModeFreeResources(_res);
	EXPECT_EQ(drmClose(fd), 0);
}

TEST_F(DispDrmTest, drmModeGetPropertyBlob_crtc)
{
	disp_test_params_t params = {0};
	drmModePropertyBlobPtr blobptr = NULL;
	struct resources *res;
	struct crtc *obj;
	int32_t i, j, m, n;
	int32_t fd;
	uint32_t blob_id;

	disp_gtest_info("------- Test case DispDrmTest drmModeGetPropertyBlob_crtc -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
						res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		EXPECT_EQ(res->count_crtcs, MAX_IDU_NUM);
		EXPECT_EQ(res->count_planes, MAX_IDU_PLANE_NUM);
		// test for each crtc
		for (j = 0; j < res->count_crtcs; j++) {
			EXPECT_TRUE((obj = &res->crtcs[j]) != NULL);
			// test all properties
			for (m = 0; m < obj->props->count_props; m++) {
				disp_gtest_dbg("crtc%d property%d has %d blobs properties", j, m, obj->props_info[m]->count_blobs);
				for (n = 0; n < obj->props_info[m]->count_blobs; n++) {
					blob_id = obj->props_info[m]->blob_ids[n];
					EXPECT_TRUE((blobptr = drmModeGetPropertyBlob(fd, blob_id)) != NULL);
					drmModeFreePropertyBlob(blobptr);
				}
			}
		}
		EXPECT_EQ(free_resources(res), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeGetPropertyBlob_connector)
{
	disp_test_params_t params = {0};
	drmModePropertyBlobPtr blobptr = NULL;
	struct resources *res;
	struct connector *obj;
	int32_t i, j, m, n;
	int32_t fd;
	uint32_t blob_id;

	disp_gtest_info("------- Test case DispDrmTest drmModeGetPropertyBlob_connector -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
						res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		EXPECT_EQ(res->count_crtcs, MAX_IDU_NUM);
		EXPECT_EQ(res->count_planes, MAX_IDU_PLANE_NUM);
		for (j = 0; j < res->count_connectors; j++) {
			EXPECT_TRUE((obj = &res->connectors[j]) != NULL);
			// test all properties
			for (m = 0; m < obj->props->count_props; m++) {
				disp_gtest_dbg("connector%d property%d has %d blobs properties", j, m, obj->props_info[m]->count_blobs);
				for (n = 0; n < obj->props_info[m]->count_blobs; n++) {
					blob_id = obj->props_info[m]->blob_ids[n];
					EXPECT_TRUE((blobptr = drmModeGetPropertyBlob(fd, blob_id)) != NULL);
					drmModeFreePropertyBlob(blobptr);
				}
			}
		}
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeGetPropertyBlob_plane)
{
	disp_test_params_t params = {0};
	drmModePropertyBlobPtr blobptr = NULL;
	struct resources *res;
	struct plane *obj;
	int32_t i, j, m, n;
	int32_t fd;
	uint32_t blob_id;

	disp_gtest_info("------- Test case DispDrmTest drmModeGetPropertyBlob_plane -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
						res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		EXPECT_EQ(res->count_crtcs, MAX_IDU_NUM);
		EXPECT_EQ(res->count_planes, MAX_IDU_PLANE_NUM);
		for (j = 0; j < res->count_planes; j++) {
			EXPECT_TRUE((obj = &res->planes[j]) != NULL);
			// test all properties
			for (m = 0; m < obj->props->count_props; m++) {
				disp_gtest_dbg("plane%d property%d has %d blobs properties", j, m, obj->props_info[m]->count_blobs);
				for (n = 0; n < obj->props_info[m]->count_blobs; n++) {
					blob_id = obj->props_info[m]->blob_ids[n];
					EXPECT_TRUE((blobptr = drmModeGetPropertyBlob(fd, blob_id)) != NULL);
					drmModeFreePropertyBlob(blobptr);
				}
			}
		}
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeGetPropertyBlob_invalid)
{
	disp_test_params_t params = {0};
	drmModePropertyBlobPtr blobptr = NULL;
	struct resources *res;
	struct crtc *crtc_obj;
	int32_t i, j, m, n;
	int32_t fd;
	uint32_t blob_id;

	disp_gtest_info("------- Test case DispDrmTest drmModeGetPropertyBlob_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
						res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		EXPECT_EQ(res->count_crtcs, MAX_IDU_NUM);
		EXPECT_EQ(res->count_planes, MAX_IDU_PLANE_NUM);
		// test for each crtc
		for (j = 0; j < res->count_crtcs; j++) {
			EXPECT_TRUE((crtc_obj = &res->crtcs[j]) != NULL);
			// test all properties
			for (m = 0; m < crtc_obj->props->count_props; m++) {
				for (n = 0; n < crtc_obj->props_info[m]->count_blobs; n++) {
					blob_id = crtc_obj->props_info[m]->blob_ids[n];
					EXPECT_TRUE((blobptr = drmModeGetPropertyBlob(-1, blob_id)) == NULL);
					EXPECT_TRUE((blobptr = drmModeGetPropertyBlob(-1, -1)) == NULL);
					EXPECT_TRUE((blobptr = drmModeGetPropertyBlob(fd, -1)) == NULL);
				}
			}
		}
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

// doublecheck
TEST_F(DispDrmTest, drm_property_type_is)
{
	disp_test_params_t params = {0};
	drmModePropertyBlobPtr blobptr = NULL;
	struct resources *res;
	struct crtc *crtc_obj;
	int32_t i, j, k, m;
	int32_t fd;
	uint32_t blob_id;

	disp_gtest_info("------- Test case DispDrmTest drm_property_type_is -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
						res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		EXPECT_EQ(res->count_crtcs, MAX_IDU_NUM);
		EXPECT_EQ(res->count_planes, MAX_IDU_PLANE_NUM);
		// test for each crtc
		for (j = 0; j < res->count_crtcs; j++) {
			EXPECT_TRUE((crtc_obj = &res->crtcs[j]) != NULL);
			// test all properties
			for (k = 0; k < crtc_obj->props->count_props; k++) {
				if (drm_property_type_is(crtc_obj->props_info[k], DRM_MODE_PROP_BLOB)) {
					for (m = 0; m < crtc_obj->props_info[k]->count_blobs; m++) {
						blob_id = crtc_obj->props_info[k]->blob_ids[m];
						EXPECT_TRUE((blobptr = drmModeGetPropertyBlob(fd, blob_id)) != NULL);
						if (blobptr) {
							drmModeFreePropertyBlob(blobptr);
						}
					}
				}
			}
		}
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeFormatModifierBlobIterNext)
{
	disp_test_params_t params = {0};
	drmModePropertyBlobPtr blobptr = NULL;
	drmModeFormatModifierIterator iter = {0};
	struct resources *res;
	struct crtc *crtc_obj;
	int32_t i, j, m, n;
	int32_t fd;
	uint32_t blob_id;
	int32_t blob_next_num = 0;

	disp_gtest_info("------- Test case DispDrmTest drmModeFormatModifierBlobIterNext -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
						res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		EXPECT_EQ(res->count_crtcs, MAX_IDU_NUM);
		EXPECT_EQ(res->count_planes, MAX_IDU_PLANE_NUM);
		// test for each crtc
		for (j = 0; j < res->count_crtcs; j++) {
			EXPECT_TRUE((crtc_obj = &res->crtcs[j]) != NULL);
			// test all properties
			for (m = 0; m < crtc_obj->props->count_props; m++) {
				for (n = 0; n < crtc_obj->props_info[m]->count_blobs; n++) {
					blob_id = crtc_obj->props_info[m]->blob_ids[n];
					EXPECT_TRUE((blobptr = drmModeGetPropertyBlob(fd, blob_id)) != NULL);
					if (blobptr == NULL) {
						return;
					}
					while (drmModeFormatModifierBlobIterNext(blobptr, &iter)) {
						blob_next_num++;
					}
					EXPECT_GE(blob_next_num, 0);
					drmModeFreePropertyBlob(blobptr);
				}
			}
		}
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeFormatModifierBlobIterNext_invalid)
{
	disp_test_params_t params = {0};
	drmModePropertyBlobPtr blobptr = NULL;
	drmModeFormatModifierIterator iter = {0};
	struct resources *res;
	struct crtc *crtc_obj;
	int32_t i, j, m, n;
	int32_t fd;
	uint32_t blob_id;
	int32_t blob_next_num = -1;

	disp_gtest_info("------- Test case DispDrmTest drmModeFormatModifierBlobIterNext_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
						res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		EXPECT_EQ(res->count_crtcs, MAX_IDU_NUM);
		EXPECT_EQ(res->count_planes, MAX_IDU_PLANE_NUM);
		// test for each crtc
		for (j = 0; j < res->count_crtcs; j++) {
			EXPECT_TRUE((crtc_obj = &res->crtcs[j]) != NULL);
			// test all properties
			for (m = 0; m < crtc_obj->props->count_props; m++) {
				for (n = 0; n < crtc_obj->props_info[m]->count_blobs; n++) {
					blob_id = crtc_obj->props_info[m]->blob_ids[n];
					EXPECT_TRUE((blobptr = drmModeGetPropertyBlob(fd, blob_id)) != NULL);
					if (blobptr == NULL) {
						return;
					}
					while (drmModeFormatModifierBlobIterNext(NULL, &iter)) {
						blob_next_num++;
					}
					while (drmModeFormatModifierBlobIterNext(NULL, NULL)) {
						blob_next_num++;
					}
					while (drmModeFormatModifierBlobIterNext(blobptr, NULL)) {
						blob_next_num++;
					}
					EXPECT_LT(blob_next_num, 0);
					drmModeFreePropertyBlob(blobptr);
				}
			}
		}
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeFreePropertyBlob)
{
	disp_test_params_t params = {0};
	drmModePropertyBlobPtr blobptr = NULL;
	struct resources *res;
	struct crtc *crtc_obj;
	int32_t i, j, m, n;
	int32_t fd;
	uint32_t blob_id;

	disp_gtest_info("------- Test case DispDrmTest drmModeFreePropertyBlob -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
						res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		EXPECT_EQ(res->count_crtcs, MAX_IDU_NUM);
		EXPECT_EQ(res->count_planes, MAX_IDU_PLANE_NUM);
		// test for each crtc
		for (j = 0; j < res->count_crtcs; j++) {
			EXPECT_TRUE((crtc_obj = &res->crtcs[j]) != NULL);
			// test all properties
			for (m = 0; m < crtc_obj->props->count_props; m++) {
				for (n = 0; n < crtc_obj->props_info[m]->count_blobs; n++) {
					blob_id = crtc_obj->props_info[m]->blob_ids[n];
					EXPECT_TRUE((blobptr = drmModeGetPropertyBlob(fd, blob_id)) != NULL);
					drmModeFreePropertyBlob(blobptr);
				}
			}
		}
		EXPECT_EQ(free_resources(res), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeFreePropertyBlob_invalid)
{
	disp_test_params_t params = {0};
	drmModePropertyBlobPtr blobptr = NULL;
	struct resources *res;
	struct crtc *crtc_obj;
	int32_t i, j, m, n;
	int32_t fd;
	uint32_t blob_id;

	disp_gtest_info("------- Test case DispDrmTest drmModeFreePropertyBlob_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
						res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		EXPECT_EQ(res->count_crtcs, MAX_IDU_NUM);
		EXPECT_EQ(res->count_planes, MAX_IDU_PLANE_NUM);
		// test for each crtc
		for (j = 0; j < res->count_crtcs; j++) {
			EXPECT_TRUE((crtc_obj = &res->crtcs[j]) != NULL);
			// test all properties
			for (m = 0; m < crtc_obj->props->count_props; m++) {
				for (n = 0; n < crtc_obj->props_info[m]->count_blobs; n++) {
					blob_id = crtc_obj->props_info[m]->blob_ids[n];
					EXPECT_TRUE((blobptr = drmModeGetPropertyBlob(fd, blob_id)) != NULL);
					drmModeFreePropertyBlob(blobptr);
					drmModeFreePropertyBlob(NULL);
				}
			}
		}
		EXPECT_EQ(free_resources(res), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeConnectorSetProperty)
{
	disp_test_params_t params = {0};
	struct resources *res;
	struct connector *obj;
	int32_t i, j, k, m;
	int32_t fd;
	uint32_t object_id;
	uint32_t property_id;

	disp_gtest_info("------- Test case DispDrmTest drmModeConnectorSetProperty -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
						res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		EXPECT_GT(res->count_connectors, 0);
		for (j = 0; j < res->count_connectors; j++) {
			EXPECT_TRUE((obj = &res->connectors[j]) != NULL);
			object_id = obj->connector->connector_id;
			// test all properties of each connector
			for (k = 0; k < obj->props->count_props; k++) {
				property_id = obj->props_info[k]->prop_id;
				/* the property has two cases, it is either enum or enum blob
				 */
				disp_gtest_dbg("property's name is %s.", obj->props_info[k]->name);
				disp_gtest_dbg("property's count_values is %d, count_enums is %d, "
								"count_blobs is %d.",
								obj->props_info[k]->count_values,
								obj->props_info[k]->count_enums,
								obj->props_info[k]->count_blobs);
				for (m = 0; m < obj->props_info[k]->count_values; m++) {
					if (obj->props_info[k]->flags & DRM_MODE_PROP_IMMUTABLE) {
						EXPECT_LT(drmModeConnectorSetProperty(fd, object_id, property_id,
									obj->props_info[k]->values[m]), 0);
					} else if (obj->props_info[k]->flags & DRM_MODE_PROP_BITMASK) {
						EXPECT_EQ(drmModeConnectorSetProperty(fd, object_id, property_id,
								obj->props_info[k]->enums[m].value), 0);
					} else {
						EXPECT_EQ(drmModeConnectorSetProperty(fd, object_id, property_id,
									obj->props_info[k]->values[m]), 0);
					}
				}
			}
		}
		EXPECT_EQ(free_resources(res), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmCheckModesettingSupported)
{
	disp_test_params_t params = {0};
	int32_t i;

	disp_gtest_info("------- Test case DispDrmTest drmCheckModesettingSupported -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++){
		EXPECT_LT(drmCheckModesettingSupported("pci:0001:01:02.3"), 0);
	}
}

TEST_F(DispDrmTest, drmCheckModesettingSupported_invalid)
{
	disp_test_params_t params = {0};
	int32_t i;

	disp_gtest_info("------- Test case DispDrmTest drmCheckModesettingSupported_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++){
		EXPECT_LT(drmCheckModesettingSupported("error_busid"), 0);
	}
}

TEST_F(DispDrmTest, drmModeCrtcGetGamma)
{
	disp_test_params_t params = {0};
	drmModeRes *res;
	int32_t i, j;
	int32_t fd;
	uint32_t crtc_id;
	uint16_t red[GAMMA_SIZE];
	uint16_t green[GAMMA_SIZE];
	uint16_t blue[GAMMA_SIZE];

	disp_gtest_info("------- Test case DispDrmTest idu_drm_drmModeGetCrtc -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		res = drmModeGetResources(fd);
		for (j = 0; j < res->count_crtcs; j++) {
			crtc_id = res->crtcs[j];
			EXPECT_EQ(drmModeCrtcGetGamma(fd, crtc_id, GAMMA_SIZE, red, green, blue), 0);
		}
		drmModeFreeResources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeCrtcGetGamma_invalid)
{
	disp_test_params_t params = {0};
	drmModeRes *res;
	int32_t i, j;
	int32_t fd;
	uint32_t crtc_id;
	uint16_t red[GAMMA_SIZE];
	uint16_t green[GAMMA_SIZE];
	uint16_t blue[GAMMA_SIZE];

	disp_gtest_info("------- Test case DispDrmTest drmModeCrtcGetGamma_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		res = drmModeGetResources(fd);
		for (j = 0; j < res->count_crtcs; j++) {
			crtc_id = res->crtcs[j];
			EXPECT_LT(drmModeCrtcGetGamma(-1, crtc_id, GAMMA_SIZE, red, green, blue), 0);
			EXPECT_LT(drmModeCrtcGetGamma(fd, U32_MAX, GAMMA_SIZE, red, green, blue), 0);
			EXPECT_LT(drmModeCrtcGetGamma(fd, crtc_id, 0, red, green, blue), 0);
			EXPECT_LT(drmModeCrtcGetGamma(fd, crtc_id, GAMMA_SIZE, NULL, green, blue), 0);
		}
		drmModeFreeResources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeCrtcSetGamma)
{
	disp_test_params_t params = {0};
	drmModeRes *res;
	int32_t i, j, k;
	int32_t fd;
	uint32_t crtc_id;
	uint16_t red[GAMMA_SIZE];
	uint16_t green[GAMMA_SIZE];
	uint16_t blue[GAMMA_SIZE];

	disp_gtest_info("------- Test case DispDrmTest drmModeCrtcSetGamma -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		res = drmModeGetResources(fd);
		for (j = 0; j < res->count_crtcs; j++) {
			crtc_id = res->crtcs[j];
			for (k = 0; k < GAMMA_SIZE; k++) {
				red[k] = k;
				green[k] = k;
				blue[k] = k;
			}
			EXPECT_EQ(drmModeCrtcSetGamma(fd, crtc_id, GAMMA_SIZE, red, green, blue), 0);
		}
		drmModeFreeResources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeCrtcSetGamma_invalid)
{
	disp_test_params_t params = {0};
	drmModeRes *res;
	int32_t i, j, k;
	int32_t fd;
	uint32_t crtc_id;
	uint16_t red[GAMMA_SIZE];
	uint16_t green[GAMMA_SIZE];
	uint16_t blue[GAMMA_SIZE];

	disp_gtest_info("------- Test case DispDrmTest drmModeCrtcSetGamma_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		res = drmModeGetResources(fd);
		for (j = 0; j < res->count_crtcs; j++) {
			crtc_id = res->crtcs[j];
			for (k = 0; k < GAMMA_SIZE; k++) {
				red[k] = k;
				green[k] = k;
				blue[k] = k;
			}
			EXPECT_LT(drmModeCrtcSetGamma(-1, crtc_id, GAMMA_SIZE, red, green, blue), 0);
			EXPECT_LT(drmModeCrtcSetGamma(fd, U32_MAX, GAMMA_SIZE, red, green, blue), 0);
			EXPECT_LT(drmModeCrtcSetGamma(fd, crtc_id, 0, red, green, blue), 0);
			EXPECT_LT(drmModeCrtcSetGamma(fd, crtc_id, GAMMA_SIZE, NULL, green, blue), 0);
		}
		drmModeFreeResources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmHandleEvent)
{
	disp_test_params_t params = {0};
	drmVBlank vbl;
	drmEventContext evctx;
	struct vbl_info handler_info;
	struct timeval timeout;
	fd_set fds;
	int32_t i;
	int32_t fd;
	int32_t ret;

	disp_gtest_info("------- Test case DispDrmTest drmHandleEvent -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		vbl.request.type = (drmVBlankSeqType)(DRM_VBLANK_RELATIVE | DRM_VBLANK_SECONDARY);
		vbl.request.sequence = 0;
		EXPECT_LT(ret = drmWaitVBlank(fd, &vbl), 0);
		if (ret != 0) {
			disp_gtest_err("drmWaitVBlank (relative) failed ret: %d", ret);
			EXPECT_EQ(drmClose(fd), 0);
			return;
		}
		disp_gtest_info("starting count: %d", vbl.request.sequence);
		handler_info.vbl_count = 0;
		gettimeofday(&handler_info.start, NULL);

		/* Queue an event for frame + 1 */
		vbl.request.type = (drmVBlankSeqType)(DRM_VBLANK_RELATIVE | DRM_VBLANK_EVENT | DRM_VBLANK_SECONDARY);
		vbl.request.sequence = 1;
		vbl.request.signal = (unsigned long)&handler_info;
		EXPECT_EQ(ret = drmWaitVBlank(fd, &vbl), 0);
		if (ret != 0) {
			printf("drmWaitVBlank (relative, event) failed ret: %i\n", ret);
			EXPECT_EQ(drmClose(fd), 0);
			return;
		}

		/* Set up our event handler */
		memset(&evctx, 0, sizeof evctx);
		evctx.version = DRM_EVENT_CONTEXT_VERSION;
		evctx.vblank_handler = vblank_handler;
		evctx.page_flip_handler = NULL;

		/* Poll for events */
		while (1) {
			timeout.tv_sec = 3;
			timeout.tv_usec = 0;

			FD_ZERO(&fds);
			FD_SET(0, &fds);
			FD_SET(fd, &fds);
			EXPECT_GT(ret = select(fd + 1, &fds, NULL, NULL, &timeout), 0);

			if (ret <= 0) {
				disp_gtest_err("select timed out or error (ret %d)\n",
					ret);
				continue;
			} else if (FD_ISSET(0, &fds)) {
				break;
			}

			EXPECT_EQ(ret = drmHandleEvent(fd, &evctx), 0);
			if (ret != 0) {
				disp_gtest_err("drmHandleEvent failed: %i\n", ret);
				return;
			}
		}
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmHandleEvent_invalid)
{
	disp_test_params_t params = {0};
	drmVBlank vbl;
	drmEventContext evctx;
	struct vbl_info handler_info;
	struct timeval timeout;
	fd_set fds;
	int32_t i;
	int32_t fd;
	int32_t ret;

	disp_gtest_info("------- Test case DispDrmTest drmHandleEvent_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		vbl.request.type = (drmVBlankSeqType)(DRM_VBLANK_RELATIVE | DRM_VBLANK_SECONDARY);
		vbl.request.sequence = 0;
		EXPECT_LT(ret = drmWaitVBlank(fd, &vbl), 0);
		if (ret != 0) {
			disp_gtest_err("drmWaitVBlank (relative) failed ret: %d", ret);
			EXPECT_EQ(drmClose(fd), 0);
			return;
		}
		disp_gtest_info("starting count: %d", vbl.request.sequence);
		handler_info.vbl_count = 0;
		gettimeofday(&handler_info.start, NULL);

		/* Queue an event for frame + 1 */
		vbl.request.type = (drmVBlankSeqType)(DRM_VBLANK_RELATIVE | DRM_VBLANK_EVENT | DRM_VBLANK_SECONDARY);
		vbl.request.sequence = 1;
		vbl.request.signal = (unsigned long)&handler_info;
		EXPECT_EQ(ret = drmWaitVBlank(fd, &vbl), 0);
		if (ret != 0) {
			printf("drmWaitVBlank (relative, event) failed ret: %i\n", ret);
			EXPECT_EQ(drmClose(fd), 0);
			return;
		}

		/* Set up our event handler */
		memset(&evctx, 0, sizeof evctx);
		evctx.version = DRM_EVENT_CONTEXT_VERSION;
		evctx.vblank_handler = vblank_handler;
		evctx.page_flip_handler = NULL;

		/* Poll for events */
		while (1) {
			timeout.tv_sec = 3;
			timeout.tv_usec = 0;

			FD_ZERO(&fds);
			FD_SET(0, &fds);
			FD_SET(fd, &fds);
			EXPECT_GT(ret = select(fd + 1, &fds, NULL, NULL, &timeout), 0);

			if (ret <= 0) {
				disp_gtest_err("select timed out or error (ret %d)\n",
					ret);
				continue;
			} else if (FD_ISSET(0, &fds)) {
				break;
			}

			EXPECT_EQ(ret = drmHandleEvent(fd, &evctx), 0);
			if (ret != 0) {
				disp_gtest_err("drmHandleEvent failed: %i\n", ret);
				return;
			}
		}
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeGetPlane)
{
	disp_test_params_t params = {0};
	drmModePlane *plane;
	struct resources *res;
	uint32_t plane_id;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeGetPlane -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		EXPECT_GT(res->count_planes, 0);
		if (res->count_planes == 0) {
			free_resources(res);
			EXPECT_EQ(drmClose(fd), 0);
			FAIL() << "Test failed because the count_planes is 0.";
			return;
		}
		for (j = 0; j < res->count_planes; j++) {
			plane_id = res->planes[j].plane->plane_id;
			EXPECT_TRUE((plane = drmModeGetPlane(fd, plane_id)) != NULL);
			drmModeFreePlane(plane);
		}
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeGetPlane_invalid)
{
	disp_test_params_t params = {0};
	drmModePlane *plane;
	struct resources *res;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeGetPlane_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		EXPECT_GT(res->count_planes, 0);
		if (res->count_planes == 0) {
			free_resources(res);
			EXPECT_EQ(drmClose(fd), 0);
			FAIL() << "Test failed because the count_planes is 0.";
		}
		for (j = 0; j < res->count_planes; j++) {
			EXPECT_TRUE((plane = drmModeGetPlane(fd, U32_MAX)) == NULL);
		}
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeFreePlane)
{
	disp_test_params_t params = {0};
	drmModePlane *plane;
	struct resources *res;
	uint32_t plane_id;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeFreePlane -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		EXPECT_GT(res->count_planes, 0);
		if (res->count_planes == 0) {
			free_resources(res);
			EXPECT_EQ(drmClose(fd), 0);
			FAIL() << "Test failed because the count_planes is 0.";
		}
		for (j = 0; j < res->count_planes; j++) {
			plane_id = res->planes[j].plane->plane_id;
			EXPECT_TRUE((plane = drmModeGetPlane(fd, plane_id)) != NULL);
			drmModeFreePlane(plane);
		}
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeFreePlane_invalid)
{
	disp_test_params_t params = {0};
	drmModePlane *plane;
	struct resources *res;
	uint32_t plane_id;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeFreePlane_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		EXPECT_GT(res->count_planes, 0);
		if (res->count_planes == 0) {
			free_resources(res);
			EXPECT_EQ(drmClose(fd), 0);
			FAIL() << "Test failed because the count_planes is 0.";
		}
		for (j = 0; j < res->count_planes; j++) {
			plane_id = res->planes[j].plane->plane_id;
			EXPECT_TRUE((plane = drmModeGetPlane(fd, plane_id)) != NULL);
			drmModeFreePlane(NULL);
			drmModeFreePlane(plane);
		}
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeGetPlaneResources)
{
	disp_test_params_t params = {0};
	drmModePlaneResPtr plane_res;
	int32_t fd;
	int32_t i;

	disp_gtest_info("------- Test case DispDrmTest drmModeGetPlaneResources -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((plane_res = drmModeGetPlaneResources(fd)) != NULL);
		drmModeFreePlaneResources(plane_res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeGetPlaneResources_invalid)
{
	disp_test_params_t params = {0};
	drmModePlaneResPtr plane_res;
	int32_t fd;
	int32_t i;

	disp_gtest_info("------- Test case DispDrmTest drmModeGetPlaneResources_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((plane_res = drmModeGetPlaneResources(-1)) == NULL);
		drmModeFreePlaneResources(plane_res);
		EXPECT_EQ(drmClose((int32_t)fd), 0);
		EXPECT_TRUE((plane_res = drmModeGetPlaneResources(-1)) == NULL);
		drmModeFreePlaneResources(plane_res);
	}
}

TEST_F(DispDrmTest, drmModeFreePlaneResources)
{
	disp_test_params_t params = {0};
	drmModePlaneResPtr plane_res;
	int32_t fd;
	int32_t i;

	disp_gtest_info("------- Test case DispDrmTest drmModeFreePlaneResources -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((plane_res = drmModeGetPlaneResources(fd)) != NULL);
		drmModeFreePlaneResources(plane_res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeFreePlaneResources_invalid)
{
	disp_test_params_t params = {0};
	drmModePlaneResPtr plane_res;
	int32_t fd;
	int32_t i;

	disp_gtest_info("------- Test case DispDrmTest drmModeFreePlaneResources_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((plane_res = drmModeGetPlaneResources(fd)) != NULL);
		drmModeFreePlaneResources(NULL);
		EXPECT_EQ(drmClose(fd), 0);
		drmModeFreePlaneResources(plane_res);
	}
}

TEST_F(DispDrmTest, drmModeObjectGetProperties_crtc)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeCrtcPtr crtc;
	drmModeObjectProperties *props;
	uint32_t crtcid;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeObjectGetProperties_crtc -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_crtcs; j++) {
			EXPECT_TRUE((crtc = drmModeGetCrtc(fd, resources->crtcs[j])) != NULL);
			crtcid = crtc->crtc_id;
			EXPECT_TRUE((props = drmModeObjectGetProperties(fd, crtcid,
						DRM_MODE_OBJECT_CRTC)) != NULL);
			drmModeFreeObjectProperties(props);
			drmModeFreeCrtc(crtc);
		}
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeObjectGetProperties_crtc_invalid)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeCrtcPtr crtc;
	drmModeObjectProperties *props;
	uint32_t crtcid;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeObjectGetProperties_crtc_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_crtcs; j++) {
			EXPECT_TRUE((crtc = drmModeGetCrtc(fd, resources->crtcs[j])) != NULL);
			crtcid = crtc->crtc_id;
			EXPECT_TRUE((props = drmModeObjectGetProperties(-1, crtcid,
						DRM_MODE_OBJECT_CRTC)) == NULL);
			EXPECT_TRUE((props = drmModeObjectGetProperties(fd, U32_MAX,
						DRM_MODE_OBJECT_CRTC)) == NULL);
			EXPECT_TRUE((props = drmModeObjectGetProperties(fd, crtcid,
						U32_MAX)) == NULL);
			drmModeFreeCrtc(crtc);
		}
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeObjectGetProperties_connector)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeConnector *connector;
	drmModeObjectProperties *props;
	uint32_t connectorid;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeObjectGetProperties_connector -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_connectors; j++) {
			EXPECT_TRUE((connector = drmModeGetConnector(fd, resources->connectors[j])) != NULL);
			connectorid = connector->connector_id;
			EXPECT_TRUE((props = drmModeObjectGetProperties(fd, connectorid,
						DRM_MODE_OBJECT_CONNECTOR)) != NULL);
			drmModeFreeObjectProperties(props);
			drmModeFreeConnector(connector);
		}
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeObjectGetProperties_connector_invalid)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeConnector *connector;
	drmModeObjectProperties *props;
	uint32_t connectorid;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeObjectGetProperties_connector_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_connectors; j++) {
			EXPECT_TRUE((connector = drmModeGetConnector(fd, resources->connectors[j])) != NULL);
			connectorid = connector->connector_id;
			EXPECT_TRUE((props = drmModeObjectGetProperties(-1, connectorid,
						DRM_MODE_OBJECT_CONNECTOR)) == NULL);
			EXPECT_TRUE((props = drmModeObjectGetProperties(fd, U32_MAX,
						DRM_MODE_OBJECT_CONNECTOR)) == NULL);
			EXPECT_TRUE((props = drmModeObjectGetProperties(fd, U32_MAX,
						U32_MAX)) == NULL);
			drmModeFreeConnector(connector);
		}
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeObjectGetProperties_fb)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeFBPtr fb;
	drmModeObjectProperties *props;
	uint32_t fbid;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeObjectGetProperties_fb -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_fbs; j++) {
			EXPECT_TRUE((fb = drmModeGetFB(fd, resources->fbs[j])) != NULL);
			fbid = fb->fb_id;
			EXPECT_TRUE((props = drmModeObjectGetProperties(fd, fbid,
						DRM_MODE_OBJECT_FB)) != NULL);
			drmModeFreeObjectProperties(props);
			drmModeFreeFB(fb);
		}
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeObjectGetProperties_fb_invalid)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeFBPtr fb;
	drmModeObjectProperties *props;
	uint32_t fbid;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeObjectGetProperties_fb_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_fbs; j++) {
			EXPECT_TRUE((fb = drmModeGetFB(fd, resources->fbs[j])) != NULL);
			fbid = fb->fb_id;
			EXPECT_TRUE((props = drmModeObjectGetProperties(-1, fbid,
						DRM_MODE_OBJECT_FB)) == NULL);
			EXPECT_TRUE((props = drmModeObjectGetProperties(fd, U32_MAX,
						DRM_MODE_OBJECT_FB)) == NULL);
			EXPECT_TRUE((props = drmModeObjectGetProperties(fd, fbid,
						U32_MAX)) == NULL);
			drmModeFreeFB(fb);
		}
		drmModeFreeResources(resources);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeObjectGetProperties_encoder)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeEncoderPtr encoder;
	drmModeObjectProperties *props;
	uint32_t encoderid;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeObjectGetProperties_encoder -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_encoders; j++) {
			EXPECT_TRUE((encoder = drmModeGetEncoder(fd, resources->encoders[j])) != NULL);
			encoderid = encoder->encoder_id;
			EXPECT_TRUE((props = drmModeObjectGetProperties(fd, encoderid,
						DRM_MODE_OBJECT_ENCODER)) == NULL);
			if (props == NULL) {
				disp_gtest_err("when cycle%d, get encoder(id %d) property fail", j, encoderid);
			}
			drmModeFreeEncoder(encoder);
		}
		drmModeFreeResources(resources);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeObjectGetProperties_encoder_invalid)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeEncoderPtr encoder;
	drmModeObjectProperties *props;
	uint32_t encoderid;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeObjectGetProperties_encoder_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_encoders; j++) {
			EXPECT_TRUE((encoder = drmModeGetEncoder(fd, resources->encoders[j])) != NULL);
			encoderid = encoder->encoder_id;
			EXPECT_TRUE((props = drmModeObjectGetProperties(-1, encoderid,
						DRM_MODE_OBJECT_ENCODER)) == NULL);
			EXPECT_TRUE((props = drmModeObjectGetProperties(fd, U32_MAX,
						DRM_MODE_OBJECT_ENCODER)) == NULL);
			EXPECT_TRUE((props = drmModeObjectGetProperties(fd, encoderid,
						U32_MAX)) == NULL);
			drmModeFreeEncoder(encoder);
		}
		drmModeFreeResources(resources);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeFreeObjectProperties)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeConnector *connector;
	drmModeObjectProperties *props;
	uint32_t connectorid;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeFreeObjectProperties -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_connectors; j++) {
			EXPECT_TRUE((connector = drmModeGetConnector(fd, resources->connectors[j])) != NULL);
			connectorid = connector->connector_id;
			EXPECT_TRUE((props = drmModeObjectGetProperties(fd, connectorid,
						DRM_MODE_OBJECT_CONNECTOR)) != NULL);
			drmModeFreeObjectProperties(props);
			drmModeFreeConnector(connector);
		}
		drmModeFreeResources(resources);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeFreeObjectProperties_invalid)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeConnector *connector;
	drmModeObjectProperties *props;
	uint32_t connectorid;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeFreeObjectProperties_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_connectors; j++) {
			EXPECT_TRUE((connector = drmModeGetConnector(fd, resources->connectors[j])) != NULL);
			connectorid = connector->connector_id;
			EXPECT_TRUE((props = drmModeObjectGetProperties(fd, connectorid,
						DRM_MODE_OBJECT_CONNECTOR)) != NULL);

			drmModeFreeObjectProperties(NULL);
			props->props = NULL;
			drmModeFreeObjectProperties(NULL); /* will not free  props->props */
			props->prop_values = NULL;
			drmModeFreeObjectProperties(props);  /* will not free  props->prop_values */
			// drmModeFreeObjectProperties(props_b);
			drmModeFreeConnector(connector);
		}
		drmModeFreeResources(resources);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeObjectSetProperty)
{
	disp_test_params_t params = {0};
	struct crtc *crtc_obj;
	struct plane *plane_obj;
	struct connector *connector_obj;
	struct resources *res;
	int32_t i, j, k, m;
	int32_t ret;
	int32_t fd;
	uint32_t object_id;
	uint32_t property_id;
	uint64_t rotation_value;

	disp_gtest_info("------- Test case DispDrmTest drmModeObjectSetProperty_crtc -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
			res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		EXPECT_EQ(res->count_crtcs, MAX_IDU_NUM);
		EXPECT_EQ(res->count_planes, MAX_IDU_PLANE_NUM);
		EXPECT_EQ(drmSetClientCap(fd, DRM_CLIENT_CAP_ATOMIC, 1), 0);
		// test for each crtc
		for (j = 0; j < res->count_crtcs; j++) {
			EXPECT_TRUE((crtc_obj = &res->crtcs[j]) != NULL);
			object_id = crtc_obj->crtc->crtc_id;
			// test all properties of each crtc
			for (k = 0; k < crtc_obj->props->count_props; k++) {
				property_id = crtc_obj->props_info[k]->prop_id;
				/* the property has two cases, it is either enum or enum blob
				 */
				disp_gtest_dbg("property's name is %s.", crtc_obj->props_info[k]->name);
				disp_gtest_dbg("property's count_values is %d, count_enums is %d, "
								"count_blobs is %d.",
								crtc_obj->props_info[k]->count_values,
								crtc_obj->props_info[k]->count_enums,
								crtc_obj->props_info[k]->count_blobs);
				for (m = 0; m < crtc_obj->props_info[k]->count_values; m++) {
					/*
					 * one add with 1 commit.
					 */
					if (crtc_obj->props_info[k]->flags & DRM_MODE_PROP_IMMUTABLE) {
						EXPECT_LT(ret = drmModeObjectSetProperty(fd, object_id,
									DRM_MODE_OBJECT_CRTC, property_id,
								crtc_obj->props_info[k]->values[m]), 0);
						if (ret >= 0) {
							disp_gtest_dbg("property's name is %s.", crtc_obj->props_info[k]->name);
						}
					} else if (crtc_obj->props_info[k]->flags & DRM_MODE_PROP_BITMASK) {
						EXPECT_EQ(ret = drmModeObjectSetProperty(fd, object_id,
									DRM_MODE_OBJECT_CRTC, property_id,
								crtc_obj->props_info[k]->enums[m].value), 0);
					} else {
						EXPECT_EQ(ret = drmModeObjectSetProperty(fd, object_id,
									DRM_MODE_OBJECT_CRTC, property_id,
								crtc_obj->props_info[k]->values[m]), 0);
						if (ret != 0) {
							disp_gtest_err("property's name is %s, flags is 0x%x, value is %d, property_id is %d.",
							crtc_obj->props_info[k]->name, crtc_obj->props_info[k]->flags, crtc_obj->props_info[k]->values[m], property_id);
						}
					}
				}
			}
		}

		// test for each plane
		for (j = 0; j < res->count_planes; j++) {
			EXPECT_TRUE((plane_obj = &res->planes[j]) != NULL);
			object_id = plane_obj->plane->plane_id;
			// test all properties of each crtc
			for (k = 0; k < plane_obj->props->count_props; k++) {
				property_id = plane_obj->props_info[k]->prop_id;
				/* the property has two cases, it is either enum or enum blob
				 */
				disp_gtest_dbg("property's name is %s.", plane_obj->props_info[k]->name);
				disp_gtest_dbg("property's count_values is %d, count_enums is %d, "
								"count_blobs is %d.",
								plane_obj->props_info[k]->count_values,
								plane_obj->props_info[k]->count_enums,
								plane_obj->props_info[k]->count_blobs);
				// maybe is DRM_MODE_PROP_BITMASK, DRM_MODE_PROP_ENUM property
				for (m = 0; m < plane_obj->props_info[k]->count_values; m++) {
					/*
					 * one add with 1 commit.
					 */
					if (plane_obj->props_info[k]->flags & DRM_MODE_PROP_IMMUTABLE) {
						EXPECT_EQ(ret = drmModeObjectSetProperty(fd, object_id,
									DRM_MODE_OBJECT_PLANE, property_id,
								plane_obj->props_info[k]->values[m]), -EINVAL);
						if (ret != -EINVAL) {
							disp_gtest_dbg("property's name is %s.", plane_obj->props_info[k]->name);
						}
					} else if (plane_obj->props_info[k]->flags & DRM_MODE_PROP_BITMASK) {
						if (strcmp(plane_obj->props_info[k]->enums[m].name, "rotation") == 0) {
#define rotation_type_get_value(type, value)	\
	if ((type) == __builtin_ffs(DRM_MODE_ROTATE_0)) {	\
		value = DRM_MODE_ROTATE_0;	\
	} else if ((type) == __builtin_ffs(DRM_MODE_REFLECT_X)) {	\
		value = DRM_MODE_REFLECT_X;	\
	} else if ((type) == __builtin_ffs(DRM_MODE_REFLECT_Y)) {	\
		value = DRM_MODE_REFLECT_Y;	\
	}
							rotation_type_get_value(plane_obj->props_info[k]->enums[m].value, rotation_value);
							EXPECT_EQ(ret = drmModeObjectSetProperty(fd, object_id,
									DRM_MODE_OBJECT_PLANE, property_id,
								rotation_value), 0);
#undef rotation_type_get_value
						}
					} else {
						EXPECT_EQ(ret = drmModeObjectSetProperty(fd, object_id,
									DRM_MODE_OBJECT_PLANE, property_id,
								plane_obj->props_info[k]->values[m]), 0);
						if (ret != 0) {
							disp_gtest_dbg("property's name is %s, flags is 0x%x.",
							plane_obj->props_info[k]->name, plane_obj->props_info[k]->flags);
						}
					}
				}
			}
		}

		// test for each connector
		for (j = 0; j < res->count_connectors; j++) {
			EXPECT_TRUE((connector_obj = &res->connectors[j]) != NULL);
			object_id = connector_obj->connector->connector_id;
			// test all properties of each crtc
			for (k = 0; k < connector_obj->props->count_props; k++) {
				property_id = connector_obj->props_info[k]->prop_id;
				/* the property has two cases, it is either enum or enum blob
				 */
				disp_gtest_dbg("property's name is %s.", connector_obj->props_info[k]->name);
				disp_gtest_dbg("property's count_values is %d, count_enums is %d, "
								"count_blobs is %d.",
								connector_obj->props_info[k]->count_values,
								connector_obj->props_info[k]->count_enums,
								connector_obj->props_info[k]->count_blobs);
				for (m = 0; m < connector_obj->props_info[k]->count_values; m++) {
					/*
					 * one add with 1 commit.
					 */
					if (connector_obj->props_info[k]->flags & DRM_MODE_PROP_IMMUTABLE) {
						EXPECT_EQ(ret = drmModeObjectSetProperty(fd, object_id,
									DRM_MODE_OBJECT_CONNECTOR, property_id,
								connector_obj->props_info[k]->values[m]), -EINVAL);
						if (ret != -EINVAL) {
							disp_gtest_dbg("property's name is %s.", connector_obj->props_info[k]->name);
						}
					} else if (connector_obj->props_info[k]->flags & DRM_MODE_PROP_BITMASK) {
						EXPECT_EQ(ret = drmModeObjectSetProperty(fd, object_id,
									DRM_MODE_OBJECT_CONNECTOR, property_id,
								connector_obj->props_info[k]->enums[m].value), 0);
					} else {
						EXPECT_EQ(drmModeObjectSetProperty(fd, object_id,
									DRM_MODE_OBJECT_CONNECTOR, property_id,
								connector_obj->props_info[k]->values[m]), 0);
					}
				}
			}
		}
		EXPECT_EQ(free_resources(res), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeObjectSetProperty_invalid)
{
	disp_test_params_t params = {0};
	drmModePropertyRes **props_info;
	struct crtc *crtc_obj;
	struct plane *plane_obj;
	struct connector *connector_obj;
	struct resources *res;
	int32_t i, j, k, m;
	int32_t fd;
	uint32_t object_id;
	uint32_t object_type;
	uint32_t property_id;
	uint32_t property_value;
	uint32_t cycle_num;

	disp_gtest_info("------- Test case DispDrmTest drmModeObjectSetProperty_crtc -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

#define test_exception_drmModeObjectSetProperty(fd, props_info, object_id, object_type, property_id, cycle_num, is_enums)	\
	for (m = 0; m < cycle_num; m++) {	\
		if (is_enums) {						\
			property_value = props_info[k]->enums[m].value;	\
		} else {						\
			property_value = props_info[k]->values[m];	\
		}							\
		EXPECT_LT(drmModeObjectSetProperty(-1, object_id,			\
						object_type, property_id,		\
					property_value), 0);		\
		EXPECT_LT(drmModeObjectSetProperty(fd, U32_MAX,		\
						object_type, property_id,	\
					property_value), 0);			\
		EXPECT_LT(drmModeObjectSetProperty(fd, object_id,				\
						U32_MAX, property_id,				\
					property_value), 0);					\
		EXPECT_LT(drmModeObjectSetProperty(fd, object_id,				\
						object_type, U32_MAX,				\
					property_value), 0);					\
		EXPECT_LT(drmModeObjectSetProperty(fd, object_id,				\
						object_type, property_id,			\
					U32_MAX), 0);						\
	}

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
			res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		EXPECT_EQ(res->count_crtcs, MAX_IDU_NUM);
		EXPECT_EQ(res->count_planes, MAX_IDU_PLANE_NUM);
		EXPECT_EQ(drmSetClientCap(fd, DRM_CLIENT_CAP_ATOMIC, 1), 0);
		// test for each crtc
		for (j = 0; j < res->count_crtcs; j++) {
			EXPECT_TRUE((crtc_obj = &res->crtcs[j]) != NULL);
			object_id = crtc_obj->crtc->crtc_id;
			// test all properties of each crtc
			for (k = 0; k < crtc_obj->props->count_props; k++) {
				property_id = crtc_obj->props_info[k]->prop_id;
				// the property has two cases, it is either enum or enum blob
				disp_gtest_dbg("property's name is %s.", crtc_obj->props_info[k]->name);
				disp_gtest_dbg("property's count_values is %d, count_enums is %d, "
								"count_blobs is %d.",
								crtc_obj->props_info[k]->count_values,
								crtc_obj->props_info[k]->count_enums,
								crtc_obj->props_info[k]->count_blobs);
				props_info = crtc_obj->props_info;
				object_type = DRM_MODE_OBJECT_CRTC;
				cycle_num = crtc_obj->props_info[k]->count_values;
				test_exception_drmModeObjectSetProperty(fd, props_info, object_id,
					object_type, property_id, cycle_num, false);
				cycle_num = crtc_obj->props_info[k]->count_enums;
				test_exception_drmModeObjectSetProperty(fd, props_info, object_id,
					object_type, property_id, cycle_num, true);
			}
		}

		// test for each plane
		for (j = 0; j < res->count_planes; j++) {
			EXPECT_TRUE((plane_obj = &res->planes[j]) != NULL);
			object_id = plane_obj->plane->plane_id;
			// test all properties of each plane
			for (k = 0; k < plane_obj->props->count_props; k++) {
				property_id = plane_obj->props_info[k]->prop_id;
				// the property has two cases, it is either enum or enum blob
				disp_gtest_dbg("property's name is %s.", plane_obj->props_info[k]->name);
				disp_gtest_dbg("property's count_values is %d, count_enums is %d, "
								"count_blobs is %d.",
								plane_obj->props_info[k]->count_values,
								plane_obj->props_info[k]->count_enums,
								plane_obj->props_info[k]->count_blobs);
				props_info = plane_obj->props_info;
				object_type = DRM_MODE_OBJECT_CRTC;
				cycle_num = plane_obj->props_info[k]->count_values;
				test_exception_drmModeObjectSetProperty(fd, props_info, object_id,
					object_type, property_id, cycle_num, false);
				cycle_num = plane_obj->props_info[k]->count_enums;
				test_exception_drmModeObjectSetProperty(fd, props_info, object_id,
					object_type, property_id, cycle_num, true);
			}
		}

		// test for each connector
		for (j = 0; j < res->count_connectors; j++) {
			EXPECT_TRUE((connector_obj = &res->connectors[j]) != NULL);
			object_id = connector_obj->connector->connector_id;
			// test all properties of each connector
			for (k = 0; k < connector_obj->props->count_props; k++) {
				property_id = connector_obj->props_info[k]->prop_id;
				// the property has two cases, it is either enum or enum blob
				disp_gtest_dbg("property's name is %s.", connector_obj->props_info[k]->name);
				disp_gtest_dbg("property's count_values is %d, count_enums is %d, "
								"count_blobs is %d.",
								connector_obj->props_info[k]->count_values,
								connector_obj->props_info[k]->count_enums,
								connector_obj->props_info[k]->count_blobs);
				props_info = connector_obj->props_info;
				object_type = DRM_MODE_OBJECT_CRTC;
				cycle_num = connector_obj->props_info[k]->count_values;
				test_exception_drmModeObjectSetProperty(fd, props_info, object_id,
					object_type, property_id, cycle_num, false);
				cycle_num = connector_obj->props_info[k]->count_enums;
				test_exception_drmModeObjectSetProperty(fd, props_info, object_id,
					object_type, property_id, cycle_num, true);
			}
		}
		EXPECT_EQ(free_resources(res), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeGetEncoder)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeEncoderPtr encoder;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeGetEncoder -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_encoders; j++) {
			EXPECT_TRUE((encoder = drmModeGetEncoder(fd, resources->encoders[j])) != NULL);
			drmModeFreeEncoder(encoder);
		}
		drmModeFreeResources(resources);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeGetEncoder_invalid)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeEncoderPtr encoder;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeGetEncoder_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_encoders; j++) {
			EXPECT_TRUE((encoder = drmModeGetEncoder(-1, resources->encoders[j])) == NULL);
			EXPECT_TRUE((encoder = drmModeGetEncoder(fd, -1)) == NULL);
			drmModeFreeEncoder(encoder);
		}
		drmModeFreeResources(resources);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeFreeEncoder)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeEncoderPtr encoder;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeFreeEncoder -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_encoders; j++) {
			EXPECT_TRUE((encoder = drmModeGetEncoder(fd, resources->encoders[j])) != NULL);
			drmModeFreeEncoder(encoder);
		}
		drmModeFreeResources(resources);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeFreeEncoder_invalid)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeEncoderPtr encoder;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeFreeEncoder_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_encoders; j++) {
			EXPECT_TRUE((encoder = drmModeGetEncoder(fd, resources->encoders[j])) != NULL);
			drmModeFreeEncoder(NULL);
			drmModeFreeEncoder(encoder);
		}
		drmModeFreeResources(resources);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeFreeProperty)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeConnector *connector;
	drmModeObjectProperties *props;
	drmModePropertyPtr prop;
	uint32_t connectorid;
	int32_t i, j, k;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest drmModeFreeProperty -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
	for (i = 0; i < params.loop_cnt; i++) {
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get connector info
		for (j = 0; j < resources->count_connectors; j++) {
			EXPECT_TRUE((connector = drmModeGetConnector(fd, resources->connectors[j])) != NULL);
			connectorid = connector->connector_id;
			drmModeFreeConnector(connector);
			EXPECT_TRUE((props = drmModeObjectGetProperties(fd, connectorid,
						DRM_MODE_OBJECT_CONNECTOR)) != NULL);
			for (k = 0; k < props->count_props; k++) {
				EXPECT_TRUE((prop = drmModeGetProperty(fd, props->props[k])) != NULL);
				drmModeFreeProperty(prop);
			}
			drmModeFreeObjectProperties(props);
		}
		drmModeFreeResources(resources);
	}
	EXPECT_EQ(drmClose(fd), 0);
}

TEST_F(DispDrmTest, drmModeFreeProperty_invalid)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeConnector *connector;
	drmModeObjectProperties *props;
	drmModePropertyPtr prop;
	uint32_t connectorid;
	int32_t i, j, k;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest drmModeFreeProperty_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
	for (i = 0; i < params.loop_cnt; i++) {
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get connector info
		for (j = 0; j < resources->count_connectors; j++) {
			EXPECT_TRUE((connector = drmModeGetConnector(fd, resources->connectors[j])) != NULL);
			connectorid = connector->connector_id;
			drmModeFreeConnector(connector);
			EXPECT_TRUE((props = drmModeObjectGetProperties(fd, connectorid,
						DRM_MODE_OBJECT_CONNECTOR)) != NULL);
			for (k = 0; k < props->count_props; k++) {
				EXPECT_TRUE((prop = drmModeGetProperty(fd, props->props[k])) != NULL);
				prop->values = NULL;
				prop->enums = NULL;
				prop->blob_ids = NULL;
				drmModeFreeProperty(prop);
				// drmModeFreeProperty(prop_b); // double free or corruption (fasttop)
			}
			drmModeFreeObjectProperties(props);
		}
		drmModeFreeResources(resources);
	}
	EXPECT_EQ(drmClose(fd), 0);
}

TEST_F(DispDrmTest, drmModeFreeConnector)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeConnector *connector;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeFreeConnector -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_connectors; j++) {
			EXPECT_TRUE((connector = drmModeGetConnector(fd, resources->connectors[j])) != NULL);
			drmModeFreeConnector(connector);
		}
		drmModeFreeResources(resources);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeFreeConnector_invalid)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeConnector *connector;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeFreeConnector_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_connectors; j++) {
			EXPECT_TRUE((connector = drmModeGetConnector(fd, resources->connectors[j])) != NULL);
			connector->encoders = NULL;
			connector->prop_values = NULL;
			connector->props = NULL;
			connector->modes = NULL;
			drmModeFreeConnector(connector);
			// drmModeFreeConnector(connector_b);
		}
		drmModeFreeResources(resources);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeGetConnector)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeConnector *connector;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeGetConnector -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_connectors; j++) {
			EXPECT_TRUE((connector = drmModeGetConnector(fd, resources->connectors[j])) != NULL);
			drmModeFreeConnector(connector);
		}
		drmModeFreeResources(resources);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeGetConnector_invalid)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeConnector *connector;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeGetConnector_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_connectors; j++) {
			EXPECT_TRUE((connector = drmModeGetConnector(-1, resources->connectors[j])) == NULL);
			EXPECT_TRUE((connector = drmModeGetConnector(fd, -1)) == NULL);
		}
		drmModeFreeResources(resources);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeGetConnectorCurrent)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeConnector *connector;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeGetConnectorCurrent -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_connectors; j++) {
			EXPECT_TRUE((connector = drmModeGetConnectorCurrent(fd, resources->connectors[j])) != NULL);
			drmModeFreeConnector(connector);
		}
		drmModeFreeResources(resources);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeGetConnectorCurrent_invalid)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeConnector *connector;
	int32_t fd;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest drmModeGetConnectorCurrent_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_connectors; j++) {
			EXPECT_TRUE((connector = drmModeGetConnectorCurrent(-1, resources->connectors[j])) == NULL);
			EXPECT_TRUE((connector = drmModeGetConnectorCurrent(fd, -1)) == NULL);
		}
		drmModeFreeResources(resources);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeAttachMode)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeConnector *connector;
	drmModeModeInfo mode_info;
	uint32_t connectorid;
	int32_t fd;
	int32_t i, j, k;

	disp_gtest_info("------- Test case DispDrmTest drmModeAttachMode -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_connectors; j++) {
			EXPECT_TRUE((connector = drmModeGetConnector(fd, resources->connectors[j])) != NULL);
			connectorid = connector->connector_id;
			drmModeFreeConnector(connector);
			for (k = 0; k < connector->count_modes; k++) {
				mode_info = connector->modes[k];
				EXPECT_EQ(drmModeAttachMode(fd, connectorid, &mode_info), 0);
				EXPECT_EQ(drmModeDetachMode(fd, connectorid, &mode_info), 0);
			}
		}
		drmModeFreeResources(resources);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeAttachMode_invalid)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeConnector *connector;
	drmModeModeInfo mode_info;
	uint32_t connectorid;
	int32_t fd;
	int32_t i, j, k;

	disp_gtest_info("------- Test case DispDrmTest drmModeAttachMode_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_connectors; j++) {
			EXPECT_TRUE((connector = drmModeGetConnector(fd, resources->connectors[j])) != NULL);
			connectorid = connector->connector_id;
			drmModeFreeConnector(connector);
			for (k = 0; k < connector->count_modes; k++) {
				mode_info = connector->modes[k];
				EXPECT_LT(drmModeAttachMode(-1, connectorid, &mode_info), 0);
				// when connectorid is invalid, should return failure, but is correct now
				EXPECT_EQ(drmModeAttachMode(fd, -1, &mode_info), 0);
				// will cause Segmentation fault (core dumped)
				// because libdrm interface drmModeAttachMode memcpy mode_info directly, so comment it
				// EXPECT_EQ(drmModeAttachMode(fd, connectorid, NULL), 0);
			}
		}
		drmModeFreeResources(resources);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeDetachMode)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeConnector *connector;
	drmModeModeInfo mode_info;
	uint32_t connectorid;
	int32_t fd;
	int32_t i, j, k;

	disp_gtest_info("------- Test case DispDrmTest drmModeDetachMode -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_connectors; j++) {
			EXPECT_TRUE((connector = drmModeGetConnector(fd, resources->connectors[j])) != NULL);
			connectorid = connector->connector_id;
			drmModeFreeConnector(connector);
			for (k = 0; k < connector->count_modes; k++) {
				mode_info = connector->modes[k];
				EXPECT_EQ(drmModeAttachMode(fd, connectorid, &mode_info), 0);
				EXPECT_EQ(drmModeDetachMode(fd, connectorid, &mode_info), 0);
			}
		}
		drmModeFreeResources(resources);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeDetachMode_invalid)
{
	disp_test_params_t params = {0};
	drmModeRes *resources;
	drmModeConnector *connector;
	drmModeModeInfo mode_info;
	uint32_t connectorid;
	int32_t fd;
	int32_t i, j, k;

	disp_gtest_info("------- Test case DispDrmTest drmModeDetachMode_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		//1 get DRM device resources
		EXPECT_TRUE((resources = drmModeGetResources(fd)) != NULL);
		//2 get object info
		for (j = 0; j < resources->count_connectors; j++) {
			EXPECT_TRUE((connector = drmModeGetConnector(fd, resources->connectors[j])) != NULL);
			connectorid = connector->connector_id;
			drmModeFreeConnector(connector);
			for (k = 0; k < connector->count_modes; k++) {
				mode_info = connector->modes[k];
				EXPECT_EQ(drmModeAttachMode(fd, connectorid, &mode_info), 0);
				EXPECT_LT(drmModeDetachMode(-1, connectorid, &mode_info), 0);
				// when connectorid is invalid, should return failure, but is correct now
				EXPECT_EQ(drmModeDetachMode(fd, -1, &mode_info), 0);
				// will cause Segmentation fault (core dumped)
				// because libdrm interface drmModeAttachMode memcpy mode_info directly, so comment it
				// EXPECT_EQ(drmModeAttachMode(fd, connectorid, NULL), 0);
			}
		}
		drmModeFreeResources(resources);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeConnectorSetProperty_invalid)
{
	disp_test_params_t params = {0};
	struct resources *res;
	struct connector *obj;
	int32_t i, j, k, m;
	int32_t fd;
	uint32_t object_id;
	uint32_t property_id;

	disp_gtest_info("------- Test case DispDrmTest drmModeConnectorSetProperty_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
						res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		EXPECT_GT(res->count_connectors, 0);
		for (j = 0; j < res->count_connectors; j++) {
			EXPECT_TRUE((obj = &res->connectors[j]) != NULL);
			object_id = obj->connector->connector_id;
			// test all properties of each connector
			for (k = 0; k < obj->props->count_props; k++) {
				property_id = obj->props_info[k]->prop_id;
				/* the property has two cases, it is either enum or enum blob
				 */
				disp_gtest_dbg("property's name is %s.", obj->props_info[k]->name);
				disp_gtest_dbg("property's count_values is %d, count_enums is %d, "
								"count_blobs is %d.",
								obj->props_info[k]->count_values,
								obj->props_info[k]->count_enums,
								obj->props_info[k]->count_blobs);
				for (m = 0; m < obj->props_info[k]->count_values; m++) {
					EXPECT_LT(drmModeConnectorSetProperty(-1, object_id, property_id,
									obj->props_info[k]->values[m]), 0);
					EXPECT_LT(drmModeConnectorSetProperty(fd, U32_MAX, property_id,
									obj->props_info[k]->values[m]), 0);
					EXPECT_LT(drmModeConnectorSetProperty(fd, U32_MAX, U32_MAX,
									obj->props_info[k]->values[m]), 0);
					EXPECT_LT(drmModeConnectorSetProperty(fd, U32_MAX, property_id,
									U32_MAX), 0);
				}
			}
		}
		EXPECT_EQ(free_resources(res), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, drmModeGetProperty_invalid)
{
	disp_test_params_t params = {0};
	drmModeRes *_res;
	struct resources *res;
	int32_t i, j;
	int32_t fd;

	disp_gtest_info("------- Test case DispDrmTest drmModeGetProperty_invalid -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
	EXPECT_TRUE((res = (struct resources *)calloc(1, sizeof(*res))) != NULL);

	EXPECT_EQ(drmSetClientCap(fd, DRM_CLIENT_CAP_UNIVERSAL_PLANES, 1), 0);

	EXPECT_TRUE((_res = drmModeGetResources(fd)) != NULL);

	res->count_crtcs = _res->count_crtcs;
	res->count_encoders = _res->count_encoders;
	res->count_connectors = _res->count_connectors;
	res->count_fbs = _res->count_fbs;

	EXPECT_TRUE((res->crtcs = (struct crtc *)calloc(res->count_crtcs, sizeof(*res->crtcs))) != NULL);
	EXPECT_TRUE((res->encoders = (struct encoder *)calloc(res->count_encoders, sizeof(*res->encoders))) != NULL);
	EXPECT_TRUE((res->connectors = (struct connector *)calloc(res->count_connectors, sizeof(*res->connectors))) != NULL);
	EXPECT_TRUE((res->fbs = (struct fb *)calloc(res->count_fbs, sizeof(*res->fbs))) != NULL);

#define get_resource(_res, __res, type, Type)					\
	do {									\
		for (i = 0; i < (int)(_res)->count_##type##s; ++i) {	\
			uint32_t type##id = (__res)->type##s[i];			\
			(_res)->type##s[i].type =							\
				drmModeGet##Type(fd, type##id);			\
			if (!(_res)->type##s[i].type)						\
				fprintf(stderr, "could not get %s %i: %s\n",	\
					#type, type##id,							\
					strerror(errno));			\
		}								\
	} while (0)
	get_resource(res, _res, crtc, Crtc);
	get_resource(res, _res, connector, Connector);
#undef get_resource

	for (j = 0; j < params.loop_cnt; j++) {
		//1 get properties
#define get_properties(_res, type, Type)					\
		do {									\
			for (i = 0; i < (int)(_res)->count_##type##s; ++i) {	\
				struct type *obj = &res->type##s[i];			\
				unsigned int j;						\
				obj->props =						\
					drmModeObjectGetProperties(fd, obj->type->type##_id, \
								DRM_MODE_OBJECT_##Type); \
				if (!obj->props) {					\
					fprintf(stderr,					\
						"could not get %s %i properties: %s\n", \
						#type, obj->type->type##_id,		\
						strerror(errno));			\
					continue;					\
				}							\
				obj->props_info = (drmModePropertyRes **)calloc(obj->props->count_props,	\
							sizeof(*obj->props_info));	\
				if (!obj->props_info)					\
					continue;					\
				for (j = 0; j < obj->props->count_props; ++j) {		\
					obj->props_info[j] =				\
						drmModeGetProperty(fd, -1);		\
					EXPECT_TRUE(obj->props_info[j] == NULL);	\
					obj->props_info[j] =				\
						drmModeGetProperty(-1, obj->props->props[j]);	\
					EXPECT_TRUE(obj->props_info[j] == NULL);	\
				}							\
			}								\
		} while (0)
		get_properties(_res, crtc, CRTC);
		get_properties(_res, connector, CONNECTOR);
#undef get_properties

#define free_properties(_res, type)					\
		do {									\
			for (i = 0; i < (int)(_res)->count_##type##s; ++i) {	\
				unsigned int j;										\
				for (j = 0; j < res->type##s[i].props->count_props; ++j)\
					drmModeFreeProperty(res->type##s[i].props_info[j]);\
				free(res->type##s[i].props_info);			\
				drmModeFreeObjectProperties(res->type##s[i].props);	\
			}								\
		} while (0)
		free_properties(_res, connector);
		free_properties(_res, crtc);
#undef free_properties
	} // end of for
	free(res);
	drmModeFreeResources(_res);
	EXPECT_EQ(drmClose(fd), 0);
}

TEST_F(DispDrmTest, drmModeGetPropertyBlob)
{
	disp_test_params_t params = {0};
	drmModePropertyBlobPtr blobptr = NULL;
	struct resources *res;
	struct crtc *crtc_obj;
	struct plane *plane_obj;
	struct connector *connector_obj;
	int32_t i, j, m, n;
	int32_t fd;
	uint32_t blob_id;

	disp_gtest_info("------- Test case DispDrmTest drmModeGetPropertyBlob -----");
	memset(&params, 0x0, sizeof(disp_test_params_t));
	params.idu_id = 0;
	params.run_time = 10;
	params.loop_cnt = loop;

	for (i = 0; i < params.loop_cnt; i++) {
		EXPECT_GT(fd = drmOpen(DRV_NAME, NULL), 0);
		EXPECT_TRUE((res = get_resources(fd)) != NULL);
		disp_gtest_dbg("count_crtcs %d, count_encoders %d, count_connectors %d, " \
						"count_fbs %d, count_planes %d.", \
						res->count_crtcs, res->count_encoders, res->count_connectors, \
						res->count_fbs, res->count_planes);
		// drmModeGetPropertyBlob crtcs
		EXPECT_EQ(res->count_crtcs, MAX_IDU_NUM);
		for (j = 0; j < res->count_crtcs; j++) {
			EXPECT_TRUE((crtc_obj = &res->crtcs[j]) != NULL);
			// test all properties
			for (m = 0; m < crtc_obj->props->count_props; m++) {
				disp_gtest_dbg("crtc%d property%d has %d blobs properties", j, m, crtc_obj->props_info[m]->count_blobs);
				for (n = 0; n < crtc_obj->props_info[m]->count_blobs; n++) {
					blob_id = crtc_obj->props_info[m]->blob_ids[n];
					EXPECT_TRUE((blobptr = drmModeGetPropertyBlob(fd, blob_id)) != NULL);
					drmModeFreePropertyBlob(blobptr);
				}
			}
		}

		// drmModeGetPropertyBlob connectors
		for (j = 0; j < res->count_connectors; j++) {
			EXPECT_TRUE((connector_obj = &res->connectors[j]) != NULL);
			// test all properties
			for (m = 0; m < connector_obj->props->count_props; m++) {
				disp_gtest_dbg("connector%d property%d has %d blobs properties", j, m, connector_obj->props_info[m]->count_blobs);
				for (n = 0; n < connector_obj->props_info[m]->count_blobs; n++) {
					blob_id = connector_obj->props_info[m]->blob_ids[n];
					EXPECT_TRUE((blobptr = drmModeGetPropertyBlob(fd, blob_id)) != NULL);
					drmModeFreePropertyBlob(blobptr);
				}
			}
		}

		// drmModeGetPropertyBlob for planes
		EXPECT_EQ(res->count_planes, MAX_IDU_PLANE_NUM);
		for (j = 0; j < res->count_planes; j++) {
			EXPECT_TRUE((plane_obj = &res->planes[j]) != NULL);
			// test all properties
			for (m = 0; m < plane_obj->props->count_props; m++) {
				disp_gtest_dbg("plane%d property%d has %d blobs properties", j, m, plane_obj->props_info[m]->count_blobs);
				for (n = 0; n < plane_obj->props_info[m]->count_blobs; n++) {
					blob_id = plane_obj->props_info[m]->blob_ids[n];
					EXPECT_TRUE((blobptr = drmModeGetPropertyBlob(fd, blob_id)) != NULL);
					drmModeFreePropertyBlob(blobptr);
				}
			}
		}
		EXPECT_EQ(free_resources(res), 0);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, invalid_drmModeSetPlane_fb)
{
	disp_test_params_t params = {0};
	drmModePlane *plane;
	struct resources *res;
	struct plane_arg plane_arg[2];
	uint32_t plane_id;
	uint32_t count = 0;
	int32_t width = 1920;
	int32_t height = 1080;
	int32_t fd;
	int32_t x, y;
	int32_t ret;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest invalid_drmModeSetPlane_fb -----\n");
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
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_NV12, width, height,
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
					0, x, y, width, height, 0 << 16,
					0 << 16, width << 16, height << 16), 0);
		bo_fb_destroy(fd, plane_arg, count);
		count = 0;
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}


TEST_F(DispDrmTest, invalid_drmModeSetPlane_plane_id)
{
	disp_test_params_t params = {0};
	drmModePlane *plane;
	struct resources *res;
	struct plane_arg plane_arg[2];
	uint32_t plane_id;
	uint32_t count = 0;
	int32_t width = 1920;
	int32_t height = 1080;
	int32_t fd;
	int32_t x, y;
	int32_t ret;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest invalid_drmModeSetPlane_plane_id -----\n");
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
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_NV12, width, height,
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
		EXPECT_LT(ret = drmModeSetPlane(fd, U32_MAX, plane->crtc_id, plane_arg[count].fb_id,
					0, x, y, width, height, 0 << 16,
					0 << 16, width << 16, height << 16), 0);
		bo_fb_destroy(fd, plane_arg, count);
		count = 0;
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, invalid_drmModeSetPlane_crtc_id)
{
	disp_test_params_t params = {0};
	drmModePlane *plane;
	struct resources *res;
	struct plane_arg plane_arg[2];
	uint32_t plane_id;
	uint32_t count = 0;
	int32_t width = 1920;
	int32_t height = 1080;
	int32_t fd;
	int32_t x, y;
	int32_t ret;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest invalid_drmModeSetPlane_crtc_id -----\n");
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
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_NV12, width, height,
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
		EXPECT_LT(ret = drmModeSetPlane(fd, plane->plane_id, U32_MAX, plane_arg[count].fb_id,
					0, x, y, width, height, 0 << 16,
					0 << 16, width << 16, height << 16), 0);
		bo_fb_destroy(fd, plane_arg, count);
		count = 0;
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, invalid_drmModeSetPlane_fb_id)
{
	disp_test_params_t params = {0};
	drmModePlane *plane;
	struct resources *res;
	struct plane_arg plane_arg[2];
	uint32_t plane_id;
	uint32_t count = 0;
	int32_t width = 1920;
	int32_t height = 1080;
	int32_t fd;
	int32_t x, y;
	int32_t ret;
	int32_t i, j;


	disp_gtest_info("------- Test case DispDrmTest invalid_drmModeSetPlane_fb_id -----\n");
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
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_NV12, width, height,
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
		EXPECT_LT(ret = drmModeSetPlane(fd, plane->plane_id, plane->crtc_id, U32_MAX,
					0, x, y, width, height, 0 << 16,
					0 << 16, width << 16, height << 16), 0);
		bo_fb_destroy(fd, plane_arg, count);
		count = 0;
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, invalid_drmModeSetPlane_flags)
{
	disp_test_params_t params = {0};
	drmModePlane *plane;
	struct resources *res;
	struct plane_arg plane_arg[2];
	uint32_t plane_id;
	uint32_t count = 0;
	int32_t width = 1920;
	int32_t height = 1080;
	int32_t fd;
	int32_t x, y;
	int32_t ret;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest invalid_drmModeSetPlane_flags -----\n");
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
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_NV12, width, height,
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
					U32_MAX, x, y, width, height, 0 << 16,
					0 << 16, width << 16, height << 16), 0);
		bo_fb_destroy(fd, plane_arg, count);
		count = 0;
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, invalid_drmModeSetPlane_crtc_x)
{
	disp_test_params_t params = {0};
	drmModePlane *plane;
	struct resources *res;
	struct plane_arg plane_arg[2];
	uint32_t plane_id;
	uint32_t count = 0;
	int32_t width = 1920;
	int32_t height = 1080;
	int32_t fd;
	int32_t y;
	int32_t ret;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest invalid_drmModeSetPlane_crtc_x -----\n");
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
		y = res->planes[0].plane->y;
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_NV12, width, height,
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
		EXPECT_LT(ret = drmModeSetPlane(fd, plane->plane_id, plane->crtc_id, plane_arg[count].fb_id,
					0, INT_MAX, y, width, height, 0 << 16,
					0 << 16, width << 16, height << 16), 0);
		bo_fb_destroy(fd, plane_arg, count);
		count = 0;
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}


TEST_F(DispDrmTest, invalid_drmModeSetPlane_crtc_y)
{
	disp_test_params_t params = {0};
	drmModePlane *plane;
	struct resources *res;
	struct plane_arg plane_arg[2];
	uint32_t plane_id;
	uint32_t count = 0;
	int32_t width = 1920;
	int32_t height = 1080;
	int32_t fd;
	int32_t x;
	int32_t ret;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest invalid_drmModeSetPlane_crtc_y -----\n");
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
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_NV12, width, height,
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
		EXPECT_LT(ret = drmModeSetPlane(fd, plane->plane_id, plane->crtc_id, plane_arg[count].fb_id,
					0, x, INT_MAX, width, height, 0 << 16,
					0 << 16, width << 16, height << 16), 0);
		bo_fb_destroy(fd, plane_arg, count);
		count = 0;
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, invalid_drmModeSetPlane_crtc_w)
{
	disp_test_params_t params = {0};
	drmModePlane *plane;
	struct resources *res;
	struct plane_arg plane_arg[2];
	uint32_t plane_id;
	uint32_t count = 0;
	int32_t width = 1920;
	int32_t height = 1080;
	int32_t fd;
	int32_t x, y;
	int32_t ret;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest invalid_drmModeSetPlane_crtc_w -----\n");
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
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_NV12, width, height,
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
		EXPECT_LT(ret = drmModeSetPlane(fd, plane->plane_id, plane->crtc_id, plane_arg[count].fb_id,
					0, x, y, INT_MAX, height, 0 << 16,
					0 << 16, width << 16, height << 16), 0);
		bo_fb_destroy(fd, plane_arg, count);
		count = 0;
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, invalid_drmModeSetPlane_crtc_h)
{
	disp_test_params_t params = {0};
	drmModePlane *plane;
	struct resources *res;
	struct plane_arg plane_arg[2];
	uint32_t plane_id;
	uint32_t count = 0;
	int32_t width = 1920;
	int32_t height = 1080;
	int32_t fd;
	int32_t x, y;
	int32_t ret;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest invalid_drmModeSetPlane_crtc_h -----\n");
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
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_NV12, width, height,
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
		EXPECT_LT(ret = drmModeSetPlane(fd, plane->plane_id, plane->crtc_id, plane_arg[count].fb_id,
					0, x, y, width, INT_MAX, 0 << 16,
					0 << 16, width << 16, height << 16), 0);
		bo_fb_destroy(fd, plane_arg, count);
		count = 0;
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, invalid_drmModeSetPlane_src_x)
{
	disp_test_params_t params = {0};
	drmModePlane *plane;
	struct resources *res;
	struct plane_arg plane_arg[2];
	uint32_t plane_id;
	uint32_t count = 0;
	int32_t width = 1920;
	int32_t height = 1080;
	int32_t fd;
	int32_t x, y;
	int32_t ret;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest invalid_drmModeSetPlane_src_x -----\n");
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
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_NV12, width, height,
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
		EXPECT_LT(ret = drmModeSetPlane(fd, plane->plane_id, plane->crtc_id, plane_arg[count].fb_id,
					0, x, y, width, height, width << 16,
					0 << 16, width << 16, height << 16), 0);
		bo_fb_destroy(fd, plane_arg, count);
		count = 0;
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, invalid_drmModeSetPlane_src_y)
{
	disp_test_params_t params = {0};
	drmModePlane *plane;
	struct resources *res;
	struct plane_arg plane_arg[2];
	uint32_t plane_id;
	uint32_t count = 0;
	int32_t width = 1920;
	int32_t height = 1080;
	int32_t fd;
	int32_t x, y;
	int32_t ret;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest invalid_drmModeSetPlane_src_y -----\n");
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
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_NV12, width, height,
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
		EXPECT_LT(ret = drmModeSetPlane(fd, plane->plane_id, plane->crtc_id, plane_arg[count].fb_id,
					0, x, y, width, height, 0 << 16,
					height << 16, width << 16, height << 16), 0);
		bo_fb_destroy(fd, plane_arg, count);
		count = 0;
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, invalid_drmModeSetPlane_src_w)
{
	disp_test_params_t params = {0};
	drmModePlane *plane;
	struct resources *res;
	struct plane_arg plane_arg[2];
	uint32_t plane_id;
	uint32_t count = 0;
	int32_t width = 1920;
	int32_t height = 1080;
	int32_t fd;
	int32_t x, y;
	int32_t ret;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest invalid_drmModeSetPlane_src_w -----\n");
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
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_NV12, width, height,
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
		EXPECT_LT(ret = drmModeSetPlane(fd, plane->plane_id, plane->crtc_id, plane_arg[count].fb_id,
					0, x, y, width, height, 0 << 16,
					0 << 16, (width + 1) << 16, height << 16), 0);
		bo_fb_destroy(fd, plane_arg, count);
		count = 0;
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}

TEST_F(DispDrmTest, invalid_drmModeSetPlane_src_h)
{
	disp_test_params_t params = {0};
	drmModePlane *plane;
	struct resources *res;
	struct plane_arg plane_arg[2];
	uint32_t plane_id;
	uint32_t count = 0;
	int32_t width = 1920;
	int32_t height = 1080;
	int32_t fd;
	int32_t x, y;
	int32_t ret;
	int32_t i, j;

	disp_gtest_info("------- Test case DispDrmTest invalid_drmModeSetPlane_src_h -----\n");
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
		EXPECT_EQ(ret = bo_fb_create(fd, DRM_FORMAT_NV12, width, height,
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
		EXPECT_LT(ret = drmModeSetPlane(fd, plane->plane_id, plane->crtc_id, plane_arg[count].fb_id,
					0, x, y, width, height, 0 << 16,
					0 << 16, width << 16, (height + 1) << 16), 0);
		bo_fb_destroy(fd, plane_arg, count);
		count = 0;
		free_resources(res);
		EXPECT_EQ(drmClose(fd), 0);
	}
}
