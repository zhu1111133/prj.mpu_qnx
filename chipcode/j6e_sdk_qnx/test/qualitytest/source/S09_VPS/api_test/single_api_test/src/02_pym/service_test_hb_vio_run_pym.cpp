#include <fstream>
#include <iostream>
#include <unistd.h>
#include "gtest/gtest.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "vio_api_test.h"
#include "vio_api_utilities.h"
#include "vio_test_utilities.h"
#include "vio_test_imgs_and_cfgs.h"
#include "hb_mem_mgr.h"

using namespace std;

static pthread_mutex_t ion_lock = PTHREAD_MUTEX_INITIALIZER; /*PRQA S 3004*/
static uint32_t g_ion_opened = 0;
static int32_t m_ionClient = -1;

static int32_t vpm_hb_mem_init(void)
{
	uint32_t v_major, V_minor, v_patch;

	pthread_mutex_lock(&ion_lock);
	if (g_ion_opened == 0u) {
		m_ionClient = hb_mem_module_open();
		if (m_ionClient < 0) {
			printf("hb_mem_module_open failed ret %d\n", m_ionClient);
			m_ionClient = -1;
			g_ion_opened = 0;
			pthread_mutex_unlock(&ion_lock);
			return -1;
		}
		hb_mem_get_version(&v_major, &V_minor, &v_patch);
		printf("hb_mem_module_open success version: %u.%u.%u\n", v_major, V_minor, v_patch);
		g_ion_opened = 1;
	} else {
		g_ion_opened++;
		printf("skip hb mem open count %d.\n", g_ion_opened);
	}
	pthread_mutex_unlock(&ion_lock);
	return 0;
}

static void vpm_hb_mem_deinit(void)
{
	int32_t ret;

	pthread_mutex_lock(&ion_lock);
	if (g_ion_opened > 0u) {
		g_ion_opened--;
		printf("Try release hb mem  open count %d.\n", g_ion_opened);
	}

	if ((g_ion_opened == 0u) && (m_ionClient == 0)) {
		ret = hb_mem_module_close();
		if (ret < 0) {
			printf("hb_mem_module_close failed ret %d\n", ret);
		} else {
			printf("vpm release hb mem done.\n");
		}
		m_ionClient = -1;
		g_ion_opened = 0;
	}
	pthread_mutex_unlock(&ion_lock);
	return;
}

namespace vps
{
namespace vpm
{
namespace
{
class service_test_hb_vio_run_pym : public ::testing::Test {
    protected:
	service_test_hb_vio_run_pym()
	{
		// You can do set-up work for each test here.
	}
	~service_test_hb_vio_run_pym()
	{
		// You can do clean-up work that doesn't throw exceptions here.
	}

	void api_test_with_pym_fb(int api_order, const char *vio_cfg, uint32_t pipe_mask, const char *cam_cfg,
				  uint32_t cam_index, uint32_t cam_mask, int sensor_type)
	{
		int ret = testSetUP(api_order, vio_cfg, pipe_mask, cam_cfg, cam_index, cam_mask, sensor_type);
		if (ret != 0) {
			testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
			return;
		}
		for (int i = 0; i < MAX_PIPE; i++) {
			if (BIT(i) & pipe_mask) {
				hb_vio_buffer_t src_buf;
				pym_buffer_v3_t pym_buf;
				//ret += testPYMFeedback(i, &src_buf, fb_8m_yuv);
				test_api_info("run_pym test %u times...", get_loops);
				ret = hb_vio_get_data(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
				for (int j = 0; j < get_loops; j++) {
					test_api_info("j=%d", j);
					EXPECT_EQ(hb_vio_run_pym(i, &src_buf), HB_VIO_NO_ERR);
					EXPECT_EQ(hb_vio_get_data(i, HB_VIO_PYM_DATA_V3, &pym_buf), HB_VIO_NO_ERR);
					EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3, &pym_buf), HB_VIO_NO_ERR);
				}
				EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf), HB_VIO_NO_ERR);
			}
		}
		testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
	}

	void api_test_with_pym_ddr_pym(int data_type, int api_order, const char *vio_cfg, uint32_t pipe_mask,
				       const char *cam_cfg, uint32_t cam_index, uint32_t cam_mask, int sensor_type)
	{
		int ret = testSetUP(api_order, vio_cfg, pipe_mask, cam_cfg, cam_index, cam_mask, sensor_type);
		if (ret != 0) {
			testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
			return;
		}
		for (int i = 0; i < MAX_PIPE; i++) {
			if (BIT(i) & pipe_mask) {
				hb_vio_buffer_t src_buf;
				pym_buffer_v3_t pym_buf;
				test_api_info("run_pym test %u times...", get_loops);
				for (int j = 0; j < get_loops; j++) {
					test_api_info("j=%d", j);
					EXPECT_EQ(hb_cam_get_data(i, HB_CAM_YUV_DATA, &src_buf), HB_VIO_NO_ERR);
					EXPECT_EQ(hb_vio_run_pym(i, &src_buf), HB_VIO_NO_ERR);
					EXPECT_EQ(hb_vio_get_data(i, HB_VIO_PYM_DATA_V3, &pym_buf), HB_VIO_NO_ERR);
					EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3, &pym_buf), HB_VIO_NO_ERR);
					EXPECT_EQ(hb_cam_free_data(i, HB_CAM_YUV_DATA, &src_buf), HB_VIO_NO_ERR);
				}
			}
		}
		testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
	}
	void api_test_with_isp_ddr_pym(int data_type, int api_order, const char *vio_cfg, uint32_t pipe_mask,
				       const char *cam_cfg, uint32_t cam_index, uint32_t cam_mask, int sensor_type)
	{
		int ret = testSetUP(api_order, vio_cfg, pipe_mask, cam_cfg, cam_index, cam_mask, sensor_type);
		if (ret != 0) {
			testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
			return;
		}
		for (int i = 0; i < MAX_PIPE; i++) {
			if (BIT(i) & pipe_mask) {
				hb_vio_buffer_t src_buf;
				pym_buffer_v3_t pym_buf;
				test_api_info("run_pym test %u times...", get_loops);
				for (int j = 0; j < get_loops; j++) {
					test_api_info("j=%d", j);
					EXPECT_EQ(hb_vio_get_data(i, HB_VIO_ISP_YUV_DATA, &src_buf), HB_VIO_NO_ERR);
					EXPECT_EQ(hb_vio_run_pym(i, &src_buf), HB_VIO_NO_ERR);
					EXPECT_EQ(hb_vio_free_ispbuf(i, &src_buf), HB_VIO_NO_ERR);
					EXPECT_EQ(hb_vio_get_data(i, HB_VIO_PYM_DATA_V3, &pym_buf), HB_VIO_NO_ERR);
					EXPECT_EQ(hb_vio_free_pymbuf(i, HB_VIO_PYM_DATA_V3, &pym_buf), HB_VIO_NO_ERR);
				}
			}
		}
		testTearDown(api_order, pipe_mask, cam_index, cam_mask, sensor_type);
	}
};

TEST_F(service_test_hb_vio_run_pym, run_pym0_HB_VIO_PYM_FEEDBACK_SRC_DATA_4k)
{
	test_api_func_case("hb_vio_run_pym on pym0, src:HB_VIO_PYM_FEEDBACK_SRC_DATA 4k");
	uint32_t pipe_mask = 1;
	api_test_with_pym_fb(VIO_START, vio_cfg_pipe_1, pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);
}

#if 0
			TEST_F(service_test_hb_vio_run_pym, run_pym0_HB_VIO_CIM_YUV_DATA){
				test_api_func_case("hb_vio_run_pym on pym0, src:HB_VIO_CIM_YUV_DATA 1080P");
				api_test_with_pym_ddr_pym(HB_VIO_CIM_YUV_DATA, VIO_START, cimdma_ddr_yuv_ddr_pym0, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, YUV_1080P);
			}

			TEST_F(service_test_hb_vio_run_pym, run_pym0_HB_VIO_ISP_YUV_DATA){
				test_api_func_case("hb_vio_run_pym on pym0, src:HB_VIO_ISP_YUV_DATA 1080P");
				api_test_with_isp_ddr_pym(HB_VIO_ISP_YUV_DATA, VIO_START, cimdma_isp0_ddr_pym0, vio_pipe_mask, cam_cfg_file, cam_index, cam_port_mask, RAW_1080P);
			}
#endif

TEST_F(service_test_hb_vio_run_pym, run_pym_less_pipe_id)
{
	test_api_bad_case("hb_vio_run_pym on pym0, run_pym_less_pipe_id");
	uint32_t pipe_mask = 1;
	int ret = testSetUP(VIO_START, cimdma_isp0_ddr_pym0, pipe_mask, cam_cfg_file, cam_index, pipe_mask, FEEDBACK);
	if (ret != 0) {
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & pipe_mask) {
			hb_vio_buffer_t src_buf;
			ret = hb_vio_get_data(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
			EXPECT_EQ(hb_vio_run_pym(-1, &src_buf), -HB_VIO_CLIENT_BAD_PIPEID);
			hb_vio_free_pymbuf(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
		}
	}
	testTearDown(VIO_START, pipe_mask, cam_index, pipe_mask, FEEDBACK);
}

TEST_F(service_test_hb_vio_run_pym, run_pym_more_pipe_id)
{
	test_api_bad_case("hb_vio_run_pym on pym0, run_pym_more_pipe_id");

	int ret = testSetUP(VIO_START, cimdma_isp0_ddr_pym0, 1, cam_cfg_file, cam_index, 1, FEEDBACK);
	if (ret != 0) {
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & 1) {
			hb_vio_buffer_t src_buf;
			ret = hb_vio_get_data(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
			EXPECT_EQ(hb_vio_run_pym(MAX_PIPE, &src_buf), -HB_VIO_CLIENT_BAD_PIPEID);
			hb_vio_free_pymbuf(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
		}
	}
	testTearDown(VIO_START, 1, cam_index, 1, FEEDBACK);
}

TEST_F(service_test_hb_vio_run_pym, run_pym_unexist_pipe_id)
{
	test_api_bad_case("hb_vio_run_pym on pym0, run_pym_unexist_pipe_id");
	int ret = testSetUP(VIO_START, cimdma_isp0_ddr_pym0, 1, cam_cfg_file, cam_index, 1, FEEDBACK);
	if (ret != 0) {
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & 1) {
			hb_vio_buffer_t src_buf;
			ret = hb_vio_get_data(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
			EXPECT_EQ(hb_vio_run_pym(i + 1, &src_buf), -HB_VIO_PIPELINE_NULL_POINTER);
			hb_vio_free_pymbuf(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
		}
	}
	testTearDown(VIO_START, 1, cam_index, 1, FEEDBACK);
}

TEST_F(service_test_hb_vio_run_pym, run_pym_null_src)
{
	test_api_bad_case("hb_vio_run_pym on pym0, run_pym_null_src");
	int ret = testSetUP(VIO_START, cimdma_isp0_ddr_pym0, 1, cam_cfg_file, cam_index, 1, FEEDBACK);
	if (ret != 0) {
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & 1) {
			hb_vio_buffer_t src_buf;
			ret = hb_vio_get_data(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
			EXPECT_EQ(hb_vio_run_pym(i, NULL), -HB_VIO_CLIENT_PARAM_NULL);
			hb_vio_free_pymbuf(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
		}
	}
	testTearDown(VIO_START, 1, cam_index, 1, FEEDBACK);
}

TEST_F(service_test_hb_vio_run_pym, run_pym_before_vio_start)
{
	test_api_bad_case("hb_vio_run_pym on pym, run_pym_before_vio_start");
	int ret = testSetUP(VIO_INIT, cimdma_isp0_ddr_pym0, 1, cam_cfg_file, cam_index, 1, FEEDBACK);
	hb_mem_graphic_buf_t grap_buffer;

	int64_t alloc_flags = 0;
	alloc_flags = 0;
	int32_t format = MEM_PIX_FMT_NV12;
	int32_t width, height, stride;
	width = 3840;
	height = 2160;
	stride = 3840;

	alloc_flags = HB_MEM_USAGE_MAP_INITIALIZED | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD | HB_MEM_USAGE_CPU_READ_OFTEN |
		      HB_MEM_USAGE_CPU_WRITE_OFTEN;
	alloc_flags = alloc_flags | HB_MEM_USAGE_CACHED;

	ASSERT_EQ(hb_mem_alloc_graph_buf(width, height, format, alloc_flags, stride, height, &grap_buffer), 0);
	hb_vio_buffer_t src_buf;
	src_buf.img_info.fd[0] = grap_buffer.fd[0];
	src_buf.img_info.fd[1] = grap_buffer.fd[1];
	src_buf.img_info.planeCount = grap_buffer.plane_cnt;
	src_buf.img_info.pipeline_id = 0;
	src_buf.img_addr.width = width;
	src_buf.img_addr.stride_size = stride;
	src_buf.img_addr.height = height;
	src_buf.img_addr.addr[0] = (char *)grap_buffer.virt_addr[0];
	src_buf.img_addr.paddr[0] = grap_buffer.phys_addr[0];
	src_buf.img_info.size[0] = grap_buffer.size[0];
	src_buf.img_addr.addr[1] = (char *)grap_buffer.virt_addr[1];
	src_buf.img_addr.paddr[1] = grap_buffer.phys_addr[1];
	src_buf.img_info.size[1] = grap_buffer.size[1];

	if (ret != 0) {
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & 1) {
			EXPECT_EQ(hb_vio_run_pym(i, &src_buf), -HB_VIO_INVALID_OPERATION);
		}
	}

	hb_mem_free_buf(grap_buffer.fd[0]);

	testTearDown(VIO_START, 1, cam_index, 1, FEEDBACK);
}

TEST_F(service_test_hb_vio_run_pym, run_pym_after_vio_stop)
{
	test_api_bad_case("hb_vio_run_pym on pym, run_pym_after_vio_stop");
	int ret = testSetUP(VIO_STOP, cimdma_isp0_ddr_pym0, 1, cam_cfg_file, cam_index, 1, FEEDBACK);

	hb_mem_graphic_buf_t grap_buffer;

	int64_t alloc_flags = 0;
	alloc_flags = 0;
	int32_t format = MEM_PIX_FMT_NV12;
	int32_t width, height, stride;
	width = 3840;
	height = 2160;
	stride = 3840;

	alloc_flags = HB_MEM_USAGE_MAP_INITIALIZED | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD | HB_MEM_USAGE_CPU_READ_OFTEN |
		      HB_MEM_USAGE_CPU_WRITE_OFTEN;
	alloc_flags = alloc_flags | HB_MEM_USAGE_CACHED;

	ASSERT_EQ(hb_mem_alloc_graph_buf(width, height, format, alloc_flags, stride, height, &grap_buffer), 0);
	hb_vio_buffer_t src_buf;
	src_buf.img_info.fd[0] = grap_buffer.fd[0];
	src_buf.img_info.fd[1] = grap_buffer.fd[1];
	src_buf.img_info.planeCount = grap_buffer.plane_cnt;
	src_buf.img_info.pipeline_id = 0;
	src_buf.img_addr.width = width;
	src_buf.img_addr.stride_size = stride;
	src_buf.img_addr.height = height;
	src_buf.img_addr.addr[0] = (char *)grap_buffer.virt_addr[0];
	src_buf.img_addr.paddr[0] = grap_buffer.phys_addr[0];
	src_buf.img_info.size[0] = grap_buffer.size[0];
	src_buf.img_addr.addr[1] = (char *)grap_buffer.virt_addr[1];
	src_buf.img_addr.paddr[1] = grap_buffer.phys_addr[1];
	src_buf.img_info.size[1] = grap_buffer.size[1];

	if (ret != 0) {
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & 1) {
			EXPECT_EQ(hb_vio_run_pym(i, &src_buf), -HB_VIO_INVALID_OPERATION);
		}
	}

	hb_mem_free_buf(grap_buffer.fd[0]);

	testTearDown(VIO_START, 1, cam_index, 1, FEEDBACK);
}

TEST_F(service_test_hb_vio_run_pym, run_pym_before_vio_deinit)
{
	test_api_bad_case("hb_vio_run_pym on pym, run_pym_before_vio_deinit");
	int ret = testSetUP(BEFORE_VIO_INIT, cimdma_isp0_ddr_pym0, 1, cam_cfg_file, cam_index, 1, FEEDBACK);
	hb_mem_graphic_buf_t grap_buffer;

	int64_t alloc_flags = 0;
	alloc_flags = 0;
	int32_t format = MEM_PIX_FMT_NV12;
	int32_t width, height, stride;
	width = 3840;
	height = 2160;
	stride = 3840;

	vpm_hb_mem_init();
	alloc_flags = HB_MEM_USAGE_MAP_INITIALIZED | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD | HB_MEM_USAGE_CPU_READ_OFTEN |
		      HB_MEM_USAGE_CPU_WRITE_OFTEN;
	alloc_flags = alloc_flags | HB_MEM_USAGE_CACHED;

	ASSERT_EQ(hb_mem_alloc_graph_buf(width, height, format, alloc_flags, stride, height, &grap_buffer), 0);
	hb_vio_buffer_t src_buf = {0};
	src_buf.img_info.fd[0] = grap_buffer.fd[0];
	src_buf.img_info.fd[1] = grap_buffer.fd[1];
	src_buf.img_info.planeCount = grap_buffer.plane_cnt;
	src_buf.img_info.pipeline_id = 0;
	src_buf.img_addr.width = width;
	src_buf.img_addr.stride_size = stride;
	src_buf.img_addr.height = height;
	src_buf.img_addr.addr[0] = (char *)grap_buffer.virt_addr[0];
	src_buf.img_addr.paddr[0] = grap_buffer.phys_addr[0];
	src_buf.img_info.size[0] = grap_buffer.size[0];
	src_buf.img_addr.addr[1] = (char *)grap_buffer.virt_addr[1];
	src_buf.img_addr.paddr[1] = grap_buffer.phys_addr[1];
	src_buf.img_info.size[1] = grap_buffer.size[1];
	if (ret != 0) {
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & 1) {
			EXPECT_EQ(hb_vio_run_pym(i, &src_buf), -HB_VIO_PIPELINE_NULL_POINTER);
		}
	}
	hb_mem_free_buf(grap_buffer.fd[0]);

	vpm_hb_mem_deinit();
	testTearDown(VIO_START, 1, cam_index, 1, FEEDBACK);
}
TEST_F(service_test_hb_vio_run_pym, run_pym_after_vio_deinit)
{
	test_api_bad_case("hb_vio_run_pym on pym, run_pym_after_vio_deinit");
	int ret = testSetUP(VIO_DEINIT, cimdma_isp0_ddr_pym0, 1, cam_cfg_file, cam_index, 1, FEEDBACK);
	if (ret != 0) {
		return;
	}
	for (int i = 0; i < MAX_PIPE; i++) {
		if (BIT(i) & 1) {
			hb_vio_buffer_t src_buf;
			ret = hb_vio_get_data(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
			EXPECT_EQ(hb_vio_run_pym(i, &src_buf), -HB_VIO_PIPELINE_NULL_POINTER);
			hb_vio_free_pymbuf(i, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
		}
	}
	testTearDown(VIO_START, 1, cam_index, 1, FEEDBACK);
}

}
}
}