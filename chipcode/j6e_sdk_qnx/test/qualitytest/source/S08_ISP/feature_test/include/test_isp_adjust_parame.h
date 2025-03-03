#ifndef __TEST_ISP_ADIUST_PARAME_H__
#define __TEST_ISP_ADIUST_PARAME_H__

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

#include "isp_test_utils.h"
#include "test_isp_common_data.h"
#include "test_isp_check_tuning.h"
#include "vio_log.h"

void static_config_tuning(uint32_t pipe_id, test_isp_context_t *isp_ctx);

int32_t dynamic_config_tuning(uint32_t pipe_id, uint32_t dynamic_num,
			      test_isp_context_t *isp_ctx);

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // __TEST_ISP_ADIUST_PARAME_H__