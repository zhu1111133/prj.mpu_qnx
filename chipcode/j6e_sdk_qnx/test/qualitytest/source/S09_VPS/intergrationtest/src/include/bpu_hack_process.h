// Copyright 2022, Inc.
// All rights reserved.

#ifndef __BPU_HACK_PROCESS__
#define __BPU_HACK_PROCESS__

#include "vpm_test.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
int bpu_init(void);
int bpu_process_test(uint64_t input_addr, uint32_t size);
int bpu_deinit(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
