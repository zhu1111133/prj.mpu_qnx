/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*  \file   media_codec_H265_j6.cpp
*  \brief  test codec api
*  \author jinkai.shen
*  \date   2023.09.20
*/
#include "common.h"
#include <gtest/gtest.h>

using namespace ::testing;

int startVIO() {
    int ret = 0;
    int32_t i;

    ret = hb_vio_init(vpm_cfg_file);
    if (ret < 0) {
        test_err(TAG, "Failed to init vio.");
        return -1;
    }

    ret = hb_cam_init(g_mx_cam_index, vin_cfg_file);
    if (ret < 0) {
        test_err(TAG, "Failed to init camera.");
        hb_vio_deinit();
        return -1;
    }

    if (g_mx_pipeline_num > 0) {
        for (i = 0; i < g_mx_pipeline_num; i++) {
            ret = hb_vio_start_pipeline(i);
            if (ret < 0) {
                test_err(TAG, "Failed to start vio pipeline.");
                hb_cam_deinit(g_mx_cam_index);
                hb_vio_deinit();
                return -1;
            }
        }
    }
    else {
        test_err(TAG, "No test to do!");
        hb_cam_deinit(g_mx_cam_index);
        hb_vio_deinit();
        return -1;
    }

    ret = hb_cam_get_fps(0, &g_mx_fps);
    if (ret < 0) {
        test_err(TAG, "hb_cam_get_fps fail!");
        hb_cam_deinit(g_mx_cam_index);
        hb_vio_deinit();
        return -1;
    }
    for (i = 0; i < g_mx_pipeline_num; i++) {
        ret = hb_cam_start(i);
        if (ret < 0) {
            test_err(TAG, "Failed to start camera.");
            stopVIO();
            return -1;
        }
    }

    test_debug(TAG, "Success to start VIO.");
    return 0;
}

int stopVIO() {
    int32_t i;
    for (i = 0; i < g_mx_pipeline_num; i++) {
        hb_cam_stop(i);
    }
    sleep(1);
    if (g_mx_pipeline_num > 0) {
        for (i = 0; i < g_mx_pipeline_num; i++) {
            hb_vio_stop_pipeline(i);
        }
    }
    hb_cam_deinit(g_mx_cam_index);
    hb_vio_deinit();
    return 0;
}