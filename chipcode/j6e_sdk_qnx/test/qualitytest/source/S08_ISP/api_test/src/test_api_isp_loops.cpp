#include <gtest/gtest.h>
#include <getopt.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif  /* __cplusplus */

#include <iostream>

#ifdef __cplusplus
}
#endif    /* __cplusplus */

#include "test_api_isp_src.h"

using namespace ::std;
using namespace ::testing;

namespace isp {
    namespace {
        // The fixture for testing class all api fatigue test.
        class ISPApiFatigueTest : public  ::testing::Test {
        protected:
            virtual void SetUp() {
                cout << "ISPApiFatigueTest SetUp" << endl;
            }
            virtual void TearDown() {
                cout << "ISPApiFatigueTest Teardown" << endl;
            }
        };
    }

typedef struct {
    uint32_t pipe_id;
} data_thread_param_t;

void* get_data_thread_func(void* arg) {
    data_thread_param_t* params = (data_thread_param_t*)arg;
    hb_vio_buffer_t buf;
    int pid = getpid();
    int ret;

    memset(&buf, 0x00, sizeof(hb_vio_buffer_t));

    ret = hb_vio_get_data(params->pipe_id, HB_VIO_ISP_YUV_DATA, &buf);
    if (ret != 0) {
        test_vio_err("hb_vio_get_data pipe %d failed, ret=%d", params->pipe_id, ret);
        pthread_exit(NULL);
    }

    if (buf.img_info.time_stamp == 0xffff) {
        test_vio_info("buf.img_info.frame_id =%d buf.img_info.time_stamp=%ld\n", buf.img_info.frame_id, buf.img_info.time_stamp);
        dump_vio_buf(HB_VIO_ISP_RAW_DATA, pid, &buf);
    }

    hb_vio_free_ispbuf(params->pipe_id, &buf);

    pthread_exit(NULL);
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
    pthread_t data_thread;
    data_thread_param_t data_params;

    pipe_id = *((uint32_t*)arg);
    data_params.pipe_id = pipe_id;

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
                test_vio_err("fail pipe_id(%d) get_calib=%d set_calib=%d\n", pipe_id, get_ptr[i], ptr[i]);
                error_num += 1;
            }
        }

        ret = pthread_create(&data_thread, NULL, get_data_thread_func, &data_params);
        if (ret != 0) {
            test_vio_err("Failed to create data thread, ret=%d", ret);
            return NULL;
        }

        if (error_num)
            break;
        test_vio_info("pipe_id(%d) loop %d\n", pipe_id, k);
        usleep(33 * 1000);
    }
    return NULL;
}

    void* loop_set_get_command(void* arg) {
        int32_t ret = 0;
        int k = 0;
        int error_num = 0;
        uint32_t section = 0;
        uint32_t command = 0;
        uint32_t data = 0;
        uint32_t get_data = 0;
        uint32_t pipe_id = 0;

        pipe_id = *((uint32_t*)arg);

        section = 3;
        command = 33;
        data = 1;

        for (k = 0; k < MAX_LOOP_NUM; k++) {
            ret = hb_isp_set_command_param(pipe_id, section, command, data);
            EXPECT_EQ(ret, 0);
            ret = hb_isp_get_command_param(pipe_id, section, command, &get_data);
            EXPECT_EQ(ret, 0);
            if (data != get_data) {
                test_vio_err("fail pipe_id(%d) get_command=%d set_command=%d\n", pipe_id, get_data, data);
                error_num += 1;
            }
            if (error_num)
                break;
            test_vio_info("pipe_id(%d) loop %d\n", pipe_id, k);
            usleep(10 * 1000);
        }
        return NULL;
    }

    void* loop_set_get_hard(void* arg) {
        int32_t ret = 0;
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
                test_vio_err("fail pipe_id(%d) get_hard=%d set_hard=%d\n", pipe_id, get_ptr, ptr);
                error_num += 1;
            }
            if (error_num)
                break;
            test_vio_info("pipe_id(%d) loop %d\n", pipe_id, k);
            usleep(10 * 1000);
        }
        return NULL;
    }

    void* loop_get_zone_info(void* arg) {
        int32_t ret = 0;
        int k = 0;
        uint32_t pipe_id = 0;
        isp_zone_info_t zone_info;

        pipe_id = *((uint32_t*)arg);

        for (k = 0; k < MAX_LOOP_NUM; k++) {
            memset(&zone_info, 0x0, sizeof(isp_zone_info_t));
            ret = hb_isp_get_zone_info(pipe_id, ISP_AE_5BIN, &zone_info);
            EXPECT_EQ(ret, 0);
            if (ret) {
                test_vio_err("pipe_id %d get_zone_info failed ret = %d !\n", pipe_id, ret);
                break;
            }

            test_vio_info("pipe_id(%d) loop %d\n", pipe_id, k);
            usleep(10 * 1000);
        }
        return NULL;
    }

    TEST_F(ISPApiFatigueTest, loop_multi_thread_set_get_calib) {
        int32_t ret = 0;
        int32_t i = 0;
        uint32_t pipe_id[ISP_MAX_PIPE_NUM] = { 0, };
        pthread_t thread[ISP_MAX_PIPE_NUM];
        void* retval[ISP_MAX_PIPE_NUM];

        ret = vio_cam_setup(vio_ctx, VIO_INIT | CAM_INIT | VIO_START| CAM_START);
        ASSERT_EQ(ret, 0);

        // single thread loop: thread_mask = 1; multithreaded loop: thread_mask = 15 or 240
        for (i = 0; i < ISP_MAX_PIPE_NUM; i++) {
            if (isp_pipe_ctx.thread_mask & BIT(i)) {
                pipe_id[i] = i;
                ret = pthread_create(&thread[i], NULL, &loop_set_get_calib, (void*)&pipe_id[i]);
            }
        }

        for (i = 0; i < ISP_MAX_PIPE_NUM; i++) {
            if (isp_pipe_ctx.thread_mask & BIT(i)) {
                pthread_join(thread[i], &retval[i]);
                test_vio_info("thread: %ld, return: %ld\n", thread[i], (intptr_t)retval[i]);
            }
        }

        ret = vio_cam_teardown(vio_ctx, CAM_STOP | VIO_DEINIT | CAM_DEINIT | VIO_STOP);
        EXPECT_EQ(ret, 0);
    }

    TEST_F(ISPApiFatigueTest, loop_multi_thread_set_get_command) {
        int32_t ret = 0;
        int32_t i = 0;
        uint32_t pipe_id[ISP_MAX_PIPE_NUM] = { 0, };
        pthread_t thread[ISP_MAX_PIPE_NUM];
        void* retval[ISP_MAX_PIPE_NUM];

        ret = vio_cam_setup(vio_ctx, VIO_INIT | CAM_INIT | VIO_START| CAM_START);
        ASSERT_EQ(ret, 0);

        // single thread loop: thread_mask = 1; multithreaded loop: thread_mask = 15 or 240
        for (i = 0; i < ISP_MAX_PIPE_NUM; i++) {
            if (isp_pipe_ctx.thread_mask & BIT(i)) {
                pipe_id[i] = i;
                ret = pthread_create(&thread[i], NULL, &loop_set_get_command, (void*)&pipe_id[i]);
            }
        }

        for (i = 0; i < ISP_MAX_PIPE_NUM; i++) {
            if (isp_pipe_ctx.thread_mask & BIT(i)) {
                pthread_join(thread[i], &retval[i]);
                test_vio_info("thread: %ld, return: %ld\n", thread[i], (intptr_t)retval[i]);
            }
        }

        ret = vio_cam_teardown(vio_ctx, CAM_STOP | VIO_DEINIT | CAM_DEINIT | VIO_STOP);
        EXPECT_EQ(ret, 0);
    }

    TEST_F(ISPApiFatigueTest, loop_multi_thread_set_get_hard) {
        int32_t ret = 0;
        int32_t i = 0;
        uint32_t pipe_id[ISP_MAX_PIPE_NUM] = { 0, };
        pthread_t thread[ISP_MAX_PIPE_NUM];
        void* retval[ISP_MAX_PIPE_NUM];

        ret = vio_cam_setup(vio_ctx, VIO_INIT | CAM_INIT | VIO_START| CAM_START);
        ASSERT_EQ(ret, 0);

        // single thread loop: thread_mask = 1; multithreaded loop: thread_mask = 15 or 240
        for (i = 0; i < ISP_MAX_PIPE_NUM; i++) {
            if (isp_pipe_ctx.thread_mask & BIT(i)) {
                pipe_id[i] = i;
                ret = pthread_create(&thread[i], NULL, &loop_set_get_hard, (void*)&pipe_id[i]);
            }
        }

        for (i = 0; i < ISP_MAX_PIPE_NUM; i++) {
            if (isp_pipe_ctx.thread_mask & BIT(i)) {
                pthread_join(thread[i], &retval[i]);
                test_vio_info("thread: %ld, return: %ld\n", thread[i], (intptr_t)retval[i]);
            }
        }

        ret = vio_cam_teardown(vio_ctx, CAM_STOP | VIO_DEINIT | CAM_DEINIT | VIO_STOP);
        EXPECT_EQ(ret, 0);
    }

    TEST_F(ISPApiFatigueTest, loop_multi_thread_get_zone_info) {
        int32_t ret = 0;
        int32_t i = 0;
        uint32_t pipe_id[ISP_MAX_PIPE_NUM] = { 0, };
        pthread_t thread[ISP_MAX_PIPE_NUM];
        void* retval[ISP_MAX_PIPE_NUM];

        ret = vio_cam_setup(vio_ctx, VIO_INIT | CAM_INIT | VIO_START| CAM_START);
        ASSERT_EQ(ret, 0);

        // single thread loop: thread_mask = 1; multithreaded loop: thread_mask = 15 or 240
        for (i = 0; i < ISP_MAX_PIPE_NUM; i++) {
            if (isp_pipe_ctx.thread_mask & BIT(i)) {
                pipe_id[i] = i;
                ret = pthread_create(&thread[i], NULL, &loop_get_zone_info, (void*)&pipe_id[i]);
            }
        }

        for (i = 0; i < ISP_MAX_PIPE_NUM; i++) {
            if (isp_pipe_ctx.thread_mask & BIT(i)) {
                pthread_join(thread[i], &retval[i]);
                test_vio_info("thread: %ld, return: %ld\n", thread[i], (intptr_t)retval[i]);
            }
        }

        ret = vio_cam_teardown(vio_ctx, CAM_STOP | VIO_DEINIT | CAM_DEINIT | VIO_STOP);
        EXPECT_EQ(ret, 0);
    }
}


