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


class ISPAutomaticTuningSetHard : public  ::testing::Test {
protected:
    virtual void SetUp() {
        cout << "ISPAutomaticTuningSetHard SetUp" << endl;
    }
    virtual void TearDown() {
        cout << "ISPAutomaticTuningSetHard Teardown" << endl;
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

TEST_F(ISPAutomaticTuningSetHard, normal) {
    int32_t ret = 0;
    uint32_t pipeline;
    const char* name = NULL;
    uint32_t param_size = 0;
    uint32_t ptr = 0;
    uint32_t get_ptr = 0;
    uint32_t ptr_array[32];
    uint32_t get_ptr_array[32];

    pipeline = 0;
    name = "Demosaic/sharp_alt_ldu";
    param_size = 1;
    ptr = 68;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    name = "Pipeline/Bypass sinter";
    printf("======%s: 0xe040======\n", name);
    param_size = 1;
    ptr = 1;
    EXPECT_EQ(hb_isp_set_hardware_param(pipeline, name, param_size, &ptr), 0);
    EXPECT_EQ(hb_isp_get_hardware_param(pipeline, name, param_size, &get_ptr), 0);
    EXPECT_EQ(ptr, get_ptr);
    ptr = 2;
    EXPECT_EQ(hb_isp_set_hardware_param(pipeline, name, param_size, &ptr), HB_FAILURE);

    name = "Color Matrix/Enable";
    printf("======%s: 0xe900======\n", name);
    param_size = 1;
    ptr = 1;
    EXPECT_EQ(hb_isp_set_hardware_param(pipeline, name, param_size, &ptr), 0);
    EXPECT_EQ(hb_isp_get_hardware_param(pipeline, name, param_size, &get_ptr), 0);
    EXPECT_EQ(ptr, get_ptr);

    name = "gamma be0 mem/Data";
    printf("======%s: 0x10000======\n", name);
    param_size = 32;
    for ( int i = 0; i < param_size; i++) {
	    ptr_array[i] = i;
    }
    EXPECT_EQ(hb_isp_set_hardware_param(pipeline, name, param_size, ptr_array), 0);
    EXPECT_EQ(hb_isp_get_hardware_param(pipeline, name, param_size, get_ptr_array), 0);
    for ( int i = 0; i < param_size; i++) {
	EXPECT_EQ(ptr_array[i], get_ptr_array[i]);
    }

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningSetHard, pipeline_before_init) {
    int32_t ret = 0;
    uint32_t pipeline;
    const char* name = NULL;
    uint32_t param_size = 0;
    uint32_t ptr = 0;

    pipeline = 0;
    name = "Demosaic/sharp_alt_ldu";
    param_size = 1;
    ptr = 68;

    ret = hb_isp_set_hardware_param(pipeline, name, param_size, &ptr);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);
}

TEST_F(ISPAutomaticTuningSetHard, pipeline_after_stop) {
    int32_t ret = 0;
    uint32_t pipeline;
    const char* name = NULL;
    uint32_t param_size = 0;
    uint32_t ptr = 0;

    pipeline = 0;
    name = "Demosaic/sharp_alt_ldu";
    param_size = 1;
    ptr = 68;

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

    ret = hb_isp_set_hardware_param(pipeline, name, param_size, &ptr);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);   // -HB_VIO_ISP_NOT_INIT
}

TEST_F(ISPAutomaticTuningSetHard, pipeline_gt_15) {
    int32_t ret = 0;
    uint32_t pipeline;
    const char* name = NULL;
    uint32_t param_size = 0;
    uint32_t ptr = 0;

    pipeline = 16;
    name = "Demosaic/sharp_alt_ldu";
    param_size = 1;
    ptr = 68;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_set_hardware_param(pipeline, name, param_size, &ptr);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningSetHard, name_invalid) {
    int32_t ret = 0;
    uint32_t pipeline;
    const char* name = NULL;
    uint32_t param_size = 0;
    uint32_t ptr = 0;

    pipeline = 0;
    name = "Demosaic/sharp_alt_lduc";
    param_size = 1;
    ptr = 68;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_set_hardware_param(pipeline, name, param_size, &ptr);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningSetHard, name_empty) {
    int32_t ret = 0;
    uint32_t pipeline;
    const char* name = NULL;
    uint32_t param_size = 0;
    uint32_t ptr = 0;

    pipeline = 0;
    //name = "Demosaic/sharp_alt_ldu";
    param_size = 1;
    ptr = 68;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_set_hardware_param(pipeline, name, param_size, &ptr);
    EXPECT_EQ(ret, -HB_VIO_ISP_NULL_POINTER);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningSetHard, param_size_gt_value) {
    int32_t ret = 0;
    uint32_t pipeline;
    const char* name = NULL;
    uint32_t param_size = 0;
    uint32_t ptr = 0;

    pipeline = 16;
    name = "Demosaic/sharp_alt_ldu";
    param_size = 2;
    ptr = 68;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_set_hardware_param(pipeline, name, param_size, &ptr);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningSetHard, param_size_lt_value) {
    int32_t ret = 0;
    uint32_t pipeline;
    const char* name = NULL;
    uint32_t param_size = 0;
    uint32_t ptr = 0;

    pipeline = 16;
    name = "Demosaic/sharp_alt_ldu";
    param_size = 0;
    ptr = 68;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_set_hardware_param(pipeline, name, param_size, &ptr);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningSetHard, ptr_empty) {
    int32_t ret = 0;
    uint32_t pipeline;
    const char* name = NULL;
    uint32_t param_size = 0;
    uint32_t ptr = 0;

    pipeline = 16;
    name = "Demosaic/sharp_alt_ldu";
    param_size = 1;
    ptr = 68;

    ret = startVIO();
    ASSERT_EQ(ret, 0);
	if (cam_cfg_file != NULL) {
		ret = hb_cam_start(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
			return;
		}
	}

    ret = hb_isp_set_calibration_param(pipeline, name, param_size, param_size, NULL);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

//TEST_F(ISPAutomaticTuningSetHard, test_normal) {
//    int32_t ret = 0;
//    uint32_t pipeline;
//    const char* name = NULL;
//    uint32_t param_size = 0;
//    uint32_t param_size = 0;
//    uint16_t ptr[2] = { 0 };
//
//    pipeline = 0;
//    name = "CALIBRATION_LIGHT_SRC";
//    param_size = 2;
//    param_size = 3;
//    ptr[0] = 296;
//    ptr[1] = 179;
//
//    ret = startVIO();
//    ASSERT_EQ(ret, 0);
//    ret = hb_cam_start(0);
//    ASSERT_EQ(ret, 0);
//
//    ret = hb_isp_set_calibration_param(pipeline, name, param_size, param_size, ptr);
//    EXPECT_EQ(ret, 0);
//
//    ret = stopVIO();
//    EXPECT_EQ(ret, 0);
//}
