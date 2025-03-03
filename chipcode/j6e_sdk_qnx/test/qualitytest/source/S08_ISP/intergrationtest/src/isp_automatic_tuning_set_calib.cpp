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


class ISPAutomaticTuningSetCalib : public  ::testing::Test {
protected:
    virtual void SetUp() {
        cout << "ISPAutomaticTuningSetCalib SetUp" << endl;
    }
    virtual void TearDown() {
        cout << "ISPAutomaticTuningSetCalib Teardown" << endl;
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


TEST_F(ISPAutomaticTuningSetCalib, pipeline_before_init) {
    int32_t ret = 0;
    uint32_t pipeline;
    const char* name = NULL;
    uint32_t param_type = 0;
    uint32_t param_size = 0;
    uint16_t ptr[12] = { 0, };

    pipeline = 0;
    name = "CALIBRATION_LIGHT_SRC";
    param_type = 2;
    param_size = 12;
    ptr[0] = 296;
    ptr[1] = 179;

    ret = hb_isp_set_calibration_param(pipeline, name, param_type, param_size, (void*)ptr);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);
}

TEST_F(ISPAutomaticTuningSetCalib, pipeline_after_stop) {
    int32_t ret = 0;
    uint32_t pipeline;
    const char* name = NULL;
    uint32_t param_type = 0;
    uint32_t param_size = 0;
    uint16_t ptr[12] = { 0, };

    pipeline = 0;
    name = "CALIBRATION_LIGHT_SRC";
    param_type = 2;
    param_size = 12;
    ptr[0] = 296;
    ptr[1] = 179;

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

    ret = hb_isp_set_calibration_param(pipeline, name, param_type, param_size, (void*)ptr);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);
}

TEST_F(ISPAutomaticTuningSetCalib, pipeline_gt_15) {
    int32_t ret = 0;
    uint32_t pipeline;
    const char* name = NULL;
    uint32_t param_type = 0;
    uint32_t param_size = 0;
    uint16_t ptr[12] = { 0, };

    pipeline = 16;
    name = "CALIBRATION_LIGHT_SRC";
    param_type = 2;
    param_size = 12;
    ptr[0] = 296;
    ptr[1] = 179;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_set_calibration_param(pipeline, name, param_type, param_size, (void*)ptr);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningSetCalib, name_invalid) {
    int32_t ret = 0;
    uint32_t pipeline;
    const char* name = NULL;
    uint32_t param_type = 0;
    uint32_t param_size = 0;
    uint16_t ptr[12] = { 0, };

    pipeline = 0;
    name = "CALIBRATION_LIGHT_SRD";
    param_type = 2;
    param_size = 12;
    ptr[0] = 296;
    ptr[1] = 179;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_set_calibration_param(pipeline, name, param_type, param_size, (void*)ptr);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningSetCalib, name_empty) {
    int32_t ret = 0;
    uint32_t pipeline;
    const char* name = NULL;
    uint32_t param_type = 0;
    uint32_t param_size = 0;
    uint16_t ptr[12] = { 0, };

    pipeline = 0;
    //name = "CALIBRATION_LIGHT_SRD";
    param_type = 2;
    param_size = 12;
    ptr[0] = 296;
    ptr[1] = 179;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_set_calibration_param(pipeline, name, param_type, param_size, (void*)ptr);
    EXPECT_EQ(ret, -HB_VIO_ISP_NULL_POINTER);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningSetCalib, param_type_gt_width) {
    int32_t ret = 0;
    uint32_t pipeline;
    const char* name = NULL;
    uint32_t param_type = 0;
    uint32_t param_size = 0;
    uint16_t ptr[3] = { 0, };

    pipeline = 0;
    name = "CALIBRATION_WB_STRENGTH";
    param_type = 3;
    param_size = 3;
    ptr[0] = 296;
    ptr[1] = 179;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_set_calibration_param(pipeline, name, param_type, param_size, (void*)ptr);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningSetCalib, param_type_lt_width) {
    int32_t ret = 0;
    uint32_t pipeline;
    const char* name = NULL;
    uint32_t param_type = 0;
    uint32_t param_size = 0;
    uint16_t ptr[3] = { 0, };

    pipeline = 0;
    name = "CALIBRATION_WB_STRENGTH";
    param_type = 1;
    param_size = 3;
    ptr[0] = 296;
    ptr[1] = 179;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_set_calibration_param(pipeline, name, param_type, param_size, (void*)ptr);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningSetCalib, param_size_lt_rows) {
    int32_t ret = 0;
    uint32_t pipeline;
    const char* name = NULL;
    uint32_t param_type = 0;
    uint32_t param_size = 0;
    uint16_t ptr[3] = { 0,};

    pipeline = 0;
    name = "CALIBRATION_WB_STRENGTH";
    param_type = 2;
    param_size = 2;
    ptr[0] = 296;
    ptr[1] = 179;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_set_calibration_param(pipeline, name, param_type, param_size, (void*)ptr);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningSetCalib, param_size_gt_rows) {
    int32_t ret = 0;
    uint32_t pipeline;
    const char* name = NULL;
    uint32_t param_type = 0;
    uint32_t param_size = 0;
    uint16_t ptr[3] = { 0, };

    pipeline = 0;
    name = "CALIBRATION_WB_STRENGTH";
    param_type = 2;
    param_size = 4;
    ptr[0] = 296;
    ptr[1] = 179;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_set_calibration_param(pipeline, name, param_type, param_size, (void*)ptr);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningSetCalib, ptr_empty) {
    int32_t ret = 0;
    uint32_t pipeline;
    const char* name = NULL;
    uint32_t param_type = 0;
    uint32_t param_size = 0;
    //uint16_t ptr[12] = { 0, };
    void* ptr = NULL;

    pipeline = 0;
    name = "CALIBRATION_LIGHT_SRC";
    param_type = 2;
    param_size = 12;
    //ptr[0] = 296;
    //ptr[1] = 179;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_set_calibration_param(pipeline, name, param_type, param_size, ptr);
    EXPECT_EQ(ret, -HB_VIO_ISP_NULL_POINTER);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

// TEST_F(ISPAutomaticTuningSetCalib, test_normal) {
//    int32_t ret = 0;
//    uint32_t pipeline;
//    const char* name = NULL;
//    uint32_t param_type = 0;
//    uint32_t param_size = 0;
//    uint16_t ptr[12] = { 0, };

//    pipeline = 0;
//    name = "CALIBRATION_LIGHT_SRC";
//    param_type = 2;
//    param_size = 12;
//    ptr[0] = 296;
//    ptr[1] = 179;

//    ret = startVIO();
//    ASSERT_EQ(ret, 0);
//    ret = hb_cam_start(0);
//    ASSERT_EQ(ret, 0);

//    ret = hb_isp_set_calibration_param(pipeline, name, param_type, param_size, ptr);
//    EXPECT_EQ(ret, 0);

//    ret = stopVIO();
//    EXPECT_EQ(ret, 0);
// }
