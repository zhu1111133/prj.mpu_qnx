// Copyright (c) 2020 Horizon Robotics.All Rights Reserved.
//
// The material in this file is confidential and contains trade secrets
// of Horizon Robotics Inc. This is proprietary information owned by
// Horizon Robotics Inc. No part of this work may be disclosed,
// reproduced, copied, transmitted, or used in any way for any purpose,
// without the express written permission of Horizon Robotics Inc.

#ifndef _HB_DSP_H_
#define _HB_DSP_H_

#include "stdint.h"

#ifdef __cplusplus
extern "C" {
#endif  // __cplusplus

#define HB_DSP_INITIALIZE_DISPATCH_CTRL_PARAM(param) \
  {                                                  \
    (param)->priority = 0;                           \
    (param)->custom_id = 0;                          \
    (param)->task_handle = NULL;                     \
    (param)->reserved1 = 0;                          \
    (param)->reserved2 = 0;                          \
  }

#ifndef MAP_FAILED
#define MAP_FAILED ((void *)-1)
#endif

/**
 * init environment
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_env_init();

/**
 * start multitasking, in fact it should never return
 * @return 0 if success, return defined error code otherwise
 */
void hb_dsp_start();

typedef int (*handle_fn)(void *input, void *output, void *tm);

/**
 * Map ddr address
 * @param[in] ddr_address
 * @param[in] size
 * @return pointer to the mapped area
 */
void *hb_dsp_mem_map(uint64_t ddr_address, uint64_t size);

/**
 * Unmap ddr address
 * @param[in] ddr_address
 */
void hb_dsp_mem_unmap(uint32_t ddr_address);

/**
 * register custom op, should be called before hb_dsp_start
 * @param[in] latency: op latency(microseconds), if no latency info, set 0
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_register_fn(int cmd, handle_fn handle, int latency);

/**
 * unregister custom op
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_unregister_fn(int cmd);

/* dispatch task on dsp */

typedef void *hb_dsp_task_t;

typedef struct {
  int32_t priority;
  int64_t custom_id;
  handle_fn task_handle;
  int32_t reserved1;
  int32_t reserved2;
} hb_dsp_dispatch_ctrl_param;

/**
 * dsp dispatch task
 * @param[out] task: return a pointer represent the task if success,  otherwise
 * nullptr
 * @param[out] output: output data
 * @param[in] input: input data
 * @param[in] dispatch_ctrl_param: dispatch control parameters
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_dispatch_task(hb_dsp_task_t *task,
                         void *input,
                         void *output,
                         hb_dsp_dispatch_ctrl_param *dispatch_ctrl_param);

/**
 * Wait util task completed or timeout.
 * @param[in] task: pointer to the task
 * @param[in] timeout: timeout of milliseconds
 * @return 0 if success, return defined error code otherwise
 */
int hb_dsp_wait_task_done(hb_dsp_task_t task, int timeout);

/**
 * Release a task and its related resources.
 * @param[in] task: pointer to the task
 * @return 0 if success, return defined error code otherwise
 */

int hb_dsp_release_task(hb_dsp_task_t task);

#ifdef __cplusplus
}
#endif  // __cplusplus

#endif  // _HB_DSP_H_
