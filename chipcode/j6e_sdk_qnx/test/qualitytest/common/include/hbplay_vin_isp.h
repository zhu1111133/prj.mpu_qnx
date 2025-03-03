#ifndef __TEST_HBPLAY_VIN_ISP_H__
#define __TEST_HBPLAY_VIN_ISP_H__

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
#include "pr_comp.h"
#include "vio_log.h"
#include "isp_test_utils.h"
#include "hb_tool_server.h"

typedef enum ENUM_PYM_LAYER_TYPE {
	PYM_BASE0_DATA = 0u,
	PYM_BASE1_DATA,
	PYM_BASE2_DATA,
	PYM_BASE3_DATA,
	PYM_BASE4_DATA,
	PYM_BASE5_DATA,
	PYM_DS0_DATA, //6
	PYM_DS1_DATA,
	PYM_DS2_DATA,
	PYM_DS3_DATA,
	PYM_DS4_DATA,
	PYM_DS5_DATA, //11
	PYM_INVAILD_DATA
} PYM_LAYER_TYPE_E;

int raw_img_hbplayer_show(tool_event_t		*vpm_isp_event,
			  const hb_vio_buffer_t *normal_buf);

/**
 * @brief Hobotplayer plays yuv data from pym
 * @param[in] vpm_isp_event The isp event
 * @param[in] pym_buf The resulting pym data structure
 * @param[in] enable_layer Need to display the playing pym layer
 * @return Result error code
 */
int pym_img_hbplayer_show(tool_event_t		*vpm_isp_event,
			  const pym_buffer_v3_t *pym_buf,
			  PYM_LAYER_TYPE_E	 enable_layer);

/**
 * @brief Hobotplayer plays yuv data
 * @param[in] normal_buf The resulting yuv data structure
 * @param[in] vpm_isp_event The isp event
 * @return Result error code
 */
int yuv_img_hbplayer_show(tool_event_t		*vpm_isp_event,
			  const hb_vio_buffer_t *normal_buf);

void preheat_trace_cmd();

void start_vio_trace();

void endless_loop();

void extract_trace();

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // __HBPLAY_VIN_ISP_H__