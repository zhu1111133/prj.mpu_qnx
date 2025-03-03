#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/time.h>

#include "gtest/gtest.h"
#include "dp_worker.h"
#include "hb_vin_data_info.h"
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "vapi_isp_case.h"
#include "vpm_gdc_case.h"
#include "vpm_pym_case.h"
#include "common_utils.h"
#include "bpu_process.h"
#include "iar_draw.h"
#include "vpm_test.h"
#include "buf_info_convert.h"

#ifdef ENABLE_DISPLAY
#include "idu_interface.h"
#endif
#ifdef ENABLE_HBPLAYER
#include "hb_tool_server.h"
tool_event_t *vpm_bpu_event;
#endif
#define vio_test_pr_fmt(fmt) "[VIO TEST BPU TC]:[%s][%d]" fmt, __func__, __LINE__

using namespace ::testing;

class VpmBpuTest : public testing::Test {
    protected:
	virtual void SetUp()
	{
		std::cout << "SetUp VpmBpuTest case" << std::endl;
		dp_worker_init();
#ifdef ENABLE_HBPLAYER
		vpm_bpu_event = hb_tool_start_transfer(0);
		hb_tool_event_setcb(vpm_bpu_event, NULL, NULL, NULL, NULL, NULL);
#endif
	}

	virtual void TearDown()
	{
		std::cout << "TearDown VpmBpuTest case" << std::endl;
		dp_worker_deinit();
#ifdef ENABLE_HBPLAYER
		hb_tool_stop_transfer(vpm_bpu_event);
#endif
	}

    public:
	uint32_t m_vpmpipeid;
};

#if 0
TEST_F(VpmBpuTest, feedback_pym_bpu_process)
{
	vio_gtest_dbg("------- Test case VpmBpuTest feedback_pym_bpu_process -----\n");
	int32_t ret;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.loop_cnt = 5;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.pym_id = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	char bpu_model_file[MAX_VIO_FILE_NAME];
	char src_input_file[MAX_VIO_FILE_NAME];
	char request_model[MAX_VIO_FILE_NAME];

	if (TestContext.hbm_type == HBM_DETECT) {
		if (soc_version == J5_V_1_0) {
			snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/v1.0/detection.hbm");
		} else if (soc_version == J5_V_2_0) {
			snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/v2.0/detection.hbm");
		} else {
			ret = -1;
			vio_gtest_dbg("BPUCASE: invaild soc version ~ nul hbm");
			ASSERT_EQ(ret, (int32_t)0);
		}
		snprintf(src_input_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/bpu_sample_1280_704.yuv");
		snprintf(request_model, MAX_VIO_FILE_NAME, "detection");
	} else {
		vio_gtest_dbg("err Invaild hbm_type %u\n", TestContext.hbm_type);
	}

	int feature_num = -1;

	VIO_DATA_TYPE_E fb_data_type;
	VIO_DATA_TYPE_E pym_data_type;
	hb_vio_buffer_t src_vpm_buf;
	pym_buffer_v3_t pym_buf;

	PYM_LAYER_TYPE pym_layer_type = (PYM_LAYER_TYPE)TestContext.pym_show_layer;

#ifdef ENABLE_DISPLAY
	if (TestContext.iar_display > 0) {
		ASSERT_EQ(start_iar_display(&TestContext), (int32_t)0);
	}
#endif
	ret = bpu_model_load(bpu_model_file, request_model, &g_model_handle);
	ASSERT_EQ(ret, (int32_t)0);
	ret = bpu_feature_handle_load(g_model_handle, &g_feature_handle, &feature_num, &g_bpu_total_size);
	ASSERT_EQ(ret, (int32_t)0);
	ASSERT_NE(feature_num, -1);

	g_bpu_region = bpu_mem_attach(g_bpu_total_size);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	if (TestContext.loop_cnt != 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			const char *src_pic = src_input_file;

			fb_data_type = HB_VIO_PYM_FEEDBACK_SRC_DATA;
			pym_data_type = HB_VIO_PYM_DATA_V3;

			ret = hb_vio_get_data(TestContext.work_info.pipe_id, fb_data_type, &src_vpm_buf);
			ASSERT_EQ(ret, (int32_t)0);

			vio_gtest_dbg("BPUCASE: SRC buf info paddr 0x%llx, vaddr 0x%x,0x%x, size %u\n",
				      src_vpm_buf.img_addr.paddr[0], src_vpm_buf.img_addr.addr[0],
				      src_vpm_buf.img_addr.addr[1], src_vpm_buf.img_info.size[0]);

			ret = read_yuv420_file(src_pic, src_vpm_buf.img_addr.addr[0], src_vpm_buf.img_addr.addr[1],
					       src_vpm_buf.img_info.size[0]);
			ASSERT_EQ(ret, (int32_t)0);

			ret = hb_vio_run_pym(TestContext.work_info.pipe_id, &src_vpm_buf);
			ASSERT_EQ(ret, (int32_t)0);

			ret = hb_vio_get_data(TestContext.work_info.pipe_id, pym_data_type, &pym_buf);
			if (ret < 0) {
				hb_vio_free_pymbuf(TestContext.work_info.pipe_id, fb_data_type, &src_vpm_buf);
				vio_gtest_dbg("BPUCASE: Pipe(%u) HB_VIO_PYM_ADV_DATA get failed\n",
					      TestContext.work_info.pipe_id);
				ASSERT_EQ(ret, (int32_t)0);
			}

			pym_buf_info_print(&pym_buf);

			ret = bpu_module_process(&TestContext, pym_data_type, &pym_buf, pym_layer_type, NULL);
			if (ret < 0) {
				vio_gtest_dbg("BPUCASE: pipe(%u) bpu_module_process failed.\n",
					      TestContext.work_info.pipe_id);
			}

#ifdef ENABLE_HBPLAYER
			if (TestContext.pym_show_layer >= PYM_DS0_DATA &&
			    TestContext.pym_show_layer < PYM_INVAILD_DATA &&
			    TestContext.isp_show != HBPLAYER_ISP_DATA_ENABLE && (TestContext.hbplayer_show)) {
				pym_img_hbplayer_show((void *)vpm_bpu_event, &pym_buf, pym_layer_type);
			}
#endif

			ret = hb_vio_free_pymbuf(TestContext.work_info.pipe_id, fb_data_type, &src_vpm_buf);
			if (ret < 0) {
				vio_gtest_dbg("BPUCASE: pipe(%u)pym frame%d src buf%d free failed.\n",
					      TestContext.work_info.pipe_id, src_vpm_buf.img_info.frame_id,
					      src_vpm_buf.img_info.buf_index);
				ASSERT_EQ(ret, (int32_t)0);
			}

			ret |= hb_vio_free_pymbuf(TestContext.work_info.pipe_id, pym_data_type, &pym_buf);
			if (ret < 0) {
				vio_gtest_dbg("BPUCASE: pipe(%u)pym frame%d buf%d free failed.\n",
					      TestContext.work_info.pipe_id, pym_buf.pym_img_info.frame_id,
					      pym_buf.pym_img_info.buf_index);
				ASSERT_EQ(ret, (int32_t)0);
			}

			vio_gtest_dbg("BPUCASE: pipe(%d)Test pym feedback_pym_bpu_process work loop %d.\n", pipe_id,
				      TestContext.work_info.work_count);
			TestContext.work_info.work_count++;
		}
	} else {
		vio_gtest_dbg("BPUCASE: pipe(%d)Notice:: Feedback_pym_bpu_process only work in loop %d.\n", pipe_id,
			      TestContext.work_info.work_count);
	}

	bpu_mem_unattach(g_bpu_region);
#ifdef ENABLE_DISPLAY
	if (TestContext.iar_display > 0) {
		ASSERT_EQ(stop_iar_display(&TestContext), (int32_t)0);
	}
#endif
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmBpuTest, vpm_pym_bpu_process)
{
	vio_gtest_dbg("------- Test case VpmBpuTest vpm_pym_bpu_process -----\n");
	int32_t ret;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.loop_cnt = 0;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.need_bpu_process = 1; //enable bpu process
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;

	context_info_check(&TestContext);

	char bpu_model_file[MAX_VIO_FILE_NAME];
	char src_input_file[MAX_VIO_FILE_NAME];
	char request_model[MAX_VIO_FILE_NAME];

	if (TestContext.hbm_type == HBM_DETECT) {
		if (soc_version == J5_V_1_0) {
			snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/v1.0/detection.hbm");
		} else if (soc_version == J5_V_2_0) {
			snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/v2.0/detection.hbm");
		} else {
			ret = -1;
			vio_gtest_dbg("BPUCASE: invaild soc version ~ nul hbm");
			ASSERT_EQ(ret, (int32_t)0);
		}
		snprintf(src_input_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/bpu_sample_1280_704.yuv");
		snprintf(request_model, MAX_VIO_FILE_NAME, "detection");
	} else {
		vio_gtest_dbg("err Invaild hbm_type %u\n", TestContext.hbm_type);
	}

	int feature_num = -1;

#ifdef ENABLE_DISPLAY
	if (TestContext.iar_display > 0) {
		ASSERT_EQ(start_iar_display(&TestContext), (int32_t)0);
	}
#endif

	ret = bpu_model_load(bpu_model_file, request_model, &g_model_handle);
	ASSERT_EQ(ret, (int32_t)0);
	ret = bpu_feature_handle_load(g_model_handle, &g_feature_handle, &feature_num, &g_bpu_total_size);
	ASSERT_EQ(ret, (int32_t)0);
	ASSERT_NE(feature_num, -1);

	g_bpu_region = bpu_mem_attach(g_bpu_total_size);
	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_start(pipe_id), 0);

	if (TestContext.loop_cnt != 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			TestContext.work_info.work_count++;
			EXPECT_EQ(pym_data_worker_func(&TestContext), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test pym pym_bpu_process work loop %d.\n", pipe_id,
				      TestContext.work_info.work_count);
		}
	} else {
		ret = pthread_create(&TestContext.work_info.thid, NULL, pym_data_worker_thread, (void *)(&TestContext));
		vio_gtest_dbg("pipe(%d)Test pym work thread%lu---running.\n", pipe_id, TestContext.work_info.thid);
		sleep(TestContext.run_time);
		TestContext.work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym work thread%lu---try stop.\n", pipe_id, TestContext.work_info.thid);
		pthread_join(TestContext.work_info.thid, NULL);
		EXPECT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);
	}

	bpu_mem_unattach(g_bpu_region);

#ifdef ENABLE_DISPLAY
	if (TestContext.iar_display > 0) {
		ASSERT_EQ(stop_iar_display(&TestContext), (int32_t)0);
	}
#endif
	ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmBpuTest, multi_vpm_pym_bpu_process)
{
	vio_gtest_dbg("------- Test case VpmPymTest multi_vpm_pym_bpu_process -----\n");
	int32_t ret = 0;

	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX];

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].need_bpu_process = 1; //enable bpu process
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
	}

	char bpu_model_file[MAX_VIO_FILE_NAME];
	char src_input_file[MAX_VIO_FILE_NAME];
	char request_model[MAX_VIO_FILE_NAME];

	if (TestContext[0].hbm_type == HBM_DETECT) {
		if (soc_version == J5_V_1_0) {
			snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/v1.0/detection.hbm");
		} else if (soc_version == J5_V_2_0) {
			snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/v2.0/detection.hbm");
		} else {
			ret = -1;
			vio_gtest_dbg("BPUCASE: invaild soc version ~ nul hbm");
			ASSERT_EQ(ret, (int32_t)0);
		}
		snprintf(src_input_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/bpu_sample_1280_704.yuv");
		snprintf(request_model, MAX_VIO_FILE_NAME, "detection");
	} else {
		vio_gtest_dbg("err Invaild hbm_type %u\n", TestContext[0].hbm_type);
		ret = -1;
		ASSERT_EQ(ret, 0);
	}

	int feature_num = -1;

	ret = bpu_model_load(bpu_model_file, request_model, &g_model_handle);
	ASSERT_EQ(ret, (int32_t)0);
	ret = bpu_feature_handle_load(g_model_handle, &g_feature_handle, &feature_num, &g_bpu_total_size);
	ASSERT_EQ(ret, (int32_t)0);
	ASSERT_NE(feature_num, -1);

	g_bpu_region = bpu_mem_attach(g_bpu_total_size);
	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		ASSERT_EQ(hb_cam_start(id), 0);

		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_data_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---running.\n", id, TestContext[id].work_info.thid);
	}

	sleep(TestContext[0].run_time);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

	bpu_mem_unattach(g_bpu_region);
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}
#endif
