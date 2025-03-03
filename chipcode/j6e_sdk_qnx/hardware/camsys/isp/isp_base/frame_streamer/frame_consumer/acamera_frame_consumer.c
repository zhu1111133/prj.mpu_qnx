/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2023 ARM or its affiliates
*
* This program is free software; you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation; version 2.
* This program is distributed in the hope that it will be useful, but
* WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
* or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
* for more details.
* You should have received a copy of the GNU General Public License along
* with this program; if not, write to the Free Software Foundation, Inc.,
* 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
*
*/

#include "osal.h"
#include "acamera_frame_consumer.h"
#include "acamera_frame_stream_api.h"
#include "acamera_logger.h"
#include "isp_drv.h"

#define TEST_DOUBLE_BUFFER 0

#if TEST_DOUBLE_BUFFER
#include "system_timer.h"
#endif

// Common callback owner ID for all contexts
static int callback_owner_id[ISP_IP_MAX];

static void frame_consumer_notify_callback(const unsigned int hw_id, const unsigned int slot_id, const aframe_type_t type, const aframe_state_t state, void *private)
{
	return;
}

int frame_consumer_initialize(uint32_t hw_id)
{
	// Enable all frame streams on all context by default
	int i;
	for (i = 0; i < FIRMWARE_SENSOR_NUMBER; i++) {
		// Raw stream is disabled here so TDMF use-case doesn't deliver raw frames by default
		frame_stream_set_param(hw_id, i, AFRAME_TYPE_RAW, FRAME_STREAM_PARAM_IS_ENABLED, 0);
		frame_stream_set_param(hw_id, i, AFRAME_TYPE_OUT, FRAME_STREAM_PARAM_IS_ENABLED, 1);
		frame_stream_set_param(hw_id, i, AFRAME_TYPE_META, FRAME_STREAM_PARAM_IS_ENABLED, 1);
	}

	callback_owner_id[hw_id] = frame_stream_register_notify_callback(
		hw_id,
		frame_consumer_notify_callback,
		FRAME_STREAM_EVENT_OUT_FULL | FRAME_STREAM_EVENT_RAW_FULL | FRAME_STREAM_EVENT_META_FULL,
		-1, -1, NULL);
	if (callback_owner_id[hw_id] < 0) {
		LOG(LOG_CRIT, "[hw%d]frame_stream_register_notify_callback register call failed with rc %d", hw_id, callback_owner_id[hw_id]);
		return callback_owner_id[hw_id];
	}

	return 0;
}

int frame_consumer_deinitialize(uint32_t hw_id)
{
	int rc = frame_stream_register_notify_callback(
		hw_id,
		NULL,
		FRAME_STREAM_EVENT_OUT_FULL | FRAME_STREAM_EVENT_RAW_FULL | FRAME_STREAM_EVENT_META_FULL,
		-1, callback_owner_id[hw_id], NULL);
	if (rc < 0) {
		LOG(LOG_CRIT, "[hw%d]frame_stream_register_notify_callback deregister call failed with rc %d", hw_id, rc);
		return rc;
	}

	return 0;
}
