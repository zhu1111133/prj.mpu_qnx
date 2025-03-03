#ifndef __TEST_ISP_TUNING_H__
#define __TEST_ISP_TUNING_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdarg.h>
#include <pthread.h>

#include "hb_api_isp.h"
#include "hb_comm_isp.h"
#include "hb_isp_internal.h"

#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include "hbmem.h"

#include "hb_vpm_data_info.h"
#include "hb_vpm_common.h"
#include "hb_vio_interface.h"
#include "hb_vin_data_info.h"

#include "log.h"
#include "common_log.h"
#include "vio_log.h"

#include "isp_test_utils.h"
#include "test_isp_common_data.h"
#include "test_isp_check_tuning.h"

/**
 * @brief Get the isp's tuning data
 * Memory needs to be applied externally for the isp context and isp information
 * Avoid repeatedly applying for and releasing memory internally
 * @param[in] isp_ctx Test the isp context
 * @param[in] buf ISP buffer
 * @param[in] isp_context Tuning context
 * @param[in] isp_info Tuning isp_info
 * @param[in] ae5bin_stats Tuning ae5bin
 * @return Result error code
 */
int32_t test_isp_get_isp_tuning(test_isp_context_t *isp_ctx,
				hb_vio_buffer_t *buf, isp_info_t *isp_info,
				isp_ae5bin_stats_t *ae5bin_stats,uint32_t i);
/**
 * @brief Get the isp's tuning data
 * Memory needs to be applied externally for the isp context and isp information
 * Avoid repeatedly applying for and releasing memory internally
 * @param[in] isp_ctx Test the isp context
 * @param[in] buf ISP buffer
 * @param[in] isp_context Tuning context
 * @param[in] isp_info Tuning isp_info
 * @return Result error code
 */
int32_t test_isp_get_isp_tuning_mp(test_isp_context_t *isp_ctx,
				hb_vio_buffer_t *buf, isp_info_t *isp_info);
/**
 * @brief Adjust calib parameters
 * @param[in] calib_cfg calib parameter
 * @return Result error code
 */
int32_t isp_auto_tuning_calib_func(calib_parameter_t *calib_cfg,
				   uint32_t	      pipe_id);

/**
 * @brief Adjust command parameters
 * @param[in] command_cfg command parameter
 * @return Result error code
 */
int32_t isp_auto_tuning_command_func(command_parameter_t *command_cfg,
				     uint32_t		  pipe_id);

/**
 * @brief Adjust hardware parameters
 * @param[in] hardware_cfg hardware parameter
 * @return Result error code
 */
int32_t isp_auto_tuning_hardware_func(hardware_parameter_t *hardware_cfg,
				      uint32_t		    pipe_id);

void *test_isp_tuning_thread(void *arg);

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // __TEST_ISP_TUNING_H__