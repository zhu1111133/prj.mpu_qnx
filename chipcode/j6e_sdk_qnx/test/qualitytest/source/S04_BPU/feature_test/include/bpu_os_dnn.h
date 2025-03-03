// Copyright 2022, Inc.
// All rights reserved.

#ifndef __BPU_OS_DNN_
#define __BPU_OS_DNN_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define DNN_TAG "DNN_TEST"
#define MAX_DNN_TASK (8)

int32_t bpu_dnn_init(const char *bpu_hbm_file);

int32_t bpu_dnn_process(uint32_t pipe_id, char *address, uint16_t width,
			uint16_t height);

void bpu_dnn_deinit();

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
