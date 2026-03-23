//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file report_send.c
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#ifndef DIAG_REPORT_REPORT_SEND_H_
#define DIAG_REPORT_REPORT_SEND_H_

#include "cam_config.h"

#ifdef CAM_CONFIG_LIBDIAG_EN
#include "diaglib.h"

#else
/* diag as cam_info for test */
#include <stdint.h>

#include "camera_log.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_PAYLOAD_SIZE	(16u)

#define EventStaFixed   1               // error recovery
#define EventStaFail    2               // error happened

/**
 * @brief Report event
 *
 * @param[in] module_id:(range: 0x0FFF - 0xFFFF)
 * @param[in] event_id: (range: 1 - 0xFFFF)
 * @param[in] event_status; EventStaFixed : error recovery, EventStaFail : error happened
 * @param[out] None
 *
 * @retval =0: mean succ!
 * @retval <0: mean fail!
 */
static inline int32_t hb_diag_send_event(uint16_t module_id, uint16_t event_id, uint8_t event_status)
{
	cam_info(">>> diag module_id 0x%x event_id 0x%x status %d\n",
		module_id, event_id, event_status);
	return 0;
}

/**
 * @brief Report event with payload
 *
 * @param[in] module_id:(range: 0x0FFF - 0xFFFF)
 * @param[in] event_id: (range: 1 - 0xFFFF)
 * @param[in] event_status; EventStaFixed : error recovery, EventStaFail : error happened
 * @param[in] payload: payload info
 * @param[out] None
 *
 * @retval =0: mean succ!
 * @retval <0: mean fail!
 */
static inline int32_t hb_diag_send_event_payload(uint16_t module_id, uint16_t event_id, uint8_t event_status, uint8_t payload[MAX_PAYLOAD_SIZE])
{
	cam_info(">>> diag module_id 0x%x event_id 0x%x status %d: [0x%x,0x%x,0x%x,0x%x,...]\n",
		module_id, event_id, event_status, payload[0], payload[1], payload[2], payload[3]);
	return 0;
}

#ifdef __cplusplus
}
#endif

#endif // CAM_CONFIG_LIBDIAG_EN

#endif // DIAG_REPORT_REPORT_SEND_H_
