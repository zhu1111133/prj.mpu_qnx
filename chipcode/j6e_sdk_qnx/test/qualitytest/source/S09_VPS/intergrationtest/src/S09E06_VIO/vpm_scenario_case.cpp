#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>

#include "gtest/gtest.h"
#include "dp_worker.h"
#include "gdc_json_parser.h"
#include "hb_vin_data_info.h"
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"
#include "hb_isp_internal.h"
#include "hb_comm_isp.h"
#include "hb_vpm_common.h"
#include "vapi_isp_case.h"
#include "vpm_gdc_case.h"
#include "vpm_pym_case.h"
#include "common_utils.h"
#include "vpm_test.h"
#include "iar_draw.h"
#include "buf_info_convert.h"
#include "frame_info_state_check.h"
#ifdef ENABLE_BPU
#include "bpu_hack_process.h"
#include "bpu_process_with_model.h"
#include "bpu_dnn.h"
#endif
#ifdef ENABLE_DISPLAY
#include "idu_interface.h"
#endif

#ifdef ENABLE_HBPLAYER
#include "hb_tool_server.h"
tool_event_t *vpm_scenario_event;
#endif
#define vio_test_pr_fmt(fmt) "[VIO TEST SCENARIO TC]:[%s][%d]" fmt, __func__, __LINE__

using namespace ::testing;

class VpmScenarioTest : public testing::Test {
    protected:
	virtual void SetUp()
	{
		vio_gtest_dbg("SetUp VpmScenarioTest case");
		vpm_frame_check_init();
		dp_worker_init();
#ifdef ENABLE_HBPLAYER
		vpm_scenario_event = hb_tool_start_transfer(0);
		hb_tool_event_setcb(vpm_scenario_event, NULL, NULL, NULL, NULL, NULL);
#endif
	}

	virtual void TearDown()
	{
		vio_gtest_dbg("TearDown VpmScenarioTest case");
		dp_worker_deinit();
#ifdef ENABLE_HBPLAYER
		hb_tool_stop_transfer(vpm_scenario_event);
#endif
	}
};

TEST_F(VpmScenarioTest, vpm_scenario_isp_data)
{
	vio_gtest_dbg("------- Test case vpm_scenario_isp_data check-----\n");
	int32_t ret;
	int32_t need_loop = 0;
	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_start(pipe_id), 0);

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_ISP_YUV_DATA;
	context_info_check(&TestContext);
loop:
	TestContext.work_info.running = 1;
	TestContext.work_info.work_count = 0;
	need_loop = 0;
	if (TestContext.loop_cnt > 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			EXPECT_EQ(vapi_isp_data_worker_func(&TestContext), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test isp work loop %d.\n", pipe_id, TestContext.work_info.work_count);
			vin_handle_loop_do(0x1 << pipe_id);
		}
	} else {
		ret = pthread_create(&TestContext.work_info.thid, NULL, vapi_isp_data_worker_thread,
				     (void *)(&TestContext));
		vio_gtest_dbg("pipe(%d)Test isp work thread%lu---running.\n", pipe_id, TestContext.work_info.thid);

		vin_handle_init(0x1 << pipe_id);
		sleep(TestContext.run_time);
		vin_handle_deinit();

		TestContext.work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test isp work thread%lu---try stop.\n", pipe_id, TestContext.work_info.thid);
		pthread_join(TestContext.work_info.thid, NULL);
		vio_gtest_dbg("------- Test case vpm_scenario_pym_data pthread_join done---\n");
	}
	EXPECT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);

	if (TestContext.cam_start_stop) {
		printf("cam_stop loop again !\n");
		ASSERT_EQ(hb_cam_stop(pipe_id), (int32_t)0);
	}
	if (TestContext.vio_start_stop) {
		printf("vio_stop loop again !\n");
		ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), (int32_t)0);
	}
	if (TestContext.vio_start_stop) {
		ASSERT_EQ(hb_vio_start_pipeline(pipe_id), (int32_t)0);
		TestContext.vio_start_stop--;
		need_loop = 1;
		printf("vio_start loop again !\n");
	}
	if (TestContext.cam_start_stop) {
		printf("cam_start loop again !\n");
		ASSERT_EQ(hb_cam_start(pipe_id), (int32_t)0);
		TestContext.cam_start_stop--;
		need_loop = 1;
	}

	if (need_loop) {
		goto loop;
	}

	ASSERT_EQ(hb_cam_stop(pipe_id), (int32_t)0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), (int32_t)0);
	ASSERT_EQ(hb_cam_deinit(cam_index), (int32_t)0);
	ASSERT_EQ(hb_vio_deinit(), (int32_t)0);
}

TEST_F(VpmScenarioTest, vpm_scenario_pym_data)
{
	vio_gtest_dbg("------- Test case vpm_scenario_pym_data -----\n");
	int32_t ret;
	int32_t need_loop = 0;
	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_start(pipe_id), 0);

	vpm_test_context TestContext;

	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.pym_id = 0;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.pipe_id = pipe_id;
	context_info_check(&TestContext);

loop:
	TestContext.work_info.running = 1;
	TestContext.work_info.work_count = 0;
	need_loop = 0;
#ifdef ENABLE_DISPLAY
	if (TestContext.iar_display > 0) {
		ASSERT_EQ(start_iar_display(&TestContext), (int32_t)0);
	}
#endif

	if (TestContext.loop_cnt > 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			EXPECT_EQ(pym_data_worker_func(&TestContext), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test pym_data func loop %d.\n", pipe_id,
				      TestContext.work_info.work_count);
			vin_handle_loop_do(0x1 << pipe_id);
		}
	} else {
		ret = pthread_create(&TestContext.work_info.thid, NULL, pym_data_worker_thread, (void *)(&TestContext));
		vio_gtest_dbg("pipe(%d)Test pym work thread%lu---running.\n", pipe_id, TestContext.work_info.thid);

		vin_handle_init(0x1 << pipe_id);
		sleep(TestContext.run_time);
		vin_handle_deinit();

		TestContext.work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym work thread%lu---try stop.\n", pipe_id, TestContext.work_info.thid);
		pthread_join(TestContext.work_info.thid, NULL);
	}
	EXPECT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);
#ifdef ENABLE_DISPLAY
	if (TestContext.iar_display > 0) {
		ASSERT_EQ(stop_iar_display(&TestContext), (int32_t)0);
	}
#endif

	if (TestContext.cam_start_stop) {
		printf("cam_stop loop again !\n");
		ASSERT_EQ(hb_cam_stop(pipe_id), (int32_t)0);
	}
	if (TestContext.vio_start_stop) {
		printf("vio_stop loop again !\n");
		ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), (int32_t)0);
	}
	if (TestContext.vio_start_stop) {
		ASSERT_EQ(hb_vio_start_pipeline(pipe_id), (int32_t)0);
		TestContext.vio_start_stop--;
		need_loop = 1;
		printf("vio_start loop again !\n");
	}
	if (TestContext.cam_start_stop) {
		printf("cam_start loop again !\n");
		ASSERT_EQ(hb_cam_start(pipe_id), (int32_t)0);
		TestContext.cam_start_stop--;
		need_loop = 1;
	}

	if (need_loop) {
		goto loop;
	}

	ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}
}

TEST_F(VpmScenarioTest, vpm_scenario_isp_pym_data)
{
	vio_gtest_dbg("------- Test case vpm_scenario_isp_pym_data -----\n");
	int32_t ret;
	int32_t need_loop = 0;
	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_start(pipe_id), 0);

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_ISP_YUV_DATA;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	vpm_test_context TestContext_Plus;
	memset(&TestContext_Plus, 0x0, sizeof(vpm_test_context));
	TestContext_Plus.run_time = 10;
	TestContext_Plus.need_dump = 0;
	TestContext_Plus.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext_Plus.work_info.pipe_id = pipe_id;
	TestContext_Plus.work_info.running = 1;
	context_info_check(&TestContext_Plus);

loop:
	TestContext.work_info.running = 1;
	TestContext.work_info.work_count = 0;
	TestContext_Plus.work_info.running = 1;
	TestContext_Plus.work_info.work_count = 0;
	need_loop = 0;
	if (TestContext.loop_cnt != 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			EXPECT_EQ(vapi_isp_data_worker_func(&TestContext), (int32_t)0);
			EXPECT_EQ(pym_data_worker_func(&TestContext_Plus), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test isp&pym work loop %d.\n", pipe_id,
				      TestContext.work_info.work_count);
			vin_handle_loop_do(0x1 << pipe_id);
		}
	} else {
		ret = pthread_create(&TestContext_Plus.work_info.thid, NULL, pym_data_worker_thread,
				     (void *)(&TestContext_Plus));
		vio_gtest_dbg("pipe(%d)Test pym work thread%lu---running.\n", pipe_id, TestContext_Plus.work_info.thid);

		ret = pthread_create(&TestContext.work_info.thid, NULL, vapi_isp_data_worker_thread,
				     (void *)(&TestContext));
		vio_gtest_dbg("pipe(%d)Test isp work thread%lu---running.\n", pipe_id, TestContext.work_info.thid);

		vin_handle_init(0x1 << pipe_id);
		sleep(TestContext.run_time);
		vin_handle_deinit();

		TestContext_Plus.work_info.running = 0;
		TestContext.work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym work thread%lu---try stop.\n", pipe_id,
			      TestContext_Plus.work_info.thid);
		pthread_join(TestContext_Plus.work_info.thid, NULL);
		EXPECT_EQ(TestContext_Plus.error[TestContext_Plus.work_info.data_type], (uint32_t)0);

		vio_gtest_dbg("pipe(%d)Test isp work thread%lu---try stop.\n", pipe_id, TestContext.work_info.thid);
		pthread_join(TestContext.work_info.thid, NULL);
		EXPECT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);
	}

	if (TestContext.cam_start_stop) {
		printf("cam_stop loop again !\n");
		ASSERT_EQ(hb_cam_stop(pipe_id), (int32_t)0);
	}
	if (TestContext.vio_start_stop) {
		printf("vio_stop loop again !\n");
		ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), (int32_t)0);
	}
	if (TestContext.vio_start_stop) {
		ASSERT_EQ(hb_vio_start_pipeline(pipe_id), (int32_t)0);
		TestContext.vio_start_stop--;
		need_loop = 1;
		printf("vio_start loop again !\n");
	}
	if (TestContext.cam_start_stop) {
		printf("cam_start loop again !\n");
		ASSERT_EQ(hb_cam_start(pipe_id), (int32_t)0);
		TestContext.cam_start_stop--;
		need_loop = 1;
	}

	if (need_loop) {
		goto loop;
	}

	ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmScenarioTest, vpm_scenario_isp_gdc_process)
{
	vio_gtest_dbg("------- Test case vpm_scenario_isp_gdc_process -----\n");
	int32_t ret;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	int32_t need_loop = 0;

	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_start(pipe_id), 0);

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = 180;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_ISP_YUV_DATA;
	TestContext.gdc_cfg = "/etc/camsys/res/1080p_180_affine.json";
	context_info_check(&TestContext);

loop:
	need_loop = 0;
	TestContext.work_info.running = 1;
	TestContext.work_info.work_count = 0;

	ASSERT_EQ(gdc_cfg_bin_gen(TestContext.gdc_cfg, NULL, (void **)&cfg_buf, &config_size), 0);
	ASSERT_EQ(hb_vio_set_gdc_cfg(pipe_id, cfg_buf, config_size), 0);
	hb_vio_free_gdc_cfg(cfg_buf);
	ret = pthread_create(&TestContext.work_info.thid, NULL, vapi_isp_data_worker_thread, (void *)(&TestContext));
	vio_gtest_dbg("pipe(%d)Test isp work thread%lu---running.\n", pipe_id, TestContext.work_info.thid);

	vin_handle_init(0x1 << pipe_id);
	sleep(TestContext.run_time);
	vin_handle_deinit();

	TestContext.work_info.running = 0;
	vio_gtest_dbg("pipe(%d)Test isp work thread%lu---try stop.\n", pipe_id, TestContext.work_info.thid);
	pthread_join(TestContext.work_info.thid, NULL);
	EXPECT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);

	if (TestContext.cam_start_stop) {
		printf("cam_stop loop again !\n");
		ASSERT_EQ(hb_cam_stop(pipe_id), (int32_t)0);
	}
	if (TestContext.vio_start_stop) {
		printf("vio_stop loop again !\n");
		ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), (int32_t)0);
	}
	if (TestContext.vio_start_stop) {
		ASSERT_EQ(hb_vio_start_pipeline(pipe_id), (int32_t)0);
		TestContext.vio_start_stop--;
		need_loop = 1;
		printf("vio_start loop again !\n");
	}
	if (TestContext.cam_start_stop) {
		printf("cam_start loop again !\n");
		ASSERT_EQ(hb_cam_start(pipe_id), (int32_t)0);
		TestContext.cam_start_stop--;
		need_loop = 1;
	}

	if (need_loop) {
		printf("loop again !\n");
		goto loop;
	}

	ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmScenarioTest, vpm_scenario_pym_gdc_process)
{
	vio_gtest_dbg("------- Test case vpm_scenario_pym_gdc_process -----\n");
	int32_t ret;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	int32_t need_loop = 0;

	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_start(pipe_id), 0);

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = 180;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_ISP_YUV_DATA;
	TestContext.gdc_cfg = "/etc/camsys/res/1080p_180_affine.json";
	context_info_check(&TestContext);

loop:
	need_loop = 0;
	TestContext.work_info.running = 1;
	ASSERT_EQ(gdc_cfg_bin_gen(TestContext.gdc_cfg, NULL, (void **)&cfg_buf, &config_size), 0);
	ASSERT_EQ(hb_vio_set_gdc_cfg(pipe_id, cfg_buf, config_size), 0);
	hb_vio_free_gdc_cfg(cfg_buf);
	ret = pthread_create(&TestContext.work_info.thid, NULL, pym_data_worker_thread, (void *)(&TestContext));
	vio_gtest_dbg("pipe(%d)Test isp work thread%lu---running.\n", pipe_id, TestContext.work_info.thid);

	vin_handle_init(0x1 << pipe_id);
	sleep(TestContext.run_time);
	vin_handle_deinit();

	TestContext.work_info.running = 0;
	vio_gtest_dbg("pipe(%d)Test isp work thread%lu---try stop.\n", pipe_id, TestContext.work_info.thid);
	pthread_join(TestContext.work_info.thid, NULL);
	EXPECT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);

	if (TestContext.cam_start_stop) {
		printf("cam_stop loop again !\n");
		ASSERT_EQ(hb_cam_stop(pipe_id), (int32_t)0);
	}
	if (TestContext.vio_start_stop) {
		printf("vio_stop loop again !\n");
		ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), (int32_t)0);
	}
	if (TestContext.vio_start_stop) {
		ASSERT_EQ(hb_vio_start_pipeline(pipe_id), (int32_t)0);
		TestContext.vio_start_stop--;
		need_loop = 1;
		printf("vio_start loop again !\n");
	}
	if (TestContext.cam_start_stop) {
		printf("cam_start loop again !\n");
		ASSERT_EQ(hb_cam_start(pipe_id), (int32_t)0);
		TestContext.cam_start_stop--;
		need_loop = 1;
	}
	if (need_loop) {
		printf("loop again !\n");
		goto loop;
	}

	ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmScenarioTest, multi_streams_deinit_init_loop)
{
	vio_gtest_info("------- Test case VpmPymTest multi_streams_deinit_init_loop -----\n");

	for (uint32_t i = 0; i < 10; i++) {
		ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
		}

		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_deinit(cam_index), 0);
		}
		ASSERT_EQ(hb_vio_deinit(), 0);
		vio_gtest_info("------- Test case VpmPymTest multi_streams_deinit_init_loop end -----\n");
	}
}

TEST_F(VpmScenarioTest, multi_streams_copmlex_pym_and_isp_gdc_pym2)
{
	vio_gtest_dbg("------- Test case VpmPymTest multi_streams_copmlex_pym_and_isp_gdc_pym2 -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	int32_t need_loop = 0;
	uint32_t *cfg_buf[HB_VIO_PIPELINE_MAX];
	uint64_t config_size[HB_VIO_PIPELINE_MAX];

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		TestContext[id].gdc_cfg = NULL;
		context_info_check(&TestContext[id]);

		if (((bpu_enable_mask >> id) & 0x0001) == 1) {
			TestContext[id].need_bpu_process = 1;
			vio_gtest_dbg("bpu_enable_mask = %d pipe %d bpu process enable.\n", bpu_enable_mask, id);
		} else {
			TestContext[id].need_bpu_process = 0;
		}

#ifdef ENABLE_DISPLAY
		if (TestContext[id].iar_display > 0) {
			ASSERT_EQ(start_iar_display(&TestContext[id]), (int32_t)0);
		}
#endif
	}

#ifdef ENABLE_BPU
	//bpu_init();
#endif
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_start(id), 0);
		}
	}

	ASSERT_EQ(gdc_cfg_bin_gen(TestContext[0].gdc_cfg, NULL, (void **)&cfg_buf[0], &config_size[0]), 0);
	ASSERT_EQ(hb_vio_set_gdc_cfg(4, cfg_buf[0], config_size[0]), 0);
	hb_vio_free_gdc_cfg(cfg_buf[0]);
	ASSERT_EQ(hb_vio_start_pipeline(4), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 1;
		TestContext[id].work_info.work_count = 0;
		TestContext[id].error[TestContext[id].work_info.data_type] = 0;
		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_data_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---running.\n", id, TestContext[id].work_info.thid);

		if (TestContext[id].isp_show > 0) {
			ret = pthread_create(&TestContext[id].work_info.thid_second, NULL,
					     isp_data_gdc_pym2_worker_thread, (void *)(&TestContext[id]));
			vio_gtest_info("pipe(%d)Test isp work thread %lu---running.\n", id,
				       TestContext[id].work_info.thid_second);
		}
	}

	//vin_handle_init(pipe_mask);
	//sleep(TestContext[0].run_time);
	sleep(run_time);
	//vin_handle_deinit();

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
		vio_gtest_info("pipe(%d)Test pym work thread %lu---join done.\n", id, TestContext[id].work_info.thid);

		if (TestContext[id].isp_show > 0) {
			pthread_join(TestContext[id].work_info.thid_second, NULL);
			vio_gtest_info("pipe(%d)Test isp work thread %lu---running.\n", id,
				       TestContext[id].work_info.thid_second);
		}

		/*
		 * pym stop do ndone wake up may dq failed one frame
		 * so allow little dq fails
		 */
		EXPECT_LE(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_stop(id), 0);
		}
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}
	ASSERT_EQ(hb_vio_stop_pipeline(4), 0);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	}

#ifdef ENABLE_BPU
	//bpu_deinit();
#endif
	ASSERT_EQ(hb_vio_deinit(), 0);
	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		//ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}
}

TEST_F(VpmScenarioTest, multi_streams_pym)
{
	vio_gtest_dbg("------- Test case VpmPymTest multi_streams_pym -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	int32_t need_loop = 0;
	uint32_t *cfg_buf[HB_VIO_PIPELINE_MAX];
	uint64_t config_size[HB_VIO_PIPELINE_MAX];
	int32_t need_bpu = 0;

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);

		vio_gtest_info("TestContext[id].sleep_time = %d\n", TestContext[id].sleep_time);

		if (((bpu_enable_mask >> id) & 0x0001) == 1) {
			TestContext[id].need_bpu_process = 1;
			need_bpu = 1;
			vio_gtest_dbg("bpu_enable_mask = %d pipe %d bpu process enable.\n", bpu_enable_mask, id);
		} else {
			TestContext[id].need_bpu_process = 0;
		}

#ifdef ENABLE_HBPLAYER
		TestContext[id].hb_event = vpm_scenario_event;
		vio_gtest_info("Test prepare  TestContext event (%p).\n", TestContext[id].hb_event);
#endif


#ifdef ENABLE_DISPLAY
		if (TestContext[id].iar_display > 0) {
			ASSERT_EQ(start_iar_display(&TestContext[id]), (int32_t)0);
		}
#endif
	}

#ifdef ENABLE_BPU
	if (need_bpu == 1) {
		vio_gtest_info("------- Test case bpu_init_with_model-----\n");
		ASSERT_EQ(bpu_dnn_init(bpu_hbm_file), 0);
	}
#endif

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		if (TestContext[id].need_gdc_process >= 0) {
			ASSERT_EQ(gdc_cfg_bin_gen(TestContext[id].gdc_cfg, NULL, (void **)&cfg_buf[id],
						  &config_size[id]),
				  0);
			ASSERT_EQ(hb_vio_set_gdc_cfg(id, cfg_buf[id], config_size[id]), 0);
			hb_vio_free_gdc_cfg(cfg_buf[id]);
		}
	}

loop:
	need_loop = 0;

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_start(id), 0);
		}

		TestContext[id].work_info.running = 1;
		TestContext[id].work_info.work_count = 0;
		TestContext[id].error[TestContext[id].work_info.data_type] = 0;
		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_data_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_info("pipe(%d)Test pym work thread %lu---running.\n", id, TestContext[id].work_info.thid);

		if (TestContext[id].isp_show > 0) {
			ret = pthread_create(&TestContext[id].work_info.thid_second, NULL,
					     complex_isp_data_worker_thread, (void *)(&TestContext[id]));
			vio_gtest_info("pipe(%d)Test isp work thread %lu---running.\n", id,
				       TestContext[id].work_info.thid_second);
		}
	}



#ifdef ENABLE_CAM_DIAG
	if (cam_diag_inj) {
		cam_diag_inject_start();
	}
#endif
	//vin_handle_init(pipe_mask);
	//sleep(TestContext[0].run_time);
	sleep(run_time);
	//vin_handle_deinit();
#ifdef ENABLE_CAM_DIAG
	if (cam_diag_inj) {
		cam_diag_inject_stop();
	}
#endif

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
		vio_gtest_info("pipe(%d)Test pym work thread %lu---join done.\n", id, TestContext[id].work_info.thid);

		if (TestContext[id].isp_show > 0) {
			pthread_join(TestContext[id].work_info.thid_second, NULL);
			vio_gtest_info("pipe(%d)Test pym work thread %lu---join done.\n", id,
				       TestContext[id].work_info.thid_second);
		}

		/*
		 * pym stop do ndone wake up may dq failed one frame
		 * so allow little dq fails
		 */
		EXPECT_LE(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (TestContext[id].cam_start_stop) {
			printf("pipe%d cam stop\n", id);
			if (cam_cfg_file != NULL) {
				ASSERT_EQ(hb_cam_stop(id), (int32_t)0);
			}
		}
		if (TestContext[id].vio_start_stop) {
			printf("pipe%d vio stop\n", id);
			ASSERT_EQ(hb_vio_stop_pipeline(id), (int32_t)0);
		}
		if (TestContext[id].vio_start_stop) {
			printf("pipe%d vio start\n", id);
			ASSERT_EQ(hb_vio_start_pipeline(id), (int32_t)0);
			TestContext[id].vio_start_stop--;
			need_loop = 1;
		}
		if (TestContext[id].cam_start_stop) {
			printf("pipe%d cam start\n", id);
			if (cam_cfg_file != NULL) {
				ASSERT_EQ(hb_cam_start(id), 0);
			}
			TestContext[id].cam_start_stop--;
			need_loop = 1;
		}
	}
	if (need_loop) {
		goto loop;
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_stop(id), 0);
		}
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

#ifdef ENABLE_BPU
	if (need_bpu == 1) {
		bpu_dnn_deinit();
	}
#endif

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);
	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}
}

TEST_F(VpmScenarioTest, multi_streams_pym_condition)
{
	vio_gtest_dbg("------- Test case VpmPymTest multi_streams_pym_condition -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	int32_t need_loop = 0;
	uint32_t *cfg_buf[HB_VIO_PIPELINE_MAX];
	uint64_t config_size[HB_VIO_PIPELINE_MAX];
	int32_t need_bpu = 0;

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);

		vio_gtest_info("TestContext[id].sleep_time = %d\n", TestContext[id].sleep_time);

		if (((bpu_enable_mask >> id) & 0x0001) == 1) {
			TestContext[id].need_bpu_process = 1;
			need_bpu = TestContext[id].need_bpu_process;
			vio_gtest_dbg("bpu_enable_mask = %d pipe %d bpu process enable.\n", bpu_enable_mask, id);
		} else {
			TestContext[id].need_bpu_process = 0;
		}

#ifdef ENABLE_HBPLAYER
		TestContext[id].hb_event = vpm_scenario_event;
		vio_gtest_info("Test prepare  TestContext event (%p).\n", TestContext[id].hb_event);
#endif


#ifdef ENABLE_DISPLAY
		if (TestContext[id].iar_display > 0) {
			ASSERT_EQ(start_iar_display(&TestContext[id]), (int32_t)0);
		}
#endif
	}

#ifdef ENABLE_BPU
	if (need_bpu == 1) {
		vio_gtest_info("------- Test case bpu_init_with_model-----\n");
		ASSERT_EQ(bpu_dnn_init(bpu_hbm_file), 0);
	}
#endif

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		if (TestContext[id].need_gdc_process >= 0) {
			ASSERT_EQ(gdc_cfg_bin_gen(TestContext[id].gdc_cfg, NULL, (void **)&cfg_buf[id],
						  &config_size[id]),
				  0);
			ASSERT_EQ(hb_vio_set_gdc_cfg(id, cfg_buf[id], config_size[id]), 0);
			hb_vio_free_gdc_cfg(cfg_buf[id]);
		}
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_start(id), 0);
		}
	}

loop:
	need_loop = 0;

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 1;
		TestContext[id].work_info.work_count = 0;
		TestContext[id].error[TestContext[id].work_info.data_type] = 0;
		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_data_cond_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_info("pipe(%d)Test pym work thread %lu---running.\n", id, TestContext[id].work_info.thid);

		if (TestContext[id].isp_show > 0 && id == 0) {
			ret = pthread_create(&TestContext[id].work_info.thid_second, NULL,
					     isp_data_condition_worker_thread, (void *)(&TestContext[id]));
			vio_gtest_info("pipe(%d)Test isp work thread %lu---running.\n", id,
				       TestContext[id].work_info.thid_second);
		}
	}

	//vin_handle_init(pipe_mask);
	//sleep(TestContext[0].run_time);
	sleep(run_time);
	//vin_handle_deinit();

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
		vio_gtest_info("pipe(%d)Test pym work thread %lu---join done.\n", id, TestContext[id].work_info.thid);

		if (TestContext[id].isp_show > 0) {
			pthread_join(TestContext[id].work_info.thid_second, NULL);
			vio_gtest_info("pipe(%d)Test pym work thread %lu---join done.\n", id,
				       TestContext[id].work_info.thid_second);
		}

		/*
		 * pym stop do ndone wake up may dq failed one frame
		 * so allow little dq fails
		 */
		EXPECT_LE(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (TestContext[id].cam_start_stop) {
			printf("pipe%d cam stop\n", id);
			if (cam_cfg_file != NULL) {
				ASSERT_EQ(hb_cam_stop(id), (int32_t)0);
			}
		}
		if (TestContext[id].vio_start_stop) {
			printf("pipe%d vio stop\n", id);
			ASSERT_EQ(hb_vio_stop_pipeline(id), (int32_t)0);
		}
		if (TestContext[id].vio_start_stop) {
			printf("pipe%d vio start\n", id);
			ASSERT_EQ(hb_vio_start_pipeline(id), (int32_t)0);
			TestContext[id].vio_start_stop--;
			need_loop = 1;
		}
		if (TestContext[id].cam_start_stop) {
			printf("pipe%d cam start\n", id);
			if (cam_cfg_file != NULL) {
				ASSERT_EQ(hb_cam_start(id), 0);
			}
			TestContext[id].cam_start_stop--;
			need_loop = 1;
		}
	}
	if (need_loop) {
		goto loop;
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_stop(id), 0);
		}
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

#ifdef ENABLE_BPU
	if (need_bpu == 1) {
		bpu_dnn_deinit();
	}
#endif

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);
	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}
}


TEST_F(VpmScenarioTest, multi_streams_pym_gdc_mix)
{
	vio_gtest_dbg("------- Test case VpmPymTest multi_streams_pym_gdc_mix -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	int32_t need_loop = 0;

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);

		if (id == 0) {
			TestContext[id].need_gdc_process = -1;
		} else {
			TestContext[id].need_gdc_process = 0;
		}

#ifdef ENABLE_DISPLAY
		if (TestContext[id].iar_display > 0) {
			ASSERT_EQ(start_iar_display(&TestContext[id]), (int32_t)0);
		}
#endif
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/480p_0_affine.json";
		const char *gdc_cfg = gdc_cfg_file;
		if (TestContext[id].gdc_cfg != NULL) {
			gdc_cfg = TestContext[id].gdc_cfg;
			vio_gtest_dbg("Test pipe %d using gdc_cfg %s \n", TestContext[id].work_info.pipe_id, gdc_cfg);
		}

		if (TestContext[id].need_gdc_process >= 0) {
			ASSERT_EQ(gdc_cfg_bin_update(TestContext[id].work_info.pipe_id, gdc_cfg), 0);
			vio_gtest_dbg("pipe(%u)gdc_cfg_bin_update cfg (%s) in first time.\n", TestContext[id].work_info.pipe_id,
					  gdc_cfg);
		}
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_start(id), 0);
		}
	}

loop:
	need_loop = 0;

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 1;
		TestContext[id].work_info.work_count = 0;
		TestContext[id].error[TestContext[id].work_info.data_type] = 0;
		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_data_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---running.\n", id, TestContext[id].work_info.thid);
	}

	//vin_handle_init(pipe_mask);
	//sleep(TestContext[0].run_time);
	sleep(run_time);
	//vin_handle_deinit();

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
		/*
		 * pym stop do ndone wake up may dq failed one frame
		 * so allow little dq fails
		 */
		EXPECT_LE(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (TestContext[id].cam_start_stop) {
			printf("pipe%d cam stop\n", id);
			if (cam_cfg_file != NULL) {
				ASSERT_EQ(hb_cam_stop(id), (int32_t)0);
			}
		}
		if (TestContext[id].vio_start_stop) {
			printf("pipe%d vio stop\n", id);
			ASSERT_EQ(hb_vio_stop_pipeline(id), (int32_t)0);
		}
		if (TestContext[id].vio_start_stop) {
			printf("pipe%d vio start\n", id);
			ASSERT_EQ(hb_vio_start_pipeline(id), (int32_t)0);
			TestContext[id].vio_start_stop--;
			need_loop = 1;
		}
		if (TestContext[id].cam_start_stop) {
			printf("pipe%d cam start\n", id);
			if (cam_cfg_file != NULL) {
				ASSERT_EQ(hb_cam_start(id), 0);
			}
			TestContext[id].cam_start_stop--;
			need_loop = 1;
		}
	}
	if (need_loop) {
		goto loop;
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_stop(id), 0);
		}
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);
	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		//ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}
}

TEST_F(VpmScenarioTest, multi_streams_pym_service)
{
	vio_gtest_dbg("------- Test case VpmPymTest multi_streams_pym_service -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	int32_t need_loop = 0;

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_start(id), 0);
		}
	}

loop:
	need_loop = 0;

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 1;
		TestContext[id].work_info.work_count = 0;
		TestContext[id].error[TestContext[id].work_info.data_type] = 0;
		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_data_service_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---running.\n", id, TestContext[id].work_info.thid);
	}

	//vin_handle_init(pipe_mask);
	//sleep(TestContext[0].run_time);
	sleep(run_time);
	//vin_handle_deinit();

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
		/*
		 * pym stop do ndone wake up may dq failed one frame
		 * so allow little dq fails
		 */
		EXPECT_LE(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}


	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (TestContext[id].cam_start_stop) {
			printf("pipe%d cam stop\n", id);
			if (cam_cfg_file != NULL) {
				ASSERT_EQ(hb_cam_stop(id), (int32_t)0);
			}
		}
		if (TestContext[id].vio_start_stop) {
			printf("pipe%d vio stop\n", id);
			ASSERT_EQ(hb_vio_stop_pipeline(id), (int32_t)0);
		}
		if (TestContext[id].vio_start_stop) {
			printf("pipe%d vio start\n", id);
			ASSERT_EQ(hb_vio_start_pipeline(id), (int32_t)0);
			TestContext[id].vio_start_stop--;
			need_loop = 1;
		}
		if (TestContext[id].cam_start_stop) {
			printf("pipe%d cam start\n", id);
			if (cam_cfg_file != NULL) {
				ASSERT_EQ(hb_cam_start(id), 0);
			}
			TestContext[id].cam_start_stop--;
			need_loop = 1;
		}
	}

	if (need_loop) {
		vio_gtest_info("after restart goto loop >>>>>>>>>>>>>>>.\n");
		goto loop;
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_stop(id), 0);
		}
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);
	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		//ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}
}


TEST_F(VpmScenarioTest, multi_init_start_stop_deinit_service)
{
	vio_gtest_dbg("------- Test case VpmScenarioTest multi_init_start_stop_deinit_service -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	int32_t need_loop = 0;
	int32_t loop_count = 1;


	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].loop_cnt = 10;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
		loop_count = TestContext[id].loop_cnt;
	}

loop:

	loop_count--;

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_start(id), 0);
		}
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 1;
		TestContext[id].work_info.work_count = 0;
		TestContext[id].error[TestContext[id].work_info.data_type] = 0;
		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_data_service_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---running.\n", id, TestContext[id].work_info.thid);
	}

	//vin_handle_init(pipe_mask);
	//sleep(TestContext[0].run_time);
	sleep(run_time);
	//vin_handle_deinit();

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
		/*
		 * pym stop do ndone wake up may dq failed one frame
		 * so allow little dq fails
		 */
		EXPECT_LE(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}


	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_stop(id), 0);
		}
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);
	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		//ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}

	if (loop_count > 0) {
		goto loop;
	}

	
}


TEST_F(VpmScenarioTest, mp_multi_streams_pym_gdc_rotate)
{
	vio_gtest_dbg("------- Test case VpmPymTest mp_multi_streams_pym_gdc_rotate -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	int32_t need_loop = 0;
	uint32_t *cfg_buf[HB_VIO_PIPELINE_MAX];
	uint64_t config_size[HB_VIO_PIPELINE_MAX];

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = 0;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_start(id), 0);
		}
	}

	ASSERT_EQ(hb_vio_start_pipeline(4), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 1;
		TestContext[id].work_info.work_count = 0;
		TestContext[id].error[TestContext[id].work_info.data_type] = 0;
		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_gdc_data_rotate_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---running.\n", id, TestContext[id].work_info.thid);
	}

	//vin_handle_init(pipe_mask);
	//sleep(TestContext[0].run_time);
	//sleep(run_time);
	//vin_handle_deinit();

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
		/*
			* pym stop do ndone wake up may dq failed one frame
			* so allow little dq fails
			*/
		EXPECT_LE(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_stop(id), 0);
		}
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

	ASSERT_EQ(hb_vio_stop_pipeline(4), 0);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);
	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		//ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}
}

TEST_F(VpmScenarioTest, mp_multi_streams_pym_gdc_differ_size)
{
	vio_gtest_dbg("------- Test case VpmPymTest mp_multi_streams_pym_gdc_differ_size -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	int32_t need_loop = 0;
	uint32_t *cfg_buf[HB_VIO_PIPELINE_MAX];
	uint64_t config_size[HB_VIO_PIPELINE_MAX];

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = 0;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_start(id), 0);
		}
	}

	ASSERT_EQ(hb_vio_start_pipeline(4), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 1;
		TestContext[id].work_info.work_count = 0;
		TestContext[id].error[TestContext[id].work_info.data_type] = 0;
		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_gdc_data_differ_size_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---running.\n", id, TestContext[id].work_info.thid);
	}

	//vin_handle_init(pipe_mask);
	//sleep(TestContext[0].run_time);
	//sleep(run_time);
	//vin_handle_deinit();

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
		/*
			* pym stop do ndone wake up may dq failed one frame
			* so allow little dq fails
			*/
		EXPECT_LE(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_stop(id), 0);
		}
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

	ASSERT_EQ(hb_vio_stop_pipeline(4), 0);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);
	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		//ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}
}

TEST_F(VpmScenarioTest, mp_multi_streams_pym_gdc)
{
	vio_gtest_dbg("------- Test case VpmPymTest mp_multi_streams_pym_gdc -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	int32_t need_loop = 0;
	uint32_t *cfg_buf[HB_VIO_PIPELINE_MAX];
	uint64_t config_size[HB_VIO_PIPELINE_MAX];

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = 0;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_start(id), 0);
		}
	}

	ASSERT_EQ(hb_vio_start_pipeline(4), 0);

	for (uint32_t id = 0; id < 1; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 1;
		TestContext[id].work_info.work_count = 0;
		TestContext[id].error[TestContext[id].work_info.data_type] = 0;
		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_gdc_data_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---running.\n", id, TestContext[id].work_info.thid);
	}

	//vin_handle_init(pipe_mask);
	//sleep(TestContext[0].run_time);
	//sleep(run_time);
	//vin_handle_deinit();

	for (uint32_t id = 0; id < 1; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < 1; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		/*
			* pym stop do ndone wake up may dq failed one frame
			* so allow little dq fails
			*/
		EXPECT_LE(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_stop(id), 0);
		}
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

	ASSERT_EQ(hb_vio_stop_pipeline(4), 0);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);
	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		//ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}
}

TEST_F(VpmScenarioTest, mp_multi_streams_pym_gdc_diff)
{
	vio_gtest_dbg("------- Test case VpmPymTest mp_multi_streams_pym_gdc_diff -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	int32_t need_loop = 0;
	uint32_t *cfg_buf[HB_VIO_PIPELINE_MAX];
	uint64_t config_size[HB_VIO_PIPELINE_MAX];

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = 0;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
	}

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_start(id), 0);
		}
	}
	ASSERT_EQ(hb_vio_start_pipeline(5), 0);

	for (uint32_t id = 0; id < 1; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 1;
		TestContext[id].work_info.work_count = 0;
		TestContext[id].error[TestContext[id].work_info.data_type] = 0;
		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_gdc_diff_data_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---running.\n", id, TestContext[id].work_info.thid);
	}

	//vin_handle_init(pipe_mask);
	//sleep(TestContext[0].run_time);
	//sleep(run_time);
	//vin_handle_deinit();

	for (uint32_t id = 0; id < 1; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < 1; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		/*
		 * pym stop do ndone wake up may dq failed one frame
		 * so allow little dq fails
		 */
		EXPECT_LE(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_stop(id), 0);
		}
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}
	ASSERT_EQ(hb_vio_stop_pipeline(5), 0);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);
	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		//ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}
}

TEST_F(VpmScenarioTest, mp_multi_streams_pym_gdc_custom)
{
	vio_gtest_dbg("------- Test case VpmPymTest mp_multi_streams_pym_gdc_custom -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	int32_t need_loop = 0;
	uint32_t *cfg_buf[HB_VIO_PIPELINE_MAX];
	uint64_t config_size[HB_VIO_PIPELINE_MAX];

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = 0;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
	}

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_start(id), 0);
		}
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 1;
		TestContext[id].work_info.work_count = 0;
		TestContext[id].error[TestContext[id].work_info.data_type] = 0;
		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_gdc_custom_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---running.\n", id, TestContext[id].work_info.thid);
	}

	//vin_handle_init(pipe_mask);
	//sleep(TestContext[0].run_time);
	//sleep(run_time);
	//vin_handle_deinit();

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
		/*
		 * pym stop do ndone wake up may dq failed one frame
		 * so allow little dq fails
		 */
		EXPECT_LE(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_stop(id), 0);
		}
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);
	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		//ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}
}

TEST_F(VpmScenarioTest, mp_multi_streams_pym_gdc_2a)
{
	vio_gtest_dbg("------- Test case VpmPymTest mp_multi_streams_pym_gdc_2a -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	int32_t need_loop = 0;
	uint32_t *cfg_buf[HB_VIO_PIPELINE_MAX];
	uint64_t config_size[HB_VIO_PIPELINE_MAX];

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = 0;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_start(id), 0);
		}
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 1;
		TestContext[id].work_info.work_count = 0;
		TestContext[id].error[TestContext[id].work_info.data_type] = 0;
		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_gdc_2a_data_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---running.\n", id, TestContext[id].work_info.thid);
	}

	//vin_handle_init(pipe_mask);
	//sleep(TestContext[0].run_time);
	//sleep(run_time);
	//vin_handle_deinit();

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
		/*
			* pym stop do ndone wake up may dq failed one frame
			* so allow little dq fails
			*/
		EXPECT_LE(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_stop(id), 0);
		}
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);
	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		//ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}
}

TEST_F(VpmScenarioTest, multi_streams_pym_gdc_process)
{
	vio_gtest_dbg("------- Test case VpmPymTest multi_streams_pym_gdc_process -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	int32_t need_loop = 0;
	uint32_t *cfg_buf[HB_VIO_PIPELINE_MAX];
	uint64_t config_size[HB_VIO_PIPELINE_MAX];

	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		ASSERT_EQ(hb_cam_start(id), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;

		TestContext[id].gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";

		context_info_check(&TestContext[id]);

		if (TestContext[id].need_gdc_process >= 0) {
			ASSERT_EQ(gdc_cfg_bin_gen(TestContext[id].gdc_cfg, NULL, (void **)&cfg_buf[id],
						  &config_size[id]),
				  0);
			ASSERT_EQ(hb_vio_set_gdc_cfg(id, cfg_buf[id], config_size[id]), 0);
			hb_vio_free_gdc_cfg(cfg_buf[id]);
		}
	}

#ifdef ENABLE_DISPLAY
	if (TestContext[0].iar_display > 0) {
		ASSERT_EQ(start_idu_display(&TestContext[0]), (int32_t)0);
	}
#endif

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 1;
		TestContext[id].work_info.work_count = 0;
		TestContext[id].error[TestContext[id].work_info.data_type] = 0;
		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_data_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---running.\n", id, TestContext[id].work_info.thid);
	}

	vin_handle_init(pipe_mask);
	//sleep(TestContext[0].run_time);
	sleep(run_time);
	vin_handle_deinit();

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
		/*
		 * pym stop do ndone wake up may dq failed one frame
		 * so allow little dq fails
		 */
		EXPECT_LE(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

#ifdef ENABLE_DISPLAY
	if (TestContext[0].iar_display > 0) {
		ASSERT_EQ(stop_idu_display(&TestContext[0]), (int32_t)0);
	}
#endif

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		//ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}
}

TEST_F(VpmScenarioTest, evm_multi_streams_pym_gdc_process)
{
	vio_gtest_dbg("------- Test case VpmPymTest evm_multi_streams_pym_gdc_process -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	int32_t need_loop = 0;
	uint32_t *cfg_buf[HB_VIO_PIPELINE_MAX];
	uint64_t config_size[HB_VIO_PIPELINE_MAX];

	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		ASSERT_EQ(hb_cam_start(id), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;

		TestContext[id].gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";

		context_info_check(&TestContext[id]);

		if (TestContext[id].need_gdc_process >= 0) {
			ASSERT_EQ(gdc_cfg_bin_gen(TestContext[id].gdc_cfg, NULL, (void **)&cfg_buf[id],
						  &config_size[id]),
				  0);
			ASSERT_EQ(hb_vio_set_gdc_cfg(id, cfg_buf[id], config_size[id]), 0);
			hb_vio_free_gdc_cfg(cfg_buf[id]);
		}
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 1;
		TestContext[id].work_info.work_count = 0;
		TestContext[id].error[TestContext[id].work_info.data_type] = 0;
		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_data_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---running.\n", id, TestContext[id].work_info.thid);
	}

	vin_handle_init(pipe_mask);
	//sleep(TestContext[0].run_time);
	sleep(run_time);
	vin_handle_deinit();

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
		/*
		 * pym stop do ndone wake up may dq failed one frame
		 * so allow little dq fails
		 */
		EXPECT_LE(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		//ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}
}

TEST_F(VpmScenarioTest, evm_mipi_bypass_multi_streams_pym)
{
	vio_gtest_dbg("------- evm_mipi_bypass_multi_streams_pym -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	int32_t need_loop = 0;

	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);

#ifdef ENABLE_DISPLAY
		if (TestContext[id].iar_display > 0) {
			ASSERT_EQ(start_iar_display(&TestContext[id]), (int32_t)0);
		}
#endif
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		ASSERT_EQ(hb_cam_start(id), 0);
	}

loop:
	need_loop = 0;

	for (uint32_t id = 1; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 1;
		TestContext[id].work_info.work_count = 0;
		TestContext[id].error[TestContext[id].work_info.data_type] = 0;
		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_data_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---running.\n", id, TestContext[id].work_info.thid);
	}

	vin_handle_init(pipe_mask);
	//sleep(TestContext[0].run_time);
	sleep(run_time);
	vin_handle_deinit();

	for (uint32_t id = 1; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 1; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		/*
		 * pym stop do ndone wake up may dq failed one frame
		 * so allow little dq fails
		 */
		EXPECT_LE(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (TestContext[id].cam_start_stop) {
			printf("pipe%d cam stop\n", id);
			ASSERT_EQ(hb_cam_stop(id), (int32_t)0);
		}
		if (TestContext[id].vio_start_stop) {
			printf("pipe%d vio stop\n", id);
			ASSERT_EQ(hb_vio_stop_pipeline(id), (int32_t)0);
		}
		if (TestContext[id].vio_start_stop) {
			printf("pipe%d vio start\n", id);
			ASSERT_EQ(hb_vio_start_pipeline(id), (int32_t)0);
			TestContext[id].vio_start_stop--;
			need_loop = 1;
		}
		if (TestContext[id].cam_start_stop) {
			printf("pipe%d cam start\n", id);
			ASSERT_EQ(hb_cam_start(id), (int32_t)0);
			TestContext[id].cam_start_stop--;
			need_loop = 1;
		}
	}
	if (need_loop) {
		goto loop;
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		//ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}
}

TEST_F(VpmScenarioTest, multi_streams_isp)
{
	vio_gtest_dbg("------- Test case VpmIspTest multi_vpm_isp_getdata -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_ISP_YUV_DATA;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
#ifdef ENABLE_HBPLAYER
		TestContext[id].hb_event = vpm_scenario_event;
		vio_gtest_info("Test prepare  TestContext event (%p).\n", TestContext[id].hb_event);
#endif
	}
	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_start(id), 0);
		}
		vio_gtest_dbg("------- id = %d -pipe_mask-%d---\n", id, pipe_mask);

		ret = pthread_create(&TestContext[id].work_info.thid, NULL, vapi_isp_data_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test isp work thread %lu---running.\n", id, TestContext[id].work_info.thid);
	}

	//sleep(TestContext[0].run_time);
	sleep(run_time);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test isp work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test isp work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (cam_cfg_file != NULL) {
			ASSERT_EQ(hb_cam_stop(id), 0);
		}
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmScenarioTest, multi_streams_data)
{
	vio_gtest_dbg("------- Test case VpmPymTest multi_streams_data -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_ISP_YUV_DATA;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		ASSERT_EQ(hb_cam_start(id), 0);

		if (TestContext[id].work_info.data_type == HB_VIO_ISP_YUV_DATA ||
		    TestContext[id].work_info.data_type == HB_VIO_ISP_RAW_DATA) {
			ret = pthread_create(&TestContext[id].work_info.thid, NULL, vapi_isp_data_worker_thread,
					     (void *)(&TestContext[id]));
			vio_gtest_dbg("pipe(%d)Test isp work thread%lu---running.\n", id,
				      TestContext[id].work_info.thid);
		} else {
			ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_data_worker_thread,
					     (void *)(&TestContext[id]));
			vio_gtest_dbg("pipe(%d)Test pym work thread %lu---running.\n", id,
				      TestContext[id].work_info.thid);
		}
	}

	vin_handle_init(pipe_mask);
	//sleep(TestContext[0].run_time);
	sleep(run_time);
	vin_handle_deinit();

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
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		//ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}
}

TEST_F(VpmScenarioTest, multi_streams_emb_data)
{
	vio_gtest_dbg("------- Test case VpmPymTest multi_streams_emb_data -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	vpm_test_context TestContext_vin[HB_VIO_PIPELINE_MAX] = {0};

	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);

		memset(&TestContext_vin[id], 0x0, sizeof(vpm_test_context));
		context_info_check(&TestContext_vin[id]);
		TestContext_vin[id].run_time = 10;
		TestContext_vin[id].need_gdc_process = -1;
		TestContext_vin[id].need_pym_process = 0;
		TestContext_vin[id].work_info.pipe_id = id;
		TestContext_vin[id].work_info.data_type = HB_VIO_EMBED_DATA;
		TestContext_vin[id].work_info.running = 1;
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		ASSERT_EQ(hb_cam_start(id), 0);

		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_data_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---running.\n", id, TestContext[id].work_info.thid);
		ret = pthread_create(&TestContext_vin[id].work_info.thid, NULL, cim_data_worker_thread,
				     (void *)(&TestContext_vin[id]));
		vio_gtest_dbg("pipe(%d)Test cim work thread %lu---running.\n", id, TestContext_vin[id].work_info.thid);
	}

	vin_handle_init(pipe_mask);
	//sleep(TestContext[0].run_time);
	sleep(run_time);
	vin_handle_deinit();

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);

		TestContext_vin[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test vin work thread %lu---try stop.\n", id, TestContext_vin[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext_vin[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test vin work thread %lu---join done.\n", id,
			      TestContext_vin[id].work_info.thid);
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		EXPECT_EQ(TestContext_vin[id].error[TestContext_vin[id].work_info.data_type], (uint32_t)0);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		//ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}
}

TEST_F(VpmScenarioTest, multi_streams_emb_info)
{
	vio_gtest_dbg("------- Test case VpmPymTest multi_streams_emb_info -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	vpm_test_context TestContext_vin[HB_VIO_PIPELINE_MAX] = {0};

	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);

		memset(&TestContext_vin[id], 0x0, sizeof(vpm_test_context));
		context_info_check(&TestContext_vin[id]);
		TestContext_vin[id].run_time = 10;
		TestContext_vin[id].need_gdc_process = -1;
		TestContext_vin[id].need_pym_process = 0;
		TestContext_vin[id].work_info.pipe_id = id;
		TestContext_vin[id].work_info.data_type = HB_VIO_EMBED_INFO;
		TestContext_vin[id].work_info.running = 1;
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		ASSERT_EQ(hb_cam_start(id), 0);

		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_data_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---running.\n", id, TestContext[id].work_info.thid);
		ret = pthread_create(&TestContext_vin[id].work_info.thid, NULL, cim_data_worker_thread,
				     (void *)(&TestContext_vin[id]));
		vio_gtest_dbg("pipe(%d)Test cim work thread %lu---running.\n", id, TestContext_vin[id].work_info.thid);
	}

	vin_handle_init(pipe_mask);
	//sleep(TestContext[0].run_time);
	sleep(run_time);
	vin_handle_deinit();

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);

		TestContext_vin[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test vin work thread %lu---try stop.\n", id, TestContext_vin[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext_vin[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test vin work thread %lu---join done.\n", id,
			      TestContext_vin[id].work_info.thid);
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		EXPECT_EQ(TestContext_vin[id].error[TestContext_vin[id].work_info.data_type], (uint32_t)0);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		//ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}
}

TEST_F(VpmScenarioTest, evm_multi_streams_set_mipi_tx)
{
	vio_gtest_dbg("------- Test case VpmPymTest evm_multi_streams_set_mipi_tx -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
	}

	ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	vin_handle_init(pipe_mask);
	sleep(run_time);
	vin_handle_deinit();

	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
}

TEST_F(VpmScenarioTest, api_test_hb_vio_json_missmatch_gdc)
{
	vio_gtest_dbg("Test case VpmGdcTest api_test_hb_vio_json_missmatch_gdc.\n");
	int32_t ret;
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 0;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = 0;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 10;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	TestContext.work_info.data_type = HB_VIO_GDC_DATA;
	context_info_check(&TestContext);

	hb_vio_buffer_t buf = {0};
	hb_vio_buffer_t dst_buf;
	gdc_config_t gdc_cfg = {0};

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	buf.img_info.buf_index = 0;
	buf.img_info.pipeline_id = 0;
	buf.img_info.data_type = HB_VIO_GDC_DATA;
	buf.img_addr.paddr[0] = 1;

	ASSERT_EQ(hb_vio_run_gdc(pipe_id, &buf, &dst_buf, 0), -HB_VIO_GDC_NULL_POINTER);
	ASSERT_EQ(hb_vio_run_gdc_opt(pipe_id, 0, &buf, &dst_buf, 0), -HB_VIO_GDC_NULL_POINTER);
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, 0, &gdc_cfg, &buf, &dst_buf, 0), -HB_VIO_GDC_NULL_POINTER);
	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, 0, &gdc_cfg, &buf, &dst_buf, 0), -HB_VIO_GDC_NULL_POINTER);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmScenarioTest, api_test_hb_vio_set_gdc_cfg_size_invalid)
{
	vio_gtest_dbg("Test case VpmScenarioTest api_test_hb_vio_set_gdc_cfg_size_invalid.\n");
	int32_t ret;
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 0;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = 0;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 10;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	TestContext.work_info.data_type = HB_VIO_GDC_DATA;
	context_info_check(&TestContext);

	uint32_t cfg_buf;

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_set_gdc_cfg(pipe_id, &cfg_buf, 64 * 1024 + 1), -HB_VIO_GDC_SET_CFG_SIZE_INVALID);
	ASSERT_EQ(hb_vio_set_gdc_cfg(pipe_id, &cfg_buf, 0), -HB_VIO_GDC_SET_CFG_SIZE_INVALID);

	ASSERT_EQ(hb_vio_set_gdc_cfg_opt(pipe_id, 0, &cfg_buf, 64 * 1024 + 1), -HB_VIO_GDC_SET_CFG_SIZE_INVALID);
	ASSERT_EQ(hb_vio_set_gdc_cfg_opt(pipe_id, 0, &cfg_buf, 0), -HB_VIO_GDC_SET_CFG_SIZE_INVALID);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmScenarioTest, api_test_hb_vio_run_gdc_adv)
{
	vio_gtest_info("Test case vpm_api_test : api_test_hb_vio_run_gdc_adv.\n");

	uint32_t pipe_id = 0;
	hb_vio_buffer_t gdc_dst_buf;
	uint32_t gdc_id = 0;
	gdc_config_t gdc_cfg;

	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 7760;
	void *gdc_cfg_vaddr = NULL;
	hb_mem_common_buf_t hb_common_buf;
	int64_t alloc_flags = 0;
	alloc_flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
		      HB_MEM_USAGE_CACHED;

	vpm_hb_mem_init();

	gdc_cfg.input_width = 1920;
	gdc_cfg.input_height = 1080;
	gdc_cfg.input_stride = 1920;
	gdc_cfg.output_width = 1920;
	gdc_cfg.output_height = 1080;
	gdc_cfg.output_stride = 1920;
	gdc_cfg.div_width = 0;
	gdc_cfg.div_height = 0;
	gdc_cfg.sequential_mode = 0;
	gdc_cfg.total_planes = 2;
	gdc_cfg.config_size = config_size;

	memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
	ASSERT_EQ(hb_mem_alloc_com_buf(config_size, alloc_flags, &hb_common_buf), 0);
	gdc_cfg_vaddr = hb_common_buf.virt_addr;
	gdc_cfg.config_addr = (uint64_t)hb_common_buf.virt_addr;

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	gdc_id = 0;

	hb_vio_buffer_t feedback_src = {0};
	feedback_src.img_info.buf_index = -1;
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &feedback_src, &gdc_dst_buf, 0),
		  -HB_VIO_RUN_INVALID_INPUT_BUF);

	feedback_src.img_info.pipeline_id = 16;
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &feedback_src, &gdc_dst_buf, 0),
		  -HB_VIO_RUN_INVALID_INPUT_BUF);

	feedback_src.img_info.data_type = HB_VIO_DATA_TYPE_MAX;
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &feedback_src, &gdc_dst_buf, 0),
		  -HB_VIO_RUN_INVALID_INPUT_BUF);

	feedback_src.img_addr.paddr[0] = 0;
	ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, gdc_id, &gdc_cfg, &feedback_src, &gdc_dst_buf, 0),
		  -HB_VIO_RUN_INVALID_INPUT_BUF);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);

	hb_mem_free_buf_with_vaddr((uint64_t)gdc_cfg_vaddr);
	vpm_hb_mem_deinit();
}

TEST_F(VpmScenarioTest, api_test_hb_vio_json_missmatch_isp)
{
	vio_gtest_dbg("Test case VpmGdcTest api_test_hb_vio_json_missmatch_gdc.\n");
	int32_t ret;
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 0;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = 0;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 10;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	TestContext.work_info.data_type = HB_VIO_ISP_YUV_DATA;
	context_info_check(&TestContext);

	hb_vio_buffer_t buf;
	buf.img_info.buf_index = 0;
	buf.img_info.pipeline_id = 0;
	buf.img_info.data_type = HB_VIO_SIF_FEEDBACK_SRC_DATA;
	buf.img_addr.paddr[0] = 1;

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_vio_run_raw(pipe_id, &buf, 0), -HB_VIO_ISP_NULL_POINTER);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmScenarioTest, api_test_hb_vio_json_missmatch_pym)
{
	vio_gtest_dbg("Test case VpmGdcTest api_test_hb_vio_json_missmatch_gdc.\n");
	int32_t ret;
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 0;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = 0;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 10;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	context_info_check(&TestContext);

	hb_vio_buffer_t buf = {0};
	buf.img_info.buf_index = 0;
	buf.img_info.pipeline_id = 0;
	buf.img_info.data_type = HB_VIO_PYM_FEEDBACK_SRC_DATA;
	buf.img_addr.paddr[0] = 1;

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_vio_run_pym(pipe_id, &buf), -HB_VIO_PYM_NULL_POINTER);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}
