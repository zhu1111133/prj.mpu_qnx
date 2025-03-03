#ifndef __TEST_ISP_COLLECT_FB_H__
#define __TEST_ISP_COLLECT_FB_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdarg.h>
#include <pthread.h>

#include "hb_api_isp.h"
#include "hb_comm_isp.h"
#include "hb_isp_internal.h"

#include "hb_vpm_data_info.h"
#include "hb_vpm_common.h"
#include "hb_vio_interface.h"
#include "hb_vin_data_info.h"

#include "log.h"
#include "common_log.h"
#include "pr_comp.h"
#include "cJSON.h"

#include "isp_test_utils.h"
#include "test_isp_common_data.h"
#include "test_isp_check_tuning.h"
#include "test_isp_dump.h"
#include "vio_log.h"

#ifndef GET_RAW_CONTEXT_AE_CNT
#define GET_RAW_CONTEXT_AE_CNT (40)
#endif

int32_t test_isp_feedback_raw_ae(test_isp_context_t *isp_ctx);

int32_t test_isp_get_raw_ae(test_isp_context_t *isp_ctx);

/**
 * @brief Collects raw,context, and yuv for a specified number of times
 * @param[in] isp_ctx Test the isp context
 * @return Result error code
 */
int32_t test_isp_get_raw_context(test_isp_context_t *isp_ctx);

/**
 * @brief Feed the collected raw and context back to the isp
 * @param[in] isp_ctx Test the isp context
 * @return Result error code
 */
int32_t test_isp_feedback_raw_context(test_isp_context_t *isp_ctx);

void *test_isp_collect_fb_thread(void *arg);

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // __TEST_ISP_COLLECT_FB_H__