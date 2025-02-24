#ifndef __TEST_ISP_PARSE_H__
#define __TEST_ISP_PARSE_H__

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

#include "log.h"
#include "common_log.h"
#include "cJSON.h"
#include "vio_log.h"

#include "isp_test_utils.h"
#include "test_isp_common_data.h"
#include "test_isp_check_tuning.h"

int32_t parse_calib_josn_file(vio_test_common_context_t  *vio_ctx,
			      calib_parameter_t	 *calib_parame);

int32_t parse_command_josn_file(vio_test_common_context_t   *vio_ctx,
				command_parameter_t *command_parame);

int32_t parse_hard_josn_file(vio_test_common_context_t 	  *vio_ctx,
			     hardware_parameter_t *hardware_parame);

/**
 * @brief Resolve isp tuning parameters
 * @param[in] vio_ctx Test the vio context
 * @param[in] tuning_ctx Test the tuning context
 * @return Result error code
 */
int32_t parse_isp_json(vio_test_common_context_t  *vio_ctx,
		       test_isp_tuning_t  *tuning_ctx);

/**
 * @brief Parse the vps configuration file
 * @param[in] vio_ctx Test the vio context
 * @param[in] vps_pipe_ctx vps pipeline context
 * @return Result error code
 */
int32_t parse_vps_json(vio_test_common_context_t  *vio_ctx,
		       test_isp_context_t *isp_ctx);

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // __TEST_ISP_PARSE_H__