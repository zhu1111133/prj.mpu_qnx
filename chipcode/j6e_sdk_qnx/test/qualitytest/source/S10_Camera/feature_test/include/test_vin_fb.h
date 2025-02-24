#ifndef __TEST_VIN_FB_H__
#define __TEST_VIN_FB_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdarg.h>
#include <vio_log.h>
#include "hb_api_isp.h"
#include "hb_comm_isp.h"
#include "hb_isp_internal.h"

#include "hb_vpm_data_info.h"
#include "hb_vin_data_info.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "hb_mem_mgr.h"
#include "log.h"
#include "vio_test_utilities.h"

#include "hb_tool_server.h"
extern tool_event_t *vpm_vin_event;

void* fb_cim_raw_worker(void* arg);

int cim_raw_feedback_worker(uint32_t pipe_id);

/**
 * @brief Compare the difference between the two timestamps
 * @param[in] start start time
 * @param[in] end end time
 * @return time difference(ms)
 */
int time_cost_ms(struct timespec *start, struct timespec *end);

#ifndef BIT
	#define BIT(n)  (1UL << (n))
#endif

#ifdef __cplusplus
}
#endif
#endif
