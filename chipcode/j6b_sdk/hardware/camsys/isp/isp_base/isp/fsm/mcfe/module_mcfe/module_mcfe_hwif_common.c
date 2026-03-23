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

#include "module_mcfe_common.h"
#include "module_mcfe_hwif.h"

#include "acamera_frontend_config.h"
#include "acamera_isp_config.h"

#include "system_timer.h" // system_timer_usleep
#include "isp.h"

unsigned char MODULE_MCFE_HWIF_VIDEOINPUT_MODE_SAFE_STOP = ACAMERA_FRONTEND_INPUT_PORT_1_MODE_REQUEST_SAFE_STOP;
unsigned char MODULE_MCFE_HWIF_VIDEOINPUT_MODE_URGENT_STOP = ACAMERA_FRONTEND_INPUT_PORT_1_MODE_REQUEST_URGENT_STOP;
unsigned char MODULE_MCFE_HWIF_VIDEOINPUT_MODE_SAFE_START = ACAMERA_FRONTEND_INPUT_PORT_1_MODE_REQUEST_SAFE_START;

void mcfe_hwif_mcfe_output_hblank_write(uint32_t hw_id, uint16_t isp_hblank)
{
	acamera_frontend_mcfe_output_hblank_write(phy_addr_isp(hw_id), isp_hblank);
}

inline void mcfe_hwif_input_wrbuf_set(uint32_t hw_id, uint8_t input, uint8_t wrbuf_first, uint8_t wrbuf_second)
{
	acamera_frontend_mcfe_input_write_buffer1_write(phy_addr_isp(hw_id), input, wrbuf_first);
	LOG(LOG_DEBUG, "Input cfg read 1st %x", acamera_frontend_mcfe_input_write_buffer1_read(phy_addr_isp(hw_id), input));
	acamera_frontend_mcfe_input_write_buffer2_write(phy_addr_isp(hw_id), input, wrbuf_second);
	LOG(LOG_DEBUG, "Input cfg read 2nd %x", acamera_frontend_mcfe_input_write_buffer2_read(phy_addr_isp(hw_id), input));
}

inline void mcfe_hwif_slot_input_config(uint32_t hw_id, uint8_t tslot, uint8_t *input, uint8_t num_of_inputs)
{
	uint8_t i;

	for (i = 0; i < MODULE_MCFE_INPUT_PORT_MAX; i++) {
		if (i < num_of_inputs) {
			acamera_frontend_mcfe_slot_inputs_write(phy_addr_isp(hw_id), tslot, i, input[i]);
		} else {
			acamera_frontend_mcfe_slot_inputs_write(phy_addr_isp(hw_id), tslot, i, 0xFF);
		}
	}
}

void mcfe_hwif_slot_inputs_config(uint32_t hw_id, uint8_t tslot, uint8_t num_of_inputs, uint8_t *inputs)
{
	uint8_t i;

	for (i = 0; i < MODULE_MCFE_INPUT_PORT_MAX; i++) {
		if (i < num_of_inputs) {
			acamera_frontend_mcfe_slot_inputs_write(phy_addr_isp(hw_id), tslot, i, inputs[i]);
		} else {
			acamera_frontend_mcfe_slot_inputs_write(phy_addr_isp(hw_id), tslot, i, 0xFF);
		}
	}
}

void mcfe_hwif_slot_output_config(uint32_t hw_id, uint8_t tslot, mcfe_hwif_slot_out_buf_cfg_t *out_buf_cfg)
{
	uint8_t i;
	for (i = 0; i < MODULE_MCFE_INPUT_PORT_MAX; i++) {
		if (i < out_buf_cfg->slot_output_num && (i < ISP_MCFE_HWIF_MAX_OUTPUTS)) {
			acamera_frontend_mcfe_slot_outputs_buffer1_write(phy_addr_isp(hw_id),
									 tslot,
									 out_buf_cfg->slot_output_buffers[i] - 1,
									 out_buf_cfg->first[i]);

			acamera_frontend_mcfe_slot_outputs_buffer2_write(phy_addr_isp(hw_id),
									 tslot,
									 out_buf_cfg->slot_output_buffers[i] - 1,
									 out_buf_cfg->second[i]);
		} else {
			acamera_frontend_mcfe_slot_outputs_buffer1_write(phy_addr_isp(hw_id),
									 tslot,
									 i,
									 0xFF);

			acamera_frontend_mcfe_slot_outputs_buffer2_write(phy_addr_isp(hw_id),
									 tslot,
									 i,
									 0xFF);
		}
	}
}

void mcfe_hwif_input_cdma_init(uint32_t hw_id)
{
	int i;
	for (i = 0; i < MODULE_MCFE_INPUT_PORT_MAX; i++) {
		// Reset CDMA configuration.
		acamera_frontend_mcfe_input_stat_valid_write(phy_addr_isp(hw_id), i, 0);
		acamera_frontend_mcfe_input_stat_base_write(phy_addr_isp(hw_id), i, 0);
		acamera_frontend_mcfe_input_stat_size_write(phy_addr_isp(hw_id), i, 0);
		acamera_frontend_mcfe_input_stat_read_units_write(phy_addr_isp(hw_id), i, 0);
	}
}

inline void mcfe_hwif_set_slot_mode(uint32_t hw_id, uint8_t tslot, uint8_t mode)
{
#if (ISP_RTL_VERSION_R >= 1) //TODO: Figure out the behaviour for R2, for now assume same as R1
	// Cancelling slot
	if (mode == ACAMERA_FRONTEND_MCFE_SLOT_MODE_INACTIVE) {
		acamera_frontend_mcfe_slot_mode_write(phy_addr_isp(hw_id), tslot, ACAMERA_FRONTEND_MCFE_SLOT_MODE_CANCEL_AND_CLEAR_ERRORS);

		// Model only updates register space when process() is called.
		// There will be no immediate reaction on slot cancel request in this case
#if !MODEL_MODULE
		// Wait until slot gets cancelled
		int iterations = 0;
		while (iterations < 100) {
			if (acamera_frontend_mcfe_slot_status_read(phy_addr_isp(hw_id), tslot) == ACAMERA_FRONTEND_MCFE_SLOT_STATUS_IDLE) {
				LOG(LOG_INFO, "[hw%d]Slot %d was cancelled after %d ms. slot_statue = %d", hw_id, tslot, iterations, acamera_frontend_mcfe_slot_status_read(phy_addr_isp(hw_id), tslot));
				break;
			}
			if (acamera_frontend_mcfe_slot_status_read(phy_addr_isp(hw_id), tslot) == ACAMERA_FRONTEND_MCFE_SLOT_STATUS_PASSING_DATA_THROUGH) {
				acamera_frontend_mcfe_slot_mode_write(phy_addr_isp(hw_id), tslot, ACAMERA_FRONTEND_MCFE_SLOT_MODE_INACTIVE);
			}
			system_timer_usleep(1000);
			iterations++;
		}

		if (iterations >= 100) {
			LOG(LOG_WARNING, "[hw%d]Failed to cancel the slot %d after %d ms.", hw_id, tslot, iterations);
		}
#endif
	}
#endif

	// Set slot mode
	acamera_frontend_mcfe_slot_mode_write(phy_addr_isp(hw_id), tslot, mode);
}

inline void mcfe_hwif_slot_trigger(uint32_t hw_id, uint8_t slot_id, int reset)
{
	if (reset)
		acamera_frontend_mcfe_start_slot_write(phy_addr_isp(hw_id), ISP_MCFE_START_SLOT_IDLE);
#if KERNEL_MODULE
	wmb();
#endif
	acamera_frontend_mcfe_start_slot_write(phy_addr_isp(hw_id), slot_id);
#if KERNEL_MODULE
	wmb();
#endif
}

uint8_t mcfe_hwif_slot_is_idle(uint32_t hw_id, uint8_t slot_id)
{
	uint8_t status = acamera_frontend_mcfe_slot_status_read(phy_addr_isp(hw_id), slot_id);
	return status == ACAMERA_FRONTEND_MCFE_SLOT_STATUS_IDLE;
}

inline uint8_t mcfe_hwif_scheduler_mode_read(uint32_t hw_id)
{
	return acamera_frontend_mcfe_scheduler_mode_read(phy_addr_isp(hw_id));
}
inline void mcfe_hwif_scheduler_mode_write(uint32_t hw_id, uint8_t mode)
{
	acamera_frontend_mcfe_scheduler_mode_write(phy_addr_isp(hw_id), mode);
}

inline int module_mcfe_check_scheduler_status(uint32_t hw_id, uint32_t exp_val, uint32_t iteration, uint32_t time_us)
{
	int rc = MCFE_ERR_GENERAL;
	int read_val;

	while (iteration) {
		read_val = mcfe_hwif_scheduler_mode_read(hw_id);
		if (read_val == exp_val) {
			rc = MCFE_ERR_NONE;
			break;
		}
		system_timer_usleep(time_us);
		iteration--;
	}

	return rc;
}

/* Video input wrapper */
/********************************************************************************
 * Type definition
 *******************************************************************************/
// Writer function wrapper
typedef struct _mcfe_input_port_wrapper_write {
	// Input port
	void (*input_port_preset)(uint32_t, uint8_t);
	void (*input_port_aclg_window2)(uint32_t, uint8_t);
	void (*input_port_fieldg_window2)(uint32_t, uint8_t);
	void (*input_port_hc_start0)(uint32_t, uint16_t);
	void (*input_port_hc_size0)(uint32_t, uint16_t);
	void (*input_port_hc_start1)(uint32_t, uint16_t);
	void (*input_port_hc_size1)(uint32_t, uint16_t);
	void (*input_port_vc_start)(uint32_t, uint16_t);
	void (*input_port_vc_size)(uint32_t, uint16_t);
	void (*input_port_mode_request)(uint32_t, uint8_t);

	// Stream crossbar
	void (*stream_xbar_stream_select)(uint32_t, uint8_t);
	void (*stream_xbar_stream_source)(uint32_t, uint8_t);
	void (*stream_xbar_stream_id)(uint32_t, uint8_t);
} mcfe_input_port_wrapper_write;

// Read function wrapper
typedef struct _mcfe_input_port_wrapper_read {
	uint8_t (*input_port_mode_status_read)(uint32_t base);
} mcfe_input_port_wrapper_read;

#define INPUT_WRAPP(INPUT_IDX, IO)                                                                             \
	{                                                                                                      \
		.input_port_preset = acamera_frontend_input_port_##INPUT_IDX##_preset_##IO,                    \
		.input_port_aclg_window2 = acamera_frontend_input_port_##INPUT_IDX##_aclg_window2_##IO,        \
		.input_port_fieldg_window2 = acamera_frontend_input_port_##INPUT_IDX##_fieldg_window2_##IO,    \
		.input_port_hc_start0 = acamera_frontend_input_port_##INPUT_IDX##_hc_start0_##IO,              \
		.input_port_hc_size0 = acamera_frontend_input_port_##INPUT_IDX##_hc_size0_##IO,                \
		.input_port_hc_start1 = acamera_frontend_input_port_##INPUT_IDX##_hc_start1_##IO,              \
		.input_port_hc_size1 = acamera_frontend_input_port_##INPUT_IDX##_hc_size1_##IO,                \
		.input_port_vc_start = acamera_frontend_input_port_##INPUT_IDX##_vc_start_##IO,                \
		.input_port_vc_size = acamera_frontend_input_port_##INPUT_IDX##_vc_size_##IO,                  \
		.input_port_mode_request = acamera_frontend_input_port_##INPUT_IDX##_mode_request_##IO,        \
		.stream_xbar_stream_select = acamera_frontend_stream_crossbar_stream##INPUT_IDX##_select_##IO, \
		.stream_xbar_stream_source = acamera_frontend_stream_crossbar_stream##INPUT_IDX##_source_##IO, \
		.stream_xbar_stream_id = acamera_frontend_stream_crossbar_stream##INPUT_IDX##_id_##IO          \
	}

#define INPUT_READ_WRAPP(INPUT_IDX, IO)                                                                    \
	{                                                                                                  \
		.input_port_mode_status_read = acamera_frontend_input_port_##INPUT_IDX##_mode_status_##IO, \
	}
static const mcfe_input_port_wrapper_read mcfe_input_port_reg_read[] = {
	INPUT_READ_WRAPP(1, read),
	INPUT_READ_WRAPP(2, read),
	INPUT_READ_WRAPP(3, read),
	INPUT_READ_WRAPP(4, read),
};

static const mcfe_input_port_wrapper_write mcfe_input_port_reg_write[] = {
	INPUT_WRAPP(1, write),
	INPUT_WRAPP(2, write),
	INPUT_WRAPP(3, write),
	INPUT_WRAPP(4, write),
};

void mcfe_hwif_input_port_config(uint32_t hw_id, uint8_t input, uint8_t aclg_window2, uint16_t hc_start0, uint16_t hc_size0, uint16_t hc_start1, uint16_t hc_size1, uint16_t vc_start, uint16_t vc_size, uint8_t stream_select, uint8_t xbar_id)
{
	mcfe_input_port_reg_write[input].input_port_preset(phy_addr_isp(hw_id), 0x6 /* Default mode: 15 */);
	mcfe_input_port_reg_write[input].input_port_aclg_window2(phy_addr_isp(hw_id), aclg_window2);
	mcfe_input_port_reg_write[input].input_port_fieldg_window2(phy_addr_isp(hw_id), aclg_window2);
	mcfe_input_port_reg_write[input].input_port_hc_start0(phy_addr_isp(hw_id), hc_start0);
	mcfe_input_port_reg_write[input].input_port_hc_size0(phy_addr_isp(hw_id), hc_size0);
	mcfe_input_port_reg_write[input].input_port_hc_start1(phy_addr_isp(hw_id), hc_start1);
	mcfe_input_port_reg_write[input].input_port_hc_size1(phy_addr_isp(hw_id), hc_size1);
	mcfe_input_port_reg_write[input].input_port_vc_start(phy_addr_isp(hw_id), vc_start);
	mcfe_input_port_reg_write[input].input_port_vc_size(phy_addr_isp(hw_id), vc_size);

	mcfe_input_port_reg_write[input].stream_xbar_stream_select(phy_addr_isp(hw_id), stream_select);
	mcfe_input_port_reg_write[input].stream_xbar_stream_source(phy_addr_isp(hw_id), xbar_id);
	mcfe_input_port_reg_write[input].stream_xbar_stream_id(phy_addr_isp(hw_id), 0);
}

void mcfe_hwif_input_port_crop(uint32_t hw_id, uint8_t input, uint16_t hc_start0, uint16_t hc_size0, uint16_t hc_start1, uint16_t hc_size1, uint16_t vc_start, uint16_t vc_size)
{
	mcfe_input_port_reg_write[input].input_port_hc_start0(phy_addr_isp(hw_id), hc_start0);
	mcfe_input_port_reg_write[input].input_port_hc_size0(phy_addr_isp(hw_id), hc_size0);
	mcfe_input_port_reg_write[input].input_port_hc_start1(phy_addr_isp(hw_id), hc_start1);
	mcfe_input_port_reg_write[input].input_port_hc_size1(phy_addr_isp(hw_id), hc_size1);
	mcfe_input_port_reg_write[input].input_port_vc_start(phy_addr_isp(hw_id), vc_start);
	mcfe_input_port_reg_write[input].input_port_vc_size(phy_addr_isp(hw_id), vc_size);
}

void mcfe_hwif_input_port_set_mode(uint32_t hw_id, uint8_t input, uint8_t mode)
{
	mcfe_input_port_reg_write[input].input_port_mode_request(phy_addr_isp(hw_id), mode);
}

uint8_t mcfe_hwif_input_port_get_status(uint32_t hw_id, uint8_t input)
{
	return mcfe_input_port_reg_read[input].input_port_mode_status_read(phy_addr_isp(hw_id));
}

void mcfe_hwif_input_fifos_config_init(uint32_t hw_id)
{
	acamera_frontend_mcfe_fifo1_low_watermark_write( phy_addr_isp(hw_id), ACAMERA_FRONTEND_MCFE_FIFO1_LOW_WATERMARK_DEFAULT );
	acamera_frontend_mcfe_fifo1_high_watermark_write( phy_addr_isp(hw_id), ACAMERA_FRONTEND_MCFE_FIFO1_HIGH_WATERMARK_DEFAULT );
	acamera_frontend_mcfe_fifo2_low_watermark_write( phy_addr_isp(hw_id), ACAMERA_FRONTEND_MCFE_FIFO2_LOW_WATERMARK_DEFAULT );
	acamera_frontend_mcfe_fifo2_high_watermark_write( phy_addr_isp(hw_id), ACAMERA_FRONTEND_MCFE_FIFO2_HIGH_WATERMARK_DEFAULT );
	acamera_frontend_mcfe_fifo3_low_watermark_write( phy_addr_isp(hw_id), ACAMERA_FRONTEND_MCFE_FIFO3_LOW_WATERMARK_DEFAULT );
	acamera_frontend_mcfe_fifo3_high_watermark_write( phy_addr_isp(hw_id), ACAMERA_FRONTEND_MCFE_FIFO3_HIGH_WATERMARK_DEFAULT );
	acamera_frontend_mcfe_fifo4_low_watermark_write( phy_addr_isp(hw_id), ACAMERA_FRONTEND_MCFE_FIFO4_LOW_WATERMARK_DEFAULT );
	acamera_frontend_mcfe_fifo4_high_watermark_write( phy_addr_isp(hw_id), ACAMERA_FRONTEND_MCFE_FIFO4_HIGH_WATERMARK_DEFAULT );
}

void mcfe_hwif_input_fifo_config_init(uint32_t hw_id, uint8_t input)
{
	switch (input) {
	case 0:
		acamera_frontend_mcfe_fifo1_low_watermark_write( phy_addr_isp(hw_id), ACAMERA_FRONTEND_MCFE_FIFO1_LOW_WATERMARK_DEFAULT );
		acamera_frontend_mcfe_fifo1_high_watermark_write( phy_addr_isp(hw_id), ACAMERA_FRONTEND_MCFE_FIFO1_HIGH_WATERMARK_DEFAULT );
		break;
	case 1:
		acamera_frontend_mcfe_fifo2_low_watermark_write( phy_addr_isp(hw_id), ACAMERA_FRONTEND_MCFE_FIFO2_LOW_WATERMARK_DEFAULT );
		acamera_frontend_mcfe_fifo2_high_watermark_write( phy_addr_isp(hw_id), ACAMERA_FRONTEND_MCFE_FIFO2_HIGH_WATERMARK_DEFAULT );
		break;
	case 2:
		acamera_frontend_mcfe_fifo3_low_watermark_write( phy_addr_isp(hw_id), ACAMERA_FRONTEND_MCFE_FIFO3_LOW_WATERMARK_DEFAULT );
		acamera_frontend_mcfe_fifo3_high_watermark_write( phy_addr_isp(hw_id), ACAMERA_FRONTEND_MCFE_FIFO3_HIGH_WATERMARK_DEFAULT );
		break;
	case 3:
		acamera_frontend_mcfe_fifo4_low_watermark_write( phy_addr_isp(hw_id), ACAMERA_FRONTEND_MCFE_FIFO4_LOW_WATERMARK_DEFAULT );
		acamera_frontend_mcfe_fifo4_high_watermark_write( phy_addr_isp(hw_id), ACAMERA_FRONTEND_MCFE_FIFO4_HIGH_WATERMARK_DEFAULT );
		break;
	}
}

void mcfe_hwif_input_fifo_config(uint32_t hw_id, uint8_t input, uint16_t data_width, uint16_t width)
{
	uint16_t fifo_low_watermark;

	fifo_low_watermark = width * data_width / 64;
	if (RAW_WIDTH_20 == data_width || RAW_WIDTH_24 == data_width) {
		fifo_low_watermark = 0x1e0;
	}

	switch (input) {
	case 0:
		acamera_frontend_mcfe_fifo1_low_watermark_write(phy_addr_isp(hw_id), fifo_low_watermark);
		break;
	case 1:
		acamera_frontend_mcfe_fifo2_low_watermark_write(phy_addr_isp(hw_id), fifo_low_watermark);
		break;
	case 2:
		acamera_frontend_mcfe_fifo3_low_watermark_write(phy_addr_isp(hw_id), fifo_low_watermark);
		break;
	case 3:
		acamera_frontend_mcfe_fifo4_low_watermark_write(phy_addr_isp(hw_id), fifo_low_watermark);
		break;
	}
}

void mcfe_hwif_input_hist_config(uint32_t hw_id, uint8_t input, uint16_t rggb_start, uint8_t cfa_pattern)
{
	uint32_t cfg_offset;
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr;

	acamera_isp_ctx_ptr = (acamera_isp_ctx_ptr_t)get_ctx_ptr(hw_id, (int32_t)input);
	if (NULL == acamera_isp_ctx_ptr) {
		LOG(LOG_ERR, "[hw%d][slot%d]acamera_isp_ctx_ptr is null ", hw_id, input);
		return ;
	}
	cfg_offset = ( ISP_HISTOGRAM_POSITION_IS_BE ) ? acamera_isp_ctx_ptr->settings.isp_base : phy_addr_isp(hw_id);

	switch (input) {
	case 0:
		acamera_isp_metering_hist_1_rggb_start_write(cfg_offset, rggb_start);
#ifdef ACAMERA_ISP_METERING_HIST_1_CFA_PATTERN_DEFAULT
		acamera_isp_metering_hist_1_cfa_pattern_write(cfg_offset, cfa_pattern);
#endif
		break;
	case 1:
		acamera_isp_metering_hist_2_rggb_start_write(cfg_offset, rggb_start);
#ifdef ACAMERA_ISP_METERING_HIST_2_CFA_PATTERN_DEFAULT
		acamera_isp_metering_hist_2_cfa_pattern_write(cfg_offset, cfa_pattern);
#endif
		break;
	case 2:
		acamera_isp_metering_hist_3_rggb_start_write(cfg_offset, rggb_start);
#ifdef ACAMERA_ISP_METERING_HIST_3_CFA_PATTERN_DEFAULT
		acamera_isp_metering_hist_3_cfa_pattern_write(cfg_offset, cfa_pattern);
#endif
		break;
	case 3:
		acamera_isp_metering_hist_4_rggb_start_write(cfg_offset, rggb_start);
#ifdef ACAMERA_ISP_METERING_HIST_4_CFA_PATTERN_DEFAULT
		acamera_isp_metering_hist_4_cfa_pattern_write(cfg_offset, cfa_pattern);
#endif
		break;
	}
}
/* Input wrapper END */

void isp_hwif_top_config(uint32_t cdma_addr, uint16_t width, uint16_t height, uint16_t rggb_start, uint8_t cfa_pattern)
{
	LOG(LOG_INFO, "isp_hwif_top_config %#x", cdma_addr);
	acamera_isp_top_rggb_start_write(cdma_addr, rggb_start);
	acamera_isp_top_active_width_write(cdma_addr, width);
	acamera_isp_top_active_height_write(cdma_addr, height);

#ifdef ACAMERA_ISP_TOP_CFA_PATTERN_DEFAULT
	acamera_isp_top_cfa_pattern_write(cdma_addr, cfa_pattern);
#endif
}

uint32_t isp_hwif_get_frame_counter(uint32_t hw_id)
{
	return acamera_frontend_frame_counter_isp_demosaic_frame_count_read(phy_addr_isp(hw_id));
}
