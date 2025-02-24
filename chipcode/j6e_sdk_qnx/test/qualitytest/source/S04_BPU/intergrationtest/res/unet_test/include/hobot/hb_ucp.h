// Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
//
// The material in this file is confidential and contains trade secrets
// of Horizon Robotics Inc. This is proprietary information owned by
// Horizon Robotics Inc. No part of this work may be disclosed,
// reproduced, copied, transmitted, or used in any way for any purpose,
// without the express written permission of Horizon Robotics Inc.

#ifndef HB_UCP_H_
#define HB_UCP_H_

#ifdef __cplusplus
extern "C" {
#endif  // __cplusplus

#include <stdint.h>

#define HB_UCP_VERSION_MAJOR 1U
#define HB_UCP_VERSION_MINOR 0U
#define HB_UCP_VERSION_PATCH 5U

typedef void *hbUCPTaskHandle_t;

typedef void (*hbUCPTaskDoneCb)(hbUCPTaskHandle_t taskHandle, int32_t status,
                                void *userdata);

#define HB_UCP_ALL_BACKENDS                                           \
  HB_UCP_CORE_ANY | HB_UCP_BPU_CORE_0 | HB_UCP_BPU_CORE_1 |           \
      HB_UCP_BPU_CORE_ANY | HB_UCP_BPU_CORE_ANY | HB_UCP_DSP_CORE_0 | \
      HB_UCP_DSP_CORE_1 | HB_UCP_DSP_CORE_ANY | HB_UCP_GDC_CORE_0 |   \
      HB_UCP_STITCH_CORE_0 | HB_UCP_LKOF_CORE_0 | HB_UCP_JPU_CORE_0 | \
      HB_UCP_VPU_CORE_0

typedef enum {
  HB_UCP_CORE_ANY = (0 << 0),
  HB_UCP_BPU_CORE_0 = (1UL << 0),
  HB_UCP_BPU_CORE_1 = (1UL << 1),
  HB_UCP_BPU_CORE_2 = (1UL << 2),
  HB_UCP_BPU_CORE_3 = (1UL << 3),
  HB_UCP_BPU_CORE_ANY = (1UL << 7),
  HB_UCP_DSP_CORE_0 = (1UL << 8),
  HB_UCP_DSP_CORE_1 = (1UL << 9),
  HB_UCP_DSP_CORE_ANY = (1UL << 15),
  HB_UCP_GDC_CORE_0 = (1UL << 16),
  HB_UCP_GDC_CORE_ANY = (1UL << 19),
  HB_UCP_STITCH_CORE_0 = (1UL << 20),
  HB_UCP_STITCH_CORE_ANY = (1UL << 23),
  HB_UCP_LKOF_CORE_0 = (1UL << 24),
  HB_UCP_JPU_CORE_0 = (1UL << 25),
  HB_UCP_JPU_CORE_1 = (1UL << 26),
  HB_UCP_JPU_CORE_2 = (1UL << 27),
  HB_UCP_JPU_CORE_ANY = (1UL << 29),
  HB_UCP_VPU_CORE_0 = (1UL << 30),
  HB_UCP_VPU_CORE_ANY = (1UL << 34)
} hbUCPBackend;

typedef enum hbUCPTaskPriority {
  HB_UCP_PRIORITY_LOWEST = 0,
  HB_UCP_PRIORITY_HIGHEST = 255
} hbUCPTaskPriority;

#define HB_UCP_INITIALIZE_SCHED_PARAM(param)    \
  {                                             \
    (param)->priority = HB_UCP_PRIORITY_LOWEST; \
    (param)->deviceId = 0;                      \
    (param)->customId = 0;                      \
    (param)->backend = HB_UCP_CORE_ANY;         \
  }

/**
 * priority: task priority
 * customId: custom priority
 * backend: conduction hardware
 * 00 ... 00 0000 0000 0000 0000 0000 0000 
 * |   ...  |   GDC   |   DSP   |  BPU   |
 * deviceId: device id
*/
typedef struct hbUCPSchedParam {
  int32_t priority;
  int64_t customId;
  uint64_t backend;
  uint32_t deviceId;
} hbUCPSchedParam;

/**
 * Get api version
 * @return const char pointer, which represents the soc name
 */
const char *hbUCPGetVersion();

/**
 * Get current running soc name
 * @return const char pointer, which represents the soc name
 */
const char *hbUCPGetSocName();

/**
 * Submit task to Unified Computing Platform with scheduling parameters
 * @param[in] taskHandle: pointer to the task
 * @param[in] schedParam: task schedule parameter
 * @return 0 if success, return defined error code otherwise
 */
int32_t hbUCPSubmitTask(hbUCPTaskHandle_t taskHandle,
                        hbUCPSchedParam *schedParam);

/**
 * Wait util task completed.
 * @param[in] taskHandle: pointer to the task
 * @param[in] timeout: timeout for waiting task, unit is milliseconds(ms)
 * @return 0 if success, return defined error code otherwise
 */
int32_t hbUCPWaitTaskDone(hbUCPTaskHandle_t taskHandle, int32_t timeout);

/**
 * Set task done callback
 * @param[in] taskHandle: pointer to the task
 * @param[in] taskDoneCb: callback function
 * @param[in] userdata: userdata 
 * @return 0 if success, return defined error code otherwise
*/
int32_t hbUCPSetTaskDoneCb(hbUCPTaskHandle_t taskHandle,
                           hbUCPTaskDoneCb taskDoneCb, void *userdata);

/**
 * Release a task and its related resources.
 * @param[in] taskHandle: pointer to the task
 * @return 0 if success, return defined error code otherwise
 */
int32_t hbUCPReleaseTask(hbUCPTaskHandle_t taskHandle);

#ifdef __cplusplus
}
#endif  // __cplusplus

#endif  // HB_UCP_H_
