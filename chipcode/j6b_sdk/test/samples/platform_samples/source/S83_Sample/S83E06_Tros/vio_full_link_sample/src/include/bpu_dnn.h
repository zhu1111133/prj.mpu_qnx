/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021-2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef __BPU_DNN_
#define __BPU_DNN_

#include "hb_vpm_data_info.h"
#include "vio_full_link_sample.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
int32_t bpu_dnn_init(const char *bpu_hbm_file);
int32_t ddr_bpu_test(const char *bpu_hbm_file);
int32_t bpu_dnn_process(uint32_t pipe_id, char *address, uint16_t width, uint16_t height, int32_t bpu_run_multicore);
void bpu_dnn_deinit(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
