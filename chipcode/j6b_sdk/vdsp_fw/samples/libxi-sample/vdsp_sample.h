/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2016-2025, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file vdsp_sample.h
 */

#ifndef VDSP_SAMPLE_H
#define VDSP_SAMPLE_H

struct vdsp_call_params {
    char cmd[40];
    union {
        struct /*xi_sample_flip_parameter*/ {
            uint32_t type;
            uint32_t buf_width;
            uint32_t buf_height;
            uint64_t vdsp_buf0;
            uint64_t vdsp_buf1;
        };
        union flip_stress_parameter {
            int32_t arr[5];
            struct {
                int32_t src_img_va;
                int32_t dst_img_va;
                int32_t threadcnt;
                int32_t testtime;
                int32_t loading;
            };
        }flip_stress;
        struct flops_stress_parameter {
            int32_t testtime;
            int32_t loading;
        }flops_stress;
    };
};

int32_t vdsp_handle_call_flip_stress(struct vdsp_call_params *params);
int32_t vdsp_handle_call_flops_stress(struct vdsp_call_params *params);

#endif
