/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2021 ARM or its affiliates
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

#include "system_timer.h" // system_timer_usleep
#include "acamera_configuration.h"
#include "acamera_frontend_config.h"
#include "acamera_logger.h"
#include "module_mcfe_hwif.h"
#include "module_mcfe_hwif_buffer_access.h"
#include "util_addr_calc.h"

// TODO: due to dependency to histogram, to be removed.
#include "module_mcfe_common.h"

#undef LOG_MODULE
#define LOG_MODULE LOG_MODULE_MCFE

#define CDMA_UNIT_METERING_HIST_1 (1 << 0)
#define CDMA_UNIT_METERING_HIST_2 (1 << 1)
#define CDMA_UNIT_METERING_HIST_3 (1 << 2)
#define CDMA_UNIT_METERING_HIST_4 (1 << 3)
#define CDMA_UNIT_ANTIFOG_HIST (1 << 4)
#define CDMA_UNIT_METERING_AE (1 << 5)
#define CDMA_UNIT_METERING_AWB (1 << 6)
#define CDMA_UNIT_CONFIG_FRONTEND_COPY (1 << 7)
#define CDMA_UNIT_IRIDIX (1 << 8)
#define CDMA_UNIT_ISP_STATS (1 << 9)
#define CDMA_UNIT_ISP_SETUP (1 << 10)
#define CDMA_UNIT_BIST (1 << 11)
#define CDMA_UNIT_GLOBAL_TM (1 << 12)
#define CDMA_UNIT_METERING (1 << 13)
#define CDMA_UNIT_DEMOSAIC (1 << 14)
#define CDMA_UNIT_SCALER_RAW (1 << 15)
#define CDMA_UNIT_SCALER_RGB (1 << 16)
#define CDMA_UNIT_COLOR_MATRIX (1 << 17)
#define CDMA_UNIT_PF_CORRECTION (1 << 18)
#define CDMA_UNIT_CNR (1 << 19)
#define CDMA_UNIT_IRIDIX_LUT (1 << 20)
#define CDMA_UNIT_SINTER_RM (1 << 21)
#define CDMA_UNIT_NOISE_PROFILES (1 << 22)
#define CDMA_UNIT_ZONES_3A (1 << 23)
#define CDMA_UNIT_GAMMA_BE (1 << 24)
#define CDMA_UNIT_CA_MEMORY (1 << 25)
#define CDMA_UNIT_OUT_FORMAT_LUT (1 << 26)
#define CDMA_UNIT_RADIAL_SHADING_LUT (1 << 27)
#define CDMA_UNIT_DEFECT_PIXEL_MEMORY (1 << 28)
#define CDMA_UNIT_SHADING_MESH_MEMORY (1 << 29)

void mcfe_hwif_input_config(uint32_t hw_id, uint8_t input, uint8_t mode, uint8_t msb_align, uint8_t data_width)
{
	acamera_frontend_mcfe_input_mode_write(phy_addr_isp(hw_id), input, mode);
	acamera_frontend_mcfe_input_msb_align_write(phy_addr_isp(hw_id), input, msb_align);
	acamera_frontend_mcfe_input_data_width_write(phy_addr_isp(hw_id), input, data_width);
}

// Init all slots.
void mcfe_hwif_slot_all_init(uint32_t hw_id)
{
	int i, j;
	int old_sched_mode;

	// Start scheduler if needed.
	old_sched_mode = mcfe_hwif_scheduler_mode_read(hw_id);
	if (old_sched_mode == 0)
		mcfe_hwif_scheduler_mode_write(hw_id, 1);

	// Cancel all slots.
	for (i = 0; i < ISP_MCFE_MAX_SLOT; i++) {
		// Reset slot mode (-> 6 -> 0)
		acamera_frontend_mcfe_slot_mode_write(phy_addr_isp(hw_id), i, 6);
	}

	//system_timer_usleep( 100000 );

	// Disable all slots.
	for (i = 0; i < ISP_MCFE_MAX_SLOT; i++) {
		acamera_frontend_mcfe_slot_mode_write(phy_addr_isp(hw_id), i, 0);

		// Reset slot event.
		acamera_frontend_mcfe_slot_event_write(phy_addr_isp(hw_id), i, 0);

		// Reset slot event.
		acamera_frontend_mcfe_slot_delay_write(phy_addr_isp(hw_id), i, 0);

		// Reset slot input/output.
		for (j = 0; j < MODULE_MCFE_INPUT_PORT_MAX; j++) {
			acamera_frontend_mcfe_slot_inputs_write(phy_addr_isp(hw_id), i, j, 0xFF);
			acamera_frontend_mcfe_slot_outputs_buffer1_write(phy_addr_isp(hw_id), i, j, 0xFF);
			acamera_frontend_mcfe_slot_outputs_buffer2_write(phy_addr_isp(hw_id), i, j, 0xFF);
		}

		// Reset CDMA configuration.
		acamera_frontend_mcfe_slot_cfg_valid_write(phy_addr_isp(hw_id), i, 0);
		acamera_frontend_mcfe_slot_cfg_base_write(phy_addr_isp(hw_id), i, 0);
		acamera_frontend_mcfe_slot_cfg_size_write(phy_addr_isp(hw_id), i, 0);
		acamera_frontend_mcfe_slot_cfg_read_units_write(phy_addr_isp(hw_id), i, 0);
		acamera_frontend_mcfe_slot_cfg_write_units_write(phy_addr_isp(hw_id), i, 0);
	}

	// Reset slot cfg ack.
	acamera_frontend_mcfe_slot_cfg_no_ack_write(phy_addr_isp(hw_id), 0);
	acamera_frontend_mcfe_input_stat_no_ack_write(phy_addr_isp(hw_id), 0);

	// Process queue clear.
	acamera_frontend_mcfe_pq_clear_write(phy_addr_isp(hw_id), 1);
	acamera_frontend_mcfe_pq_clear_write(phy_addr_isp(hw_id), 0);

	// Stop scheduler if needed.
	if (old_sched_mode == 0)
		mcfe_hwif_scheduler_mode_write(hw_id, 0);
}

void mcfe_hwif_disable_hist_on_slot_and_input(uint32_t hw_id, uint8_t slot_id, uint8_t input_id)
{
	uint32_t tmp;
	acamera_frontend_mcfe_slot_cfg_valid_write(phy_addr_isp(hw_id), slot_id, 0);
	acamera_frontend_mcfe_input_stat_valid_write(phy_addr_isp(hw_id), input_id, 0);
	tmp = acamera_frontend_mcfe_slot_cfg_read_units_read(phy_addr_isp(hw_id), slot_id);
	acamera_frontend_mcfe_slot_cfg_read_units_write(phy_addr_isp(hw_id), slot_id, tmp & 0xfffffff0); // Disable slot hw2mem.
	tmp = acamera_frontend_mcfe_slot_cfg_write_units_read(phy_addr_isp(hw_id), slot_id);
	acamera_frontend_mcfe_slot_cfg_write_units_write(phy_addr_isp(hw_id), slot_id, tmp & 0xfffffff0); // Disable slot mem2hw.
	tmp = acamera_frontend_mcfe_input_stat_read_units_read(phy_addr_isp(hw_id), input_id);
	acamera_frontend_mcfe_input_stat_read_units_write(phy_addr_isp(hw_id), input_id, tmp & 0xfffffff0); // Disable input hw2mem.
	acamera_frontend_mcfe_slot_cfg_valid_write(phy_addr_isp(hw_id), slot_id, 1);
	acamera_frontend_mcfe_input_stat_valid_write(phy_addr_isp(hw_id), input_id, 1);
}

// Apply CDMA config.
void mcfe_hwif_slot_cfg_CDMA_config(uint32_t hw_id, uint8_t slot_id, uint32_t cdma_addr, uint8_t hist_position_is_be)
{
	if (cdma_addr != (uint32_t)-1) {
		cdma_addr = ADDR_SYSPHY2ISPAS(cdma_addr);

		//unsigned short ack = acamera_frontend_mcfe_slot_cfg_no_ack_read( phy_addr_isp(hw_id) );
		//acamera_frontend_mcfe_slot_cfg_no_ack_write( phy_addr_isp(hw_id), ack | ( 1 << slot_id ) );
		acamera_frontend_mcfe_slot_cfg_base_write(phy_addr_isp(hw_id), slot_id, cdma_addr);
		acamera_frontend_mcfe_slot_cfg_size_write(phy_addr_isp(hw_id), slot_id, LEN_ADDR_ISP);
	}

	uint32_t slot_reads = CDMA_UNIT_ANTIFOG_HIST | CDMA_UNIT_METERING_AE | CDMA_UNIT_METERING_AWB | CDMA_UNIT_IRIDIX; // 0x1610
	uint32_t slot_writes = CDMA_UNIT_ISP_SETUP | CDMA_UNIT_BIST | CDMA_UNIT_GLOBAL_TM | CDMA_UNIT_METERING | CDMA_UNIT_IRIDIX_LUT | CDMA_UNIT_SINTER_RM | CDMA_UNIT_NOISE_PROFILES | CDMA_UNIT_ZONES_3A | CDMA_UNIT_GAMMA_BE | CDMA_UNIT_CA_MEMORY | CDMA_UNIT_OUT_FORMAT_LUT | CDMA_UNIT_RADIAL_SHADING_LUT | CDMA_UNIT_DEFECT_PIXEL_MEMORY | CDMA_UNIT_SHADING_MESH_MEMORY | CDMA_UNIT_IRIDIX | CDMA_UNIT_DEMOSAIC | CDMA_UNIT_SCALER_RAW | CDMA_UNIT_SCALER_RGB | CDMA_UNIT_COLOR_MATRIX | CDMA_UNIT_PF_CORRECTION | CDMA_UNIT_CNR; // 0x3FF7D000

	if (hist_position_is_be) {
		slot_reads |= CDMA_UNIT_METERING_HIST_1 | CDMA_UNIT_METERING_HIST_2 | CDMA_UNIT_METERING_HIST_3 | CDMA_UNIT_METERING_HIST_4;
		slot_writes |= CDMA_UNIT_METERING_HIST_1 | CDMA_UNIT_METERING_HIST_2 | CDMA_UNIT_METERING_HIST_3 | CDMA_UNIT_METERING_HIST_4;
		LOG(LOG_DEBUG, "[hw%d][slot%d]hist_position_is_be %d -> BE stats on slot", hw_id, slot_id, hist_position_is_be);
	}

	acamera_frontend_mcfe_slot_cfg_valid_write(phy_addr_isp(hw_id), slot_id, 0);
#ifdef ISP_J6
	acamera_frontend_mcfe_slot_cfg_read_units_write(phy_addr_isp(hw_id), slot_id, 0x00000bf1); // slot_reads Stats read from isp before slot_stop.
#else
	acamera_frontend_mcfe_slot_cfg_read_units_write(phy_addr_isp(hw_id), slot_id, 0x0000161f); // slot_reads Stats read from isp before slot_stop.
#endif

#ifdef ISP_J6
	acamera_frontend_mcfe_slot_cfg_write_units_write(phy_addr_isp(hw_id), slot_id, 0x3ffe7f71); // slot_writes Cfg written to isp after slot_start.
#else 
	acamera_frontend_mcfe_slot_cfg_write_units_write(phy_addr_isp(hw_id), slot_id, 0x3ff7500f); // slot_writes Cfg written to isp after slot_start.
#endif
	acamera_frontend_mcfe_slot_cfg_valid_write(phy_addr_isp(hw_id), slot_id, 1);
}

// Stats CDMA config.
void mcfe_hwif_slot_stat_CDMA_config(uint32_t hw_id, uint8_t input_id, uint32_t cdma_addr, uint8_t hist_position_is_be)
{
	if (cdma_addr != (uint32_t)-1) {
		uint32_t size = LEN_ADDR_ISP - (input_id * 2120);
		cdma_addr = ADDR_SYSPHY2ISPAS(cdma_addr);

		// Input stats CDMA.
		unsigned short ack = acamera_frontend_mcfe_input_stat_no_ack_read(phy_addr_isp(hw_id));
		acamera_frontend_mcfe_input_stat_no_ack_write(phy_addr_isp(hw_id), ack | (1 << input_id));
		acamera_frontend_mcfe_input_stat_base_write(phy_addr_isp(hw_id), input_id, cdma_addr);
		acamera_frontend_mcfe_input_stat_size_write(phy_addr_isp(hw_id), input_id, size);
	}

	uint32_t input_reads = 0x0;
	if (!hist_position_is_be) {
		LOG(LOG_ERR, "[hw%d][slot%d]hist_position_is_be %d -> FE stats on input", hw_id, input_id, hist_position_is_be);
		input_reads |= (1 << input_id);
	}

	acamera_frontend_mcfe_input_stat_valid_write(phy_addr_isp(hw_id), input_id, 0);
	acamera_frontend_mcfe_input_stat_read_units_write(phy_addr_isp(hw_id), input_id, input_reads);
	acamera_frontend_mcfe_input_stat_valid_write(phy_addr_isp(hw_id), input_id, 1);
}

/**
 * @brief      Returns a pointer to buffer register bank.
 *
 * @param[in]  type   Type of buffer
 * @param[in]  index  Index (range depends on type)
 *
 * @return     Pointer to #ISP_BUFFER_T or NULL if invalid parameters.
 *
 */
static ISP_BUFFER_T *mcfe_hwif_buff_get_ptr(uint32_t hw_id, const mcfe_hwif_buf_type_t bftype, const uint8_t idx)
{
	switch (bftype) {
	case MCFE_BUF_TYPE_RAW:
		if (acamera_buffers_is_index_valid(hw_id, ISP_RAW_BUFFERS(hw_id), idx))
			return acamera_buffers_get_ptr(ISP_RAW_BUFFERS(hw_id), idx);
		break;
	case MCFE_BUF_TYPE_OUT:
		if (acamera_buffers_is_index_valid(hw_id, ISP_OUT_BUFFERS(hw_id), idx))
			return acamera_buffers_get_ptr(ISP_OUT_BUFFERS(hw_id), idx);
		break;
	default:
		break;
	}

	LOG(LOG_ERR, "[hw%d]Invalid buffer type (%d) or index (%d).", hw_id, bftype, idx);
	return NULL;
}

/**
 * @brief      Configures buffer
 *
 * @param[in]  bftype         The bftype
 * @param[in]  idx            The index
 * @param[in]  data_width     The data width
 * @param[in]  flags          The flags
 * @param[in]  base_address   The base address
 * @param[in]  line_offset    The line offset
 * @param[in]  active_width   The active width
 * @param[in]  active_height  The active height
 *
 */
void mcfe_hwif_buff_config(uint32_t hw_id, const mcfe_hwif_buf_type_t bftype,
			   const uint8_t idx,
			   uint8_t data_width,
			   uint8_t flags,
			   uint32_t base_address,
			   uint32_t line_offset,
			   uint16_t active_width,
			   uint16_t active_height)
{
	ISP_BUFFER_T *ptr = mcfe_hwif_buff_get_ptr(hw_id, bftype, idx);

	if (ptr == NULL) {
		LOG(LOG_ERR, "[hw%d]No valid buffer pointer.", hw_id);
		return;
	}

	acamera_buffers_data_width_write(ptr, data_width);
	acamera_buffers_infinite_flag_write(ptr, (bool)(flags & MCFE_BUF_FLAG_INFINITE));
	acamera_buffers_msb_align_flag_write(ptr, (bool)(flags & MCFE_BUF_FLAG_MSB_ALIGN));
	acamera_buffers_clone_flag_write(ptr, (bool)(flags & MCFE_BUF_FLAG_CLONE));
	acamera_buffers_pool_flag_write(ptr, (bool)(flags & MCFE_BUF_FLAG_POOL));
	acamera_buffers_base_address_write(ptr, ADDR_SYSPHY2ISPAS(base_address));
	acamera_buffers_line_offset_write(ptr, line_offset);
	acamera_buffers_active_width_write(ptr, active_width);
	acamera_buffers_active_height_write(ptr, active_height);
}

/**
 * @brief      Sets buffer base address.
 *
 * @param[in]  bftype        Buffer type
 * @param[in]  idx           Buffer index
 * @param[in]  base_address  The base address
 *
 */
void mcfe_hwif_buff_addr_set(uint32_t hw_id, const mcfe_hwif_buf_type_t bftype, const uint8_t idx, uint32_t base_address)
{
	ISP_BUFFER_T *ptr = mcfe_hwif_buff_get_ptr(hw_id, bftype, idx);

	if (ptr) {
		acamera_buffers_base_address_write(ptr, ADDR_SYSPHY2ISPAS(base_address));
	} else {
		LOG(LOG_ERR, "[hw%d]No valid buffer pointer.", hw_id);
	}
}

/**
 * @brief      Gets buffer base address.
 *
 * @param[in]  bftype        Buffer type
 * @param[in]  idx           Buffer index
 *
 */
uint32_t mcfe_hwif_buff_addr_get(uint32_t hw_id, const mcfe_hwif_buf_type_t bftype, const uint8_t idx)
{
	ISP_BUFFER_T *ptr = mcfe_hwif_buff_get_ptr(hw_id, bftype, idx);

	if (ptr) {
		return (acamera_buffers_base_address_read(ptr));
	} else {
		LOG(LOG_ERR, "[hw%d]No valid buffer pointer.", hw_id);
		return 0;
	}
}

/**
 * @brief      Gets buffer line offset.
 *
 * @param[in]  bftype        Buffer type
 * @param[in]  idx           Buffer index
 *
 */
uint32_t mcfe_hwif_buff_line_offset_get(uint32_t hw_id, const mcfe_hwif_buf_type_t bftype, const uint8_t idx)
{
	ISP_BUFFER_T *ptr = mcfe_hwif_buff_get_ptr(hw_id, bftype, idx);

	if (ptr) {
		return (acamera_buffers_line_offset_read(ptr));
	} else {
		LOG(LOG_ERR, "[hw%d]No valid buffer pointer.", hw_id);
		return 0;
	}
}

/**
 * @brief      Enables buffer
 *
 * @param[in]  bftype  The bftype
 * @param[in]  idx     The index
 * @param[in]  onoff   True to enable, false to disable.
 *
 */
void mcfe_hwif_buff_enable(uint32_t hw_id, const mcfe_hwif_buf_type_t bftype, const uint8_t idx, uint8_t onoff)
{
	ISP_BUFFER_T *ptr = mcfe_hwif_buff_get_ptr(hw_id, bftype, idx);

	if (ptr) {
		acamera_buffers_valid_write(ptr, onoff);
	} else {
		LOG(LOG_ERR, "[hw%d]No valid buffer pointer.", hw_id);
	}
}

/**
 * @brief      Sets bufffer status
 *
 * @param[in]  bftype  The bftype
 * @param[in]  idx     The index
 * @param[in]  status  The status
 *
 */
void mcfe_hwif_buff_status_set(uint32_t hw_id, const mcfe_hwif_buf_type_t bftype, const uint8_t idx, uint8_t status)
{
	ISP_BUFFER_T *ptr = mcfe_hwif_buff_get_ptr(hw_id, bftype, idx);

	if (ptr) {
		acamera_buffers_status_write(ptr, status);
	} else {
		LOG(LOG_ERR, "[hw%d]No valid buffer pointer.", hw_id);
	}
}

/**
 * @brief      Reads buffer status
 *
 * @param[in]  bftype  The bftype
 * @param[in]  idx     The index
 *
 * @return     Buffer status
 *
 */
uint8_t mcfe_hwif_buff_status_get(uint32_t hw_id, mcfe_hwif_buf_type_t bftype, const uint8_t idx)
{
	ISP_BUFFER_T *ptr = mcfe_hwif_buff_get_ptr(hw_id, bftype, idx);

	if (ptr) {
		return acamera_buffers_status_read(ptr);
	} else {
		LOG(LOG_ERR, "[hw%d]No valid buffer pointer.", hw_id);
		return 0;
	}
}

/**
 * @brief      Reads buffer CRC
 *
 * @param[in]  bftype  The bftype
 * @param[in]  idx     The index
 *
 * @return     Buffer CRC
 *
 */
uint32_t mcfe_hwif_buff_crc_get(uint32_t hw_id, mcfe_hwif_buf_type_t bftype, const uint8_t idx)
{
	ISP_BUFFER_T *ptr = mcfe_hwif_buff_get_ptr(hw_id, bftype, idx);

	if (ptr) {
		return acamera_buffers_buffer_crc_read(ptr);
	} else {
		LOG(LOG_ERR, "[hw%d]No valid buffer pointer.", hw_id);
		return 0;
	}
}
