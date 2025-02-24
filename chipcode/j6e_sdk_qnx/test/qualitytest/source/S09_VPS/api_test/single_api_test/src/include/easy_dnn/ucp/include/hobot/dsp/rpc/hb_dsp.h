// Copyright (c) 2020 Horizon Robotics.All Rights Reserved.
//
// The material in this file is confidential and contains trade secrets
// of Horizon Robotics Inc. This is proprietary information owned by
// Horizon Robotics Inc. No part of this work may be disclosed,
// reproduced, copied, transmitted, or used in any way for any purpose,
// without the express written permission of Horizon Robotics Inc.

#ifndef _HB_DSP_H_
#define _HB_DSP_H_
#include <stdint.h>

#include "hb_sys.h"

#ifdef __cplusplus
extern "C" {
#endif  // __cplusplus

#define HB_DSP_VERSION_MAJOR 0U
#define HB_DSP_VERSION_MINOR 3U
#define HB_DSP_VERSION_PATCH 9U

#define HB_DSP_INITIALIZE_RPC_CTRL_PARAM(param) \
  {                                             \
    (param)->dspCoreId = HB_DSP_CORE_ANY;       \
    (param)->rpcCmd = HB_DSP_RPC_CMD_BUTT;      \
    (param)->priority = 0;                      \
    (param)->customId = 0;                      \
    (param)->reserved1 = 0;                     \
    (param)->reserved2 = 0;                     \
  }

typedef enum {
  // Naming rules: B means begin, E means end

  // [0x0, 0x400) reserved for framework
  HB_DSP_RPC_CMD_R_B = 0x0,
  HB_DSP_RPC_CMD_PING = HB_DSP_RPC_CMD_R_B,
  HB_DSP_RPC_CMD_R_E = 0x3ff,

  // [0x400, 0x800) for neural network operators
  HB_DSP_RPC_CMD_NN_B = 0x400,
  HB_DSP_RPC_CMD_NN_SOFTMAX = HB_DSP_RPC_CMD_NN_B,
  HB_DSP_RPC_CMD_NN_E = 0x7ff,

  // [0x800, 0xfff) for cv operators
  HB_DSP_RPC_CMD_CV_B = 0x800,
  HB_DSP_RPC_CMD_CV_E = 0xfff,

  // [0x1000, 0xffff] for custom purpose
  HB_DSP_RPC_CMD_BUTT = 0xffff
} hbDSPRpcCmd;

typedef enum {
  HB_DSP_RPC_PRIORITY_LOWEST = 0,
  HB_DSP_RPC_PRIORITY_HIGHEST = 255,
  HB_DSP_RPC_PRIORITY_PREEMP = HB_DSP_RPC_PRIORITY_HIGHEST
} hbDspRpcPriority;

typedef struct {
  int32_t dspCoreId;
  int32_t rpcCmd;
  int32_t priority;
  int64_t customId;
  int32_t reserved1;
  int32_t reserved2;
} hbDSPRpcCtrlParam;

/**
 * Get the version of DSP
 * 
 * @return DSP version
 */
const char *hbDSPGetVersion();

typedef void *hbDSPTask_t;

typedef void (*hbDSPTaskDoneCb)(hbDSPTask_t taskHandle, int32_t status,
                                void *userdata);

/**
 * DSP Rpc
 * @param[out] task
 * @param[inout] input
 * @param[inout] output
 * @param[in] rpcCtrlParam
 * @return 0 if success, return defined error code otherwise
 */
int32_t hbDSPRpc(hbDSPTask_t *task, hbSysMem *input, hbSysMem *output,
                 hbDSPRpcCtrlParam *rpcCtrlParam);

/**
 * Wait util task completed or timeout.
 * @param[in] task: pointer to the task
 * @param[in] timeout: timeout of milliseconds
 * @return 0 if success, return defined error code otherwise
 */
int32_t hbDSPWaitTaskDone(hbDSPTask_t task, int32_t timeout);

/**
 * Release a task and its related resources.
 * This interface will return immediately, and all operations will run in the
 * background
 * @param[in] task: pointer to the task
 * @return 0 if success, return defined error code otherwise
 */
int32_t hbDSPReleaseTask(hbDSPTask_t task);

/**
 * Set task done callback
 * @param[in] taskHandle: pointer to the task
 * @param[in] cb: callback function
 * @param[in] userdata: userdata 
 * @return 0 if success, return defined error code otherwise
*/
int32_t hbDSPSetTaskDoneCb(hbDSPTask_t taskHandle, hbDSPTaskDoneCb cb,
                           void *userdata);

int32_t hbDSPStartService();

#ifdef __cplusplus
}
#endif  // __cplusplus

#endif  // _HB_DSP_H_
