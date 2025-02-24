#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include "common_utils.h"
#include <stdlib.h>
#include <time.h>
#include <string>
#include <stdint.h>
#include "hb_powerctl.h"
#include "gtest/gtest.h"
#include "vpm_pym_case.h"
#include "hb_vin_data_info.h"
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"
#include "hb_isp_internal.h"
#include "hb_comm_isp.h"
#include "hb_vpm_common.h"
#include "frame_info_state_check.h"

#define vio_test_pr_fmt(fmt) "[SUSPEND VIO TC]:[%s][%d]" fmt, __func__, __LINE__

using namespace ::testing;

class VpmVioSuspendTest : public testing::Test {
	protected:
	virtual void SetUp()
	{
		std::cout << "SetUp VpmVioSuspendTest case" << std::endl;
	}

	virtual void TearDown()
	{
		std::cout << "TearDown VpmVioSuspendTest case" << std::endl;
	}

	public:
};

static vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

int32_t vio_suspned_init(void)
{
	int32_t ret;
	if (pipe_mask == (uint32_t)0)
		return -1;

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

	if (hb_vio_init(vio_cfg_file) != 0)
		return -1;
	if (cam_cfg_file != NULL) {
		if (hb_cam_init(cam_index, cam_cfg_file) != 0)
			return -1;
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (hb_vio_start_pipeline(id) != 0)
			return -1;
		if (cam_cfg_file != NULL) {
			if (hb_cam_start(id) != 0)
				return -1;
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
	return 0;
}

int32_t vio_suspned_deint(void)
{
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
		printf("pipe(%d)Test pym work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		/*
		 * pym stop do ndone wake up may dq failed one frame
		 * so allow little dq fails
		 */
		if (TestContext[id].error[TestContext[id].work_info.data_type] > (uint32_t)0)
			return -1;
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (cam_cfg_file != NULL) {
			if (hb_cam_stop(id) != 0)
				return -1;
		}
		if (hb_vio_stop_pipeline(id) != 0)
			return -1;
	}
	if (cam_cfg_file != NULL) {
		if (hb_cam_deinit(cam_index) != 0)
			return -1;
	}
	if (hb_vio_deinit() != 0)
		return -1;
	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		//ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}
	return 0;
}



int32_t vio_pwr_callback(pwr_act_t act, void *arg)
{
	printf("%s, act: %d, arg: %p\n", __func__, act, arg);
	if (act == 0) {
		if (vio_suspned_deint() == 0)
			printf("vio_suspned_init success\n");
		else
			printf("vio_suspned_init faild\n");
	} else {
		if (vio_suspned_init() ==0)
			printf("vio_suspned_deint success\n");
		else
			printf("vio_suspned_deint faild\n");
	}
	return 0;
}

TEST_F(VpmVioSuspendTest, vpm_vio_suspend_test) {
	struct hb_power_cb_handle *chandle;

	chandle = hb_powerctl_register_notify(vio_pwr_callback, NULL);
	if (!chandle) {
		perror("failed to register callback");
		ASSERT_EQ(0, -1);
	}
	ASSERT_EQ(vio_suspned_init(), 0);
	sleep(300);
	(void)hb_powerctl_unregister_notify(chandle);

	ASSERT_EQ(vio_suspned_deint(), 0);
}