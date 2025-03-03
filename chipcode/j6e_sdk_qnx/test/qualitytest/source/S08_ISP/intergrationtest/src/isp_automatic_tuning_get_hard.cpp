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
#define MAX_LOOP_NUM 1000
#define ISP_MAX_PIPE_NUM 8
#define BIT(i) (1UL << (i))


class ISPAutomaticTuningGetHard : public  ::testing::Test {
protected:
    virtual void SetUp() {
        cout << "ISPAutomaticTuningGetHard SetUp" << endl;
    }
    virtual void TearDown() {
        cout << "ISPAutomaticTuningGetHard Teardown" << endl;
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

void* loop_set_get_hard(void* arg) {
    int32_t ret = 0;
    int i = 0;
    int k = 0;
    int error_num = 0;
    const char* name = NULL;
    uint32_t param_size = 0;
    uint32_t ptr = 0;
    uint32_t get_ptr = 0;
    uint32_t pipe_id = 0;

    pipe_id = *((uint32_t*)arg);

    name = "Pipeline/Bypass frame stitch";
    param_size = 1;
    ptr = 1;

    for (k = 0; k < MAX_LOOP_NUM; k++) {
        ret = hb_isp_set_hardware_param(pipe_id, name, param_size, &ptr);
        EXPECT_EQ(ret, 0);
        ret = hb_isp_get_hardware_param(pipe_id, name, param_size, &get_ptr);
        EXPECT_EQ(ret, 0);
        if (ptr != get_ptr) {
            printf("fail pipe_id(%d) get_hard=%d set_hard=%d\n", pipe_id, get_ptr, ptr);
            error_num += 1;
        }
        if (error_num)
            break;
        printf("pipe_id(%d) loop %d\n", pipe_id, k);
        usleep(10 * 1000);
    }
    return NULL;
}

TEST_F(ISPAutomaticTuningGetHard, pipeline_before_init) {
    int32_t ret = 0;
    uint32_t pipeline;
    const char* name = NULL;
    uint32_t param_size = 0;
    uint32_t ptr = 0;

    pipeline = 0;
    name = "Demosaic/sharp_alt_ldu";
    param_size = 1;
    ptr = 68;

    ret = hb_isp_get_hardware_param(pipeline, name, param_size, &ptr);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);
}

TEST_F(ISPAutomaticTuningGetHard, pipeline_after_stop) {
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

    sleep(3);

    ret = hb_isp_get_hardware_param(pipeline, name, param_size, &ptr);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);   // -HB_VIO_ISP_NOT_INIT
}

TEST_F(ISPAutomaticTuningGetHard, pipeline_gt_15) {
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

    ret = hb_isp_get_hardware_param(pipeline, name, param_size, &ptr);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetHard, name_invalid) {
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

    ret = hb_isp_get_hardware_param(pipeline, name, param_size, &ptr);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetHard, name_empty) {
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

    ret = hb_isp_get_hardware_param(pipeline, name, param_size, &ptr);
    EXPECT_EQ(ret, -HB_VIO_ISP_NULL_POINTER);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetHard, param_size_gt_value) {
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

    ret = hb_isp_get_hardware_param(pipeline, name, param_size, &ptr);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetHard, param_size_lt_value) {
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

    ret = hb_isp_get_hardware_param(pipeline, name, param_size, &ptr);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetHard, ptr_empty) {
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

TEST_F(ISPAutomaticTuningGetHard, loop_set_get_hard) {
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
        ret = pthread_create(&thread[i], NULL, (void* (*)(void*))(&loop_set_get_hard), (void*)&pipeline_id[i]);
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

//TEST_F(ISPAutomaticTuningGetHard, test_normal) {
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
