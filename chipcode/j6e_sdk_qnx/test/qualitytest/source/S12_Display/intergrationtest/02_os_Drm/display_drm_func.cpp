
#include <gtest/gtest.h>
#include <xf86drm.h>
#include <xf86drmMode.h>
#include <drm/drm_fourcc.h>

#include "hbmem_buffers.h"
#include "drm_buffers.h"
#include "display_drm_test.h"
#include "drm_modetest.h"
#include "test_log_utils.h"
#include "format.h"


using namespace ::testing;

class DispDrmFuncTest : public testing::Test {
	protected:
		virtual void SetUp()
		{
			std::cout << "SetUp DispDrmFuncTest case" << std::endl;
			pthread_mutex_init(&drm_lock, NULL);
			hb_mem_module_open();
		}

		virtual void TearDown()
		{
			std::cout << "TearDown DispDrmFuncTest case" << std::endl;
			hb_mem_module_close();
			pthread_mutex_destroy(&drm_lock);
		}

	public:
		pthread_mutex_t drm_lock;

};

TEST_F(DispDrmFuncTest, get_crtc)
{
	struct device drm_dev;

	drm_dev.fd = drmOpen("hobot-drm", NULL);
	EXPECT_GE(drm_dev.fd, 0);
	drm_dev.resources = get_resources(drm_dev.fd);
	EXPECT_TRUE(drm_dev.resources != NULL);
	EXPECT_TRUE(drm_dev.resources->count_crtcs != 0);
	dump_crtcs(&drm_dev);

	free_resources(drm_dev.resources);
	drmClose(drm_dev.fd);
}

TEST_F(DispDrmFuncTest, get_encoder)
{
	struct device drm_dev;

	drm_dev.fd = drmOpen("hobot-drm", NULL);
	EXPECT_GE(drm_dev.fd, 0);
	drm_dev.resources = get_resources(drm_dev.fd);
	EXPECT_TRUE(drm_dev.resources != NULL);
	EXPECT_TRUE(drm_dev.resources->count_encoders != 0);
	dump_encoders(&drm_dev);

	free_resources(drm_dev.resources);
	drmClose(drm_dev.fd);
}

TEST_F(DispDrmFuncTest, get_connector)
{
	struct device drm_dev;

	drm_dev.fd = drmOpen("hobot-drm", NULL);
	EXPECT_GE(drm_dev.fd, 0);

	EXPECT_EQ(drmSetClientCap(drm_dev.fd, DRM_CLIENT_CAP_ATOMIC, 1), 0);
	EXPECT_EQ(drmSetClientCap(drm_dev.fd, DRM_CLIENT_CAP_WRITEBACK_CONNECTORS, 1), 0);

	drm_dev.resources = get_resources(drm_dev.fd);

	EXPECT_TRUE(drm_dev.resources != NULL);
	EXPECT_TRUE(drm_dev.resources->count_connectors != 0);
	dump_connectors(&drm_dev);

	free_resources(drm_dev.resources);
	drmClose(drm_dev.fd);
}

TEST_F(DispDrmFuncTest, get_plane)
{
	struct device drm_dev;

	drm_dev.fd = drmOpen("hobot-drm", NULL);
	EXPECT_GE(drm_dev.fd, 0);
	drm_dev.resources = get_resources(drm_dev.fd);
	EXPECT_TRUE(drm_dev.resources != NULL);
	EXPECT_TRUE(drm_dev.resources->count_planes != 0);
	dump_planes(&drm_dev);

	free_resources(drm_dev.resources);
	drmClose(drm_dev.fd);
}

TEST_F(DispDrmFuncTest, get_version)
{
	struct device drm_dev;
	char info[10];
	drmVersionPtr lib_version, dri_version;

	drm_dev.fd = drmOpen("hobot-drm", NULL);
	EXPECT_GE(drm_dev.fd, 0);

	lib_version = drmGetLibVersion(drm_dev.fd);
	snprintf(info, sizeof(info), "%d.%d.%d",
		lib_version->version_major, lib_version->version_minor, lib_version->version_patchlevel);
	drmFreeVersion(lib_version);

	printf("libdrm version: %s\n", info);

	dri_version = drmGetVersion(drm_dev.fd);
	snprintf(info, sizeof(info), "%d.%d.%d",
		dri_version->version_major, dri_version->version_minor, dri_version->version_patchlevel);
	drmFreeVersion(dri_version);

	printf("driver version: %s\n", info);

	drmClose(drm_dev.fd);
}

void print_plane_args(struct plane_arg *plane)
{
	disp_gtest_info("========plane:  %d========", plane->plane_id);
	disp_gtest_info("crtc: %d", plane->crtc_id);
	disp_gtest_info("size: %dx%d", plane->w, plane->h);
	disp_gtest_info("pos: (%d, %d)", plane->x, plane->y);
	disp_gtest_info("roi: (%d, %d) %dx%d", plane->roi_x, plane->roi_y,
				plane->roi_w, plane->roi_h);
	disp_gtest_info("scale: %f", plane->scale);
	disp_gtest_info("in format: %s", plane->format_str);
	disp_gtest_info("=========================");
}

void print_pip_args(struct pipe_arg *pip)
{
	disp_gtest_info("======connector: %s======", pip->cons[0]);
	disp_gtest_info("crtc: %d", pip->crtc_id);
	disp_gtest_info("mode: %s", pip->mode_str);
	disp_gtest_info("fps: %f", pip->vrefresh);
	disp_gtest_info("out format: %s", pip->format_str);
	disp_gtest_info("=========================");
}

TEST_F(DispDrmFuncTest, atomic_display_pattern)
{
	struct device drm_dev;
	int32_t ret;
	uint32_t i;

	print_pip_args(&pipe_args[0]);
	for (i = 0; i < plane_count; i++) {
		print_plane_args(&plane_args[i]);
	}

	drm_dev.fd = drmOpen("hobot-drm", NULL);
	EXPECT_GE(drm_dev.fd, 0);

	ret = drmSetClientCap(drm_dev.fd, DRM_CLIENT_CAP_ATOMIC, 1);
	if (ret) {
		disp_gtest_err("no atomic modesetting support\n");
		free_resources(drm_dev.resources);
		drmClose(drm_dev.fd);
		ASSERT_TRUE(ret);
	}
	drm_dev.use_atomic = 1;
	EXPECT_EQ(drmSetClientCap(drm_dev.fd, DRM_CLIENT_CAP_WRITEBACK_CONNECTORS, 1), 0);


	drm_dev.resources = get_resources(drm_dev.fd);
	EXPECT_TRUE(drm_dev.resources != NULL);

	drm_dev.req = drmModeAtomicAlloc();

	if (plane_count && pip_count) {
		uint64_t cap = 0;
		ret = drmGetCap(drm_dev.fd, DRM_CAP_DUMB_BUFFER, &cap);
		if (ret || cap == 0) {
			disp_gtest_err("driver doesn't support the dumb buffer API");
		}

		if (pip_count) {
			set_mode(&drm_dev, pipe_args, pip_count);
		}

		if (plane_count) {
			atomic_set_planes(&drm_dev, plane_args, plane_count, false);
		}

		ret = drmModeAtomicCommit(drm_dev.fd, drm_dev.req, DRM_MODE_ATOMIC_ALLOW_MODESET, NULL);
		if (ret) {
			fprintf(stderr, "Atomic Commit failed [1][%d]\n",ret);
			EXPECT_EQ(-1, 0);
		}
	}
	drmModeAtomicFree(drm_dev.req);
	free_resources(drm_dev.resources);
	drmClose(drm_dev.fd);
}

TEST_F(DispDrmFuncTest, atomic_display_image)
{
	struct device drm_dev;
	struct bo *plane_bo[6];
	int32_t ret;
	uint32_t i;

	print_pip_args(&pipe_args[0]);
	for (i = 0; i < plane_count; i++) {
		print_plane_args(&plane_args[i]);
	}

	drm_dev.fd = drmOpen("hobot-drm", NULL);
	EXPECT_GE(drm_dev.fd, 0);

	ret = drmSetClientCap(drm_dev.fd, DRM_CLIENT_CAP_ATOMIC, 1);
	if (ret) {
		disp_gtest_err("no atomic modesetting support\n");
		free_resources(drm_dev.resources);
		drmClose(drm_dev.fd);
		ASSERT_TRUE(ret);
	}
	drm_dev.use_atomic = 1;
	EXPECT_EQ(drmSetClientCap(drm_dev.fd, DRM_CLIENT_CAP_WRITEBACK_CONNECTORS, 1), 0);


	drm_dev.resources = get_resources(drm_dev.fd);
	EXPECT_TRUE(drm_dev.resources != NULL);

	drm_dev.req = drmModeAtomicAlloc();

	if (plane_count && pip_count) {
		uint64_t cap = 0;
		ret = drmGetCap(drm_dev.fd, DRM_CAP_DUMB_BUFFER, &cap);
		if (ret || cap == 0) {
			disp_gtest_err("driver doesn't support the dumb buffer API");
		}

		if (pip_count) {
			set_mode(&drm_dev, pipe_args, pip_count);
		}

		if (plane_count) {
			for (i = 0; i < plane_count; i++) {
				struct plane_arg *p = &plane_args[i];
				bo_fb_create(drm_dev.fd, p->fourcc, p->w, p->h,
                         			UTIL_PATTERN_IMAGE, &plane_bo[i], &p->fb_id);
				p->old_bo = plane_bo[i];
				EXPECT_EQ(atomic_set_plane(&drm_dev, p, 0, 0), 0);
			}
		}

		ret = drmModeAtomicCommit(drm_dev.fd, drm_dev.req, DRM_MODE_ATOMIC_ALLOW_MODESET, NULL);
		if (ret) {
			disp_gtest_err("Atomic Commit failed [1][%d]\n",ret);
			EXPECT_EQ(-1, 0);
		}
	}
	getchar();
	drmModeAtomicFree(drm_dev.req);

	drm_dev.req = drmModeAtomicAlloc();
	if (plane_count) {
		atomic_clear_planes(&drm_dev, plane_args, plane_count);
	}
	if (pip_count) {
		atomic_clear_mode(&drm_dev, pipe_args, pip_count);
	}
	ret = drmModeAtomicCommit(drm_dev.fd, drm_dev.req, DRM_MODE_ATOMIC_ALLOW_MODESET, NULL);
	if (ret) {
		disp_gtest_err("Atomic Commit failed [2][%d]\n",ret);
		EXPECT_EQ(-1, 0);
	}
	if (plane_count)
		atomic_clear_FB(&drm_dev, plane_args, plane_count);
	drmModeAtomicFree(drm_dev.req);

	free_resources(drm_dev.resources);
	drmClose(drm_dev.fd);
}

TEST_F(DispDrmFuncTest, atomic_display_graphic)
{
	struct device drm_dev;
	struct graphic_bo *plane_bo[6] = {NULL, };
	hb_mem_graphic_buf_t buf[6];
	char pattern[6][100];
	int32_t ret;
	uint32_t i;

	print_pip_args(&pipe_args[0]);
	for (i = 0; i < plane_count; i++) {
		print_plane_args(&plane_args[i]);
	}

	drm_dev.fd = drmOpen("hobot-drm", NULL);
	EXPECT_GE(drm_dev.fd, 0);

	ret = drmSetClientCap(drm_dev.fd, DRM_CLIENT_CAP_ATOMIC, 1);
	if (ret) {
		disp_gtest_err("no atomic modesetting support\n");
		free_resources(drm_dev.resources);
		drmClose(drm_dev.fd);
		ASSERT_TRUE(ret);
	}
	drm_dev.use_atomic = 1;
	EXPECT_EQ(drmSetClientCap(drm_dev.fd, DRM_CLIENT_CAP_WRITEBACK_CONNECTORS, 1), 0);


	drm_dev.resources = get_resources(drm_dev.fd);
	EXPECT_TRUE(drm_dev.resources != NULL);

	drm_dev.req = drmModeAtomicAlloc();

	if (plane_count && pip_count) {
		uint64_t cap = 0;
		ret = drmGetCap(drm_dev.fd, DRM_CAP_DUMB_BUFFER, &cap);
		if (ret || cap == 0) {
			disp_gtest_err("driver doesn't support the dumb buffer API");
		}

		if (pip_count) {
			set_mode(&drm_dev, pipe_args, pip_count);
		}

		if (plane_count) {
			for (i = 0; i < plane_count; i++) {
				struct plane_arg *p = &plane_args[i];
				EXPECT_EQ(hbmem_alloc_display_buffer(&buf[i], p->w, p->h, 0, fourcc_to_hbmem_format(p->fourcc)), 0);
				config_to_file(pattern[i], buf[i].format, buf[i].width, buf[i].height);
				disp_gtest_info("%s: w=%d h=%d y_size=%d", pattern[i], buf[i].width, buf[i].height, buf[i].size[0]);
				read_pattern_file(pattern[i], &buf[i]);
				plane_bo[i] = graphic_bo_import(drm_dev.fd, &buf[i], &p->fb_id);
				p->old_gbo = plane_bo[i];
				disp_gtest_info("fb_id = %d\n", p->fb_id);
				EXPECT_EQ(atomic_set_plane(&drm_dev, p, 0, 0), 0);
			}
		}

		ret = drmModeAtomicCommit(drm_dev.fd, drm_dev.req, DRM_MODE_ATOMIC_ALLOW_MODESET, NULL);
		if (ret) {
			disp_gtest_err("Atomic Commit failed [1][%d]\n",ret);
			EXPECT_EQ(-1, 0);
		}
	}

	usleep(time_ms * 1000);

	drmModeAtomicFree(drm_dev.req);

	drm_dev.req = drmModeAtomicAlloc();
	if (plane_count) {
		atomic_clear_planes(&drm_dev, plane_args, plane_count);
	}
	if (pip_count) {
		atomic_clear_mode(&drm_dev, pipe_args, pip_count);
	}
	ret = drmModeAtomicCommit(drm_dev.fd, drm_dev.req, DRM_MODE_ATOMIC_ALLOW_MODESET, NULL);
	if (ret) {
		disp_gtest_err("Atomic Commit failed [2][%d]\n",ret);
		EXPECT_EQ(-1, 0);
	}
	if (plane_count)
		atomic_clear_FB(&drm_dev, plane_args, plane_count);
	drmModeAtomicFree(drm_dev.req);

	free_resources(drm_dev.resources);
	drmClose(drm_dev.fd);
}



