// Copyright 2022, Inc.
// All rights reserved.

#ifndef __VAPI_ISP_CASE__
#define __VAPI_ISP_CASE__

#include "vpm_test.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
int vapi_isp_data_worker_func(vpm_test_context *context);
void *vapi_isp_data_worker_thread(void *arg);
void *complex_isp_data_worker_thread(void *arg);
extern int vapi_isp_file_feedback_worker_func(vpm_test_context *context);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
