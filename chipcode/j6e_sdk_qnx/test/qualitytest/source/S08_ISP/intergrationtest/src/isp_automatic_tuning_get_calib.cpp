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

#define MAX_LOOP_NUM 1000
#define ISP_MAX_PIPE_NUM 8
#define BIT(i) (1UL << (i))

using namespace ::std;

using namespace ::testing;
#define TEST_OBJECTIVES(_name)              \
	{                                   \
		puts("------------------"); \
		puts(_name);                \
		puts("------------------"); \
	}

class ISPAutomaticTuningGetCalib : public  ::testing::Test {
protected:
    virtual void SetUp() {
        cout << "ISPAutomaticTuningGetCalib SetUp" << endl;
    }
    virtual void TearDown() {
        cout << "ISPAutomaticTuningGetCalib Teardown" << endl;
    }
public:
};

static int startVIO() {
    int ret = 0;
    uint32_t i;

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

    for (i = 0; i < ISP_MAX_PIPE_NUM; i++) {
        if (pipe_mask & BIT(i)) {
            ret = hb_vio_start_pipeline(i);
            if (ret < 0) {
                TEST_OBJECTIVES("Failed to start vio pipeline %d.\n");
				if (cam_cfg_file != NULL) {
                    hb_cam_deinit(cam_index);
                }
                hb_vio_deinit();
                return -1;
            }
        }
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
    uint32_t i;
	if (cam_cfg_file != NULL) {
		ret = hb_cam_stop(pipe_id);
		if (ret < 0) {
			TEST_OBJECTIVES("Failed to hb_cam_stops failed.\n");
			return -1;
		}
	}

    for (i = 0; i < ISP_MAX_PIPE_NUM; i++) {
        if (pipe_mask & BIT(i)) {
            hb_vio_stop_pipeline(i);
        }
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

void* loop_set_get_calib(void* arg) {
    int32_t ret = 0;
    int i = 0;
    int k = 0;
    int error_num = 0;
    const char* name = NULL;
    uint32_t param_type = 0;
    uint32_t param_size = 0;
    uint16_t ptr[4] = { 0, };
    uint32_t pipe_id = 0;
    uint16_t get_ptr[4] = { 0, };

    pipe_id = *((uint32_t*)arg);

    name = "CALIBRATION_STATIC_WB";
    param_type = 2;
    param_size = 4;
    ptr[0] = 3;
    ptr[1] = 256;
    ptr[2] = 256;
    ptr[3] = 400;

    for (k = 0; k < MAX_LOOP_NUM; k++) {
        ret = hb_isp_set_calibration_param(pipe_id, name, param_type, param_size, ptr);
        EXPECT_EQ(ret, 0);
        memset(get_ptr, 0x0, sizeof(get_ptr));
        ret = hb_isp_get_calibration_param(pipe_id, name, param_type, param_size, get_ptr);
        EXPECT_EQ(ret, 0);
        for (i = 0; i < 4; i++) {
            if (ptr[i] != get_ptr[i]) {
                printf("fail pipe_id(%d) get_calib=%d set_calib=%d\n", pipe_id, get_ptr[i], ptr[i]);
                error_num += 1;
            }
        }
        if (error_num)
            break;
        printf("pipe_id(%d) loop %d\n", pipe_id, k);
        usleep(10 * 1000);
    }
    return NULL;
}

TEST_F(ISPAutomaticTuningGetCalib, pipeline_before_init) {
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

    ret = hb_isp_get_calibration_param(pipeline, name, param_type, param_size, (void*)ptr);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);
}

TEST_F(ISPAutomaticTuningGetCalib, pipeline_after_stop) {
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

    ret = hb_isp_get_calibration_param(pipeline, name, param_type, param_size, (void*)ptr);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);
}

TEST_F(ISPAutomaticTuningGetCalib, pipeline_gt_15) {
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

    ret = hb_isp_get_calibration_param(pipeline, name, param_type, param_size, (void*)ptr);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetCalib, name_invalid) {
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
    //ret = hb_cam_start(0);
    //ASSERT_EQ(ret, 0);

    ret = hb_isp_get_calibration_param(pipeline, name, param_type, param_size, (void*)ptr);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetCalib, name_empty) {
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

    ret = hb_isp_get_calibration_param(pipeline, name, param_type, param_size, (void*)ptr);
    EXPECT_EQ(ret, -HB_VIO_ISP_NULL_POINTER);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetCalib, param_type_gt_width) {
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

    ret = hb_isp_get_calibration_param(pipeline, name, param_type, param_size, (void*)ptr);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetCalib, param_type_lt_width) {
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

    ret = hb_isp_get_calibration_param(pipeline, name, param_type, param_size, (void*)ptr);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetCalib, param_size_lt_rows) {
    int32_t ret = 0;
    uint32_t pipeline;
    const char* name = NULL;
    uint32_t param_type = 0;
    uint32_t param_size = 0;
    uint16_t ptr[3] = { 0, };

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

    ret = hb_isp_get_calibration_param(pipeline, name, param_type, param_size, (void*)ptr);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetCalib, param_size_gt_rows) {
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

    ret = hb_isp_get_calibration_param(pipeline, name, param_type, param_size, (void*)ptr);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetCalib, ptr_empty) {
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

    ret = hb_isp_get_calibration_param(pipeline, name, param_type, param_size, ptr);
    EXPECT_EQ(ret, -HB_VIO_ISP_NULL_POINTER);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetCalib, loop_set_get_calib) {
    int32_t ret = 0;
    int32_t i = 0;
    uint32_t pipeline_id[ISP_MAX_PIPE_NUM] = { 0, };
    pthread_t thread[4];
    void* retval[4];

    ret = startVIO();
    ASSERT_EQ(ret, 0);
    for (i = 0; i < ISP_MAX_PIPE_NUM; i++) {
        if (pipe_id & BIT(i)) {
			if (cam_cfg_file != NULL) {
				ret = hb_cam_start(pipe_id);
				if (ret < 0) {
					TEST_OBJECTIVES("Failed to hb_cam_start failed.\n");
					return;
				}
			}
        }
    }

    for (i = 0; i < 4; i++) {
		if (((pipe_mask >> i) & 0x0001) == 0)
			continue;
        pipeline_id[i] = i;
        ret = pthread_create(&thread[i], NULL, (void* (*)(void*))(&loop_set_get_calib), (void*)&pipeline_id[i]);
    }

    for (i = 0; i < 4; i++) {
		if (((pipe_mask >> i) & 0x0001) == 0)
			continue;
        pthread_join(thread[i], &retval[i]);
        printf("thread: %ld, return: %ld\n", thread[i], (intptr_t)retval[i]);
    }

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

// TEST_F(ISPAutomaticTuningGetCalib, test_normal) {
//     int32_t ret = 0;
//     uint32_t pipeline;
//     const char* name = NULL;
//     uint32_t param_type = 0;
//     uint32_t param_size = 0;
//     uint32_t ptr[9] = { 0 };

//     pipeline = 0;
//     name = "CALIBRATION_AE_EXPOSURE_CORRECTION";
//     param_type = 4;
//     param_size = 9;
//     ptr[0] = 10;
//     ptr[0] = 1000;
//     ptr[0] = 350000;
//     ptr[0] = 423426;
//     ptr[0] = 750000;
//     ptr[0] = 890431;
//     ptr[0] = 1540000;
//     ptr[0] = 4048902;
//     ptr[0] = 5000000;

//     ret = startVIO();
//     ASSERT_EQ(ret, 0);
//     ret = hb_cam_start(0);
//     ASSERT_EQ(ret, 0);

//     ret = hb_isp_set_calibration_param(pipeline, name, param_type, param_size, ptr);
//     EXPECT_EQ(ret, 0);
//     ret = hb_isp_get_calibration_param(pipeline, name, param_type, param_size, ptr);
//     EXPECT_EQ(ret, 0);

//     ret = stopVIO();
//     EXPECT_EQ(ret, 0);
// }
