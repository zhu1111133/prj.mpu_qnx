#include <gtest/gtest.h>
//#include <gmock/gmock.h>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>
#include "vpm_test.h"

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

#include <iostream>

#ifdef __cplusplus
}
#endif /* __cplusplus */

#include "hb_api_isp.h"
#include "hb_comm_isp.h"
#include "hb_isp_internal.h"

#include "hb_vpm_data_info.h"
#include "hb_vin_data_info.h"
#include "hb_vio_interface.h"
//#include "hb_vpm_interface.h"
#include "hb_vpm_common.h"
//#include "hb_vin_interface.h"
#include "common_utils.h"
#include "gtest/gtest.h"

//#include "j5_isp_api_src.h"

using namespace ::std;

using namespace ::testing;
#define TEST_OBJECTIVES(_name)              \
	{                                   \
		puts("------------------"); \
		puts(_name);                \
		puts("------------------"); \
	}

class ISPApi5bin : public ::testing::Test
{
protected:
    virtual void SetUp()
    {
        cout << "ISPApi5bin SetUp" << endl;
    }
    virtual void TearDown()
    {
        cout << "ISPApi5bin TearDown" << endl;
    }

public:
};

int startVIO() {
    int ret = 0;

	ret = hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index);
    if (ret < 0) {
        TEST_OBJECTIVES("Failed to cfg check.\n");
        return -1;
    }

	ret = hb_vio_init(vio_cfg_file);
    if (ret < 0) {
        TEST_OBJECTIVES("Failed to hb_vio_init failed.\n");
        return -1;
    }

	if (cam_cfg_file != NULL) {
		ret = hb_cam_init(cam_index, cam_cfg_file);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_init failed.\n");
			return -1;
		}
	}

	ret = hb_vio_start_pipeline(pipe_id);
	if (ret < 0) {
		TEST_OBJECTIVES("Failed to hb_vio_start_pipeline failed.\n");
		return -1;
	}

	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return -1;
		}
	}
    return ret;
}

int stopVIO() {
    int ret = 0;
	if (cam_cfg_file != NULL) {
		ret = hb_cam_stop(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_stops failed.\n");
			return -1;
		}
	}

	ret = hb_vio_stop_pipeline(pipe_id);
	if (ret < 0) {
		TEST_OBJECTIVES("Failed to hb_vio_stop_pipeline failed.\n");
		return -1;
	}

	if (cam_cfg_file != NULL) {
		ret = hb_cam_deinit(cam_index);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_deinit failed.\n");
			return -1;
		}
	}

	ret = hb_vio_deinit();
	if (ret < 0) {
		TEST_OBJECTIVES("Failed to hb_vio_deinit failed.\n");
		return -1;
	}
    return ret;
}

#if 0
/*set_hist_thresh_info*/
TEST_F(ISPApi5bin, set_hist_thresh_info_before_vio_init)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    isp_hist_thresh_info.hist_01 = 16;
    isp_hist_thresh_info.hist_12 = 1952;
    isp_hist_thresh_info.hist_34 = 2560;
    isp_hist_thresh_info.hist_45 = 3040;
	TEST_OBJECTIVES("set_context ptx is NULL");

    ret = hb_isp_set_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
	printf("set_hist_thresh_info_before_vio_init ret = %d\n", ret);

    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);
}
#endif

TEST_F(ISPApi5bin, set_hist_thresh_info_before_cam_init)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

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

    isp_hist_thresh_info.hist_01 = 16;
    isp_hist_thresh_info.hist_12 = 1952;
    isp_hist_thresh_info.hist_34 = 2560;
    isp_hist_thresh_info.hist_45 = 3040;

    ret = hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index);
    ASSERT_EQ(ret, 0);
    ret = hb_vio_init(vio_cfg_file);
    ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    ASSERT_EQ(ret, -1);
    ret = hb_vio_deinit();
    ASSERT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, set_hist_thresh_info_before_vio_start_pipeline)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    isp_hist_thresh_info.hist_01 = 16;
    isp_hist_thresh_info.hist_12 = 1952;
    isp_hist_thresh_info.hist_34 = 2560;
    isp_hist_thresh_info.hist_45 = 3040;

    ret = hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index);
    ASSERT_EQ(ret, 0);
    ret = hb_vio_init(vio_cfg_file);
    ASSERT_EQ(ret, 0);
    //ret = hb_cam_init(cam_index, cam_cfg_file);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
	printf("set_hist_thresh_info_before_vio_init ret = %d\n", ret);
    EXPECT_EQ(ret, -1);
    ret = hb_vio_deinit();
    ASSERT_EQ(ret, 0);
}


TEST_F(ISPApi5bin, set_hist_thresh_info_before_cam_start)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    isp_hist_thresh_info_t get_isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    isp_hist_thresh_info.hist_01 = 16;
    isp_hist_thresh_info.hist_12 = 1952;
    isp_hist_thresh_info.hist_34 = 2560;
    isp_hist_thresh_info.hist_45 = 3040;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, 0);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, set_hist_thresh_info_pipeline_id_uninitialized)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 8;

    isp_hist_thresh_info.hist_01 = 16;
    isp_hist_thresh_info.hist_12 = 1952;
    isp_hist_thresh_info.hist_34 = 2560;
    isp_hist_thresh_info.hist_45 = 3040;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, set_hist_thresh_info_pipeline_id_eq_16)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 16;

    isp_hist_thresh_info.hist_01 = 16;
    isp_hist_thresh_info.hist_12 = 1952;
    isp_hist_thresh_info.hist_34 = 2560;
    isp_hist_thresh_info.hist_45 = 3040;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, set_hist_thresh_info_hist_01_eq_0)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    isp_hist_thresh_info.hist_01 = 0;
    isp_hist_thresh_info.hist_12 = 1952;
    isp_hist_thresh_info.hist_34 = 2560;
    isp_hist_thresh_info.hist_45 = 3040;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, set_hist_thresh_info_hist_01_lt_16)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    isp_hist_thresh_info.hist_01 = 15;
    isp_hist_thresh_info.hist_12 = 1952;
    isp_hist_thresh_info.hist_34 = 2560;
    isp_hist_thresh_info.hist_45 = 3040;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, set_hist_thresh_info_hist_01_gl_hist_12)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    isp_hist_thresh_info.hist_01 = 1200;
    isp_hist_thresh_info.hist_12 = 1056;
    isp_hist_thresh_info.hist_34 = 2560;
    isp_hist_thresh_info.hist_45 = 3040;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, set_hist_thresh_info_hist_01_eq_4095)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    isp_hist_thresh_info.hist_01 = 4095;
    isp_hist_thresh_info.hist_12 = 1056;
    isp_hist_thresh_info.hist_34 = 2560;
    isp_hist_thresh_info.hist_45 = 3040;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, set_hist_thresh_info_hist_12_eq_hist_01)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    isp_hist_thresh_info.hist_01 = 1056;
    isp_hist_thresh_info.hist_12 = 1056;
    isp_hist_thresh_info.hist_34 = 2560;
    isp_hist_thresh_info.hist_45 = 3040;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, HB_FAILURE );

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, set_hist_thresh_info_hist_12_gl_hist_34)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    isp_hist_thresh_info.hist_01 = 1056;
    isp_hist_thresh_info.hist_12 = 2200;
    isp_hist_thresh_info.hist_34 = 2048;
    isp_hist_thresh_info.hist_45 = 3040;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, HB_FAILURE );

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, set_hist_thresh_info_hist_12_eq_4095)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    isp_hist_thresh_info.hist_01 = 1056;
    isp_hist_thresh_info.hist_12 = 4095;
    isp_hist_thresh_info.hist_34 = 2048;
    isp_hist_thresh_info.hist_45 = 3040;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, HB_FAILURE );

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, set_hist_thresh_info_hist_34_eq_hist_12)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    isp_hist_thresh_info.hist_01 = 1056;
    isp_hist_thresh_info.hist_12 = 1920;
    isp_hist_thresh_info.hist_34 = 1920;
    isp_hist_thresh_info.hist_45 = 3040;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, HB_FAILURE );

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, set_hist_thresh_info_hist_34_gl_hist_45)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    isp_hist_thresh_info.hist_01 = 320;
    isp_hist_thresh_info.hist_12 = 1056;
    isp_hist_thresh_info.hist_34 = 3040;
    isp_hist_thresh_info.hist_45 = 2864;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, HB_FAILURE );

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, set_hist_thresh_info_hist_34_eq_4095)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    isp_hist_thresh_info.hist_01 = 320;
    isp_hist_thresh_info.hist_12 = 1056;
    isp_hist_thresh_info.hist_34 = 4095;
    isp_hist_thresh_info.hist_45 = 2864;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, HB_FAILURE );

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, set_hist_thresh_info_hist_45_eq_hist_34)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    isp_hist_thresh_info.hist_01 = 320;
    isp_hist_thresh_info.hist_12 = 1952;
    isp_hist_thresh_info.hist_34 = 2560;
    isp_hist_thresh_info.hist_45 = 2560;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, set_hist_thresh_info_hist_45_max)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    isp_hist_thresh_info.hist_01 = 320;
    isp_hist_thresh_info.hist_12 = 1952;
    isp_hist_thresh_info.hist_34 = 2560;
    isp_hist_thresh_info.hist_45 = 4096;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, HB_FAILURE );

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, set_hist_thresh_info_is_null)
{
    int ret = 0;
    uint32_t pipeline_id = 0;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(pipeline_id, NULL);
    EXPECT_EQ(ret, -HB_VIO_ISP_NULL_POINTER );

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

/*get_hist_thresh_info*/
TEST_F(ISPApi5bin, get_hist_thresh_info_before_vio_init)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    memset(&isp_hist_thresh_info, 0x0, sizeof(isp_hist_thresh_info_t));
    ret = hb_isp_get_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);
}

TEST_F(ISPApi5bin, get_hist_thresh_info_before_cam_init)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

	ret = hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index);
    ASSERT_EQ(ret, 0);
    ret = hb_vio_init(vio_cfg_file);
    ASSERT_EQ(ret, 0);

    memset(&isp_hist_thresh_info, 0x0, sizeof(isp_hist_thresh_info_t));
    ret = hb_isp_get_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, -1);
    ret = hb_vio_deinit();
    ASSERT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, get_hist_thresh_info_before_vio_start_pipeline)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

	ret = hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index);
    ASSERT_EQ(ret, 0);
    ret = hb_vio_init(vio_cfg_file);
    ASSERT_EQ(ret, 0);
    //ret = hb_cam_init(cam_index, cam_cfg_file);
    //ASSERT_EQ(ret, 0);

    memset(&isp_hist_thresh_info, 0x0, sizeof(isp_hist_thresh_info_t));
    ret = hb_isp_get_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, -1);
    ret = hb_vio_deinit();
    ASSERT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, get_hist_thresh_info_before_cam_start)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    memset(&isp_hist_thresh_info, 0x0, sizeof(isp_hist_thresh_info_t));
    ret = hb_isp_get_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, 0);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, get_hist_thresh_info_before_set_hist)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    memset(&isp_hist_thresh_info, 0x0, sizeof(isp_hist_thresh_info_t));
    ret = hb_isp_get_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, 0);
    printf("get_hist_thresh_info：%d %d %d %d\n",
           isp_hist_thresh_info.hist_01, isp_hist_thresh_info.hist_12,
           isp_hist_thresh_info.hist_34, isp_hist_thresh_info.hist_45);
    if (isp_hist_thresh_info.hist_01 <= 0 ||
        isp_hist_thresh_info.hist_01 >= isp_hist_thresh_info.hist_12 ||
        isp_hist_thresh_info.hist_12 >= isp_hist_thresh_info.hist_34 ||
        isp_hist_thresh_info.hist_34 >= isp_hist_thresh_info.hist_45 ||
        isp_hist_thresh_info.hist_45 >= 4095)
    {
        ret = -1;
    }
    EXPECT_EQ(ret, 0);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, get_hist_thresh_info_pipeline_id_uninitialized)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 8;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    memset(&isp_hist_thresh_info, 0x0, sizeof(isp_hist_thresh_info_t));
    ret = hb_isp_get_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, get_hist_thresh_info_pipeline_id_eq_16)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 16;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    memset(&isp_hist_thresh_info, 0x0, sizeof(isp_hist_thresh_info_t));
    ret = hb_isp_get_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, get_hist_thresh_info_is_null)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    isp_hist_thresh_info.hist_01 = 16;
    isp_hist_thresh_info.hist_12 = 1952;
    isp_hist_thresh_info.hist_34 = 2560;
    isp_hist_thresh_info.hist_45 = 3040;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(pipeline_id, &isp_hist_thresh_info);
    EXPECT_EQ(ret, 0);

    ret = hb_isp_get_hist_thresh_info(pipeline_id, NULL);
    EXPECT_EQ(ret, -HB_VIO_ISP_NULL_POINTER);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

/*get_zone_info*/
TEST_F(ISPApi5bin, get_zone_info_before_vio_init)
{
    int ret = 0;
    isp_zone_info_t zone_info;
    uint32_t pipeline_id = 0;

    memset(&zone_info, 0x0, sizeof(isp_zone_info_t));
    ret = hb_isp_get_zone_info(pipeline_id, ISP_AE_5BIN, &zone_info);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);
}

TEST_F(ISPApi5bin, get_zone_info_before_cam_init)
{
    int ret = 0;
    isp_zone_info_t zone_info;
    uint32_t pipeline_id = 0;

	ret = hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index);
    ASSERT_EQ(ret, 0);
    ret = hb_vio_init(vio_cfg_file);
    ASSERT_EQ(ret, 0);

    memset(&zone_info, 0x0, sizeof(isp_zone_info_t));
    ret = hb_isp_get_zone_info(pipeline_id, ISP_AE_5BIN, &zone_info);
    EXPECT_EQ(ret, -1);
    ret = hb_vio_deinit();
    ASSERT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, get_zone_info_before_vio_start_pipeline)
{
    int ret = 0;
    isp_zone_info_t zone_info;
    uint32_t pipeline_id = 0;

	ret = hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index);
    ASSERT_EQ(ret, 0);
    ret = hb_vio_init(vio_cfg_file);
    ASSERT_EQ(ret, 0);
    //ret = hb_cam_init(cam_index, cam_cfg_file);
    //ASSERT_EQ(ret, 0);

    memset(&zone_info, 0x0, sizeof(isp_zone_info_t));
    ret = hb_isp_get_zone_info(pipeline_id, ISP_AE_5BIN, &zone_info);
    EXPECT_EQ(ret, -1);
    ret = hb_vio_deinit();
    ASSERT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, get_zone_info_before_cam_start)
{
    int ret = 0;
    isp_zone_info_t zone_info;
    uint32_t pipeline_id = 0;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    memset(&zone_info, 0x0, sizeof(isp_zone_info_t));
    ret = hb_isp_get_zone_info(pipeline_id, ISP_AE_5BIN, &zone_info);
    EXPECT_EQ(ret, 0);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, get_zone_info_before_set_hist)
{
    int ret = 0;
    isp_zone_info_t zone_info;
    uint32_t pipeline_id = 0;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    memset(&zone_info, 0x0, sizeof(isp_zone_info_t));
    ret = hb_isp_get_zone_info(pipeline_id, ISP_AE_5BIN, &zone_info);
    EXPECT_EQ(ret, 0);
    printf("zone_info: %d %d\n", zone_info.v, zone_info.h);
    if (zone_info.h != 15 || zone_info.v != 15)
    {
        printf("pipe_id %d get_zone_info failed h=%d v=%d !\n",
               pipeline_id, zone_info.h, zone_info.v);
        ret = -1;
    }
    EXPECT_EQ(ret, 0);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, get_zone_info_pipeline_id_uninitialized)
{
    int ret = 0;
    isp_zone_info_t zone_info;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 8;

    isp_hist_thresh_info.hist_01 = 16;
    isp_hist_thresh_info.hist_12 = 1952;
    isp_hist_thresh_info.hist_34 = 2560;
    isp_hist_thresh_info.hist_45 = 3040;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(0, &isp_hist_thresh_info);
    EXPECT_EQ(ret, 0);

    memset(&zone_info, 0x0, sizeof(isp_zone_info_t));
    ret = hb_isp_get_zone_info(pipeline_id, ISP_AE_5BIN, &zone_info);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, get_zone_info_pipeline_id_eq_16)
{
    int ret = 0;
    isp_zone_info_t zone_info;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 16;

    isp_hist_thresh_info.hist_01 = 16;
    isp_hist_thresh_info.hist_12 = 1952;
    isp_hist_thresh_info.hist_34 = 2560;
    isp_hist_thresh_info.hist_45 = 3040;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(0, &isp_hist_thresh_info);
    EXPECT_EQ(ret, 0);

    memset(&zone_info, 0x0, sizeof(isp_zone_info_t));
    ret = hb_isp_get_zone_info(pipeline_id, ISP_AE_5BIN, &zone_info);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, get_zone_info_type_non_5bin)
{
    int ret = 0;
    isp_zone_info_t zone_info;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    isp_hist_thresh_info.hist_01 = 16;
    isp_hist_thresh_info.hist_12 = 1952;
    isp_hist_thresh_info.hist_34 = 2560;
    isp_hist_thresh_info.hist_45 = 3040;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(0, &isp_hist_thresh_info);
    EXPECT_EQ(ret, 0);

    memset(&zone_info, 0x0, sizeof(isp_zone_info_t));
    ret = hb_isp_get_zone_info(pipeline_id, ISP_CTX, &zone_info);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = hb_isp_get_zone_info(pipeline_id, ISP_AE, &zone_info);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = hb_isp_get_zone_info(pipeline_id, ISP_AWB, &zone_info);
    EXPECT_EQ(ret, 0);

    ret = hb_isp_get_zone_info(pipeline_id, ISP_AF, &zone_info);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = hb_isp_get_zone_info(pipeline_id, ISP_LUMVAR, &zone_info);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = hb_isp_get_zone_info(pipeline_id, ISP_AE_INFO, &zone_info);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = hb_isp_get_zone_info(pipeline_id, ISP_AWB_INFO, &zone_info);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, get_zone_info_type_max)
{
    int ret = 0;
    isp_zone_info_t zone_info;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    isp_hist_thresh_info.hist_01 = 16;
    isp_hist_thresh_info.hist_12 = 1952;
    isp_hist_thresh_info.hist_34 = 2560;
    isp_hist_thresh_info.hist_45 = 3040;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(0, &isp_hist_thresh_info);
    EXPECT_EQ(ret, 0);

    memset(&zone_info, 0x0, sizeof(isp_zone_info_t));
    ret = hb_isp_get_zone_info(pipeline_id, ISP_TYPE_MAX, &zone_info);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, get_zone_info_is_null)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    isp_hist_thresh_info.hist_01 = 16;
    isp_hist_thresh_info.hist_12 = 1952;
    isp_hist_thresh_info.hist_34 = 2560;
    isp_hist_thresh_info.hist_45 = 3040;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(0, &isp_hist_thresh_info);
    EXPECT_EQ(ret, 0);

    ret = hb_isp_get_zone_info(pipeline_id, ISP_AE_5BIN, NULL);
    EXPECT_EQ(ret, -HB_VIO_ISP_NULL_POINTER);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

/*get_ae5bin_statistics*/
TEST_F(ISPApi5bin, get_ae5bin_statistics_before_vio_init)
{
    int ret = 0;
    isp_ae5bin_stats_t ae5bin_stats;
    uint32_t pipeline_id = 0;

    memset(&ae5bin_stats, 0x0, sizeof(isp_ae5bin_stats_t));
    ae5bin_stats.ae_5bin_ptr = (void *)malloc(ISP_AE_5BIN_LEN);
    ret = hb_isp_get_ae5bin_statistics(pipeline_id, &ae5bin_stats);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);

    free(ae5bin_stats.ae_5bin_ptr);
    ae5bin_stats.ae_5bin_ptr = NULL;
}


TEST_F(ISPApi5bin, get_ae5bin_statistics_before_cam_init)
{
    int ret = 0;
    isp_ae5bin_stats_t ae5bin_stats;
    uint32_t pipeline_id = 0;

	ret = hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index);
    ASSERT_EQ(ret, 0);
    ret = hb_vio_init(vio_cfg_file);
    ASSERT_EQ(ret, 0);

    memset(&ae5bin_stats, 0x0, sizeof(isp_ae5bin_stats_t));
    ae5bin_stats.ae_5bin_ptr = (void *)malloc(ISP_AE_5BIN_LEN);
    ret = hb_isp_get_ae5bin_statistics(pipeline_id, &ae5bin_stats);
    EXPECT_EQ(ret, -1);
    ret = hb_vio_deinit();
    ASSERT_EQ(ret, 0);

    free(ae5bin_stats.ae_5bin_ptr);
    ae5bin_stats.ae_5bin_ptr = NULL;
}

TEST_F(ISPApi5bin, get_ae5bin_statistics_before_vio_start_pipeline)
{
    int ret = 0;
    isp_ae5bin_stats_t ae5bin_stats;
    uint32_t pipeline_id = 0;

	ret = hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index);
    ASSERT_EQ(ret, 0);
    ret = hb_vio_init(vio_cfg_file);
    ASSERT_EQ(ret, 0);
    //ret = hb_cam_init(cam_index, cam_cfg_file);
    //ASSERT_EQ(ret, 0);

    memset(&ae5bin_stats, 0x0, sizeof(isp_ae5bin_stats_t));
    ae5bin_stats.ae_5bin_ptr = (void *)malloc(ISP_AE_5BIN_LEN);
    ret = hb_isp_get_ae5bin_statistics(pipeline_id, &ae5bin_stats);
    EXPECT_EQ(ret, -1);

	ret = hb_vio_deinit();
    ASSERT_EQ(ret, 0);

    free(ae5bin_stats.ae_5bin_ptr);
    ae5bin_stats.ae_5bin_ptr = NULL;
}

TEST_F(ISPApi5bin, get_ae5bin_statistics_pipeline_id_eq_16)
{
    int ret = 0;
    isp_ae5bin_stats_t ae5bin_stats;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 16;

    isp_hist_thresh_info.hist_01 = 16;
    isp_hist_thresh_info.hist_12 = 1952;
    isp_hist_thresh_info.hist_34 = 2560;
    isp_hist_thresh_info.hist_45 = 3040;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(0, &isp_hist_thresh_info);

    memset(&ae5bin_stats, 0x0, sizeof(isp_ae5bin_stats_t));
    ae5bin_stats.ae_5bin_ptr = (void *)malloc(ISP_AE_5BIN_LEN);
    ret = hb_isp_get_ae5bin_statistics(pipeline_id, &ae5bin_stats);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);

    free(ae5bin_stats.ae_5bin_ptr);
    ae5bin_stats.ae_5bin_ptr = NULL;
}

TEST_F(ISPApi5bin, get_ae5bin_statistics_is_null)
{
    int ret = 0;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 0;

    isp_hist_thresh_info.hist_01 = 16;
    isp_hist_thresh_info.hist_12 = 1952;
    isp_hist_thresh_info.hist_34 = 2560;
    isp_hist_thresh_info.hist_45 = 3040;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(0, &isp_hist_thresh_info);

    ret = hb_isp_get_ae5bin_statistics(pipeline_id, NULL);
    EXPECT_EQ(ret, -HB_VIO_ISP_NULL_POINTER);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPApi5bin, get_ae5bin_statistics_before_cam_start)
{
    int ret = 0;
    isp_ae5bin_stats_t ae5bin_stats;
    uint32_t pipeline_id = 0;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    memset(&ae5bin_stats, 0x0, sizeof(isp_ae5bin_stats_t));
    ae5bin_stats.ae_5bin_ptr = (void *)malloc(ISP_AE_5BIN_LEN);
    ret = hb_isp_get_ae5bin_statistics(pipeline_id, &ae5bin_stats);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);

    free(ae5bin_stats.ae_5bin_ptr);
    ae5bin_stats.ae_5bin_ptr = NULL;
}

TEST_F(ISPApi5bin, get_ae5bin_statistics_pipeline_id_uninitialized)
{
    int ret = 0;
    isp_ae5bin_stats_t ae5bin_stats;
    isp_hist_thresh_info_t isp_hist_thresh_info;
    uint32_t pipeline_id = 8;

    isp_hist_thresh_info.hist_01 = 16;
    isp_hist_thresh_info.hist_12 = 1952;
    isp_hist_thresh_info.hist_34 = 2560;
    isp_hist_thresh_info.hist_45 = 3040;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_set_hist_thresh_info(0, &isp_hist_thresh_info);

    memset(&ae5bin_stats, 0x0, sizeof(isp_ae5bin_stats_t));
    ae5bin_stats.ae_5bin_ptr = (void *)malloc(ISP_AE_5BIN_LEN);
    ret = hb_isp_get_ae5bin_statistics(pipeline_id, &ae5bin_stats);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);

    free(ae5bin_stats.ae_5bin_ptr);
    ae5bin_stats.ae_5bin_ptr = NULL;
}

TEST_F(ISPApi5bin, get_ae5bin_statistics_before_set_hist)
{
    int ret = 0;
    isp_ae5bin_stats_t ae5bin_stats;
    uint32_t pipeline_id = 0;
    isp_hist_thresh_info_t szz_isp_hist_thresh_info;
    isp_zone_info_t szz_zoneinfo;
    uint32_t Psum[5];
    uint32_t BIN[5];
    uint16_t *p2;
    int tmp_x, tmp_y;
    uint64_t sssum = 0;

    ret = startVIO();
    ASSERT_EQ(ret, 0);

    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    memset(&ae5bin_stats, 0x0, sizeof(isp_ae5bin_stats_t));
    ae5bin_stats.ae_5bin_ptr = (void *)malloc(ISP_AE_5BIN_LEN);
    ret = hb_isp_get_ae5bin_statistics(pipeline_id, &ae5bin_stats);
    EXPECT_EQ(ret, HB_FAILURE);
    printf("ae5bin: %d %lu\n", ae5bin_stats.frame_id, ae5bin_stats.timestamp);

    hb_isp_get_zone_info(pipeline_id, ISP_AE_5BIN, &szz_zoneinfo);
    hb_isp_get_hist_thresh_info(pipeline_id, &szz_isp_hist_thresh_info);

    Psum[0] = 0;
    Psum[1] = (szz_isp_hist_thresh_info.hist_12 - szz_isp_hist_thresh_info.hist_01) / 2 + szz_isp_hist_thresh_info.hist_01;
    Psum[2] = (szz_isp_hist_thresh_info.hist_34 - szz_isp_hist_thresh_info.hist_12) / 2 + szz_isp_hist_thresh_info.hist_12;
    Psum[3] = (szz_isp_hist_thresh_info.hist_45 - szz_isp_hist_thresh_info.hist_34) / 2 + szz_isp_hist_thresh_info.hist_34;
    Psum[4] = (4095 - szz_isp_hist_thresh_info.hist_45) / 2 + szz_isp_hist_thresh_info.hist_45;

    p2 = (uint16_t *)(ae5bin_stats.ae_5bin_ptr);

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

    ret = stopVIO();
    EXPECT_EQ(ret, 0);

    free(ae5bin_stats.ae_5bin_ptr);
    ae5bin_stats.ae_5bin_ptr = NULL;
}
