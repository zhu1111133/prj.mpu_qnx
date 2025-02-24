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


class ISPAutomaticTuningSetCommand : public  ::testing::Test {
protected:
    virtual void SetUp() {
        cout << "ISPAutomaticTuningSetCommand SetUp" << endl;
    }
    virtual void TearDown() {
        cout << "ISPAutomaticTuningSetCommand Teardown" << endl;
    }
public:
};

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


TEST_F(ISPAutomaticTuningSetCommand, pipeline_before_init) {
    int32_t ret = 0;
    uint32_t pipeline = 0;
    uint32_t section = 0;
    uint32_t command = 0;
    uint32_t data = 0;

    pipeline = 0;
    section = 3;
    command = 32;
    data = 1;

    ret = hb_isp_set_command_param(pipeline, section, command, data);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);
}

TEST_F(ISPAutomaticTuningSetCommand, pipeline_after_stop) {
    int32_t ret = 0;
    uint32_t pipeline = 0;
    uint32_t section = 0;
    uint32_t command = 0;
    uint32_t data = 0;

    pipeline = 0;
    section = 3;
    command = 32;
    data = 1;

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

    ret = hb_isp_set_command_param(pipeline, section, command, data);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);   // -HB_VIO_ISP_NOT_INIT
}

TEST_F(ISPAutomaticTuningSetCommand, pipeline_gt_15) {
    int32_t ret = 0;
    uint32_t pipeline = 0;
    uint32_t section = 0;
    uint32_t command = 0;
    uint32_t data = 0;

    pipeline = 16;
    section = 3;
    command = 32;
    data = 1;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_set_command_param(pipeline, section, command, data);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningSetCommand, command_eq_0) {
    int32_t ret = 0;
    uint32_t pipeline = 0;
    uint32_t section = 0;
    uint32_t command = 0;
    uint32_t data = 0;

    pipeline = 0;
    section = 3;
    command = 0;
    data = 1;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_set_command_param(pipeline, section, command, data);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningSetCommand, command_eq_10000) {
    int32_t ret = 0;
    uint32_t pipeline = 0;
    uint32_t section = 0;
    uint32_t command = 0;
    uint32_t data = 0;

    pipeline = 0;
    section = 3;
    command = 10000;
    data = 1;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_set_command_param(pipeline, section, command, data);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningSetCommand, section_eq_0) {
    int32_t ret = 0;
    uint32_t pipeline = 0;
    uint32_t section = 0;
    uint32_t command = 0;
    uint32_t data = 0;
    uint32_t get_data = 0;

    pipeline = 0;
    section = 0;
    command = 32;
    data = 1;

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
    EXPECT_EQ(hb_isp_set_command_param(pipeline, section, command, data), 0);
    EXPECT_EQ(hb_isp_get_command_param(pipeline, section, command, &get_data), 0);
    EXPECT_EQ(data, get_data);
    printf("==========command 43=========\n");
    command = 43;
    EXPECT_EQ(hb_isp_set_command_param(pipeline, section, command, data), 0);
    EXPECT_EQ(hb_isp_get_command_param(pipeline, section, command, &get_data), 0);
    EXPECT_EQ(data, get_data);
    printf("==========command 73=========\n");
    command = 73;
    EXPECT_EQ(hb_isp_set_command_param(pipeline, section, command, data), 0);
    EXPECT_EQ(hb_isp_get_command_param(pipeline, section, command, &get_data), 0);
    EXPECT_EQ(data, get_data);
    printf("==========command 113=========\n");
    command = 113;
    EXPECT_EQ(hb_isp_set_command_param(pipeline, section, command, data), 0);
    EXPECT_EQ(hb_isp_get_command_param(pipeline, section, command, &get_data), 0);
    EXPECT_EQ(data, get_data);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningSetCommand, section_eq_2) {
    int32_t ret = 0;
    uint32_t pipeline = 0;
    uint32_t section = 0;
    uint32_t command = 0;
    uint32_t data = 0;

    pipeline = 0;
    section = 2;
    command = 32;
    data = 1;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_set_command_param(pipeline, section, command, data);
    EXPECT_EQ(ret, 0);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningSetCommand, data_gt_0) {
    int32_t ret = 0;
    uint32_t pipeline = 0;
    uint32_t section = 0;
    uint32_t command = 0;
    uint32_t data = 0;

    pipeline = 0;
    section = 3;
    command = 32;
    data = 3000;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_set_command_param(pipeline, section, command, data);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

//TEST_F(ISPAutomaticTuningSetCommand, test_normal) {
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
//    ret = hb_isp_set_command_param(pipeline, section, command, data);
//    EXPECT_EQ(ret, 0);
//
//    ret = stopVIO();
//    EXPECT_EQ(ret, 0);
//}
