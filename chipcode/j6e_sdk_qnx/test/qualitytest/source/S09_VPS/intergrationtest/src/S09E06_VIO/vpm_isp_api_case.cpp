#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>

#include "gtest/gtest.h"
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "vpm_test.h"
#include "common_utils.h"
#include "hb_api_isp.h"
#include "hbn_api_isp.h"
#include "hb_mem_mgr.h"
#include "vapi_isp_case.h"
#include "hb_isp_internal.h"

#include "util_crc16.h" //fast ccitt


#define vio_test_pr_fmt(fmt) "[VIO TEST VPM API TC]:[%s][%d]" fmt, __func__, __LINE__
typedef struct ae_stats_info_s {
	uint32_t stats[1024];
} ae_stats_info_t;


#define api_test_hb_isp_run_algo(x, y) TEST_F(x, y)
#define api_test_hb_isp_pause_algo(x, y) TEST_F(x, y)
#define api_test_hb_isp_module_control(x, y) TEST_F(x, y)
#define api_test_hb_isp_ae_statistics(x, y) TEST_F(x, y)
#define api_test_hb_isp_awb_statistics(x, y) TEST_F(x, y)
#define api_test_hb_isp_command(x, y) TEST_F(x, y)
#define api_test_hb_isp_context(x, y) TEST_F(x, y)
#define api_test_hb_isp_ae_info(x, y) TEST_F(x, y)
#define api_test_hb_isp_awb_info(x, y) TEST_F(x, y)
#define api_test_hb_isp_get_version(x, y) TEST_F(x, y)
#define api_test_hb_isp_get_2a_info(x, y) TEST_F(x, y)
#define api_test_hb_isp_get_ae5bin_statistics(x, y) TEST_F(x, y)
#define api_test_hb_isp_calibration_param(x, y) TEST_F(x, y)

#define api_test_hb_isp_algo_mp(x, y) TEST_F(x, y)
#define api_test_hb_isp_module_control_mp(x, y) TEST_F(x, y)
#define api_test_hb_isp_ae_statistics_mp(x, y) TEST_F(x, y)
#define api_test_hb_isp_awb_statistics_mp(x, y) TEST_F(x, y)
#define api_test_hb_isp_get_2a_info_mp(x, y) TEST_F(x, y)
#define api_test_hb_isp_ae_info_mp(x, y) TEST_F(x, y)
#define api_test_hb_isp_awb_info_mp(x, y) TEST_F(x, y)

#define api_test_hbn_isp_get_algo(x, y) TEST_F(x, y)
#define api_test_hbn_isp_set_algo(x, y) TEST_F(x, y)
#define api_test_hbn_isp_module_control(x, y) TEST_F(x, y)
#define api_test_hbn_isp_ae_statistics(x, y) TEST_F(x, y)
#define api_test_hbn_isp_awb_statistics(x, y) TEST_F(x, y)
#define api_test_hbn_isp_command(x, y) TEST_F(x, y)
#define api_test_hbn_isp_context(x, y) TEST_F(x, y)
#define api_test_hbn_isp_ae_info(x, y) TEST_F(x, y)
#define api_test_hbn_isp_awb_info(x, y) TEST_F(x, y)
#define api_test_hbn_isp_get_version(x, y) TEST_F(x, y)
#define api_test_hbn_isp_get_2a_info(x, y) TEST_F(x, y)
#define api_test_hbn_isp_get_ae5bin_statistics(x, y) TEST_F(x, y)
#define api_test_hbn_isp_calibration_param(x, y) TEST_F(x, y)

using namespace ::testing;
#define TEST_OBJECTIVES(_name)              \
	{                                   \
		puts("------------------"); \
		puts(_name);                \
		puts("------------------"); \
	}

class VpmISPApiTest : public testing::Test {
    protected:
	virtual void SetUp()
	{
		std::cout << "SetUp VpmApiTest case" << std::endl;
		m_pipeid = 0;
	}

	virtual void TearDown()
	{
		std::cout << "TearDown VpmApiTest case" << std::endl;
	}

    public:
	uint32_t m_pipeid;
};

#define BIT(i) (1UL << (i))

static inline unsigned long BITFIELD(const size_t x)
{
	return (x >= sizeof(unsigned long) * 8) ? (unsigned long)-1 :
						  (BIT(x)) - 1;
}

#define BF_GET(y, start, len) (((y) >> (start)) & BITFIELD(len))


api_test_hb_isp_run_algo(VpmISPApiTest, vpm_api_test_hb_isp_run_algo)
{
	vio_gtest_err("Test case vpm_isp_api_test : vpm_isp_init.\n");
	std::cout << "TEST_F VpmIspTest vpm_isp_file_raw_feedback" << std::endl;
	uint32_t pipeline_id;
	isp_cmd_api_t cmd_api;

	// normal
	EXPECT_EQ(hb_isp_run_algo(10), -HB_VIO_ISP_NOT_INIT);
	//ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_start(pipe_id), 0);

	// normal
	EXPECT_EQ(hb_isp_run_algo(0), HB_SUCCESS);
	cmd_api.dir = ISP_CMD_DIR_GET;
	cmd_api.cmd = ISP_CMD_SYSTEM_MANUAL_EXPOSURE;
	cmd_api.cmd_type = ISP_CMD_TYPE_TSYSTEM;
	EXPECT_EQ(hb_isp_command(0, &cmd_api), HB_SUCCESS);
	EXPECT_EQ(cmd_api.ret_value, 0);
	cmd_api.cmd = ISP_CMD_SYSTEM_MANUAL_INTEGRATION_TIME;
	EXPECT_EQ(hb_isp_command(0, &cmd_api), HB_SUCCESS);
	EXPECT_EQ(cmd_api.ret_value, 0);
	cmd_api.cmd = ISP_CMD_SYSTEM_MANUAL_SENSOR_ANALOG_GAIN;
	EXPECT_EQ(hb_isp_command(0, &cmd_api), HB_SUCCESS);
	EXPECT_EQ(cmd_api.ret_value, 0);
	cmd_api.cmd = ISP_CMD_SYSTEM_MANUAL_SENSOR_DIGITAL_GAIN;
	EXPECT_EQ(hb_isp_command(0, &cmd_api), HB_SUCCESS);
	EXPECT_EQ(cmd_api.ret_value, 0);
	cmd_api.cmd = ISP_CMD_SYSTEM_MANUAL_ISP_DIGITAL_GAIN;
	EXPECT_EQ(hb_isp_command(0, &cmd_api), HB_SUCCESS);
	EXPECT_EQ(cmd_api.ret_value, 0);
	cmd_api.cmd = ISP_CMD_SYSTEM_MANUAL_AWB;
	EXPECT_EQ(hb_isp_command(0, &cmd_api), HB_SUCCESS);
	EXPECT_EQ(cmd_api.ret_value, 0);
	// repeat
	EXPECT_EQ(hb_isp_run_algo(0), HB_SUCCESS);
	EXPECT_EQ(hb_isp_run_algo(0), HB_SUCCESS);

	TEST_OBJECTIVES("pipeline_id gt 15");
	pipeline_id = 24;
	EXPECT_EQ(hb_isp_run_algo(pipeline_id), -HB_VIO_ISP_ILLEGAL_PARAM);

	TEST_OBJECTIVES("pipeline_id uninitialized");
	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);

	//EXPECT_EQ(hb_isp_run_algo(0), -HB_VIO_ISP_NOT_INIT);
	//EXPECT_EQ(hb_isp_run_algo(1), -HB_VIO_ISP_NOT_INIT);
}

api_test_hb_isp_pause_algo(VpmISPApiTest, vpm_api_test_hb_isp_pause_algo)
{
	vio_gtest_err("Test case vpm_isp_api_test : vpm_isp_init.\n");
	std::cout << "TEST_F VpmIspTest vpm_isp_file_raw_feedback" << std::endl;
	uint32_t pipeline_id;
	isp_cmd_api_t cmd_api;

	//ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_start(pipe_id), 0);

	TEST_OBJECTIVES("not run_algo");
	EXPECT_EQ(hb_isp_pause_algo(pipe_id), HB_SUCCESS);

	// nomal
	EXPECT_EQ(hb_isp_run_algo(pipe_id), HB_SUCCESS);

	TEST_OBJECTIVES("pipeline_id gt 24");
	pipeline_id = 24;
	EXPECT_EQ(hb_isp_pause_algo(pipeline_id), -HB_VIO_ISP_ILLEGAL_PARAM);

	// normal
	pipeline_id = 0;
	EXPECT_EQ(hb_isp_pause_algo(pipeline_id), HB_SUCCESS);
	cmd_api.dir = ISP_CMD_DIR_GET;
	cmd_api.cmd = ISP_CMD_SYSTEM_MANUAL_EXPOSURE;
	cmd_api.cmd_type = ISP_CMD_TYPE_TSYSTEM;
	EXPECT_EQ(hb_isp_command(0, &cmd_api), HB_SUCCESS);
	EXPECT_EQ(cmd_api.ret_value, 1);
	cmd_api.cmd = ISP_CMD_SYSTEM_MANUAL_INTEGRATION_TIME;
	EXPECT_EQ(hb_isp_command(0, &cmd_api), HB_SUCCESS);
	EXPECT_EQ(cmd_api.ret_value, 1);
	cmd_api.cmd = ISP_CMD_SYSTEM_MANUAL_SENSOR_ANALOG_GAIN;
	EXPECT_EQ(hb_isp_command(0, &cmd_api), HB_SUCCESS);
	EXPECT_EQ(cmd_api.ret_value, 1);
	cmd_api.cmd = ISP_CMD_SYSTEM_MANUAL_SENSOR_DIGITAL_GAIN;
	EXPECT_EQ(hb_isp_command(0, &cmd_api), HB_SUCCESS);
	EXPECT_EQ(cmd_api.ret_value, 1);
	cmd_api.cmd = ISP_CMD_SYSTEM_MANUAL_ISP_DIGITAL_GAIN;
	EXPECT_EQ(hb_isp_command(0, &cmd_api), HB_SUCCESS);
	EXPECT_EQ(cmd_api.ret_value, 1);
	cmd_api.cmd = ISP_CMD_SYSTEM_MANUAL_AWB;
	EXPECT_EQ(hb_isp_command(0, &cmd_api), HB_SUCCESS);
	EXPECT_EQ(cmd_api.ret_value, 1);
	// repeat
	EXPECT_EQ(hb_isp_pause_algo(pipeline_id), HB_SUCCESS);
	EXPECT_EQ(hb_isp_pause_algo(pipeline_id), HB_SUCCESS);

	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

api_test_hb_isp_algo_mp(VpmISPApiTest, mp_vpm_api_test_hb_isp_algo)
{
	vio_gtest_err("Test case vpm_isp_api_test : vpm_isp_init.\n");
	std::cout << "TEST_F VpmIspTest vpm_isp_file_raw_feedback" << std::endl;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 50;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 0;
	TestContext.pym_id = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_ISP_YUV_DATA;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	// normal
	EXPECT_EQ(hb_isp_run_algo(0), HB_SUCCESS);
	// repeat
	EXPECT_EQ(hb_isp_pause_algo(0), HB_SUCCESS);
}

api_test_hb_isp_module_control(VpmISPApiTest, vpm_api_test_hb_isp_module_control)
{
	vio_gtest_err("Test case vpm_isp_api_test : vpm_isp_init.\n");
	std::cout << "TEST_F VpmIspTest vpm_isp_file_raw_feedback" << std::endl;
	isp_module_ctrl_u unModCtrl;
	isp_module_ctrl_u get_unModCtrl;

	//ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_start(pipe_id), 0);

	// not set_module_control
	EXPECT_EQ(hb_isp_get_module_control(0, &unModCtrl), HB_SUCCESS);
	printf("pipeline = %d, unModCtrl.isp_module_ctrl_reg1.u32Key = %d\n", 0, unModCtrl.isp_module_ctrl_reg1.u32Key);

	// normal
	unModCtrl.isp_module_ctrl_reg1.u32Key = 0xb967ffe4;
	EXPECT_EQ(hb_isp_set_module_control(0, &unModCtrl), HB_SUCCESS);
	EXPECT_EQ(hb_isp_get_module_control(0, &get_unModCtrl), HB_SUCCESS);
	EXPECT_EQ(unModCtrl.isp_module_ctrl_reg1.u32Key, get_unModCtrl.isp_module_ctrl_reg1.u32Key);

	// repeat
	unModCtrl.isp_module_ctrl_reg1.bitBypassInputFormatter = 1;
	EXPECT_EQ(hb_isp_set_module_control(0, &unModCtrl), HB_SUCCESS);

	TEST_OBJECTIVES("set&get unModCtrl eq NULL");
	EXPECT_EQ(hb_isp_set_module_control(0, NULL), -HB_VIO_ISP_NULL_POINTER);
	EXPECT_EQ(hb_isp_get_module_control(0, NULL), -HB_VIO_ISP_NULL_POINTER);

	TEST_OBJECTIVES("pipeline_id eq 24");
	EXPECT_EQ(hb_isp_set_module_control(24, &unModCtrl), -HB_VIO_ISP_ILLEGAL_PARAM);
	EXPECT_EQ(hb_isp_get_module_control(24, &unModCtrl), -HB_VIO_ISP_ILLEGAL_PARAM);

	TEST_OBJECTIVES("pipeline_id uninitialized");
	EXPECT_EQ(hb_isp_set_module_control(7, &unModCtrl), -HB_VIO_ISP_NOT_INIT);

	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);

	EXPECT_EQ(hb_isp_set_module_control(0, &unModCtrl), -HB_VIO_ISP_NOT_INIT);
}
api_test_hb_isp_module_control_mp(VpmISPApiTest, mp_vpm_api_test_hb_isp_module_control)
{
	vio_gtest_err("Test case vpm_isp_api_test : vpm_isp_init.\n");
	std::cout << "TEST_F VpmIspTest vpm_isp_file_raw_feedback" << std::endl;
	isp_module_ctrl_u unModCtrl;
	isp_module_ctrl_u get_unModCtrl;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 50;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 0;
	TestContext.pym_id = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_ISP_YUV_DATA;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	unModCtrl.isp_module_ctrl_reg1.u32Key = 0xb967ffe4;
	EXPECT_EQ(hb_isp_set_module_control(0, &unModCtrl), HB_SUCCESS);
	EXPECT_EQ(hb_isp_get_module_control(0, &get_unModCtrl), HB_SUCCESS);
	EXPECT_EQ(unModCtrl.isp_module_ctrl_reg1.u32Key, get_unModCtrl.isp_module_ctrl_reg1.u32Key);
}

api_test_hb_isp_ae_statistics(VpmISPApiTest, vpm_api_test_hb_isp_ae_statistics)
{
	vio_gtest_err("Test case vpm_isp_api_test : vpm_isp_init.\n");
	std::cout << "TEST_F VpmIspTest vpm_isp_file_raw_feedback" << std::endl;
	int time_out = 3000;
	isp_statistics_t ae_statistics;

	//ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_start(pipe_id), 0);

	//// normal
	// EXPECT_EQ(hb_isp_get_ae_statistics(pipeline_id, &ae_statistics, time_out), HB_SUCCESS);
	// printf("statistics.crc_en = %d\n", ae_statistics.crc_en);
	// printf("statistics.data = %#x\n", ae_statistics.data);
	// printf("statistics.len = %d\n", ae_statistics.len);
	// printf("statistics.frame_id = %d\n", ae_statistics.frame_id);
	// printf("statistics.timestamp = %llu\n", ae_statistics.timestamp);
	// printf("statistics.buf_idx = %d\n", ae_statistics.buf_idx);
	// EXPECT_NE(ae_statistics.data, nullptr);

	TEST_OBJECTIVES("ae_statistics is NULL");
	EXPECT_EQ(hb_isp_get_ae_statistics(pipe_id, NULL, time_out), -HB_VIO_ISP_NULL_POINTER);

	TEST_OBJECTIVES("get pipeline get 15");
	EXPECT_EQ(hb_isp_get_ae_statistics(24, &ae_statistics, time_out), -HB_VIO_ISP_ILLEGAL_PARAM);

	TEST_OBJECTIVES("release ae_statistics is NULL");
	EXPECT_EQ(hb_isp_release_ae_statistics(pipe_id, NULL), -HB_VIO_ISP_NULL_POINTER);

	TEST_OBJECTIVES("release pipeline_id eq 16");
	EXPECT_EQ(hb_isp_release_ae_statistics(24, &ae_statistics), -HB_VIO_ISP_ILLEGAL_PARAM);

	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);

	TEST_OBJECTIVES("pipeline uninitialized");
	EXPECT_EQ(hb_isp_get_ae_statistics(5, &ae_statistics, time_out), -HB_VIO_ISP_NOT_INIT);
	EXPECT_EQ(hb_isp_get_ae_statistics(0, &ae_statistics, time_out), -HB_VIO_ISP_NOT_INIT);

	TEST_OBJECTIVES("release pipeline_id uninitialized");
	EXPECT_EQ(hb_isp_release_ae_statistics(5, &ae_statistics), -HB_VIO_ISP_NOT_INIT);
	EXPECT_EQ(hb_isp_release_ae_statistics(0, &ae_statistics), -HB_VIO_ISP_NOT_INIT);
}


static uint16_t ae_get_crc(void *data)
{
	uint16_t crc16 = 0xffff;
	size_t i;

	/* We do not include the CRC in the crc calculation. */
	for (i = 0; i < (HISTOGRAM_BUFFER_WRODS - 1); ++i) {
		const uint32_t elem = ((uint32_t *)data)[i];
		crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 24, 8));
		crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 16, 8));
		crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 8, 8));
		crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 0, 8));

		//printf("ae_statistics:crc16:%#x, data:%#x, i:%d\n", crc16, data, i);
	}

	return crc16;
}


api_test_hb_isp_ae_statistics_mp(VpmISPApiTest, mp_vpm_api_test_hb_isp_ae_statistics)
{
	vio_gtest_err("Test case vpm_isp_api_test : vpm_isp_init.\n");
	std::cout << "TEST_F VpmIspTest vpm_isp_file_raw_feedback" << std::endl;
	isp_statistics_t ae_statistics;
	uint32_t i;
	int time_out = 3000;
	 uint32_t crc_hw;
	uint16_t calc_crc16;
	uint32_t counter;

	TEST_OBJECTIVES("hb_isp_get_ae_statistics");
	EXPECT_EQ(hb_isp_get_ae_statistics(pipe_id, &ae_statistics, time_out), HB_SUCCESS);

	for (i = 0; i < ae_statistics.len; i += 4) {
		printf("gtest+++..AeStat get[%p]:%#x\n", (uint32_t *)((uint64_t)ae_statistics.data + i),
		       *(uint32_t *)((uint64_t)ae_statistics.data + i));
	}
	printf("ae_statistics.timestamp = 0x%lx\n", ae_statistics.timestamp);

	calc_crc16 = ae_get_crc(ae_statistics.data);
	crc_hw = ((uint32_t *)ae_statistics.data)[HISTOGRAM_BUFFER_WRODS - 1];
	counter = ((uint32_t *)ae_statistics.data)[HISTOGRAM_BUFFER_WRODS - 2];

	printf("ae_statistics:counter: %#x, calc_crc16:%#x, crc_hw:%#x\n", counter, calc_crc16, crc_hw);

	TEST_OBJECTIVES("hb_isp_release_ae_statistics");
	EXPECT_EQ(hb_isp_release_ae_statistics(pipe_id, &ae_statistics), HB_SUCCESS);
}

api_test_hb_isp_awb_statistics(VpmISPApiTest, vpm_api_test_hb_isp_awb_statistics)
{
	vio_gtest_err("Test case vpm_isp_api_test : vpm_isp_init.\n");
	std::cout << "TEST_F VpmIspTest vpm_isp_file_raw_feedback" << std::endl;
	int time_out = 3000;
	isp_statistics_t awb_statistics;

	//ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_start(pipe_id), 0);

	//// normal
	// EXPECT_EQ(hb_isp_get_ae_statistics(pipeline_id, &ae_statistics, time_out), HB_SUCCESS);
	// printf("statistics.crc_en = %d\n", ae_statistics.crc_en);
	// printf("statistics.data = %#x\n", ae_statistics.data);
	// printf("statistics.len = %d\n", ae_statistics.len);
	// printf("statistics.frame_id = %d\n", ae_statistics.frame_id);
	// printf("statistics.timestamp = %llu\n", ae_statistics.timestamp);
	// printf("statistics.buf_idx = %d\n", ae_statistics.buf_idx);
	// EXPECT_NE(ae_statistics.data, nullptr);

	TEST_OBJECTIVES("awb_statistics is NULL");
	EXPECT_EQ(hb_isp_get_awb_statistics(pipe_id, NULL, time_out), -HB_VIO_ISP_NULL_POINTER);

	TEST_OBJECTIVES("get pipeline get 15");
	EXPECT_EQ(hb_isp_get_awb_statistics(24, &awb_statistics, time_out), -HB_VIO_ISP_ILLEGAL_PARAM);

	TEST_OBJECTIVES("release ae_statistics is NULL");
	EXPECT_EQ(hb_isp_release_awb_statistics(pipe_id, NULL), -HB_VIO_ISP_NULL_POINTER);

	TEST_OBJECTIVES("release pipeline_id eq 16");
	EXPECT_EQ(hb_isp_release_awb_statistics(24, &awb_statistics), -HB_VIO_ISP_ILLEGAL_PARAM);

	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);

	TEST_OBJECTIVES("pipeline uninitialized");
	EXPECT_EQ(hb_isp_get_awb_statistics(5, &awb_statistics, time_out), -HB_VIO_ISP_NOT_INIT);
	EXPECT_EQ(hb_isp_get_awb_statistics(0, &awb_statistics, time_out), -HB_VIO_ISP_NOT_INIT);

	TEST_OBJECTIVES("release pipeline_id uninitialized");
	EXPECT_EQ(hb_isp_release_awb_statistics(5, &awb_statistics), -HB_VIO_ISP_NOT_INIT);
	EXPECT_EQ(hb_isp_release_awb_statistics(0, &awb_statistics), -HB_VIO_ISP_NOT_INIT);
}



static uint16_t awb_get_crc(void *data)
{
	uint16_t crc16 = 0xffff;
	size_t i;
	for (i = 0; i < (AWB_STATS_SIZE + AWB_STATS_META_SIZE - 1); ++i) {
		const uint32_t elem = ((uint32_t *)data)[i];
		crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 24, 8));
		crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 16, 8));
		crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 8, 8));
		crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 0, 8));
	}

	return crc16;
}


static uint16_t ae5bin_get_crc(void *data, isp_zone_info_t szz_zoneinfo)
{
	uint16_t crc16 = 0xffff;
	size_t i;

	//size bytest :(15*15*2 + 2 gloable + 1 counter + 1 crc )*4
	//-1:exclusive the hw crc
	for (i = 0; i < ((szz_zoneinfo.h*szz_zoneinfo.v)*2 + 2 + 1 + 1 - 1); ++i) {
		const uint32_t elem = ((uint32_t *)data)[i];
		crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 24, 8));
		crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 16, 8));
		crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 8, 8));
		crc16 = acrc_ccitt_byte(crc16, BF_GET(elem, 0, 8));
	}

	return crc16;
}


api_test_hb_isp_awb_statistics_mp(VpmISPApiTest, mp_vpm_api_test_hb_isp_awb_statistics)
{
	vio_gtest_err("Test case vpm_isp_api_test : vpm_isp_init.\n");
	std::cout << "TEST_F VpmIspTest vpm_isp_file_raw_feedback" << std::endl;
	isp_statistics_t awb_statistics;
	uint32_t i;
	int time_out = 3000;
	uint32_t crc_hw;
	uint16_t calc_crc16;
	uint32_t counter;
	isp_ae5bin_stats_t isp_ae5bin_stats = {0};
	isp_hist_thresh_info_t szz_isp_hist_thresh_info = {0};
	isp_zone_info_t szz_zoneinfo = {0};
	isp_ae5bin_stats.ae_5bin_ptr = (void *)malloc(ISP_AE_5BIN_LEN);


	isp_info_t isp_info;

	memset(&isp_info, 0x00, sizeof(isp_info_t));
	isp_info.isp_context.ptr = malloc(LEN_ADDR_ISP);
	memset(isp_info.isp_context.ptr, 0x00, LEN_ADDR_ISP);


	isp_info.ae_5bin_ptr = malloc(ISP_AE_5BIN_LEN);
	memset(isp_info.ae_5bin_ptr, 0x00, ISP_AE_5BIN_LEN);

	isp_info.awb_ptr = malloc(AWB_BUFFER_SIZE_BYTES);
	memset(isp_info.awb_ptr, 0x00, AWB_BUFFER_SIZE_BYTES);

	isp_info.ae_ptr = malloc(HISTOGRAM_BUFFER_SIZE_BYTES);
	memset(isp_info.ae_ptr, 0x00, HISTOGRAM_BUFFER_SIZE_BYTES);




	TEST_OBJECTIVES("hb_isp_get_ae_statistics");
	EXPECT_EQ(hb_isp_get_awb_statistics(pipe_id, &awb_statistics, time_out), HB_SUCCESS);

	for (i = 0; i < awb_statistics.len; i += 4) {
		printf("AwbStat get[%p]:%#x\n", (uint32_t *)((uint64_t)awb_statistics.data + i),
		       *(uint32_t *)((uint64_t)awb_statistics.data + i));
	}

	calc_crc16 = awb_get_crc(awb_statistics.data);
	crc_hw = ((uint32_t *)awb_statistics.data)[AWB_STATS_SIZE + AWB_STATS_META_SIZE - 1];
	counter = ((uint32_t *)awb_statistics.data)[AWB_STATS_SIZE + AWB_STATS_META_SIZE - 2];

	printf("awb_statistics:counter: %#x, calc_crc16:%#x, crc_hw:%#x\n", counter, calc_crc16, crc_hw);

	EXPECT_EQ(hb_isp_release_awb_statistics(pipe_id, &awb_statistics), HB_SUCCESS);

	EXPECT_EQ(hb_isp_get_zone_info(pipe_id, ISP_AE_5BIN, &szz_zoneinfo), 0);

	printf("szz_zoneinfo.h = %#x, szz_zoneinfo.v=%#x", szz_zoneinfo.h,szz_zoneinfo.v);


	printf("hb_isp_get_hist_thresh_info+++++++");
	EXPECT_EQ(hb_isp_get_hist_thresh_info(pipe_id, &szz_isp_hist_thresh_info), 0);
	printf("hb_isp_get_hist_thresh_info-------");


	EXPECT_EQ(hb_isp_get_ae5bin_statistics(pipe_id, &isp_ae5bin_stats), 0);
	for (i = 0; i < ISP_AE_5BIN_LEN; i += 4) {
		printf("isp_ae5bin_stats get[%d][%p]:%#x\n", i, (uint32_t *)((uint64_t)isp_ae5bin_stats.ae_5bin_ptr + i),
		       *(uint32_t *)((uint64_t)isp_ae5bin_stats.ae_5bin_ptr + i));
	}
	counter = ((uint32_t *)isp_ae5bin_stats.ae_5bin_ptr)[(szz_zoneinfo.h*szz_zoneinfo.v)*2 + 2]; //counter offset:v*h*2 + 2
	crc_hw = ((uint32_t *)isp_ae5bin_stats.ae_5bin_ptr)[(szz_zoneinfo.h*szz_zoneinfo.v)*2 + 2 + 1]; //hw_crc offset:v*h*2 + 2 + 1 counter

	calc_crc16 = ae5bin_get_crc(isp_ae5bin_stats.ae_5bin_ptr, szz_zoneinfo);

	printf("isp_ae5bin_stats.counter: %#x, crc_hw:%#x, calc_crc16 = %#x\n", counter, crc_hw, calc_crc16);

	/*
	EXPECT_EQ(hb_isp_get_2a_info(pipe_id, &isp_info, time_out), HB_SUCCESS);

	counter = ((uint32_t *)isp_info.ae_5bin_ptr)[(szz_zoneinfo.h*szz_zoneinfo.v)*2 + 2]; //counter offset:v*h*2 + 2
	crc_hw = ((uint32_t *)isp_info.ae_5bin_ptr)[(szz_zoneinfo.h*szz_zoneinfo.v)*2 + 2 + 1]; //hw_crc offset:v*h*2 + 2 + 1 counter

	calc_crc16 = ae5bin_get_crc(isp_info.ae_5bin_ptr, szz_zoneinfo);

	printf("hb_isp_get_2a_info:ae5bin:counter: %#x, crc_hw:%#x, calc_crc16 = %#x\n", counter, crc_hw, calc_crc16);
	*/
}

api_test_hb_isp_command(VpmISPApiTest, vpm_api_test_hb_isp_command)
{
	vio_gtest_err("Test case vpm_isp_api_test : vpm_isp_init.\n");
	std::cout << "TEST_F VpmIspTest vpm_isp_file_raw_feedback" << std::endl;
	isp_cmd_api_t cmd_api;

	//TEST_OBJECTIVES("pipeline_id is uninitialized");
	//EXPECT_EQ(hb_isp_command(1, &cmd_api), -HB_VIO_ISP_NOT_INIT);

	//ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_start(pipe_id), 0);

	// EXPECT_EQ(hb_isp_command(pipeline_id, &cmd_api), HB_SUCCESS);
	// printf("cmd_api.ret_value = %#x\n", cmd_api.ret_value);

	TEST_OBJECTIVES("pipeline_id = 24");
	EXPECT_EQ(hb_isp_command(24, &cmd_api), -HB_VIO_ISP_ILLEGAL_PARAM);

	TEST_OBJECTIVES("cmd_api is NULL");
	EXPECT_EQ(hb_isp_command(pipe_id, NULL), -HB_VIO_ISP_NULL_POINTER);

	TEST_OBJECTIVES("cmd_api.cmd_type eq -1");
	cmd_api.cmd_type = (isp_cmd_type_e)-1;
	EXPECT_EQ(hb_isp_command(pipe_id, &cmd_api), HB_FAILURE);
	printf("cmd_api.ret_value = %#x\n", cmd_api.ret_value);

	TEST_OBJECTIVES("cmd_api.cmd_type eq ISP_CMD_TYPE_BUTT");
	cmd_api.cmd_type = ISP_CMD_TYPE_BUTT;
	EXPECT_EQ(hb_isp_command(pipe_id, &cmd_api), HB_FAILURE);
	printf("cmd_api.ret_value = %#x\n", cmd_api.ret_value);

	cmd_api.cmd_type = ISP_CMD_TYPE_TSENSOR;
	TEST_OBJECTIVES("cmd_api.cmd eq -1");
	cmd_api.cmd = (isp_cmd_e)-1;
	EXPECT_EQ(hb_isp_command(pipe_id, &cmd_api), HB_FAILURE);
	printf("cmd_api.ret_value = %#x\n", cmd_api.ret_value);

	TEST_OBJECTIVES("cmd_api.cmd eq ISP_CMD_BUTT");
	cmd_api.cmd = ISP_CMD_BUTT;
	EXPECT_EQ(hb_isp_command(pipe_id, &cmd_api), HB_FAILURE);
	printf("cmd_api.ret_value = %#x, \n", cmd_api.ret_value);
	printf("cmd AE_EXPOSURE_ID: %#x  cmd ISP_CMD_BUTT: %#x\n", ISP_CMD_AE_EXPOSURE_ID, ISP_CMD_BUTT);

	cmd_api.cmd = ISP_CMD_SENSOR_EXPOSURES;
	TEST_OBJECTIVES("cmd_api.dir eq -1");
	cmd_api.dir = (isp_cmd_dir_e)-1;
	EXPECT_EQ(hb_isp_command(pipe_id, &cmd_api), HB_FAILURE);
	printf("cmd_api.ret_value = %#x\n", cmd_api.ret_value);

	TEST_OBJECTIVES("cmd_api.dir eq ISP_CMD_DIR_BUTT");
	cmd_api.dir = ISP_CMD_DIR_BUTT;
	EXPECT_EQ(hb_isp_command(pipe_id, &cmd_api), HB_FAILURE);
	printf("cmd_api.ret_value = %#x\n", cmd_api.ret_value);

	//// normal
	// cmd_api.dir = ISP_CMD_DIR_SET;
	// cmd_api.set_value = 1;
	// get_cmd_api.dir = ISP_CMD_DIR_GET;
	// for (cmd_api.cmd_type = ISP_CMD_TYPE_TSELFTEST; cmd_api.cmd_type < ISP_CMD_TYPE_BUTT;
	//     cmd_api.cmd_type = (isp_cmd_type_e)(cmd_api.cmd_type + 1))
	//{
	//     for (cmd_api.cmd = ISP_CMD_FW_REVISION; cmd_api.cmd < ISP_CMD_BUTT; cmd_api.cmd = (enum_isp_cmd_e)(cmd_api.cmd + 1))
	//     {
	//         get_cmd_api.cmd_type = cmd_api.cmd_type;
	//         get_cmd_api.cmd = cmd_api.cmd;

	//        EXPECT_EQ(hb_isp_command(pipeline_id, &cmd_api), HB_SUCCESS);
	//        EXPECT_EQ(hb_isp_command(pipeline_id, &get_cmd_api), HB_SUCCESS);
	//        printf("get_cmd_api.ret_value = %#x\n", get_cmd_api.ret_value);
	//        EXPECT_EQ(get_cmd_api.ret_value, 1);
	//    }
	//}

	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);
}

api_test_hb_isp_context(VpmISPApiTest, vpm_api_test_hb_isp_context)
{
	vio_gtest_err("Test case vpm_isp_api_test : vpm_isp_init.\n");
	std::cout << "TEST_F VpmIspTest vpm_isp_file_raw_feedback" << std::endl;
	isp_context_t ptx;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 50;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 0;
	TestContext.pym_id = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_ISP_YUV_DATA; //fellow xj3 raw feedback type
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	//TEST_OBJECTIVES("pipeline_id is uninitialized");
	//EXPECT_EQ(hb_isp_command(1, &cmd_api), -HB_VIO_ISP_NOT_INIT);

	//ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_start(pipe_id), 0);

	if (TestContext.loop_cnt > 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			EXPECT_EQ(vapi_isp_file_feedback_worker_func(&TestContext), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test isp work loop %d.\n", pipe_id, TestContext.work_info.work_count);
		}
	}

	// EXPECT_EQ(hb_isp_command(pipeline_id, &cmd_api), HB_SUCCESS);
	ptx.frame_id = 30; // Get use of
	ptx.timestamp = 123456789; // Get use of
	ptx.crc16 = 123; // Get use of
	ptx.len = 12; // Get use of
	ptx.ptr = NULL;
	TEST_OBJECTIVES("set_context ptx.ptr is NULL");
	EXPECT_EQ(hb_isp_set_context(pipe_id, &ptx), -HB_VIO_ISP_NULL_POINTER);

	ptx.ptr = malloc(LEN_ADDR_ISP);
	TEST_OBJECTIVES("set_context ptx is NULL");
	EXPECT_EQ(hb_isp_set_context(pipe_id, NULL), -HB_VIO_ISP_NULL_POINTER);

	// for (i = 0; i < LEN_ADDR_ISP / 4; i++) {
	//     printf("[%#x]:%#x\n", i * 4, *(((uint32_t*)ptx.ptr) + i));
	//     usleep(1);
	//     *(((uint32_t*)ptx.ptr) + i) += 1;
	// }

	TEST_OBJECTIVES("set_context pipeline gt 15");
	EXPECT_EQ(hb_isp_set_context(24, &ptx), -HB_VIO_ISP_ILLEGAL_PARAM);

	// normal
	// EXPECT_EQ(hb_isp_set_context(pipeline_id, &ptx), HB_SUCCESS);

	TEST_OBJECTIVES("get_context ptx is NULL");
	EXPECT_EQ(hb_isp_get_context(pipe_id, NULL), -HB_VIO_ISP_NULL_POINTER);

	TEST_OBJECTIVES("get_context pipeline gt 15");
	EXPECT_EQ(hb_isp_get_context(24, &ptx), -HB_VIO_ISP_ILLEGAL_PARAM);

	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);

	TEST_OBJECTIVES("set_context pipeline uninitialized");
	EXPECT_EQ(hb_isp_set_context(5, &ptx), -HB_VIO_ISP_NOT_INIT);
	EXPECT_EQ(hb_isp_set_context(0, &ptx), -HB_VIO_ISP_NOT_INIT);
	TEST_OBJECTIVES("get_context pipeline uninitialized");
	EXPECT_EQ(hb_isp_get_context(5, &ptx), -HB_VIO_ISP_NOT_INIT);
	EXPECT_EQ(hb_isp_get_context(0, &ptx), -HB_VIO_ISP_NOT_INIT);

	free(ptx.ptr);
}

api_test_hb_isp_ae_info(VpmISPApiTest, vpm_api_test_hb_isp_ae_info)
{
	vio_gtest_err("Test case vpm_isp_api_test : vpm_isp_init.\n");
	std::cout << "TEST_F VpmIspTest vpm_isp_file_raw_feedback" << std::endl;
	ae_info_t ae_info;
	ae_info_t get_ae_info;
	isp_cmd_api_t cmd_api;

	//TEST_OBJECTIVES("pipeline_id is uninitialized");
	//EXPECT_EQ(hb_isp_command(1, &cmd_api), -HB_VIO_ISP_NOT_INIT);

	//ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_start(pipe_id), 0);

	TEST_OBJECTIVES("pause_algo");
	hb_isp_pause_algo(pipe_id);
	EXPECT_EQ(hb_isp_get_ae_info(pipe_id, &ae_info), HB_SUCCESS);
	printf("ae_info.ae_exposure = %d\n", ae_info.ae_exposure);

	hb_isp_pause_algo(pipe_id);
	TEST_OBJECTIVES("ae_info is NULL");
	EXPECT_EQ(hb_isp_set_ae_info(pipe_id, NULL), -HB_VIO_ISP_NULL_POINTER);

	TEST_OBJECTIVES("ae_info pipeline_id gt 15");
	EXPECT_EQ(hb_isp_set_ae_info(24, &ae_info), -HB_VIO_ISP_ILLEGAL_PARAM);

	// normal
	ae_info.ae_exposure = 10000000;
	ae_info.again = 11;
	ae_info.dgain = 12;
	ae_info.ispgain = 13;
	ae_info.sys_exposure = 14;
	ae_info.status_info_exp_log2 = 10;
	ae_info.cur_lux = 10;
	EXPECT_EQ(hb_isp_set_ae_info(pipe_id, &ae_info), HB_SUCCESS);
	// get ae info param
	cmd_api.dir = ISP_CMD_DIR_GET;
	cmd_api.cmd = ISP_CMD_AE_EXPOSURE_ID;
	cmd_api.cmd_type = ISP_CMD_TYPE_TSYSTEM;
	EXPECT_EQ(hb_isp_command(pipe_id, &cmd_api), HB_SUCCESS);
	ASSERT_EQ(cmd_api.ret_value, 10000000);
	cmd_api.cmd = ISP_CMD_SYSTEM_SENSOR_ANALOG_GAIN;
	EXPECT_EQ(hb_isp_command(pipe_id, &cmd_api), HB_SUCCESS);
	EXPECT_EQ(cmd_api.ret_value, 11);
	cmd_api.cmd = ISP_CMD_SYSTEM_SENSOR_DIGITAL_GAIN;
	EXPECT_EQ(hb_isp_command(pipe_id, &cmd_api), HB_SUCCESS);
	EXPECT_EQ(cmd_api.ret_value, 12);
	cmd_api.cmd = ISP_CMD_SYSTEM_ISP_DIGITAL_GAIN;
	EXPECT_EQ(hb_isp_command(pipe_id, &cmd_api), HB_SUCCESS);
	EXPECT_EQ(cmd_api.ret_value, 13);
	cmd_api.cmd = ISP_CMD_SYSTEM_EXPOSURE;
	EXPECT_EQ(hb_isp_command(pipe_id, &cmd_api), HB_SUCCESS);
	EXPECT_EQ(cmd_api.ret_value, 14);

	EXPECT_EQ(hb_isp_get_ae_info(pipe_id, &get_ae_info), HB_SUCCESS);
	EXPECT_EQ(get_ae_info.again, 11);
	EXPECT_EQ(get_ae_info.dgain, 12);
	EXPECT_EQ(get_ae_info.ispgain, 13);
	EXPECT_EQ(get_ae_info.sys_exposure, 14);
	EXPECT_EQ(get_ae_info.ae_exposure, 10000000);

	TEST_OBJECTIVES("ae_info again gt 255");
	ae_info.again = 256;
	EXPECT_EQ(hb_isp_set_ae_info(pipe_id, &ae_info), HB_FAILURE);

	ae_info.again = 10;
	TEST_OBJECTIVES("ae_info dgain gt 255");
	ae_info.dgain = 256;
	EXPECT_EQ(hb_isp_set_ae_info(pipe_id, &ae_info), HB_FAILURE);

	ae_info.dgain = 10;
	TEST_OBJECTIVES("ae_info ispgain gt 255");
	ae_info.ispgain = 256;
	EXPECT_EQ(hb_isp_set_ae_info(pipe_id, &ae_info), HB_FAILURE);

	ae_info.ispgain = 255;
	TEST_OBJECTIVES("ae_info ae_exposure gt 65535");
	ae_info.ae_exposure = 2147483648;
	EXPECT_EQ(hb_isp_set_ae_info(pipe_id, &ae_info), HB_SUCCESS);

	ae_info.ae_exposure = 65535;
	TEST_OBJECTIVES("ae_info sys_exposure gt 65535");
	ae_info.sys_exposure = 2147483648;
	EXPECT_EQ(hb_isp_set_ae_info(pipe_id, &ae_info), HB_FAILURE);

	TEST_OBJECTIVES("get_exposure exposure_info is NULL");
	EXPECT_EQ(hb_isp_get_ae_info(pipe_id, NULL), -HB_VIO_ISP_NULL_POINTER);

	TEST_OBJECTIVES("get_exposure pipeline uninitialized");
	EXPECT_EQ(hb_isp_get_ae_info(5, &get_ae_info), -HB_VIO_ISP_NOT_INIT);

	TEST_OBJECTIVES("get_exposure pipeline gt 16");
	EXPECT_EQ(hb_isp_get_ae_info(24, &get_ae_info), -HB_VIO_ISP_ILLEGAL_PARAM);

	// normal
	EXPECT_EQ(hb_isp_get_ae_info(pipe_id, &get_ae_info), HB_SUCCESS);
	printf("ae_info.ae_exposure = %d\n", ae_info.ae_exposure);

	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);

	TEST_OBJECTIVES("ae_info pipeline_id uninitialized");
	EXPECT_EQ(hb_isp_set_ae_info(5, &ae_info), -HB_VIO_ISP_NOT_INIT);
	EXPECT_EQ(hb_isp_set_ae_info(0, &ae_info), -HB_VIO_ISP_NOT_INIT);
}

api_test_hb_isp_ae_info_mp(VpmISPApiTest, mp_vpm_api_test_hb_isp_ae_info)
{
	vio_gtest_err("Test case vpm_isp_api_test : vpm_isp_init.\n");
	std::cout << "TEST_F VpmIspTest vpm_isp_file_raw_feedback" << std::endl;
	ae_info_t ae_info;
	ae_info_t get_ae_info;

	ae_info.ae_exposure = 10;
	ae_info.again = 10;
	ae_info.dgain = 10;
	ae_info.ispgain = 10;
	ae_info.sys_exposure = 10;
	ae_info.status_info_exp_log2 = 10;
	ae_info.cur_lux = 10;

	TEST_OBJECTIVES("ae_info pipeline_id");

	EXPECT_EQ(hb_isp_pause_algo(pipe_id), HB_SUCCESS);

	// normal
	EXPECT_EQ(hb_isp_set_ae_info(pipe_id, &ae_info), HB_SUCCESS);
	// normal
	EXPECT_EQ(hb_isp_get_ae_info(pipe_id, &get_ae_info), HB_SUCCESS);
	printf("ae_info.ae_exposure = %d\n", ae_info.ae_exposure);

	EXPECT_EQ(hb_isp_run_algo(pipe_id), HB_SUCCESS);
}

api_test_hb_isp_awb_info(VpmISPApiTest, vpm_api_test_hb_isp_awb_info)
{
	vio_gtest_err("Test case vpm_isp_api_test : vpm_isp_init.\n");
	std::cout << "TEST_F VpmIspTest vpm_isp_file_raw_feedback" << std::endl;
	awb_info_t awb_info = {0};
	awb_info_t get_awb_info;
	isp_cmd_api_t cmd_api;

	//TEST_OBJECTIVES("pipeline_id is uninitialized");
	//EXPECT_EQ(hb_isp_command(1, &cmd_api), -HB_VIO_ISP_NOT_INIT);

	//ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_start(pipe_id), 0);

	// EXPECT_EQ(hb_isp_get_awb_info(pipe_id, &awb_info), 0);
	printf("awb_info.bgain = %d\n", awb_info.bgain);

	hb_isp_pause_algo(pipe_id);
	TEST_OBJECTIVES("awb_info is NULL");
	EXPECT_EQ(hb_isp_set_awb_info(pipe_id, NULL), -HB_VIO_ISP_NULL_POINTER);
	TEST_OBJECTIVES("get_awb awb_info is NULL");
	EXPECT_EQ(hb_isp_get_awb_info(pipe_id, NULL), -HB_VIO_ISP_NULL_POINTER);

	// normal
	awb_info.rgain = 10;
	awb_info.bgain = 11;
	awb_info.cct = 12;
	EXPECT_EQ(hb_isp_set_awb_info(pipe_id, &awb_info), HB_SUCCESS);
	// get awb info param
	cmd_api.dir = ISP_CMD_DIR_GET;
	cmd_api.cmd = ISP_CMD_SYSTEM_AWB_RED_GAIN_ACTUAL;
	cmd_api.cmd_type = ISP_CMD_TYPE_TSYSTEM;
	EXPECT_EQ(hb_isp_command(pipe_id, &cmd_api), HB_SUCCESS);
	ASSERT_EQ(cmd_api.ret_value, 10);
	cmd_api.cmd = ISP_CMD_SYSTEM_AWB_BLUE_GAIN_ACTUAL;
	EXPECT_EQ(hb_isp_command(pipe_id, &cmd_api), HB_SUCCESS);
	ASSERT_EQ(cmd_api.ret_value, 11);
	cmd_api.cmd = ISP_CMD_SYSTEM_AWB_CCT;
	EXPECT_EQ(hb_isp_command(pipe_id, &cmd_api), HB_SUCCESS);
	ASSERT_EQ(cmd_api.ret_value, 12);

	EXPECT_EQ(hb_isp_get_awb_info(pipe_id, &get_awb_info), HB_SUCCESS);
	EXPECT_EQ(get_awb_info.rgain, 10);
	EXPECT_EQ(get_awb_info.bgain, 11);
	EXPECT_EQ(get_awb_info.cct, 12);

	TEST_OBJECTIVES("set_get_awb pipeline gt 32");
	EXPECT_EQ(hb_isp_set_awb_info(24, &awb_info), -HB_VIO_ISP_ILLEGAL_PARAM);
	EXPECT_EQ(hb_isp_get_awb_info(24, &get_awb_info), -HB_VIO_ISP_ILLEGAL_PARAM);

	TEST_OBJECTIVES("awb_info rgain gt 4095");
	awb_info.rgain = 4096;
	EXPECT_EQ(hb_isp_set_awb_info(pipe_id, &awb_info), HB_FAILURE);

	awb_info.rgain = 10;
	TEST_OBJECTIVES("awb_info bgain gt 4095");
	awb_info.bgain = 4096;
	EXPECT_EQ(hb_isp_set_awb_info(pipe_id, &awb_info), HB_FAILURE);

	awb_info.bgain = 10;
	TEST_OBJECTIVES("awb_info cct gt 65535");
	awb_info.cct = 65536;
	EXPECT_EQ(hb_isp_set_awb_info(pipe_id, &awb_info), HB_FAILURE);
	awb_info.cct = 65535;

	// normal
	// EXPECT_EQ(hb_isp_get_awb_info(pipeline_id, &get_awb_info), HB_SUCCESS);
	// printf("awb_info.rgain = %d\n", awb_info.rgain);
	// printf("awb_info.bgain = %d\n", awb_info.bgain);
	// printf("awb_info.cct = %d\n", awb_info.cct);

	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);

	TEST_OBJECTIVES("set_get_awb pipeline uninitialized");
	EXPECT_EQ(hb_isp_set_awb_info(5, &awb_info), -HB_VIO_ISP_NOT_INIT);
	EXPECT_EQ(hb_isp_get_awb_info(5, &get_awb_info), -HB_VIO_ISP_NOT_INIT);
	EXPECT_EQ(hb_isp_set_awb_info(0, &awb_info), -HB_VIO_ISP_NOT_INIT);
	EXPECT_EQ(hb_isp_get_awb_info(0, &get_awb_info), -HB_VIO_ISP_NOT_INIT);
}

api_test_hb_isp_awb_info_mp(VpmISPApiTest, mp_vpm_api_test_hb_isp_awb_info)
{
	vio_gtest_err("Test case vpm_isp_api_test : vpm_isp_init.\n");
	std::cout << "TEST_F VpmIspTest vpm_isp_file_raw_feedback" << std::endl;
	awb_info_t awb_info;
	awb_info_t get_awb_info;

	awb_info.rgain = 1;
	awb_info.bgain = 1;
	awb_info.cct = 1;
	EXPECT_EQ(hb_isp_pause_algo(pipe_id), HB_SUCCESS);
	// normal
	EXPECT_EQ(hb_isp_set_awb_info(pipe_id, &awb_info), HB_SUCCESS);
	// normal
	EXPECT_EQ(hb_isp_get_awb_info(pipe_id, &get_awb_info), HB_SUCCESS);
	printf("get_awb_info.rgain = %d\n", get_awb_info.rgain);
	EXPECT_EQ(hb_isp_run_algo(pipe_id), HB_SUCCESS);
}


static uint32_t histogram_decode_bin(const uint16_t bin)
{
	const size_t shift = BF_GET(bin, 12, 4);
	const uint32_t data = BF_GET(bin, 0, 12);
	return shift ? (data | 0x1000) << (shift - 1) : data;
}


api_test_hb_isp_get_2a_info(VpmISPApiTest, vpm_api_test_hb_isp_get_2a_info)
{
	vio_gtest_err("Test case vpm_isp_api_test : vpm_isp_init.\n");
	std::cout << "TEST_F VpmIspTest vpm_isp_file_raw_feedback" << std::endl;
	isp_info_t isp_info;
	int time_out = 3000;

#if 0
	uint32_t	i = 0;
	ae_stats_info_t ae_s = {0};
#endif

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 50;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 0;
	TestContext.pym_id = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_ISP_YUV_DATA; //fellow xj3 raw feedback type
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	memset(&isp_info, 0x00, sizeof(isp_info_t));
	isp_info.isp_context.ptr = malloc(LEN_ADDR_ISP);
	memset(isp_info.isp_context.ptr, 0x00, LEN_ADDR_ISP);


	isp_info.ae_5bin_ptr = malloc(ISP_AE_5BIN_LEN);
	memset(isp_info.ae_5bin_ptr, 0x00, ISP_AE_5BIN_LEN);

	isp_info.awb_ptr = malloc(AWB_BUFFER_SIZE_BYTES);
	memset(isp_info.awb_ptr, 0x00, AWB_BUFFER_SIZE_BYTES);

	isp_info.ae_ptr = malloc(HISTOGRAM_BUFFER_SIZE_BYTES);
	memset(isp_info.ae_ptr, 0x00, HISTOGRAM_BUFFER_SIZE_BYTES);


	printf("isp_info.isp_context.ptr = %p\n", isp_info.isp_context.ptr);
	printf("pipeline_id = %d\n", pipe_id);

	//TEST_OBJECTIVES("pipeline_id is uninitialized");
	//EXPECT_EQ(hb_isp_command(1, &cmd_api), -HB_VIO_ISP_NOT_INIT);

	//ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_start(pipe_id), 0);


	if (TestContext.loop_cnt > 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			EXPECT_EQ(vapi_isp_file_feedback_worker_func(&TestContext), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test isp work loop %d.\n", pipe_id, TestContext.work_info.work_count);
		}
	}

	EXPECT_EQ(hb_isp_get_2a_info(pipe_id, &isp_info, time_out), HB_SUCCESS);

	uint32_t *p = (uint32_t *)isp_info.ae_ptr;
#if 0
	if (p != NULL) {
		for (i = 0; i < 512; i++) {
			printf("Index: %u, Array Size: %u\n", i, (unsigned int)sizeof(p) / sizeof(p[0]));
				printf("p[%u]=%u\n", i, p[i]);
				const uint32_t data = p[i];
				ae_s.stats[i * 2] = histogram_decode_bin(BF_GET(data, 0, 16));
				ae_s.stats[i * 2 + 1] = histogram_decode_bin(BF_GET(data, 16, 16));
		}
	}else{
		vio_gtest_err("ae_ptr is NULL in check_ae_statistics.\n");
	}
#endif
	printf("isp_info.frame_id = %d\n", isp_info.frame_id);
	printf("isp_info.timestamp = %ld\n", isp_info.timestamp);

	printf("isp_info.ae_info.ae_exposure = %d\n", isp_info.ae_info.ae_exposure);
	printf("isp_info.ae_info.again = %d\n", isp_info.ae_info.again);
	printf("isp_info.ae_info.dgain = %d\n", isp_info.ae_info.dgain);
	printf("isp_info.ae_info.ispgain = %d\n", isp_info.ae_info.ispgain);
	printf("isp_info.ae_info.sys_exposure = %d\n", isp_info.ae_info.sys_exposure);
	printf("isp_info.ae_info.status_info_exp_log2 = %d\n", isp_info.ae_info.status_info_exp_log2);
	printf("sp_info.ae_info.cur_lux = %d\n", isp_info.ae_info.cur_lux);

	printf("isp_info.awb_info.rgain = %d\n", isp_info.awb_info.rgain);
	printf("isp_info.awb_info.bgain = %d\n", isp_info.awb_info.bgain);
	printf("isp_info.awb_info.cct = %d\n", isp_info.awb_info.cct);

	printf("isp_info.ptx.frame_id = %d\n", isp_info.isp_context.frame_id);
	printf("isp_info.ptx.timestamp = %lx\n", isp_info.isp_context.timestamp);
	printf("isp_info.ptx.crc16 = %d\n", isp_info.isp_context.crc16);
	printf("isp_info.ptx = %p\n", isp_info.isp_context.ptr);
	printf("isp_info.len = %d\n", isp_info.isp_context.len);

	printf("isp_info.ae_ptr = %p\n", isp_info.ae_ptr);
	printf("isp_info.ae_5bin_ptr = %p\n", isp_info.ae_5bin_ptr);
	printf("isp_info.lumvar_ptr = %p\n", isp_info.lumvar_ptr);
	printf("isp_info.awb_ptr = %p\n", isp_info.awb_ptr);
	printf("isp_info.af_ptr = %p\n", isp_info.af_ptr);

	free(isp_info.isp_context.ptr);
	free(isp_info.ae_ptr);
	free(isp_info.awb_ptr);
	free(isp_info.ae_5bin_ptr);

	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);
}

api_test_hb_isp_get_2a_info_mp(VpmISPApiTest, mp_vpm_api_test_hb_isp_get_2a_info)
{
	vio_gtest_err("Test case vpm_isp_api_test : vpm_isp_init.\n");
	std::cout << "TEST_F VpmIspTest vpm_isp_file_raw_feedback" << std::endl;
	isp_info_t isp_info;
	int time_out = 3000;
	memset(&isp_info, 0x00, sizeof(isp_info_t));
	isp_info.isp_context.ptr = malloc(LEN_ADDR_ISP);
	memset(isp_info.isp_context.ptr, 0x00, LEN_ADDR_ISP);


	isp_info.ae_5bin_ptr = malloc(ISP_AE_5BIN_LEN);
	memset(isp_info.ae_5bin_ptr, 0x00, ISP_AE_5BIN_LEN);

	isp_info.awb_ptr = malloc(AWB_BUFFER_SIZE_BYTES);
	memset(isp_info.awb_ptr, 0x00, AWB_BUFFER_SIZE_BYTES);

	isp_info.ae_ptr = malloc(HISTOGRAM_BUFFER_SIZE_BYTES);
	memset(isp_info.ae_ptr, 0x00, HISTOGRAM_BUFFER_SIZE_BYTES);

	EXPECT_EQ(hb_isp_get_2a_info(pipe_id, &isp_info, time_out), HB_SUCCESS);
	printf("isp_info.frame_id = %d\n", isp_info.frame_id);
	printf("isp_info.timestamp = %ld\n", isp_info.timestamp);

	free(isp_info.isp_context.ptr);
	free(isp_info.ae_ptr);
	free(isp_info.awb_ptr);
	free(isp_info.ae_5bin_ptr);
}

api_test_hb_isp_get_ae5bin_statistics(VpmISPApiTest, vpm_api_test_hb_isp_get_ae5bin_statistics)
{
	vio_gtest_err("Test case vpm_isp_api_test : vpm_isp_init.\n");
	std::cout << "TEST_F VpmIspTest vpm_isp_file_raw_feedback" << std::endl;
	isp_ae5bin_stats_t ae5bin_stats;
	isp_hist_thresh_info_t szz_isp_hist_thresh_info;
	isp_zone_info_t szz_zoneinfo;
	uint32_t Psum[5];
	uint32_t BIN[5];
	uint16_t *p2;
	uint64_t sssum = 0;
	int tmp_x, tmp_y;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 50;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 0;
	TestContext.pym_id = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_ISP_YUV_DATA; //fellow xj3 raw feedback type
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);
	memset(&ae5bin_stats, 0x0, sizeof(isp_ae5bin_stats_t));
	ae5bin_stats.ae_5bin_ptr = (void *)calloc(ISP_AE_5BIN_LEN, 1);

	//TEST_OBJECTIVES("pipeline_id is uninitialized");
	//EXPECT_EQ(hb_isp_command(1, &cmd_api), -HB_VIO_ISP_NOT_INIT);

	//ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_start(pipe_id), 0);

	//	EXPECT_EQ(hb_isp_get_ae5bin_statistics(pipe_id, &ae5bin_stats), 0);
	printf("ae5bin: %d %lu\n", ae5bin_stats.frame_id, ae5bin_stats.timestamp);

	EXPECT_EQ(hb_isp_get_zone_info(pipe_id, ISP_AE_5BIN, &szz_zoneinfo), 0);
	EXPECT_EQ(hb_isp_get_hist_thresh_info(pipe_id, &szz_isp_hist_thresh_info), 0);

	Psum[0] = 0;
	Psum[1] = (szz_isp_hist_thresh_info.hist_12 - szz_isp_hist_thresh_info.hist_01) / 2 +
		  szz_isp_hist_thresh_info.hist_01;
	Psum[2] = (szz_isp_hist_thresh_info.hist_34 - szz_isp_hist_thresh_info.hist_12) / 2 +
		  szz_isp_hist_thresh_info.hist_12;
	Psum[3] = (szz_isp_hist_thresh_info.hist_45 - szz_isp_hist_thresh_info.hist_34) / 2 +
		  szz_isp_hist_thresh_info.hist_34;
	Psum[4] = (4095 - szz_isp_hist_thresh_info.hist_45) / 2 + szz_isp_hist_thresh_info.hist_45;

	p2 = (uint16_t *)(ae5bin_stats.ae_5bin_ptr);
	printf("szz_zoneinfo: %d %d\n",szz_zoneinfo.v, szz_zoneinfo.h);

	for (int a = 0; a < (int)szz_zoneinfo.v; a++) {
		for (int b = 0; b < szz_zoneinfo.h; b++) {
			tmp_x = a * 15 / szz_zoneinfo.v; // x/15
			tmp_y = b * 15 / szz_zoneinfo.h; // y/15
			BIN[0] = p2[0 + b * 4 + a * szz_zoneinfo.h * 4];
			BIN[1] = p2[1 + b * 4 + a * szz_zoneinfo.h * 4];
			BIN[3] = p2[2 + b * 4 + a * szz_zoneinfo.h * 4];
			BIN[4] = p2[3 + b * 4 + a * szz_zoneinfo.h * 4];
			BIN[2] = 65535 - BIN[0] - BIN[1] - BIN[3] - BIN[4];
			sssum += ((uint64_t)BIN[0] * Psum[0] + (uint64_t)BIN[1] * Psum[1] + (uint64_t)BIN[2] * Psum[2] + (uint64_t)BIN[3] * Psum[3] +
				  (uint64_t)BIN[4] * Psum[4]);
			vio_gtest_info("tmp_x = %d, tmp_y = %d -----\n", tmp_x, tmp_y);
		}
		EXPECT_GE(sssum, (uint64_t)0);
	}

	EXPECT_EQ(hb_isp_get_ae5bin_statistics(pipe_id, NULL), -HB_VIO_ISP_NULL_POINTER);

	//EXPECT_EQ(hb_isp_get_ae5bin_statistics(pipe_id, &ae5bin_stats), 0);

	EXPECT_EQ(hb_isp_get_ae5bin_statistics(8, &ae5bin_stats), -HB_VIO_ISP_NOT_INIT);

	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);

	free(ae5bin_stats.ae_5bin_ptr);
	ae5bin_stats.ae_5bin_ptr = NULL;
}

api_test_hb_isp_calibration_param(VpmISPApiTest, vpm_api_test_hb_isp_calibration_param)
{
	vio_gtest_err("Test case vpm_isp_api_test : vpm_isp_init.\n");
	std::cout << "TEST_F VpmIspTest vpm_isp_file_raw_feedback" << std::endl;
	const char *name = NULL;
	uint32_t param_size = 0;
	uint32_t ptr = 0;
	uint32_t param_type = 3;

	name = "Demosaic/sharp_alt_ldu";
	param_size = 1;
	ptr = 68;

	//TEST_OBJECTIVES("pipeline_id is uninitialized");
	//EXPECT_EQ(hb_isp_command(1, &cmd_api), -HB_VIO_ISP_NOT_INIT);

	//ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_start(pipe_id), 0);
	EXPECT_EQ(hb_isp_get_hardware_param(24, name, param_size, &ptr), -HB_VIO_ISP_ILLEGAL_PARAM);

	name = "Demosaic/sharp_alt_lduc";
	EXPECT_EQ(hb_isp_get_hardware_param(pipe_id, name, param_size, &ptr), HB_FAILURE);

	EXPECT_EQ(hb_isp_get_hardware_param(pipe_id, NULL, param_size, &ptr), -HB_VIO_ISP_NULL_POINTER);

	name = "Demosaic/sharp_alt_ldu";
	param_size = 0;
	//coverity[callee_ptr_arith:SUPPRESS]
	EXPECT_EQ(hb_isp_get_hardware_param(pipe_id, name, param_size, &ptr), HB_FAILURE);

	EXPECT_EQ(hb_isp_set_calibration_param(pipe_id, name, param_type, param_size, NULL), -HB_VIO_ISP_NULL_POINTER);

	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	//coverity[callee_ptr_arith:SUPPRESS]
	EXPECT_EQ(hb_isp_get_hardware_param(pipe_id, name, param_size, &ptr), -HB_VIO_ISP_NOT_INIT);
}


api_test_hb_isp_get_version(VpmISPApiTest, vpm_api_test_hb_isp_get_version)
{
	vio_gtest_err("Test case vpm_isp_api_test : vpm_isp_init.\n");
	std::cout << "TEST_F VpmIspTest vpm_isp_file_raw_feedback" << std::endl;
	char isp_ver[100] = { 0 };
	char algo_ver[100] = { 0 };
	char calib_ver[100] = { 0 };

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 50;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 0;
	TestContext.pym_id = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_ISP_YUV_DATA; //fellow xj3 raw feedback type
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	//TEST_OBJECTIVES("pipeline_id is uninitialized");
	//EXPECT_EQ(hb_isp_command(1, &cmd_api), -HB_VIO_ISP_NOT_INIT);

	//ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_start(pipe_id), 0);
	TEST_OBJECTIVES("normal verion");
	EXPECT_EQ(hb_isp_get_version(pipe_id, isp_ver, algo_ver, calib_ver), HB_SUCCESS);

	TEST_OBJECTIVES("pipe_id not init ");
	EXPECT_EQ(hb_isp_get_version(5, isp_ver, algo_ver, calib_ver), -HB_VIO_ISP_NOT_INIT);
	TEST_OBJECTIVES("over max pipe_id");
	EXPECT_EQ(hb_isp_get_version(24, isp_ver, algo_ver, calib_ver), -HB_VIO_ISP_ILLEGAL_PARAM);

	TEST_OBJECTIVES("isp_ver is null");
	EXPECT_EQ(hb_isp_get_version(pipe_id, NULL, algo_ver, calib_ver), -HB_VIO_ISP_NULL_POINTER);

	TEST_OBJECTIVES("algo_ver is null");
	EXPECT_EQ(hb_isp_get_version(pipe_id, isp_ver, NULL, calib_ver), -HB_VIO_ISP_NULL_POINTER);
	TEST_OBJECTIVES("calib_ver is null");
	EXPECT_EQ(hb_isp_get_version(pipe_id, isp_ver, algo_ver, NULL), -HB_VIO_ISP_NULL_POINTER);


	TEST_OBJECTIVES("normal verion repeat");
	EXPECT_EQ(hb_isp_get_version(pipe_id, isp_ver, algo_ver, calib_ver), HB_SUCCESS);

	printf("isp_ver = %s, algo_ver = %s, calib_ver = %s", isp_ver, algo_ver, calib_ver);

	// normal
	// EXPECT_EQ(hb_isp_get_awb_info(pipeline_id, &get_awb_info), HB_SUCCESS);
	// printf("awb_info.rgain = %d\n", awb_info.rgain);
	// printf("awb_info.bgain = %d\n", awb_info.bgain);
	// printf("awb_info.cct = %d\n", awb_info.cct);

	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	//ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
	//ASSERT_EQ(hb_cam_stop(pipe_id), 0);

	TEST_OBJECTIVES("deinit get verion");
	EXPECT_EQ(hb_isp_get_version(pipe_id, isp_ver, algo_ver, calib_ver), -HB_VIO_ISP_NOT_INIT);
}

/*ISP HBN interface api test*/
api_test_hbn_isp_set_algo(VpmISPApiTest, vpm_api_test_hbn_isp_set_algo)
{
	vio_gtest_info("------- Test case VpmIsp vpm_hbn_isp_api_run_algo -----\n");
	int32_t ret, i;

	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { -1 };
	int32_t vnode_fd = -1;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_group_t out_img = { 0 };
	isp_attr_t isp_attr;
	isp_algo_type_e algo_type;
	opt_mode_e opt_mode;

	vpm_test_context TestContext;
	static const char *const test_image_res = "/app/testcase/S09_VPS/testsuite/res/1080p.raw";
	char dst_file[50];
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);
	if (vflow_fd[0] < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	algo_type = ISP_ALGO_AE;
	opt_mode = OPT_MODE_AUTO;

	TEST_OBJECTIVES("vnode is not init");

	EXPECT_EQ(hbn_isp_set_algo(vnode_fd, algo_type, opt_mode), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_ISP, 0);
	if (vnode_fd < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("isp hbn_vflow_start failed!\n");
		return;
	}
	ret = hbn_vnode_get_attr(vnode_fd, &isp_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_attr failed!\n", pipe_id);
		return;
	}

	alloc_graphic_buffer(&src_img, 3840, 2160, 1, MEM_PIX_FMT_RAW12);
	if (TestContext.need_dump) {
		read_raw_file(test_image_res, (char *)(src_img.buffer.virt_addr[0]), src_img.buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	}

	TEST_OBJECTIVES("hbn_isp_run_algo normal");
	// normal
	EXPECT_EQ(hbn_isp_set_algo(vnode_fd, algo_type, opt_mode), HB_SUCCESS);
	TEST_OBJECTIVES("hbn_isp_run_algo repeat");
	// repeat
	EXPECT_EQ(hbn_isp_set_algo(vnode_fd, algo_type, opt_mode), HB_SUCCESS);

	TEST_OBJECTIVES("hbn_isp_set_algo awb");
	algo_type = ISP_ALGO_AWB;
	opt_mode = OPT_MODE_MANUAL;
	EXPECT_EQ(hbn_isp_set_algo(vnode_fd, algo_type, opt_mode), -HB_SUCCESS);

	for (i = 0; i < TestContext.loop_cnt; i++) {
		ASSERT_EQ(hbn_vnode_sendframe(vnode_fd, 0, &src_img), 0);
		ASSERT_EQ(hbn_vnode_getframe_group(vnode_fd, 0, 1000, &out_img), 0);
		if (TestContext.need_dump) {
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[0],
							 out_img.buf_group.graph_group[0].size[0]);
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[1],
							 out_img.buf_group.graph_group[0].size[1]);
			snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.yuv", isp_attr.channel.slot_id,
				 TestContext.loop_cnt);
			dumpToFile2plane(dst_file, (char *)(out_img.buf_group.graph_group[0].virt_addr[0]),
					 (char *)(out_img.buf_group.graph_group[0].virt_addr[1]),
					 out_img.buf_group.graph_group[0].size[0], out_img.buf_group.graph_group[0].size[1]);
			if (out_img.buf_group.bit_map >> 1) {
				snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.raw",
					 isp_attr.channel.slot_id, TestContext.loop_cnt);
				dumpToFile(dst_file, (char *)(out_img.buf_group.graph_group[1].virt_addr[0]),
					   out_img.buf_group.graph_group[1].size[0]);
			}
		}
		ASSERT_EQ(hbn_vnode_releaseframe_group(vnode_fd, 0, &out_img), 0);
		vio_gtest_info("index = %d: working ...!\n", i);
	}
	//pause("==========================");
	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_info("isp hbn_vflow_stop failed!\n");
		return;
	}
	hbn_vflow_destroy(vflow_fd[0]);

	// normal
	EXPECT_EQ(hbn_isp_set_algo(vnode_fd, algo_type, opt_mode), -HBN_STATUS_ISP_INVALID_NULL_PTR);
}

api_test_hbn_isp_get_algo(VpmISPApiTest, vpm_api_test_hbn_isp_get_algo)
{
	vio_gtest_info("------- Test case VpmIsp vpm_hbn_isp_api_pause_algo -----\n");
	int32_t ret, i;
	isp_algo_type_e algo_type;
	opt_mode_e opt_mode;

	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { -1 };
	int32_t vnode_fd = -1;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_group_t out_img = { 0 };
	isp_attr_t isp_attr;

	vpm_test_context TestContext;
	static const char *const test_image_res = "/app/testcase/S09_VPS/testsuite/res/1080p.raw";
	char dst_file[50];
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);
	if (vflow_fd[0] < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}
	algo_type = ISP_ALGO_AE;

	TEST_OBJECTIVES("vnode is not init");

	EXPECT_EQ(hbn_isp_get_algo(vnode_fd, algo_type, &opt_mode), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_ISP, 0);
	if (vnode_fd < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("isp hbn_vflow_start failed!\n");
		return;
	}
	ret = hbn_vnode_get_attr(vnode_fd, &isp_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_attr failed!\n", pipe_id);
		return;
	}

	alloc_graphic_buffer(&src_img, 3840, 2160, 1, MEM_PIX_FMT_RAW12);
	if (TestContext.need_dump) {
		read_raw_file(test_image_res, (char *)(src_img.buffer.virt_addr[0]), src_img.buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	}
	TEST_OBJECTIVES("hbn_isp_run_algo normal");
	// normal
	EXPECT_EQ(hbn_isp_get_algo(vnode_fd, algo_type, &opt_mode), HB_SUCCESS);
	TEST_OBJECTIVES("hbn_isp_run_algo repeat");
	// repeat
	EXPECT_EQ(hbn_isp_get_algo(vnode_fd, algo_type, &opt_mode), HB_SUCCESS);

	TEST_OBJECTIVES("hbn_isp_set_algo awb");
	algo_type = ISP_ALGO_AWB;

	EXPECT_EQ(hbn_isp_get_algo(vnode_fd, algo_type, &opt_mode), -HB_SUCCESS);

	for (i = 0; i < TestContext.loop_cnt; i++) {
		ASSERT_EQ(hbn_vnode_sendframe(vnode_fd, 0, &src_img), 0);
		ASSERT_EQ(hbn_vnode_getframe_group(vnode_fd, 0, 1000, &out_img), 0);
		if (TestContext.need_dump) {
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[0],
							 out_img.buf_group.graph_group[0].size[0]);
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[1],
							 out_img.buf_group.graph_group[0].size[1]);
			snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.yuv", isp_attr.channel.slot_id,
				 TestContext.loop_cnt);
			dumpToFile2plane(dst_file, (char *)(out_img.buf_group.graph_group[0].virt_addr[0]),
					 (char *)(out_img.buf_group.graph_group[0].virt_addr[1]),
					 out_img.buf_group.graph_group[0].size[0], out_img.buf_group.graph_group[0].size[1]);
			if (out_img.buf_group.bit_map >> 1) {
				snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.raw",
					 isp_attr.channel.slot_id, TestContext.loop_cnt);
				dumpToFile(dst_file, (char *)(out_img.buf_group.graph_group[1].virt_addr[0]),
					   out_img.buf_group.graph_group[1].size[0]);
			}
		}
		ASSERT_EQ(hbn_vnode_releaseframe_group(vnode_fd, 0, &out_img), 0);
		vio_gtest_info("index = %d: working ...!\n", i);
	}
	//pause("==========================");
	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_info("isp hbn_vflow_stop failed!\n");
		return;
	}
	hbn_vflow_destroy(vflow_fd[0]);

	// normal
	EXPECT_EQ(hbn_isp_get_algo(vnode_fd, algo_type, &opt_mode), -HBN_STATUS_ISP_INVALID_NULL_PTR);
}

api_test_hbn_isp_module_control(VpmISPApiTest, vpm_api_test_hbn_isp_module_control)
{
	vio_gtest_info("------- Test case VpmIsp vpm_hbn_isp_api_module_control -----\n");
	int32_t ret, i;
	isp_module_ctrl_u unModCtrl;
	isp_module_ctrl_u get_unModCtrl;

	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { -1 };
	int32_t vnode_fd;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_group_t out_img = { 0 };
	isp_attr_t isp_attr;

	vpm_test_context TestContext;
	static const char *const test_image_res = "/app/testcase/S09_VPS/testsuite/res/1080p.raw";
	char dst_file[50];
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);
	if (vflow_fd[0] < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_ISP, 0);
	if (vnode_fd < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("isp hbn_vflow_start failed!\n");
		return;
	}
	ret = hbn_vnode_get_attr(vnode_fd, &isp_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_attr failed!\n", pipe_id);
		return;
	}

	alloc_graphic_buffer(&src_img, 3840, 2160, 1, MEM_PIX_FMT_RAW12);
	if (TestContext.need_dump) {
		read_raw_file(test_image_res, (char *)(src_img.buffer.virt_addr[0]), src_img.buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	}

	TEST_OBJECTIVES("vnode is not init");
	// not set_module_control
	EXPECT_EQ(hbn_isp_get_module_control(vnode_fd, &unModCtrl), HB_SUCCESS);
	printf("pipeline = %d, unModCtrl.isp_module_ctrl_reg1.u32Key = %d\n", 0, unModCtrl.isp_module_ctrl_reg1.u32Key);

	// normal
	unModCtrl.isp_module_ctrl_reg1.u32Key = 0xb967ffe4;
	EXPECT_EQ(hbn_isp_set_module_control(vnode_fd, &unModCtrl), HB_SUCCESS);
	EXPECT_EQ(hbn_isp_get_module_control(vnode_fd, &get_unModCtrl), HB_SUCCESS);
	EXPECT_EQ(unModCtrl.isp_module_ctrl_reg1.u32Key, get_unModCtrl.isp_module_ctrl_reg1.u32Key);

	// repeat
	unModCtrl.isp_module_ctrl_reg1.bitBypassInputFormatter = 1;
	EXPECT_EQ(hbn_isp_set_module_control(vnode_fd, &unModCtrl), HB_SUCCESS);

	TEST_OBJECTIVES("set&get unModCtrl eq NULL");
	EXPECT_EQ(hbn_isp_set_module_control(vnode_fd, NULL), -HBN_STATUS_ISP_INVALID_NULL_PTR);
	EXPECT_EQ(hbn_isp_get_module_control(vnode_fd, NULL), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	TEST_OBJECTIVES("pipeline_id eq 16");
	EXPECT_EQ(hbn_isp_set_module_control(16, &unModCtrl), -HBN_STATUS_ISP_INVALID_NULL_PTR);
	EXPECT_EQ(hbn_isp_get_module_control(16, &unModCtrl), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	TEST_OBJECTIVES("pipeline_id uninitialized");
	EXPECT_EQ(hbn_isp_set_module_control(5, &unModCtrl), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	for (i = 0; i < TestContext.loop_cnt; i++) {
		ASSERT_EQ(hbn_vnode_sendframe(vnode_fd, 0, &src_img), 0);
		ASSERT_EQ(hbn_vnode_getframe_group(vnode_fd, 0, 1000, &out_img), 0);
		if (TestContext.need_dump) {
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[0],
							 out_img.buf_group.graph_group[0].size[0]);
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[1],
							 out_img.buf_group.graph_group[0].size[1]);
			snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.yuv", isp_attr.channel.slot_id,
				 TestContext.loop_cnt);
			dumpToFile2plane(dst_file, (char *)(out_img.buf_group.graph_group[0].virt_addr[0]),
					 (char *)(out_img.buf_group.graph_group[0].virt_addr[1]),
					 out_img.buf_group.graph_group[0].size[0], out_img.buf_group.graph_group[0].size[1]);
			if (out_img.buf_group.bit_map >> 1) {
				snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.raw",
					 isp_attr.channel.slot_id, TestContext.loop_cnt);
				dumpToFile(dst_file, (char *)(out_img.buf_group.graph_group[1].virt_addr[0]),
					   out_img.buf_group.graph_group[1].size[0]);
			}
		}
		ASSERT_EQ(hbn_vnode_releaseframe_group(vnode_fd, 0, &out_img), 0);
		vio_gtest_info("index = %d: working ...!\n", i);
	}
	//pause("==========================");
	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_info("isp hbn_vflow_stop failed!\n");
		return;
	}
	hbn_vflow_destroy(vflow_fd[0]);

	// normal
	EXPECT_EQ(hbn_isp_set_module_control(vnode_fd, &unModCtrl), -HBN_STATUS_ISP_INVALID_NULL_PTR);
}

api_test_hbn_isp_ae_statistics(VpmISPApiTest, vpm_api_test_hbn_isp_ae_statistics)
{
	vio_gtest_info("------- Test case VpmIsp vpm_hbn_isp_api_ae_statistics -----\n");
	int32_t ret, i;
	int time_out = 3000;
	isp_statistics_t ae_statistics;

	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { -1 };
	int32_t vnode_fd;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_group_t out_img = { 0 };
	isp_attr_t isp_attr;

	vpm_test_context TestContext;
	static const char *const test_image_res = "/app/testcase/S09_VPS/testsuite/res/1080p.raw";
	char dst_file[50];
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);
	if (vflow_fd[0] < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_ISP, 0);
	if (vnode_fd < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("isp hbn_vflow_start failed!\n");
		return;
	}

	ret = hbn_vnode_get_attr(vnode_fd, &isp_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_attr failed!\n", pipe_id);
		return;
	}

	alloc_graphic_buffer(&src_img, 3840, 2160, 1, MEM_PIX_FMT_RAW12);
	if (TestContext.need_dump) {
		read_raw_file(test_image_res, (char *)(src_img.buffer.virt_addr[0]), src_img.buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	}

	//// normal
	// EXPECT_EQ(hb_isp_get_ae_statistics(pipeline_id, &ae_statistics, time_out), HB_SUCCESS);
	// printf("statistics.crc_en = %d\n", ae_statistics.crc_en);
	// printf("statistics.data = %#x\n", ae_statistics.data);
	// printf("statistics.len = %d\n", ae_statistics.len);
	// printf("statistics.frame_id = %d\n", ae_statistics.frame_id);
	// printf("statistics.timestamp = %llu\n", ae_statistics.timestamp);
	// printf("statistics.buf_idx = %d\n", ae_statistics.buf_idx);
	// EXPECT_NE(ae_statistics.data, nullptr);

	TEST_OBJECTIVES("ae_statistics is NULL");
	EXPECT_EQ(hbn_isp_get_ae_statistics(vnode_fd, NULL, time_out), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	TEST_OBJECTIVES("get pipeline get 15");
	EXPECT_EQ(hbn_isp_get_ae_statistics(16, &ae_statistics, time_out), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	TEST_OBJECTIVES("release ae_statistics is NULL");
	EXPECT_EQ(hbn_isp_release_ae_statistics(vnode_fd, NULL), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	TEST_OBJECTIVES("release pipeline_id eq 16");
	EXPECT_EQ(hbn_isp_release_ae_statistics(16, &ae_statistics), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	for (i = 0; i < TestContext.loop_cnt; i++) {
		ASSERT_EQ(hbn_vnode_sendframe(vnode_fd, 0, &src_img), 0);
		ASSERT_EQ(hbn_vnode_getframe_group(vnode_fd, 0, 1000, &out_img), 0);
		if (TestContext.need_dump) {
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[0],
							 out_img.buf_group.graph_group[0].size[0]);
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[1],
							 out_img.buf_group.graph_group[0].size[1]);
			snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.yuv", isp_attr.channel.slot_id,
				 TestContext.loop_cnt);
			dumpToFile2plane(dst_file, (char *)(out_img.buf_group.graph_group[0].virt_addr[0]),
					 (char *)(out_img.buf_group.graph_group[0].virt_addr[1]),
					 out_img.buf_group.graph_group[0].size[0], out_img.buf_group.graph_group[0].size[1]);
			if (out_img.buf_group.bit_map >> 1) {
				snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.raw",
					 isp_attr.channel.slot_id, TestContext.loop_cnt);
				dumpToFile(dst_file, (char *)(out_img.buf_group.graph_group[1].virt_addr[0]),
					   out_img.buf_group.graph_group[1].size[0]);
			}
		}
		ASSERT_EQ(hbn_vnode_releaseframe_group(vnode_fd, 0, &out_img), 0);
		vio_gtest_info("index = %d: working ...!\n", i);
	}
	//pause("==========================");
	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_info("isp hbn_vflow_stop failed!\n");
		return;
	}
	hbn_vflow_destroy(vflow_fd[0]);

	TEST_OBJECTIVES("pipeline uninitialized");
	EXPECT_EQ(hbn_isp_get_ae_statistics(5, &ae_statistics, time_out), -HBN_STATUS_ISP_INVALID_NULL_PTR);
	EXPECT_EQ(hbn_isp_get_ae_statistics(0, &ae_statistics, time_out), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	TEST_OBJECTIVES("release pipeline_id uninitialized");
	EXPECT_EQ(hbn_isp_release_ae_statistics(5, &ae_statistics), -HBN_STATUS_ISP_INVALID_NULL_PTR);
	EXPECT_EQ(hbn_isp_release_ae_statistics(0, &ae_statistics), -HBN_STATUS_ISP_INVALID_NULL_PTR);
}

api_test_hbn_isp_awb_statistics(VpmISPApiTest, vpm_api_test_hbn_isp_awb_statistics)
{
	vio_gtest_info("------- Test case VpmIsp vpm_api_test_hbn_isp_awb_statistics -----\n");
	int32_t ret, i;
	int time_out = 3000;
	isp_statistics_t awb_statistics;

	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { -1 };
	int32_t vnode_fd;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_group_t out_img = { 0 };
	isp_attr_t isp_attr;

	vpm_test_context TestContext;
	static const char *const test_image_res = "/app/testcase/S09_VPS/testsuite/res/1080p.raw";
	char dst_file[50];
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);
	if (vflow_fd[0] < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_ISP, 0);
	if (vnode_fd < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("isp hbn_vflow_start failed!\n");
		return;
	}

	ret = hbn_vnode_get_attr(vnode_fd, &isp_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_attr failed!\n", pipe_id);
		return;
	}

	alloc_graphic_buffer(&src_img, 3840 * 1.5, 2160, 1, MEM_PIX_FMT_RAW12);
	if (TestContext.need_dump) {
		read_raw_file(test_image_res, (char *)(src_img.buffer.virt_addr[0]), src_img.buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	}

	//// normal
	// EXPECT_EQ(hb_isp_get_ae_statistics(pipeline_id, &ae_statistics, time_out), HB_SUCCESS);
	// printf("statistics.crc_en = %d\n", ae_statistics.crc_en);
	// printf("statistics.data = %#x\n", ae_statistics.data);
	// printf("statistics.len = %d\n", ae_statistics.len);
	// printf("statistics.frame_id = %d\n", ae_statistics.frame_id);
	// printf("statistics.timestamp = %llu\n", ae_statistics.timestamp);
	// printf("statistics.buf_idx = %d\n", ae_statistics.buf_idx);
	// EXPECT_NE(ae_statistics.data, nullptr);

	TEST_OBJECTIVES("awb_statistics is NULL");
	EXPECT_EQ(hbn_isp_get_awb_statistics(vnode_fd, NULL, time_out), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	TEST_OBJECTIVES("get pipeline get 15");
	EXPECT_EQ(hbn_isp_get_awb_statistics(16, &awb_statistics, time_out), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	TEST_OBJECTIVES("release ae_statistics is NULL");
	EXPECT_EQ(hbn_isp_release_awb_statistics(vnode_fd, NULL), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	TEST_OBJECTIVES("release pipeline_id eq 16");
	EXPECT_EQ(hbn_isp_release_awb_statistics(16, &awb_statistics), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	for (i = 0; i < TestContext.loop_cnt; i++) {
		ASSERT_EQ(hbn_vnode_sendframe(vnode_fd, 0, &src_img), 0);
		ASSERT_EQ(hbn_vnode_getframe_group(vnode_fd, 0, 1000, &out_img), 0);
		if (TestContext.need_dump) {
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[0],
							 out_img.buf_group.graph_group[0].size[0]);
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[1],
							 out_img.buf_group.graph_group[0].size[1]);
			snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.yuv", isp_attr.channel.slot_id,
				 TestContext.loop_cnt);
			dumpToFile2plane(dst_file, (char *)(out_img.buf_group.graph_group[0].virt_addr[0]),
					 (char *)(out_img.buf_group.graph_group[0].virt_addr[1]),
					 out_img.buf_group.graph_group[0].size[0], out_img.buf_group.graph_group[0].size[1]);
			if (out_img.buf_group.bit_map >> 1) {
				snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.raw",
					 isp_attr.channel.slot_id, TestContext.loop_cnt);
				dumpToFile(dst_file, (char *)(out_img.buf_group.graph_group[1].virt_addr[0]),
					   out_img.buf_group.graph_group[1].size[0]);
			}
		}
		ASSERT_EQ(hbn_vnode_releaseframe_group(vnode_fd, 0, &out_img), 0);
		vio_gtest_info("index = %d: working ...!\n", i);
	}
	//pause("==========================");
	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_info("isp hbn_vflow_stop failed!\n");
		return;
	}
	hbn_vflow_destroy(vflow_fd[0]);

	TEST_OBJECTIVES("pipeline uninitialized");
	EXPECT_EQ(hbn_isp_get_awb_statistics(5, &awb_statistics, time_out), -HBN_STATUS_ISP_INVALID_NULL_PTR);
	EXPECT_EQ(hbn_isp_get_awb_statistics(0, &awb_statistics, time_out), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	TEST_OBJECTIVES("release pipeline_id uninitialized");
	EXPECT_EQ(hbn_isp_release_awb_statistics(5, &awb_statistics), -HBN_STATUS_ISP_INVALID_NULL_PTR);
	EXPECT_EQ(hbn_isp_release_awb_statistics(0, &awb_statistics), -HBN_STATUS_ISP_INVALID_NULL_PTR);
}

api_test_hbn_isp_command(VpmISPApiTest, vpm_api_test_hbn_isp_command)
{
	vio_gtest_info("------- Test case VpmIsp vpm_api_test_hbn_isp_command -----\n");
	int32_t ret, i;
	isp_cmd_api_t cmd_api;

	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { -1 };
	int32_t vnode_fd;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_group_t out_img = { 0 };
	isp_attr_t isp_attr;

	vpm_test_context TestContext;
	static const char *const test_image_res = "/app/testcase/S09_VPS/testsuite/res/1080p.raw";
	char dst_file[50];
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);
	if (vflow_fd[0] < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_ISP, 0);
	if (vnode_fd < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("isp hbn_vflow_start failed!\n");
		return;
	}
	ret = hbn_vnode_get_attr(vnode_fd, &isp_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_attr failed!\n", pipe_id);
		return;
	}

	alloc_graphic_buffer(&src_img, 3840 * 1.5, 2160, 1, MEM_PIX_FMT_RAW12);
	if (TestContext.need_dump) {
		read_raw_file(test_image_res, (char *)(src_img.buffer.virt_addr[0]), src_img.buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	}

	TEST_OBJECTIVES("pipeline_id = 16");
	EXPECT_EQ(hbn_isp_command(16, &cmd_api), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	TEST_OBJECTIVES("cmd_api is NULL");
	EXPECT_EQ(hbn_isp_command(vnode_fd, NULL), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	TEST_OBJECTIVES("cmd_api.cmd_type eq -1");
	cmd_api.cmd_type = (isp_cmd_type_e)-1;
	EXPECT_EQ(hbn_isp_command(vnode_fd, &cmd_api), -HBN_STATUS_ISP_SET_CONTROL_FAIL);
	printf("cmd_api.ret_value = %#x\n", cmd_api.ret_value);

	TEST_OBJECTIVES("cmd_api.cmd_type eq ISP_CMD_TYPE_BUTT");
	cmd_api.cmd_type = ISP_CMD_TYPE_BUTT;
	EXPECT_EQ(hbn_isp_command(vnode_fd, &cmd_api), -HBN_STATUS_ISP_SET_CONTROL_FAIL);
	printf("cmd_api.ret_value = %#x\n", cmd_api.ret_value);

	cmd_api.cmd_type = ISP_CMD_TYPE_TSENSOR;
	TEST_OBJECTIVES("cmd_api.cmd eq -1");
	cmd_api.cmd = (isp_cmd_e)-1;
	EXPECT_EQ(hbn_isp_command(vnode_fd, &cmd_api), -HBN_STATUS_ISP_SET_CONTROL_FAIL);
	printf("cmd_api.ret_value = %#x\n", cmd_api.ret_value);

	TEST_OBJECTIVES("cmd_api.cmd eq ISP_CMD_BUTT");
	cmd_api.cmd = ISP_CMD_BUTT;
	EXPECT_EQ(hbn_isp_command(vnode_fd, &cmd_api), -HBN_STATUS_ISP_SET_CONTROL_FAIL);
	printf("cmd_api.ret_value = %#x, \n", cmd_api.ret_value);
	printf("cmd AE_EXPOSURE_ID: %#x  cmd ISP_CMD_BUTT: %#x\n", ISP_CMD_AE_EXPOSURE_ID, ISP_CMD_BUTT);

	cmd_api.cmd = ISP_CMD_SENSOR_EXPOSURES;
	TEST_OBJECTIVES("cmd_api.dir eq -1");
	cmd_api.dir = (isp_cmd_dir_e)-1;
	EXPECT_EQ(hbn_isp_command(vnode_fd, &cmd_api), -HBN_STATUS_ISP_SET_CONTROL_FAIL);
	printf("cmd_api.ret_value = %#x\n", cmd_api.ret_value);

	TEST_OBJECTIVES("cmd_api.dir eq ISP_CMD_DIR_BUTT");
	cmd_api.dir = ISP_CMD_DIR_BUTT;
	EXPECT_EQ(hbn_isp_command(vnode_fd, &cmd_api), -HBN_STATUS_ISP_SET_CONTROL_FAIL);
	printf("cmd_api.ret_value = %#x\n", cmd_api.ret_value);

	// normal
	// EXPECT_EQ(hb_isp_get_awb_info(pipeline_id, &get_awb_info), HB_SUCCESS);
	// printf("awb_info.rgain = %d\n", awb_info.rgain);
	// printf("awb_info.bgain = %d\n", awb_info.bgain);
	// printf("awb_info.cct = %d\n", awb_info.cct);

	for (i = 0; i < TestContext.loop_cnt; i++) {
		ASSERT_EQ(hbn_vnode_sendframe(vnode_fd, 0, &src_img), 0);
		ASSERT_EQ(hbn_vnode_getframe_group(vnode_fd, 0, 1000, &out_img), 0);
		if (TestContext.need_dump) {
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[0],
							 out_img.buf_group.graph_group[0].size[0]);
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[1],
							 out_img.buf_group.graph_group[0].size[1]);
			snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.yuv", isp_attr.channel.slot_id,
				 TestContext.loop_cnt);
			dumpToFile2plane(dst_file, (char *)(out_img.buf_group.graph_group[0].virt_addr[0]),
					 (char *)(out_img.buf_group.graph_group[0].virt_addr[1]),
					 out_img.buf_group.graph_group[0].size[0], out_img.buf_group.graph_group[0].size[1]);
			if (out_img.buf_group.bit_map >> 1) {
				snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.raw",
					 isp_attr.channel.slot_id, TestContext.loop_cnt);
				dumpToFile(dst_file, (char *)(out_img.buf_group.graph_group[1].virt_addr[0]),
					   out_img.buf_group.graph_group[1].size[0]);
			}
		}
		ASSERT_EQ(hbn_vnode_releaseframe_group(vnode_fd, 0, &out_img), 0);
		vio_gtest_info("index = %d: working ...!\n", i);
	}
	//pause("==========================");
	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_info("isp hbn_vflow_stop failed!\n");
		return;
	}
	hbn_vflow_destroy(vflow_fd[0]);
}

api_test_hbn_isp_context(VpmISPApiTest, vpm_api_test_hbn_isp_context)
{
	vio_gtest_info("------- Test case VpmIsp vpm_api_test_hbn_isp_context -----\n");
	int32_t ret, i;
	isp_context_t ptx;

	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { -1 };
	int32_t vnode_fd;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_group_t out_img = { 0 };
	isp_attr_t isp_attr;

	vpm_test_context TestContext;
	static const char *const test_image_res = "/app/testcase/S09_VPS/testsuite/res/1080p.raw";
	char dst_file[50];
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);
	if (vflow_fd[0] < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_ISP, 0);
	if (vnode_fd < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("isp hbn_vflow_start failed!\n");
		return;
	}
	ret = hbn_vnode_get_attr(vnode_fd, &isp_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_attr failed!\n", pipe_id);
		return;
	}

	alloc_graphic_buffer(&src_img, 3840, 2160, 1, MEM_PIX_FMT_RAW12);
	if (TestContext.need_dump) {
		read_raw_file(test_image_res, (char *)(src_img.buffer.virt_addr[0]), src_img.buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	}

	// EXPECT_EQ(hb_isp_command(pipeline_id, &cmd_api), HB_SUCCESS);
	ptx.frame_id = 30; // Get use of
	ptx.timestamp = 123456789; // Get use of
	ptx.crc16 = 123; // Get use of
	ptx.len = 12; // Get use of
	ptx.ptr = NULL;
	TEST_OBJECTIVES("set_context ptx.ptr is NULL");
	EXPECT_EQ(hbn_isp_set_context(vnode_fd, &ptx), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	ptx.ptr = malloc(LEN_ADDR_ISP);
	TEST_OBJECTIVES("set_context ptx is NULL");
	EXPECT_EQ(hbn_isp_set_context(vnode_fd, NULL), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	// for (i = 0; i < LEN_ADDR_ISP / 4; i++) {
	//     printf("[%#x]:%#x\n", i * 4, *(((uint32_t*)ptx.ptr) + i));
	//     usleep(1);
	//     *(((uint32_t*)ptx.ptr) + i) += 1;
	// }

	TEST_OBJECTIVES("set_context pipeline gt 15");
	EXPECT_EQ(hbn_isp_set_context(16, &ptx), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	// normal
	// EXPECT_EQ(hb_isp_set_context(pipeline_id, &ptx), HB_SUCCESS);

	TEST_OBJECTIVES("get_context ptx is NULL");
	EXPECT_EQ(hbn_isp_get_context(vnode_fd, NULL), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	TEST_OBJECTIVES("get_context pipeline gt 15");
	EXPECT_EQ(hbn_isp_get_context(16, &ptx), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	for (i = 0; i < TestContext.loop_cnt; i++) {
		ASSERT_EQ(hbn_vnode_sendframe(vnode_fd, 0, &src_img), 0);
		ASSERT_EQ(hbn_vnode_getframe_group(vnode_fd, 0, 1000, &out_img), 0);
		if (TestContext.need_dump) {
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[0],
							 out_img.buf_group.graph_group[0].size[0]);
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[1],
							 out_img.buf_group.graph_group[0].size[1]);
			snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.yuv", isp_attr.channel.slot_id,
				 TestContext.loop_cnt);
			dumpToFile2plane(dst_file, (char *)(out_img.buf_group.graph_group[0].virt_addr[0]),
					 (char *)(out_img.buf_group.graph_group[0].virt_addr[1]),
					 out_img.buf_group.graph_group[0].size[0], out_img.buf_group.graph_group[0].size[1]);
			if (out_img.buf_group.bit_map >> 1) {
				snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.raw",
					 isp_attr.channel.slot_id, TestContext.loop_cnt);
				dumpToFile(dst_file, (char *)(out_img.buf_group.graph_group[1].virt_addr[0]),
					   out_img.buf_group.graph_group[1].size[0]);
			}
		}
		ASSERT_EQ(hbn_vnode_releaseframe_group(vnode_fd, 0, &out_img), 0);
		vio_gtest_info("index = %d: working ...!\n", i);
	}
	//pause("==========================");
	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_info("isp hbn_vflow_stop failed!\n");
		return;
	}
	hbn_vflow_destroy(vflow_fd[0]);

	TEST_OBJECTIVES("set_context pipeline uninitialized");
	EXPECT_EQ(hbn_isp_set_context(5, &ptx), -HBN_STATUS_ISP_INVALID_NULL_PTR);
	EXPECT_EQ(hbn_isp_set_context(0, &ptx), -HBN_STATUS_ISP_INVALID_NULL_PTR);
	TEST_OBJECTIVES("get_context pipeline uninitialized");
	EXPECT_EQ(hbn_isp_get_context(5, &ptx), -HBN_STATUS_ISP_INVALID_NULL_PTR);
	EXPECT_EQ(hbn_isp_get_context(0, &ptx), -HBN_STATUS_ISP_INVALID_NULL_PTR);
}

api_test_hbn_isp_ae_info(VpmISPApiTest, vpm_api_test_hbn_isp_ae_info)
{
	vio_gtest_info("------- Test case VpmIsp vpm_api_test_hbn_isp_ae_info -----\n");
	int32_t ret, i;
	ae_info_t ae_info;
	ae_info_t get_ae_info;

	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { -1 };
	int32_t vnode_fd;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_group_t out_img = { 0 };
	isp_attr_t isp_attr;
	isp_algo_type_e algo_type;
	opt_mode_e opt_mode;

	vpm_test_context TestContext;
	static const char *const test_image_res = "/app/testcase/S09_VPS/testsuite/res/1080p.raw";
	char dst_file[50];
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);
	if (vflow_fd[0] < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_ISP, 0);
	if (vnode_fd < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("isp hbn_vflow_start failed!\n");
		return;
	}
	ret = hbn_vnode_get_attr(vnode_fd, &isp_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_attr failed!\n", pipe_id);
		return;
	}

	alloc_graphic_buffer(&src_img, 3840, 2160, 1, MEM_PIX_FMT_RAW12);
	if (TestContext.need_dump) {
		read_raw_file(test_image_res, (char *)(src_img.buffer.virt_addr[0]), src_img.buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	}

	TEST_OBJECTIVES("pause_algo");
	algo_type = ISP_ALGO_AE;
	opt_mode = OPT_MODE_MANUAL;
	EXPECT_EQ(hbn_isp_set_algo(vnode_fd, algo_type, opt_mode), HB_SUCCESS);

	EXPECT_EQ(hbn_isp_get_ae_info(vnode_fd, &ae_info), HB_SUCCESS);
	printf("ae_info.ae_exposure = %d, vnode_fd = %d\n", ae_info.ae_exposure, vnode_fd);

	TEST_OBJECTIVES("ae_info is NULL");
	EXPECT_EQ(hbn_isp_set_ae_info(vnode_fd, NULL), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	ae_info.ae_exposure = 10;
	ae_info.again = 10;
	ae_info.dgain = 10;
	ae_info.ispgain = 10;
	ae_info.sys_exposure = 10;
	ae_info.status_info_exp_log2 = 10;
	ae_info.cur_lux = 10;

	TEST_OBJECTIVES("ae_info pipeline_id gt 15");
	EXPECT_EQ(hbn_isp_set_ae_info(16, &ae_info), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	// normal
	EXPECT_EQ(hbn_isp_set_ae_info(vnode_fd, &ae_info), HB_SUCCESS);

	TEST_OBJECTIVES("ae_info again gt 255");
	ae_info.again = 256;
	EXPECT_EQ(hbn_isp_set_ae_info(vnode_fd, &ae_info), -HBN_STATUS_ISP_SET_CONTROL_FAIL);

	ae_info.again = 10;
	TEST_OBJECTIVES("ae_info dgain gt 255");
	ae_info.dgain = 256;
	EXPECT_EQ(hbn_isp_set_ae_info(vnode_fd, &ae_info), -HBN_STATUS_ISP_SET_CONTROL_FAIL);

	ae_info.dgain = 10;
	TEST_OBJECTIVES("ae_info ispgain gt 255");
	ae_info.ispgain = 256;
	EXPECT_EQ(hbn_isp_set_ae_info(vnode_fd, &ae_info), -HBN_STATUS_ISP_SET_CONTROL_FAIL);

	ae_info.ispgain = 255;
	TEST_OBJECTIVES("ae_info ae_exposure gt 65535");
	ae_info.ae_exposure = 2147483648;
	EXPECT_EQ(hbn_isp_set_ae_info(vnode_fd, &ae_info), HB_SUCCESS);

	ae_info.ae_exposure = 65535;
	TEST_OBJECTIVES("ae_info sys_exposure gt 65535");
	ae_info.sys_exposure = 2147483648;
	EXPECT_EQ(hbn_isp_set_ae_info(vnode_fd, &ae_info), -HBN_STATUS_ISP_SET_CONTROL_FAIL);

	TEST_OBJECTIVES("get_exposure exposure_info is NULL");
	EXPECT_EQ(hbn_isp_get_ae_info(vnode_fd, NULL), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	TEST_OBJECTIVES("get_exposure pipeline uninitialized");
	EXPECT_EQ(hbn_isp_get_ae_info(5, &get_ae_info), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	TEST_OBJECTIVES("get_exposure pipeline gt 16");
	EXPECT_EQ(hbn_isp_get_ae_info(16, &get_ae_info), -HBN_STATUS_ISP_INVALID_NULL_PTR);
	// normal
	EXPECT_EQ(hbn_isp_get_ae_info(vnode_fd, &get_ae_info), HB_SUCCESS);
	printf("ae_info.ae_exposure = %d\n", ae_info.ae_exposure);

	for (i = 0; i < TestContext.loop_cnt; i++) {
		ASSERT_EQ(hbn_vnode_sendframe(vnode_fd, 0, &src_img), 0);
		ASSERT_EQ(hbn_vnode_getframe_group(vnode_fd, 0, 1000, &out_img), 0);
		if (TestContext.need_dump) {
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[0],
							 out_img.buf_group.graph_group[0].size[0]);
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[1],
							 out_img.buf_group.graph_group[0].size[1]);
			snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.yuv", isp_attr.channel.slot_id,
				 TestContext.loop_cnt);
			dumpToFile2plane(dst_file, (char *)(out_img.buf_group.graph_group[0].virt_addr[0]),
					 (char *)(out_img.buf_group.graph_group[0].virt_addr[1]),
					 out_img.buf_group.graph_group[0].size[0], out_img.buf_group.graph_group[0].size[1]);
			if (out_img.buf_group.bit_map >> 1) {
				snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.raw",
					 isp_attr.channel.slot_id, TestContext.loop_cnt);
				dumpToFile(dst_file, (char *)(out_img.buf_group.graph_group[1].virt_addr[0]),
					   out_img.buf_group.graph_group[1].size[0]);
			}
		}
		ASSERT_EQ(hbn_vnode_releaseframe_group(vnode_fd, 0, &out_img), 0);
		vio_gtest_info("index = %d: working ...!\n", i);
	}
	//pause("==========================");
	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_info("isp hbn_vflow_stop failed!\n");
		return;
	}
	hbn_vflow_destroy(vflow_fd[0]);

	TEST_OBJECTIVES("ae_info pipeline_id uninitialized");
	EXPECT_EQ(hbn_isp_set_ae_info(5, &ae_info), -HBN_STATUS_ISP_INVALID_NULL_PTR);
	EXPECT_EQ(hbn_isp_set_ae_info(0, &ae_info), -HBN_STATUS_ISP_INVALID_NULL_PTR);
}

api_test_hbn_isp_awb_info(VpmISPApiTest, vpm_api_test_hbn_isp_awb_info)
{
	vio_gtest_info("------- Test case VpmIsp vpm_api_test_hbn_isp_awb_info -----\n");
	int32_t ret, i;
	awb_info_t awb_info;
	awb_info_t get_awb_info;

	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { -1 };
	int32_t vnode_fd;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_group_t out_img = { 0 };
	isp_attr_t isp_attr;
	isp_algo_type_e algo_type;
	opt_mode_e opt_mode;

	vpm_test_context TestContext;
	static const char *const test_image_res = "/app/testcase/S09_VPS/testsuite/res/1080p.raw";
	char dst_file[50];
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);
	if (vflow_fd[0] < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_ISP, 0);
	if (vnode_fd < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("isp hbn_vflow_start failed!\n");
		return;
	}
	ret = hbn_vnode_get_attr(vnode_fd, &isp_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_attr failed!\n", pipe_id);
		return;
	}

	alloc_graphic_buffer(&src_img, 3840, 2160, 1, MEM_PIX_FMT_RAW12);
	if (TestContext.need_dump) {
		read_raw_file(test_image_res, (char *)(src_img.buffer.virt_addr[0]), src_img.buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	}

	EXPECT_EQ(hbn_isp_get_awb_info(vnode_fd, &awb_info), 0);
	printf("awb_info.bgain = %d\n", awb_info.bgain);
	algo_type = ISP_ALGO_AWB;
	opt_mode = OPT_MODE_MANUAL;
	EXPECT_EQ(hbn_isp_set_algo(vnode_fd, algo_type, opt_mode), -HB_SUCCESS);

	TEST_OBJECTIVES("awb_info is NULL");
	EXPECT_EQ(hbn_isp_set_awb_info(vnode_fd, NULL), -HBN_STATUS_ISP_INVALID_NULL_PTR);
	TEST_OBJECTIVES("get_awb awb_info is NULL");
	EXPECT_EQ(hbn_isp_get_awb_info(vnode_fd, NULL), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	awb_info.rgain = 1;
	awb_info.bgain = 1;
	awb_info.cct = 1;
	// normal
	// EXPECT_EQ(hb_isp_set_awb_info(pipeline_id, &awb_info), HB_SUCCESS);

	TEST_OBJECTIVES("set_get_awb pipeline gt 15");
	EXPECT_EQ(hbn_isp_set_awb_info(16, &awb_info), -HBN_STATUS_ISP_INVALID_NULL_PTR);
	EXPECT_EQ(hbn_isp_get_awb_info(16, &get_awb_info), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	TEST_OBJECTIVES("awb_info rgain gt 4095");
	awb_info.rgain = 4096;
	EXPECT_EQ(hbn_isp_set_awb_info(vnode_fd, &awb_info), -HBN_STATUS_ISP_SET_CONTROL_FAIL);

	awb_info.rgain = 10;
	TEST_OBJECTIVES("awb_info bgain gt 4095");
	awb_info.bgain = 4096;
	EXPECT_EQ(hbn_isp_set_awb_info(vnode_fd, &awb_info), -HBN_STATUS_ISP_SET_CONTROL_FAIL);

	awb_info.bgain = 10;
	TEST_OBJECTIVES("awb_info cct gt 65535");
	awb_info.cct = 65536;
	EXPECT_EQ(hbn_isp_set_awb_info(vnode_fd, &awb_info), -HBN_STATUS_ISP_SET_CONTROL_FAIL);
	awb_info.cct = 65535;

	// normal
	// EXPECT_EQ(hb_isp_get_awb_info(pipeline_id, &get_awb_info), HB_SUCCESS);
	// printf("awb_info.rgain = %d\n", awb_info.rgain);
	// printf("awb_info.bgain = %d\n", awb_info.bgain);
	// printf("awb_info.cct = %d\n", awb_info.cct);

	for (i = 0; i < TestContext.loop_cnt; i++) {
		ASSERT_EQ(hbn_vnode_sendframe(vnode_fd, 0, &src_img), 0);
		ASSERT_EQ(hbn_vnode_getframe_group(vnode_fd, 0, 1000, &out_img), 0);
		if (TestContext.need_dump) {
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[0],
							 out_img.buf_group.graph_group[0].size[0]);
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[1],
							 out_img.buf_group.graph_group[0].size[1]);
			snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.yuv", isp_attr.channel.slot_id,
				 TestContext.loop_cnt);
			dumpToFile2plane(dst_file, (char *)(out_img.buf_group.graph_group[0].virt_addr[0]),
					 (char *)(out_img.buf_group.graph_group[0].virt_addr[1]),
					 out_img.buf_group.graph_group[0].size[0], out_img.buf_group.graph_group[0].size[1]);
			if (out_img.buf_group.bit_map >> 1) {
				snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.raw",
					 isp_attr.channel.slot_id, TestContext.loop_cnt);
				dumpToFile(dst_file, (char *)(out_img.buf_group.graph_group[1].virt_addr[0]),
					   out_img.buf_group.graph_group[1].size[0]);
			}
		}
		ASSERT_EQ(hbn_vnode_releaseframe_group(vnode_fd, 0, &out_img), 0);
		vio_gtest_info("index = %d: working ...!\n", i);
	}
	//pause("==========================");
	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_info("isp hbn_vflow_stop failed!\n");
		return;
	}
	hbn_vflow_destroy(vflow_fd[0]);

	EXPECT_EQ(hbn_isp_set_awb_info(5, &awb_info), -HBN_STATUS_ISP_INVALID_NULL_PTR);
	EXPECT_EQ(hbn_isp_get_awb_info(5, &get_awb_info), -HBN_STATUS_ISP_INVALID_NULL_PTR);
	EXPECT_EQ(hbn_isp_set_awb_info(0, &awb_info), -HBN_STATUS_ISP_INVALID_NULL_PTR);
	EXPECT_EQ(hbn_isp_get_awb_info(0, &get_awb_info), -HBN_STATUS_ISP_INVALID_NULL_PTR);
}

api_test_hbn_isp_get_version(VpmISPApiTest, vpm_api_test_hbn_isp_get_version)
{
	vio_gtest_info("------- Test case VpmIsp vpm_api_test_hbn_isp_get_version -----\n");
	int32_t ret, i;
	char isp_ver[100] = { 0 };
	char algo_ver[100] = { 0 };
	char calib_ver[100] = { 0 };

	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { -1 };
	int32_t vnode_fd;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_group_t out_img = { 0 };
	isp_attr_t isp_attr;

	vpm_test_context TestContext;
	static const char *const test_image_res = "/app/testcase/S09_VPS/testsuite/res/1080p.raw";
	char dst_file[50];
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);
	if (vflow_fd[0] < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_ISP, 0);
	if (vnode_fd < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("isp hbn_vflow_start failed!\n");
		return;
	}
	ret = hbn_vnode_get_attr(vnode_fd, &isp_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_attr failed!\n", pipe_id);
		return;
	}

	alloc_graphic_buffer(&src_img, 3840, 2160, 1, MEM_PIX_FMT_RAW12);
	if (TestContext.need_dump) {
		read_raw_file(test_image_res, (char *)(src_img.buffer.virt_addr[0]), src_img.buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	}

	EXPECT_EQ(hbn_isp_get_version(vnode_fd, isp_ver, algo_ver, calib_ver), HB_SUCCESS);

	printf("isp_ver = %s, algo_ver = %s, calib_ver = %s", isp_ver, algo_ver, calib_ver);

	for (i = 0; i < TestContext.loop_cnt; i++) {
		ASSERT_EQ(hbn_vnode_sendframe(vnode_fd, 0, &src_img), 0);
		ASSERT_EQ(hbn_vnode_getframe_group(vnode_fd, 0, 1000, &out_img), 0);
		if (TestContext.need_dump) {
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[0],
							 out_img.buf_group.graph_group[0].size[0]);
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[1],
							 out_img.buf_group.graph_group[0].size[1]);
			snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.yuv", isp_attr.channel.slot_id,
				 TestContext.loop_cnt);
			dumpToFile2plane(dst_file, (char *)(out_img.buf_group.graph_group[0].virt_addr[0]),
					 (char *)(out_img.buf_group.graph_group[0].virt_addr[1]),
					 out_img.buf_group.graph_group[0].size[0], out_img.buf_group.graph_group[0].size[1]);
			if (out_img.buf_group.bit_map >> 1) {
				snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.raw",
					 isp_attr.channel.slot_id, TestContext.loop_cnt);
				dumpToFile(dst_file, (char *)(out_img.buf_group.graph_group[1].virt_addr[0]),
					   out_img.buf_group.graph_group[1].size[0]);
			}
		}
		ASSERT_EQ(hbn_vnode_releaseframe_group(vnode_fd, 0, &out_img), 0);
		vio_gtest_info("index = %d: working ...!\n", i);
	}
	//pause("==========================");
	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_info("isp hbn_vflow_stop failed!\n");
		return;
	}
	hbn_vflow_destroy(vflow_fd[0]);

	EXPECT_EQ(hbn_isp_get_version(vnode_fd, isp_ver, algo_ver, calib_ver), -HBN_STATUS_ISP_INVALID_NULL_PTR);
	EXPECT_EQ(hbn_isp_get_version(vnode_fd, isp_ver, algo_ver, calib_ver), -HBN_STATUS_ISP_INVALID_NULL_PTR);
}

api_test_hbn_isp_get_2a_info(VpmISPApiTest, vpm_api_test_hbn_isp_get_2a_info)
{
	vio_gtest_info("------- Test case VpmIsp vpm_api_test_hbn_isp_2a_info -----\n");
	int32_t ret, i;
	isp_info_t isp_info;
	int time_out = 3000;

	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { -1 };
	int32_t vnode_fd;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_group_t out_img = { 0 };
	isp_attr_t isp_attr;
	memset(&isp_info, 0x00, sizeof(isp_info_t));
	isp_info.isp_context.ptr = malloc(LEN_ADDR_ISP);
	memset(isp_info.isp_context.ptr, 0x00, LEN_ADDR_ISP);

	vpm_test_context TestContext;
	static const char *const test_image_res = "/app/testcase/S09_VPS/testsuite/res/1080p.raw";
	char dst_file[50];
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);
	if (vflow_fd[0] < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_ISP, 0);
	if (vnode_fd < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("isp hbn_vflow_start failed!\n");
		return;
	}
	ret = hbn_vnode_get_attr(vnode_fd, &isp_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_attr failed!\n", pipe_id);
		return;
	}

	alloc_graphic_buffer(&src_img, 3840, 2160, 1, MEM_PIX_FMT_RAW12);
	if (TestContext.need_dump) {
		read_raw_file(test_image_res, (char *)(src_img.buffer.virt_addr[0]), src_img.buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	}

	EXPECT_EQ(hb_isp_get_2a_info(pipe_id, &isp_info, time_out), HB_SUCCESS);

	printf("isp_info.frame_id = %d\n", isp_info.frame_id);
	printf("isp_info.timestamp = %ld\n", isp_info.timestamp);

	printf("isp_info.ae_info.ae_exposure = %d\n", isp_info.ae_info.ae_exposure);
	printf("isp_info.ae_info.again = %d\n", isp_info.ae_info.again);
	printf("isp_info.ae_info.dgain = %d\n", isp_info.ae_info.dgain);
	printf("isp_info.ae_info.ispgain = %d\n", isp_info.ae_info.ispgain);
	printf("isp_info.ae_info.sys_exposure = %d\n", isp_info.ae_info.sys_exposure);
	printf("isp_info.ae_info.status_info_exp_log2 = %d\n", isp_info.ae_info.status_info_exp_log2);
	printf("isp_info.ae_info.cur_lux = %d\n", isp_info.ae_info.cur_lux);

	printf("isp_info.awb_info.rgain = %d\n", isp_info.awb_info.rgain);
	printf("isp_info.awb_info.bgain = %d\n", isp_info.awb_info.bgain);
	printf("isp_info.awb_info.cct = %d\n", isp_info.awb_info.cct);

	printf("isp_info.ptx.frame_id = %d\n", isp_info.isp_context.frame_id);
	printf("isp_info.ptx.timestamp = %lx\n", isp_info.isp_context.timestamp);
	printf("isp_info.ptx.crc16 = %d\n", isp_info.isp_context.crc16);
	printf("isp_info.ptx = %p\n", isp_info.isp_context.ptr);
	printf("isp_info.len = %d\n", isp_info.isp_context.len);

	printf("isp_info.ae_ptr = %p\n", isp_info.ae_ptr);
	printf("isp_info.ae_5bin_ptr = %p\n", isp_info.ae_5bin_ptr);
	printf("isp_info.lumvar_ptr = %p\n", isp_info.lumvar_ptr);
	printf("isp_info.awb_ptr = %p\n", isp_info.awb_ptr);
	printf("isp_info.af_ptr = %p\n", isp_info.af_ptr);

	free(isp_info.isp_context.ptr);

	for (i = 0; i < TestContext.loop_cnt; i++) {
		ASSERT_EQ(hbn_vnode_sendframe(vnode_fd, 0, &src_img), 0);
		ASSERT_EQ(hbn_vnode_getframe_group(vnode_fd, 0, 1000, &out_img), 0);
		if (TestContext.need_dump) {
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[0],
							 out_img.buf_group.graph_group[0].size[0]);
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[1],
							 out_img.buf_group.graph_group[0].size[1]);
			snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.yuv", isp_attr.channel.slot_id,
				 TestContext.loop_cnt);
			dumpToFile2plane(dst_file, (char *)(out_img.buf_group.graph_group[0].virt_addr[0]),
					 (char *)(out_img.buf_group.graph_group[0].virt_addr[1]),
					 out_img.buf_group.graph_group[0].size[0], out_img.buf_group.graph_group[0].size[1]);
			if (out_img.buf_group.bit_map >> 1) {
				snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.raw",
					 isp_attr.channel.slot_id, TestContext.loop_cnt);
				dumpToFile(dst_file, (char *)(out_img.buf_group.graph_group[1].virt_addr[0]),
					   out_img.buf_group.graph_group[1].size[0]);
			}
		}
		ASSERT_EQ(hbn_vnode_releaseframe_group(vnode_fd, 0, &out_img), 0);
		vio_gtest_info("index = %d: working ...!\n", i);
	}
	//pause("==========================");
	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_info("isp hbn_vflow_stop failed!\n");
		return;
	}
	hbn_vflow_destroy(vflow_fd[0]);
}

api_test_hbn_isp_get_ae5bin_statistics(VpmISPApiTest, vpm_api_test_hbn_isp_get_ae5bin_statistics)
{
	vio_gtest_info("------- Test case VpmIsp vpm_api_test_hbn_isp_get_version -----\n");
	int32_t ret, i;
	isp_statistics_t isp_statistics;
	isp_hist_thresh_info_t szz_isp_hist_thresh_info;
	isp_zone_info_t szz_zoneinfo;
	uint32_t Psum[5];
	//uint32_t BIN[5];
	uint16_t *p2;
	//int tmp_x, tmp_y;
	//nt64_t sssum = 0;

	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { -1 };
	int32_t vnode_fd;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_group_t out_img = { 0 };
	isp_attr_t isp_attr;
	memset(&isp_statistics, 0x0, sizeof(isp_statistics_t));

	vpm_test_context TestContext;
	static const char *const test_image_res = "/app/testcase/S09_VPS/testsuite/res/1080p.raw";
	char dst_file[50];
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);
	if (vflow_fd[0] < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_ISP, 0);
	if (vnode_fd < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("isp hbn_vflow_start failed!\n");
		return;
	}
	ret = hbn_vnode_get_attr(vnode_fd, &isp_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_attr failed!\n", pipe_id);
		return;
	}

	alloc_graphic_buffer(&src_img, 3840, 2160, 1, MEM_PIX_FMT_RAW12);
	if (TestContext.need_dump) {
		read_raw_file(test_image_res, (char *)(src_img.buffer.virt_addr[0]), src_img.buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	}

	for (i = 0; i < TestContext.loop_cnt; i++) {
		ASSERT_EQ(hbn_vnode_sendframe(vnode_fd, 0, &src_img), 0);
		ASSERT_EQ(hbn_vnode_getframe_group(vnode_fd, 0, 1000, &out_img), 0);
		if (TestContext.need_dump) {
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[0],
							 out_img.buf_group.graph_group[0].size[0]);
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[1],
							 out_img.buf_group.graph_group[0].size[1]);
			snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.yuv", isp_attr.channel.slot_id,
				 TestContext.loop_cnt);
			dumpToFile2plane(dst_file, (char *)(out_img.buf_group.graph_group[0].virt_addr[0]),
					 (char *)(out_img.buf_group.graph_group[0].virt_addr[1]),
					 out_img.buf_group.graph_group[0].size[0], out_img.buf_group.graph_group[0].size[1]);
			if (out_img.buf_group.bit_map >> 1) {
				snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.raw",
					 isp_attr.channel.slot_id, TestContext.loop_cnt);
				dumpToFile(dst_file, (char *)(out_img.buf_group.graph_group[1].virt_addr[0]),
					   out_img.buf_group.graph_group[1].size[0]);
			}
		}
		ASSERT_EQ(hbn_vnode_releaseframe_group(vnode_fd, 0, &out_img), 0);
		vio_gtest_info("index = %d: working ...!\n", i);
	}

	EXPECT_EQ(hbn_isp_get_ae5bin_statistics(vnode_fd, &isp_statistics, 3000), 0);
	printf("ae5bin: %d %lu\n", isp_statistics.frame_id, isp_statistics.timestamp);

	EXPECT_EQ(hbn_isp_get_zone_info(vnode_fd, ISP_AE_5BIN, &szz_zoneinfo), 0);
	EXPECT_EQ(hbn_isp_get_hist_thresh_info(vnode_fd, &szz_isp_hist_thresh_info), 0);

	Psum[0] = 0;
	Psum[1] = (szz_isp_hist_thresh_info.hist_12 - szz_isp_hist_thresh_info.hist_01) / 2 +
		  szz_isp_hist_thresh_info.hist_01;
	Psum[2] = (szz_isp_hist_thresh_info.hist_34 - szz_isp_hist_thresh_info.hist_12) / 2 +
		  szz_isp_hist_thresh_info.hist_12;
	Psum[3] = (szz_isp_hist_thresh_info.hist_45 - szz_isp_hist_thresh_info.hist_34) / 2 +
		  szz_isp_hist_thresh_info.hist_34;
	Psum[4] = (4095 - szz_isp_hist_thresh_info.hist_45) / 2 + szz_isp_hist_thresh_info.hist_45;

#if 0
    for (int a = 0; a < (int)szz_zoneinfo.v; a++)
    {
        for (int b = 0; b < szz_zoneinfo.h; b++)
        {
            tmp_x = a * 15 / szz_zoneinfo.v; // x/15
            tmp_y = b * 15 / szz_zoneinfo.h; // y/15
            BIN[0] = p2[0 + b * 4 + a * szz_zoneinfo.h * 4];
            BIN[1] = p2[1 + b * 4 + a * szz_zoneinfo.h * 4];
            BIN[3] = p2[2 + b * 4 + a * szz_zoneinfo.h * 4];
            BIN[4] = p2[3 + b * 4 + a * szz_zoneinfo.h * 4];
            BIN[2] = 65535 - BIN[0] - BIN[1] - BIN[3] - BIN[4];
            sssum += (BIN[0] * Psum[0] +
                      BIN[1] * Psum[1] +
                      BIN[2] * Psum[2] +
                      BIN[3] * Psum[3] +
                      BIN[4] * Psum[4]);
        }
        EXPECT_GE(sssum, 0);
    }
#endif

	//pause("==========================");
	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_info("isp hbn_vflow_stop failed!\n");
		return;
	}
	hbn_vflow_destroy(vflow_fd[0]);
}

api_test_hbn_isp_calibration_param(VpmISPApiTest, vpm_api_test_hbn_isp_calibration_param)
{
	vio_gtest_info("------- Test case VpmIsp vpm_api_test_hbn_isp_get_version -----\n");
	int32_t ret, i;
	const char *name = NULL;
	uint32_t param_size = 0;
	uint32_t ptr = 0;

	name = "Demosaic/sharp_alt_ldu";
	uint32_t param_type = 3;
	param_size = 1;
	ptr = 68;

	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { -1 };
	int32_t vnode_fd;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_group_t out_img = { 0 };
	isp_attr_t isp_attr;

	vpm_test_context TestContext;
	static const char *const test_image_res = "/app/testcase/S09_VPS/testsuite/res/1080p.raw";
	char dst_file[50];
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);
	if (vflow_fd[0] < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_ISP, 0);
	if (vnode_fd < 0) {
		vio_gtest_info("isp hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("isp hbn_vflow_start failed!\n");
		return;
	}
	ret = hbn_vnode_get_attr(vnode_fd, &isp_attr);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)hbn_vnode_get_attr failed!\n", pipe_id);
		return;
	}

	EXPECT_EQ(hbn_isp_get_hardware_param(16, name, param_size, &ptr), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	name = "Demosaic/sharp_alt_lduc";
	EXPECT_EQ(hbn_isp_get_hardware_param(vnode_fd, name, param_size, &ptr), -HBN_STATUS_ISP_INVALID_PARAMETER);

	EXPECT_EQ(hbn_isp_get_hardware_param(vnode_fd, NULL, param_size, &ptr), -HBN_STATUS_ISP_INVALID_NULL_PTR);

	name = "Demosaic/sharp_alt_ldu";
	param_size = 0;
	//coverity[callee_ptr_arith:SUPPRESS]
	EXPECT_EQ(hbn_isp_get_hardware_param(vnode_fd, name, param_size, &ptr), -HBN_STATUS_ISP_INVALID_PARAMETER);

	EXPECT_EQ(hbn_isp_set_calibration_param(vnode_fd, name, param_type, param_size, NULL),
		  -HBN_STATUS_ISP_INVALID_NULL_PTR);

	alloc_graphic_buffer(&src_img, 3840, 2160, 1, MEM_PIX_FMT_RAW12);
	if (TestContext.need_dump) {
		read_raw_file(test_image_res, (char *)(src_img.buffer.virt_addr[0]), src_img.buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	}

	for (i = 0; i < TestContext.loop_cnt; i++) {
		ASSERT_EQ(hbn_vnode_sendframe(vnode_fd, 0, &src_img), 0);
		ASSERT_EQ(hbn_vnode_getframe_group(vnode_fd, 0, 1000, &out_img), 0);
		if (TestContext.need_dump) {
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[0],
							 out_img.buf_group.graph_group[0].size[0]);
			hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img.buf_group.graph_group[0].virt_addr[1],
							 out_img.buf_group.graph_group[0].size[1]);
			snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.yuv", isp_attr.channel.slot_id,
				 TestContext.loop_cnt);
			dumpToFile2plane(dst_file, (char *)(out_img.buf_group.graph_group[0].virt_addr[0]),
					 (char *)(out_img.buf_group.graph_group[0].virt_addr[1]),
					 out_img.buf_group.graph_group[0].size[0], out_img.buf_group.graph_group[0].size[1]);
			if (out_img.buf_group.bit_map >> 1) {
				snprintf(dst_file, sizeof(dst_file), "dst_1080p_slot%d_%d.raw",
					 isp_attr.channel.slot_id, TestContext.loop_cnt);
				dumpToFile(dst_file, (char *)(out_img.buf_group.graph_group[1].virt_addr[0]),
					   out_img.buf_group.graph_group[1].size[0]);
			}
		}
		ASSERT_EQ(hbn_vnode_releaseframe_group(vnode_fd, 0, &out_img), 0);
		vio_gtest_info("index = %d: working ...!\n", i);
	}

	//pause("==========================");
	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_info("isp hbn_vflow_stop failed!\n");
		return;
	}
	hbn_vflow_destroy(vflow_fd[0]);
	//coverity[callee_ptr_arith:SUPPRESS]
	EXPECT_EQ(hbn_isp_get_hardware_param(vnode_fd, name, param_size, &ptr), -HBN_STATUS_ISP_INVALID_NULL_PTR);
}
