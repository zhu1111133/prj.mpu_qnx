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

#include "acamera_calib_mgr.h"
#include "hb_comm_isp.h"
#include "system_assert.h"
#include "system_stdlib.h"
#include "acamera_configuration.h"
#include "acamera_logger.h"
#include "isp_supply_driver.h"

static acamera_calib_mgr_entry_t calib_mgr_data[ISP_IP_MAX][FIRMWARE_SENSOR_NUMBER];

acamera_calib_mgr_entry_t *acamera_calib_mgr_init(uint32_t hw_id, uint32_t slot_id, void *param)
{
	if (param == NULL) {
		return NULL;
	}

	if (slot_id >= FIRMWARE_SENSOR_NUMBER) {
		LOG(LOG_CRIT, "[hw%d][slot%d]No free space available for new calibration manager entry (%d of %d used).",
			hw_id, slot_id, FIRMWARE_SENSOR_NUMBER, FIRMWARE_SENSOR_NUMBER);
		return NULL;
	}

	calib_mgr_data[hw_id][slot_id].get_calibrations = param;
	calib_mgr_data[hw_id][slot_id].initialized = 1;
	calib_mgr_data[hw_id][slot_id].hw_id = hw_id;
	calib_mgr_data[hw_id][slot_id].slot_id = slot_id;
	calib_mgr_data[hw_id][slot_id].iq_ops = isp_module_iq_func_ops();
	system_memset((void *)calib_mgr_data[hw_id][slot_id].iq_calib_flag, 0,
			sizeof(calib_mgr_data[hw_id][slot_id].iq_calib_flag));

	return &calib_mgr_data[hw_id][slot_id];
}

void acamera_calib_mgr_deinit(acamera_calib_mgr_entry_t *entry)
{
	if (entry == NULL) {
		return;
	}

	system_memset(entry, 0, sizeof(*entry));
}

int32_t acamera_calib_mgr_update(uint32_t slot_id, acamera_calib_mgr_entry_t *entry, uint32_t wdr_mode)
{
	if (entry == NULL) {
		return -1;
	}

	if (entry->initialized != 1) {
		return -1;
	}

	// Fill calibration manager entry data
	// system_memset( entry->c.calibrations, 0, sizeof( entry->c.calibrations ) );
	system_memset((void *)entry->iq_calib_flag, 0, sizeof(entry->iq_calib_flag));
	return entry->get_calibrations(slot_id, wdr_mode, entry->c.calibrations);
}

static inline LookupTable *calib_mgr_lookup_get(acamera_calib_mgr_entry_t *entry, uint32_t idx)
{
	uint32_t ret = 0;
	uint32_t flow_id = 0;

	if (idx >= CALIBRATION_TOTAL_SIZE) {
		LOG(LOG_CRIT, "Calibration LUT index %d is out of range [0..%d]", (int)idx, CALIBRATION_TOTAL_SIZE - 1);
		return NULL;
	}

	// get from iq
	if (entry == HB_NULL) {
		return NULL;
	}

	if (entry->iq_calib_flag[idx] == 1) {
		return &entry->iq_c.calibrations[idx];
	}

	ret = isp_get_isp_flow_id(entry->hw_id, entry->slot_id, &flow_id);
	if ((entry->iq_ops) && (ret == 0)) {
		ret = ((struct sensor_iq_ops_s *)entry->iq_ops->cops)->p_sensor_iq_get_calib_data(flow_id, idx, &entry->iq_c.calibrations[idx]);
		if (ret == 0) {
			LOG(LOG_DEBUG, "[hw%d][slot%d][S%d] get calib[%d] success.", entry->hw_id, entry->slot_id, flow_id, idx);
			entry->iq_calib_flag[idx] = 1;
			return &entry->iq_c.calibrations[idx];
		}
	}

	// get from isp default
	LOG(LOG_DEBUG, "[hw%d][slot%d][S%d]get idx %d defalut data!\n", entry->hw_id, entry->slot_id, flow_id, idx);
	return entry->c.calibrations[idx];
}

int32_t calib_mgr_lut_exists(acamera_calib_mgr_entry_t *entry, uint32_t idx)
{
	int32_t ret = 0;
	if ((idx < CALIBRATION_TOTAL_SIZE) && (entry != NULL)) {
		LookupTable *lut = calib_mgr_lookup_get(entry, idx);
		if ((lut) && (lut->ptr) && (lut->rows) && (lut->cols)) {
			ret = 1;
		}
	}
	return ret;
}

void *calib_mgr_lut_get(acamera_calib_mgr_entry_t *entry, uint32_t idx)
{
	void *result = NULL;
	LookupTable *lut = calib_mgr_lookup_get(entry, idx);
	if (lut != NULL) {
		result = lut->ptr;
		if (result == NULL) {
			LOG(LOG_ERR, "[hw%d][slot%d]Calibration LUT id [%d] is not initialized (NULL).", entry->hw_id, entry->slot_id, idx);
		}
	} else {
		LOG(LOG_INFO, "[hw%d][slot%d]Calibration LUT %d(%#X) is not initialized (NULL). Going to the infinite loop",
			entry->hw_id, entry->slot_id, (int)idx, (int)idx);
		// assert( 0 );
	}
	return result;
}

// Use fast version of LUT access routines.
inline uint8_t *calib_mgr_u8_lut_get(acamera_calib_mgr_entry_t *entry, uint32_t idx)
{
	return (uint8_t *)calib_mgr_lut_get(entry, idx);
}

inline uint16_t *calib_mgr_u16_lut_get(acamera_calib_mgr_entry_t *entry, uint32_t idx)
{
	return (uint16_t *)calib_mgr_lut_get(entry, idx);
}

inline uint32_t *calib_mgr_u32_lut_get(acamera_calib_mgr_entry_t *entry, uint32_t idx)
{
	return (uint32_t *)calib_mgr_lut_get(entry, idx);
}

inline uint32_t *calib_mgr_u32_lut_get_rw(acamera_calib_mgr_entry_t *entry, uint32_t idx)
{
	return (uint32_t *)calib_mgr_lut_get(entry, idx);
}

inline modulation_entry_t *calib_mgr_mod16_lut_get(acamera_calib_mgr_entry_t *entry, uint32_t idx)
{
	return (modulation_entry_t *)calib_mgr_lut_get(entry, idx);
}

inline modulation_entry_32_t *calib_mgr_mod32_lut_get(acamera_calib_mgr_entry_t *entry, uint32_t idx)
{
	return (modulation_entry_32_t *)calib_mgr_lut_get(entry, idx);
}

inline uint32_t calib_mgr_lut_rows(acamera_calib_mgr_entry_t *entry, uint32_t idx)
{
	uint32_t result = 0;
	LookupTable *lut = calib_mgr_lookup_get(entry, idx);
	if (lut != NULL) {
		result = lut->rows;
	}
	return result;
}

inline uint32_t calib_mgr_lut_cols(acamera_calib_mgr_entry_t *entry, uint32_t idx)
{
	uint32_t result = 0;
	LookupTable *lut = calib_mgr_lookup_get(entry, idx);
	if (lut != NULL) {
		result = lut->cols;
	}
	return result;
}

inline uint32_t calib_mgr_lut_len(acamera_calib_mgr_entry_t *entry, uint32_t idx)
{
	uint32_t result = 0;
	LookupTable *lut = calib_mgr_lookup_get(entry, idx);
	if (lut != NULL) {
		result = lut->cols * lut->rows;
	}
	return result;
}

inline uint32_t calib_mgr_lut_width(acamera_calib_mgr_entry_t *entry, uint32_t idx)
{
	uint32_t result = 0;
	LookupTable *lut = calib_mgr_lookup_get(entry, idx);
	if (lut != NULL) {
		result = lut->width;
	}
	return result;
}

inline uint32_t calib_mgr_lut_size(acamera_calib_mgr_entry_t *entry, uint32_t idx)
{
	uint32_t result = 0;
	LookupTable *lut = calib_mgr_lookup_get(entry, idx);
	if (lut != NULL) {
		result = lut->cols * lut->rows * lut->width;
	}
	return result;
}

void calib_mgr_init_hal_lut(acamera_calib_mgr_entry_t *entry, uint32_t idx,
		uint32_t width, uint32_t rows, uint32_t cols, void *ptr)
{
	if ((idx >= CALIBRATION_TOTAL_SIZE) || (entry == NULL)) {
		LOG(LOG_CRIT, "Calibration LUT index %d is out of range [0..%d]", (int)idx, CALIBRATION_TOTAL_SIZE - 1);
		return;
	}

	entry->hal_c.calibrations[idx].ptr = ptr;
	entry->hal_c.calibrations[idx].rows = rows;
	entry->hal_c.calibrations[idx].cols = cols;
	entry->hal_c.calibrations[idx].width = width;
}

uint32_t calib_mgr_write_hal_lut(acamera_calib_mgr_entry_t *entry, void *data, uint32_t data_size, uint32_t idx)
{
	if ((idx >= CALIBRATION_TOTAL_SIZE) || (entry == NULL)) {
		LOG(LOG_CRIT, "Calibration LUT index %d is out of range [0..%d]", (int)idx, CALIBRATION_TOTAL_SIZE - 1);
		return 0;
	}

	uint32_t lut_size = entry->hal_c.calibrations[idx].rows *
		entry->hal_c.calibrations[idx].cols * entry->hal_c.calibrations[idx].width;

	if ((data_size != lut_size) || (entry->hal_c.calibrations[idx].ptr == NULL)) {
		LOG(LOG_ERR, "Calibration LUT index %d lut_size is %d, but now is %d", (int)idx, lut_size, data_size);
		return 0;
	}

	system_memcpy((void *)entry->hal_c.calibrations[idx].ptr, data, lut_size);

	return lut_size;
}

uint32_t calib_mgr_lut_read(acamera_calib_mgr_entry_t *entry, void *data, uint32_t data_size, uint32_t idx)
{
	LookupTable *lut = calib_mgr_lookup_get(entry, idx);

	if (lut == NULL || lut->ptr == NULL || data == NULL) {
		return 0;
	}

	uint32_t lut_size = lut->cols * lut->rows * lut->width;

	if (data_size != lut_size) {
		return 0;
	}

	system_memcpy(data, lut->ptr, lut_size);

	return lut_size;
}

uint32_t calib_mgr_lut_write(acamera_calib_mgr_entry_t *entry, const void *data, uint32_t data_size, uint32_t idx)
{
	LookupTable *lut = calib_mgr_lookup_get(entry, idx);

	if (lut == NULL || lut->ptr == NULL || data == NULL) {
		return 0;
	}

	uint32_t lut_size = lut->cols * lut->rows * lut->width;

	if (data_size != lut_size) {
		return 0;
	}

	entry->iq_calib_flag[idx] = 0;
	system_memcpy((void *)lut->ptr, data, lut_size);

	return lut_size;
}

#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
void acamera_calib_mgr_clear_flag(uint32_t hw_id, uint32_t slot_id)
{
	if ((hw_id >= ISP_IP_MAX) || (slot_id >= FIRMWARE_SENSOR_NUMBER)) {
		LOG(LOG_ERR, "hw %d slot %d is err.", hw_id, slot_id);
		return;
	}
	system_memset((void *)calib_mgr_data[hw_id][slot_id].iq_calib_flag, 0,
			sizeof(calib_mgr_data[hw_id][slot_id].iq_calib_flag));
}
#endif

