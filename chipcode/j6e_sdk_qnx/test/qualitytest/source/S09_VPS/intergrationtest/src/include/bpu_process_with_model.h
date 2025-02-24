// Copyright 2022, Inc.
// All rights reserved.

#ifndef __BPU_PROCESS_WITH_MODEL_
#define __BPU_PROCESS_WITH_MODEL_

#include "vpm_test.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
int32_t bpu_init_with_model(const char *bpu_hbm_file);
void bpu_process(uint32_t pipe_id, char * address, uint32_t size);
void bpu_deinit_with_model(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
