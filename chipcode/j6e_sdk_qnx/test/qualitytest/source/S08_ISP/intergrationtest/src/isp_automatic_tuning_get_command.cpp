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


class ISPAutomaticTuningGetCommand : public  ::testing::Test {
protected:
    virtual void SetUp() {
        cout << "ISPAutomaticTuningGetCommand SetUp" << endl;
    }
    virtual void TearDown() {
        cout << "ISPAutomaticTuningGetCommand Teardown" << endl;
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

void* loop_set_get_command(void* arg) {
    int32_t ret = 0;
    int i = 0;
    int k = 0;
    int error_num = 0;
    uint32_t section = 0;
    uint32_t command = 0;
    uint32_t data = 0;
    uint32_t get_data = 0;
    uint32_t pipe_id = 0;

    pipe_id = *((uint32_t*)arg);

    section = 3;
    command = 32;
    data = 1;
	printf("fail pipe_id(%d) get_command=%d set_command=%d\n", pipe_id, get_data, data);

    for (k = 0; k < MAX_LOOP_NUM; k++) {
        ret = hb_isp_set_command_param(pipe_id, section, command, data);
        EXPECT_EQ(ret, 0);
        ret = hb_isp_get_command_param(pipe_id, section, command, &get_data);
        EXPECT_EQ(ret, 0);
        if (data != get_data) {
            printf("fail pipe_id(%d) get_command=%d set_command=%d\n", pipe_id, get_data, data);
            error_num += 1;
        }
        if (error_num)
            break;
        printf("pipe_id(%d) loop %d\n", pipe_id, k);
        usleep(10 * 1000);
    }
    return NULL;
}

TEST_F(ISPAutomaticTuningGetCommand, pipeline_before_init) {
    int32_t ret = 0;
    uint32_t pipeline = 0;
    uint32_t section = 0;
    uint32_t command = 0;
    uint32_t data = 0;

    pipeline = 0;
    section = 3;
    command = 32;
    data = 1;

    ret = hb_isp_get_command_param(pipeline, section, command, &data);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);
}

TEST_F(ISPAutomaticTuningGetCommand, pipeline_after_stop) {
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

    ret = hb_isp_get_command_param(pipeline, section, command, &data);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);   // -HB_VIO_ISP_NOT_INIT
}

TEST_F(ISPAutomaticTuningGetCommand, pipeline_gt_15) {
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

    ret = hb_isp_get_command_param(pipeline, section, command, &data);
    EXPECT_EQ(ret, -HB_VIO_ISP_NOT_INIT);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetCommand, command_eq_0) {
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

    ret = hb_isp_get_command_param(pipeline, section, command, &data);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetCommand, command_eq_10000) {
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

    ret = hb_isp_get_command_param(pipeline, section, command, &data);
    EXPECT_EQ(ret, HB_FAILURE);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetCommand, section_eq_0) {
    int32_t ret = 0;
    uint32_t pipeline = 0;
    uint32_t section = 0;
    uint32_t command = 0;
    uint32_t data = 0;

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

    ret = hb_isp_get_command_param(pipeline, section, command, &data);
    EXPECT_EQ(ret, 0);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetCommand, section_eq_2) {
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

    ret = hb_isp_get_command_param(pipeline, section, command, &data);
    EXPECT_EQ(ret, 0);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetCommand, data_empty) {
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

    ret = hb_isp_get_command_param(pipeline, section, command, NULL);
    EXPECT_EQ(ret, -HB_VIO_ISP_NULL_POINTER);

    ret = stopVIO();
    EXPECT_EQ(ret, 0);
}

TEST_F(ISPAutomaticTuningGetCommand, loop_set_get_command) {
    int32_t ret = 0;
    int32_t i = 0;
    uint32_t pipeline[ISP_MAX_PIPE_NUM] = { 0, };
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
        pipeline[i] = i;
        ret = pthread_create(&thread[i], NULL, (void* (*)(void*))(&loop_set_get_command), (void*)&pipeline[i]);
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

//TEST_F(ISPAutomaticTuningGetCommand, test_normal) {
//    int32_t ret = 0;
//    uint32_t pipeline = 0;
//    uint32_t section = 0;
//    uint32_t command = 0;
//    uint32_t data = 0;
//
//    pipeline = 0;
//    section = 3;
//    command = 30;
//    data = 1;
//
//    ret = startVIO();
//    ASSERT_EQ(ret, 0);
//    ret = hb_cam_start(0);
//    ASSERT_EQ(ret, 0);
//
//    ret = hb_isp_get_command_param(pipeline, section, command, &data);
//    EXPECT_EQ(ret, 0);
//
//    ret = stopVIO();
//    EXPECT_EQ(ret, 0);
//}
