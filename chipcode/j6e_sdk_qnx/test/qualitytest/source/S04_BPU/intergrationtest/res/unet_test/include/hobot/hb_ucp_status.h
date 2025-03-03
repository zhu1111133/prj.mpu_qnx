// Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
//
// The material in this file is confidential and contains trade secrets
// of Horizon Robotics Inc. This is proprietary information owned by
// Horizon Robotics Inc. No part of this work may be disclosed,
// reproduced, copied, transmitted, or used in any way for any purpose,
// without the express written permission of Horizon Robotics Inc.

#ifndef HB_UCP_STATUS_H_
#define HB_UCP_STATUS_H_

#ifdef __cplusplus
extern "C" {
#endif  // __cplusplus

typedef enum {
  HB_UCP_SUCCESS = 0,
  HB_UCP_INVALID_ARGUMENT = -5000001,
  HB_UCP_TASK_TIMEOUT = -5000002,
  HB_UCP_RUN_TASK_FAILED = -5000003,
  HB_UCP_TASK_NUMBER_EXCEED_LIMIT = -5000004,
  HB_UCP_MEM_ALLOC_FAIL = -5000005,
  HB_UCP_MEM_FREE_FAIL = -5000006,
  HB_UCP_MEM_FLUSH_FAIL = -5000007,
  HB_UCP_MEM_INVALIDATE_FAIL = -5000008,
} hbUCPStatus;

}  // __cplusplus

#endif  // HB_UCP_STATUS_H_
