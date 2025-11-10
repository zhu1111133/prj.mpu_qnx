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

#ifndef __ACAMERA_CALIB_MGR_H__
#define __ACAMERA_CALIB_MGR_H__

#include "acamera_calib_mgr_settings.h"
#include "acamera_math.h"
#include "module_ctrl_ops.h"
#include "hobot_sensor_iq_api.h"

#ifndef HOBOT_MCU_CAMSYS
#define LookupTable calib_table
#else
typedef struct LookupTable {
	const void *ptr;
	const uint16_t rows;
	const uint16_t cols;
	const uint16_t width;
} LookupTable;
#endif

// Calibration table
typedef struct _ACameraCalibrations {
	LookupTable *calibrations[CALIBRATION_TOTAL_SIZE];

} ACameraCalibrations;

typedef struct iq_calibration_s {
	LookupTable calibrations[CALIBRATION_TOTAL_SIZE];
} iq_calibration_t;

// Calibration manager entry
typedef struct _acamera_calib_mgr_entry_t {
	int32_t initialized;
	uint32_t hw_id;
	uint32_t slot_id;
	int32_t (*get_calibrations)(uint32_t slot_id, uint32_t wdr_mode, void *param);
	ACameraCalibrations c;
	// add to support get iq info
	iq_calibration_t iq_c;
	volatile uint32_t iq_calib_flag[CALIBRATION_TOTAL_SIZE];
	struct vio_callback_ops *iq_ops;
	// add to support get hal info
	iq_calibration_t hal_c;
} acamera_calib_mgr_entry_t;

/**
 *   Initialize a calibration manager entry.
 *
 *   This function MUST be called before any other call to calibration manager. 
 *   It initializes a pointer to get_calibations_*() function and inits internal data. 
 *
 *   @param param - pointer to a get_calibations_*() function.
 *
 *   @return acamera_calib_mgr_entry_t pointer on success otherwise NULL
 */
acamera_calib_mgr_entry_t *acamera_calib_mgr_init(uint32_t hw_id, uint32_t slot_id, void *param);

/**
 *   Deinitialize a calibration manager entry.
 *
 *   @param entry - pointer to calibration manager entry.
 *
 *   @return none
 */
void acamera_calib_mgr_deinit(acamera_calib_mgr_entry_t *entry);

/**
 *   Update LUT tables of a calibration manager entry according to sensor mode.
 *
 *   @param entry - pointer to calibration manager entry.
 *   @param wdr_mode - sensor mode.
 *
 *   @return 0 on success otherwise -1
 */
int32_t acamera_calib_mgr_update(uint32_t slot_id, acamera_calib_mgr_entry_t *entry, uint32_t wdr_mode);

/**
 *   Check whether specified LUT exists in calibration manager entry.
 *
 *   @param entry - pointer to calibration manager entry.
 *   @param idx - LUT index
 *
 *   @return 1 if specified LUT exists otherwise 0
 */
int32_t calib_mgr_lut_exists(acamera_calib_mgr_entry_t *entry, uint32_t idx);

/**
 *   Get pointer to the specified LUT for read only operations.
 *   Pointer is const so treat data as read-only (do not recast to non-const)
 *i
 *inter to calibration manager entry.
 *index
 *i
 *   @return pointer to a LUT if specified LUT exists otherwise NULL
 */
void *calib_mgr_lut_get(acamera_calib_mgr_entry_t *entry, uint32_t idx);

uint8_t *calib_mgr_u8_lut_get(acamera_calib_mgr_entry_t *entry, uint32_t idx);

uint16_t *calib_mgr_u16_lut_get(acamera_calib_mgr_entry_t *entry, uint32_t idx);

uint32_t *calib_mgr_u32_lut_get(acamera_calib_mgr_entry_t *entry, uint32_t idx);

modulation_entry_t *calib_mgr_mod16_lut_get(acamera_calib_mgr_entry_t *entry, uint32_t idx);

modulation_entry_32_t *calib_mgr_mod32_lut_get(acamera_calib_mgr_entry_t *entry, uint32_t idx);

/**
 *   Get pointer to the specified LUT for read-write operations.
 *
 *   @param entry - pointer to calibration manager entry.
 *   @param idx - LUT index
 *
 *   @return pointer to a LUT if specified LUT exists otherwise NULL
 */
uint32_t *calib_mgr_u32_lut_get_rw(acamera_calib_mgr_entry_t *entry, uint32_t idx);

/**
 *   Get property of a specified LUT.
 *
 *   @param entry - pointer to calibration manager entry.
 *   @param idx - LUT index
 *
 *   @return property value on success otherwise 0
 */
uint32_t calib_mgr_lut_rows(acamera_calib_mgr_entry_t *entry, uint32_t idx);

uint32_t calib_mgr_lut_cols(acamera_calib_mgr_entry_t *entry, uint32_t idx);

uint32_t calib_mgr_lut_len(acamera_calib_mgr_entry_t *entry, uint32_t idx);

uint32_t calib_mgr_lut_width(acamera_calib_mgr_entry_t *entry, uint32_t idx);

uint32_t calib_mgr_lut_size(acamera_calib_mgr_entry_t *entry, uint32_t idx);

void calib_mgr_init_hal_lut(acamera_calib_mgr_entry_t *entry, uint32_t idx,
		uint32_t width, uint32_t rows, uint32_t cols, void *ptr);

uint32_t calib_mgr_write_hal_lut(acamera_calib_mgr_entry_t *entry, void *data, uint32_t data_size, uint32_t idx);

/**
 *   Read/Write LUT data from/to supplied buffer.
 *
 *   @param entry - pointer to calibration manager entry.
 *   @param data - pointer to a buffer.
 *   @param data_size - size of a buffer in bytes.
 *   @param idx - LUT index.
 *
 *   @return number of bytes read/written otherwise 0
 */
uint32_t calib_mgr_lut_write(acamera_calib_mgr_entry_t *entry, const void *data, uint32_t data_size, uint32_t idx);
uint32_t calib_mgr_lut_read(acamera_calib_mgr_entry_t *entry, void *data, uint32_t data_size, uint32_t idx);
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
void acamera_calib_mgr_clear_flag(uint32_t hw_id, uint32_t slot_id);
#endif

#endif // __ACAMERA_CALIB_MGR_H__
