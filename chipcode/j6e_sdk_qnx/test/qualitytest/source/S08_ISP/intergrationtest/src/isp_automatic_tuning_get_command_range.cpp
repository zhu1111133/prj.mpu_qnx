#include <gtest/gtest.h>
//#include <gmock/gmock.h>
#include <getopt.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif  /* __cplusplus */

#include <iostream>

#ifdef __cplusplus
}
#endif    /* __cplusplus */

#include "hb_api_isp.h"
#include "hb_comm_isp.h"
#include "hb_isp_internal.h"

#include "hb_vpm_data_info.h"
#include "hb_vin_data_info.h"
#include "hb_vio_interface.h"
//#include "hb_vpm_interface.h"
#include "hb_vpm_common.h"
//#include "hb_vin_interface.h"
#include "vpm_test.h"

using namespace ::std;

using namespace ::testing;
#define TEST_OBJECTIVES(_name)              \
	{                                   \
		puts("------------------"); \
		puts(_name);                \
		puts("------------------"); \
	}

static int startVIO() {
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

static int stopVIO() {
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
class ISPAutomaticTuningGetCommandRange : public  ::testing::Test {
protected:
    virtual void SetUp() {
        cout << "ISPAutomaticTuningGetCommandRange SetUp" << endl;
    }
    virtual void TearDown() {
        cout << "ISPAutomaticTuningGetCommandRange Teardown" << endl;
    }
public:
};

TEST_F(ISPAutomaticTuningGetCommandRange, pipeline_before_init) {
    int32_t ret = 0;
    uint32_t pipeline = 0;
    uint32_t section = 0;
    uint32_t command = 0;
    uint32_t max = 0;
    uint32_t min = 0;

    pipeline = 0;
    section = 3;
    command = 32;

    ret = hb_isp_get_command_range(pipeline, section, command, &max, &min);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);
}

TEST_F(ISPAutomaticTuningGetCommandRange, pipeline_after_stop) {
    int32_t ret = 0;
    uint32_t pipeline = 0;
    uint32_t section = 0;
    uint32_t command = 0;
    uint32_t max = 0;
    uint32_t min = 0;

    pipeline = 0;
    section = 3;
    command = 32;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = stopVIO();
    EXPECT_EQ(ret, 0);

    ret = hb_isp_get_command_range(pipeline, section, command, &max, &min);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);
}

TEST_F(ISPAutomaticTuningGetCommandRange, pipeline_gt_15) {
    int32_t ret = 0;
    uint32_t pipeline = 0;
    uint32_t section = 0;
    uint32_t command = 0;
    uint32_t max = 0;
    uint32_t min = 0;

    pipeline = 16;
    section = 3;
    command = 32;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_get_command_range(pipeline, section, command, &max, &min);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetCommandRange, command_eq_0) {
    int32_t ret = 0;
    uint32_t pipeline = 0;
    uint32_t section = 0;
    uint32_t command = 0;
    uint32_t max = 0;
    uint32_t min = 0;

    pipeline = 0;
    section = 3;
    command = 0;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_get_command_range(pipeline, section, command, &max, &min);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetCommandRange, command_eq_10000) {
    int32_t ret = 0;
    uint32_t pipeline = 0;
    uint32_t section = 0;
    uint32_t command = 0;
    uint32_t max = 0;
    uint32_t min = 0;

    pipeline = 0;
    section = 3;
    command = 10000;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_get_command_range(pipeline, section, command, &max, &min);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetCommandRange, section_eq_0) {
    int32_t ret = 0;
    uint32_t pipeline = 0;
    uint32_t section = 0;
    uint32_t command = 0;
    uint32_t max = 0;
    uint32_t min = 0;

    pipeline = 0;
    section = 0;
    command = 32;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    printf("==========command 32=========\n");
    command = 32;
    ret = hb_isp_get_command_range(pipeline, section, command, &max, &min);
    EXPECT_EQ(ret, 0);
    EXPECT_EQ(min, 0);
    EXPECT_EQ(max, 1);
    printf("==========command 50=========\n");
    command = 50;
    ret = hb_isp_get_command_range(pipeline, section, command, &max, &min);
    EXPECT_EQ(ret, 0);
    EXPECT_EQ(min, 0);
    EXPECT_EQ(max, 256);
    printf("==========command 73=========\n");
    command = 73;
    ret = hb_isp_get_command_range(pipeline, section, command, &max, &min);
    EXPECT_EQ(ret, 0);
    EXPECT_EQ(min, 0);
    EXPECT_EQ(max, 65535);
    printf("==========command 63=========\n");
    command = 63;
    ret = hb_isp_get_command_range(pipeline, section, command, &max, &min);
    EXPECT_EQ(ret, 0);
    EXPECT_EQ(min, 0);
    EXPECT_EQ(max, 255);
    

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetCommandRange, section_eq_2) {
    int32_t ret = 0;
    uint32_t pipeline = 0;
    uint32_t section = 0;
    uint32_t command = 0;
    uint32_t max = 0;
    uint32_t min = 0;

    pipeline = 0;
    section = 2;
    command = 32;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_get_command_range(pipeline, section, command, &max, &min);
    EXPECT_EQ(ret, 0);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetCommandRange, max_empty) {
    int32_t ret = 0;
    uint32_t pipeline = 0;
    uint32_t section = 0;
    uint32_t command = 0;
    uint32_t max = 0;
    uint32_t min = 0;

    pipeline = 0;
    section = 3;
    command = 32;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_get_command_range(pipeline, section, command, NULL, &min);
    EXPECT_EQ(ret, -HB_VIO_ISP_NULL_POINTER);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetCommandRange, min_empty) {
    int32_t ret = 0;
    uint32_t pipeline = 0;
    uint32_t section = 0;
    uint32_t command = 0;
    uint32_t max = 0;
    uint32_t min = 0;

    pipeline = 0;
    section = 3;
    command = 32;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_get_command_range(pipeline, section, command, &max, NULL);
    EXPECT_EQ(ret, -HB_VIO_ISP_NULL_POINTER);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

//TEST_F(ISPAutomaticTuningGetCommandRange, test_normal) {
//    int32_t ret = 0;
//    uint32_t pipeline = 0;
//    uint32_t section = 0;
//    uint32_t command = 0;
//    uint32_t data = 0;
//
//    pipeline = 0;
//    section = 3;
//    command = 32;
//    data = 1;
//
//    ret = startVIO();
//    ASSERT_EQ(ret, 0);
//    ret = hb_cam_start(0);
//    ASSERT_EQ(ret, 0);
//
//    ret = hb_isp_get_command_range(pipeline, section, command, &max, &min);
//    EXPECT_EQ(ret, 0);
//
//    ret = stopVIO();
//    EXPECT_EQ(ret, 0);
//}
