// Copyright (c) 2020 Horizon Robotics.All Rights Reserved.
//
// The material in this file is confidential and contains trade secrets
// of Horizon Robotics Inc. This is proprietary information owned by
// Horizon Robotics Inc. No part of this work may be disclosed,
// reproduced, copied, transmitted, or used in any way for any purpose,
// without the express written permission of Horizon Robotics Inc.

#ifndef _HB_DSP_ERR_CODE_H_
#define _HB_DSP_ERR_CODE_H_

#ifdef __cplusplus
extern "C" {
#endif  // __cplusplus

typedef enum {
  HB_DSP_SUCCESS = 0,
  HB_DSP_INVALID_ARGUMENT = -7000001,
  HB_DSP_MEM_ALLOC_FAIL = -7000002,
  HB_DSP_TASK_TIME_OUT = -7000003,
  HB_DSP_CMD_UNAVAILABLE = -7000004,
  HB_DSP_DSP_UNAVAILABLE = -7000005,
  HB_DSP_TASK_RUN_FAIL = -7000006,
  HB_DSP_OP_NOT_REGISTER = -7000007,
  HB_DSP_MMAP_FAIL = -7000008,
  HB_DSP_XV_ALLOC_FAIL = -7000009,
  HB_DSP_XV_FREE_FAIL = -7000010,
  HB_DSP_IDMA_COPY_FAIL = -7000011,
  HB_DSP_IDMA_BAD_INIT = -7000012,
  HB_DSP_TASK_NUMBER_EXCEED_LIMIT = -7000013,
  HB_DSP_INVALID_SCALE = -7000014,
} hbDSPStatus;

#ifdef __cplusplus
}
#endif  // __cplusplus

#endif  // _HB_DSP_ERR_CODE_H_
