#ifndef __TEST_ISP_SRC_H__
#define __TEST_ISP_SRC_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdarg.h>

#include "hb_api_isp.h"
#include "hb_comm_isp.h"
#include "hb_isp_internal.h"

#include "hb_vpm_data_info.h"
#include "hb_vpm_common.h"
#include "hb_vio_interface.h"
#include "hb_vin_data_info.h"

#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include "hbmem.h"

#include "log.h"
#include "common_log.h"
#include "pr_comp.h"
#include "cJSON.h"

#include "isp_test_utils.h"
#include "test_isp_common_data.h"
#include "test_isp_check_tuning.h"
#include "test_isp_dump.h"
#include "test_isp_adjust_parame.h"
#include "test_isp_tuning.h"
#include "vio_log.h"
#include "vio_test_utilities.h"
#include "hbplay_vin_isp.h"
#include "hb_tool_server.h"


/**
 * @brief Get the isp's frame and tuning data
 * @param[in] isp_ctx Test the isp context
 * @return Result error code
 */
int test_isp_get_isp_frame(test_isp_context_t *isp_ctx);

/**
 * @brief isp raw feedback
 * @param[in] isp_ctx Test the isp context
 * @return Result error code
 */
int32_t test_isp_raw_feedback(test_isp_context_t *isp_ctx);

/**
 * @brief isp raw feedback, get data from pym
 * @param[in] isp_ctx Test the isp context
 * @return Result error code
 */
int32_t test_isp_raw_feedback_to_pym(test_isp_context_t *isp_ctx);

/**
 * @brief Get the pym's frame and tuning data
 * @param[in] isp_ctx Test the pym
 * @return Result error code
 */
//int32_t pym_work_get_frame_thread(test_isp_context_t *isp_ctx);
int32_t test_isp_get_isp_frame(test_isp_context_t *isp_ctx);

void *test_isp_src_thread(void *arg);

void start_vio_trace();

void endless_loop();

void extract_trace();

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // __TEST_ISP_SRC_H__