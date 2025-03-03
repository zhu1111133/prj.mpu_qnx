#ifndef __TEST_ISP_INIT_H__
#define __TEST_ISP_INIT_H__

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

#include "isp_test_utils.h"
#include "test_isp_common_data.h"
#include "test_isp_parse.h"
#include "vio_log.h"

#include "hb_tool_server.h"


/**
 * @brief start the vio link
 * @param[in] vio_ctx Test the vio context
 * @return Result error code
 */
int startVIO(vio_test_common_context_t  *vio_ctx);

/**
 * @brief Stop vio link
 * @param[in] vio_ctx Test the vio context
 * @return Result error code
 */
int stopVIO(vio_test_common_context_t  *vio_ctx);

/**
 * @brief init the vio link
 * @param[in] vio_ctx Test the vio context
 * @return Result error code
 */
int initVIO(vio_test_common_context_t  *vio_ctx);

/**
 * @brief deinit the vio link
 * @param[in] vio_ctx Test the vio context
 * @return Result error code
 */
int deinitVIO(vio_test_common_context_t  *vio_ctx);

int32_t init_isp_ctx(test_isp_context_t *isp_ctx, vio_test_common_context_t  *vio_ctx,
		     test_isp_tuning_t	  *tuning_ctx,
		     calib_parameter_t	  *calib_parame,
		     command_parameter_t  *command_parame,
		     hardware_parameter_t *hardware_parame);

void deinit_isp_ctx(vio_test_common_context_t 	 *vio_ctx,
		    calib_parameter_t	 *calib_parame,
		    hardware_parameter_t *hardware_parame);

void static_config_tuning(uint32_t pipe_id, test_isp_context_t *isp_ctx);

int32_t dynamic_config_tuning(uint32_t pipe_id, uint32_t dynamic_num,
			      test_isp_context_t *isp_ctx);

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // __TEST_ISP_INIT_H__