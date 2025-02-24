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
#include "hb_vpm_common.h"
#include "hb_vin_data_info.h"
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"
#include "vapi_isp_case.h"
#include "vpm_gdc_case.h"
#include "vpm_pym_case.h"
#include "common_utils.h"
#include "vpm_test.h"
#define vio_test_pr_fmt(fmt) "[VIO TEST VIN TC]:[%s][%d]" fmt, __func__, __LINE__

using namespace ::testing;

class VinApiTest : public testing::Test {
    protected:
	virtual void SetUp()
	{
		std::cout << "SetUp VinApiTest case" << std::endl;
	}

	virtual void TearDown()
	{
		std::cout << "TearDown VinApiTest case" << std::endl;
	}

    public:
};

TEST_F(VinApiTest, vin_open_close)
{
	vio_gtest_dbg("------- Test case VpmPymTest feedback_pym -----\n");
	uint32_t pipe_id = m_pipeid;
	int32_t ret;
	uint32_t port_index = 0;
	uint32_t camera_index = 0;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	while (TestContext.run_time) {
		ASSERT_EQ(hb_cam_init(camera_index, cam_cfg_file), 0);
		//ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

		//ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
		ASSERT_EQ(hb_cam_deinit(camera_index), 0);
		TestContext.run_time--;
	}
	sleep(10);
}

TEST_F(VinApiTest, vin_cim_data)
{
	vio_gtest_dbg("------- Test case VinApiTest vin_cim_data -----\n");
	int32_t ret;
	uint32_t pipe_id = 0;
	uint32_t port_index = 0;
	uint32_t camera_index = 0;
	hb_vio_buffer_t buf;

	ASSERT_EQ(hb_cam_init(camera_index, cam_cfg_file), 0);
	ASSERT_EQ(hb_cam_start(port_index), 0);

	vpm_test_context TestContext;
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_PYM_ADV_DATA;
	TestContext.work_info.running = 1;

	memset(&buf, 0, sizeof(hb_vio_buffer_t));
	hb_cam_get_data(port_index, HB_CAM_RAW_DATA, &buf);
	vio_gtest_dbg("addr = 0x%p size = %d\n", buf.img_addr.addr[0], buf.img_info.size[0]);
	dumpToFile((char *)"test.raw", buf.img_addr.addr[0], buf.img_info.size[0]);

	hb_cam_free_data(port_index, HB_CAM_RAW_DATA, &buf);

	ASSERT_EQ(hb_cam_stop(port_index), 0);
	ASSERT_EQ(hb_cam_deinit(camera_index), 0);
}
