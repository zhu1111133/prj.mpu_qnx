/*    Copyright (C) 2018 Horizon Inc.
 *
 *    This program is free software; you can redistribute it and/or modify
 *    it under the terms of the GNU General Public License as published by
 *    the Free Software Foundation; either version 2 of the License, or
 *    (at your option) any later version.
 *
 *    This program is distributed in the hope that it will be useful,
 *    but WITHOUT ANY WARRANTY; without even the implied warranty of
 *    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *    GNU General Public License for more details.
 */

/**
 * @file common_camera.h
 *
 * @NO{S10E02C08}
 * @ASIL{B}
 */

#ifndef COMMON_CAMERA_SUBDEV_H
#define COMMON_CAMERA_SUBDEV_H

#include "hobot_sensor_uapi.h"

#define FIRMWARE_CAMERA_NUMBER 16u

//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS],	## violation reason SYSSW_V_2.2_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
const static uint32_t rgbir_4x4_to_rggb[8] = {(uint32_t)BAYER_RGGB_START_GBRG, (uint32_t)BAYER_RGGB_START_BGGR,
									(uint32_t)BAYER_RGGB_START_GBRG, (uint32_t)BAYER_RGGB_START_BGGR,
									(uint32_t)BAYER_RGGB_START_RGGB, (uint32_t)BAYER_RGGB_START_GRBG,
									(uint32_t)BAYER_RGGB_START_RGGB, (uint32_t)BAYER_RGGB_START_GRBG};

/**
 * @struct _setting_param_t
 * sensor params struct which transfer to isp by callback
 * @NO{S10E02C08}
 */
struct _setting_param_t {
    uint32_t lines_per_second;
    uint32_t analog_gain_max;
    uint32_t digital_gain_max;
    uint32_t exposure_time_max;
    uint32_t exposure_time_min;
    uint32_t exposure_time_limit;
	uint32_t exposure_time_long_max;
    uint16_t active_width;
    uint16_t active_height;
	uint32_t fps;
	uint8_t data_width;				// Bits per pixel.
	bayer_start_u bayer_start;		// RGGB pattern start (R/Gr/Gb/B).
	bayer_pattern_e bayer_pattern;	// CFA pattern type (RGGB/RCCC/RIrGB/RGIrB).
	uint8_t exposure_max_bit_width;
};

struct sensor_priv_old {
	uint32_t gain_buf[4];
	uint32_t dgain_buf[4];
	uint32_t line_buf[4];
};

/**
 * @struct sensor_isp_ops_s
 * sensor operation functions sturct for isp callback
 * @NO{S10E02C08}
 */
struct sensor_isp_ops_s {
	int32_t (* sensor_alloc_analog_gain) (uint32_t chn, int32_t *gain_ptr);
	int32_t (* sensor_alloc_digital_gain) (uint32_t chn, int32_t *gain_ptr);
	int32_t (* sensor_alloc_integration_time) (uint32_t chn, uint32_t *line_ptr);
	int32_t (* sensor_update) (uint32_t chn, struct sensor_priv_old *updata, int32_t effect);
	uint32_t (* read_register) (uint32_t chn, uint32_t address);
	int32_t (* write_register) (uint32_t chn, uint32_t address, uint32_t data);
	int32_t (* sensor_get_para)(uint32_t chn, struct _setting_param_t *user_para);
	int32_t (* sensor_awb_para)(uint32_t chn, uint32_t rgain, uint32_t bgain,
			uint32_t grgain, uint32_t gbgain, uint32_t temper);
	int32_t (* sensor_set_led) (uint32_t chn, int32_t brightness);
	void *reserved_func[6];
	uint32_t end_magic;
};

/**
 * @enum enum_sensor_frame_event_e
 * sensor frame event type for cim cops
 * @NO{S10E02C08}
 */
typedef enum _sensor_frame_event_e {
	SENSOR_FRAME_START = 0u,
	SENSOR_FRAME_END = 1u,

	SENSOR_FRAME_EVENT_MAX,
} sensor_frame_event_e;

/**
 * @struct sensor_cim_ops_s
 * sensor operation functions sturct for cim callback
 * @NO{S10E02C08}
 */
struct sensor_cim_ops_s {
	int32_t (* sensor_get_para)(uint32_t chn, struct _setting_param_t *user_para);
	void (*sensor_frame_event)(int32_t flow_id, enum _sensor_frame_event_e event);
	int32_t (*sensor_get_ts_compensate)(int32_t flow_id);
	uint32_t (*sensor_get_emb_info)(int32_t flow_id, char *emb_data);
	void *reserved_func[3];
	uint32_t end_magic;
};

#define SENSOR_COPS_MAGIC		(0x4053656E)
#define SENSOR_OPS_END_MAGIC		(0x2653656E)
#define SENSOR_OPS_CHECK(p)		(((p) != NULL) && ((p)->end_magic == SENSOR_OPS_END_MAGIC))
#define SENSOR_OPS_CHECK_STRICT(p)	(SENSOR_OPERATIONS_CHECK(p) && ((p)->reserved_func[0] == NULL))

#endif // COMMON_CAMERA_SUBDEV_H

