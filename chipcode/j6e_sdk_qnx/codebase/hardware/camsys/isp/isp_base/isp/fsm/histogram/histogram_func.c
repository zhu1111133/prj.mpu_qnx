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

#include "system_stdlib.h"
#include "acamera_frontend_config.h"
#include "acamera_histogram_mem_config.h"
#include "acamera_isp_ctx.h"
#include "acamera_logger.h"
#include "ae_update_histogram.h"
#include "af_update_histogram.h"
#include "bitop.h"
#include "util_crc16.h" //fast ccitt
#include "ae_statistics.h"
#include "acamera.h"
#include "isp_drv.h"
#include "isp_frameid.h"

#ifdef ISP_STL
#include "aid_helper.h"
#endif

#if defined(ISP_HAS_SBUF_FSM)
#include "sbuf.h"
#endif

#if STATISTICS_BUFFER_DATA_LOCALLY
/** Local buffer for histogram data, For certain systems this can improve
 * performance as it saves us from having to read memory twice. Once for
 * checksum, second for processing. */
static uint32_t l_histogram_set_buffer[ISP_IP_MAX][HISTOGRAM_BUFFER_WRODS] = { 0 };
#endif

static int get_mem_hist_id(histogram_fsm_const_ptr_t p_fsm)
{
	if (ISP_HISTOGRAM_POSITION_IS_BE) {
		return 0;
	} else {
#if defined(ISP_HAS_MCFE_FSM)
		return module_mcfe_get_input_for_slot_id(p_fsm->p_fsmgr->acamera_isp_ctx_ptr->hw_id, ACAMERA_FSM2ICTX_PTR(p_fsm)->slot_id);
#else
		return ACAMERA_FSM2ICTX_PTR(p_fsm)->slot_id;
#endif /* ISP_HAS_MCFE_FSM */
	}
}

static uint32_t histogram_read(histogram_fsm_const_ptr_t p_fsm, const size_t index, const uint16_t histmem_offset)
{
	const uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
#if STATISTICS_BUFFER_DATA_LOCALLY
	(void)histmem_offset; // On a locally buffered version just ignore the offset.
	(void)p_fsm; // Ditto.
	return l_histogram_set_buffer[hw_id][index];
#else
	return system_isp_read_32(
		ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base +
		ACAMERA_HISTOGRAM_MEM_BASE_ADDR +
		histmem_offset +
		(index << 2));
#endif
}

static uint16_t histogram_get_crc(histogram_fsm_const_ptr_t p_fsm, const uint16_t histmem_offset)
{
	uint16_t crc16 = 0xffff;
	size_t i;
	/* We do not include the CRC in the crc calculation. */
	for (i = 0; i < (HISTOGRAM_BUFFER_WRODS - 1); ++i) {
		const uint32_t data = histogram_read(p_fsm, i, histmem_offset);
		crc16 = acrc_ccitt_byte(crc16, BF_GET(data, 24, 8));
		crc16 = acrc_ccitt_byte(crc16, BF_GET(data, 16, 8));
		crc16 = acrc_ccitt_byte(crc16, BF_GET(data, 8, 8));
		crc16 = acrc_ccitt_byte(crc16, BF_GET(data, 0, 8));
	}

	return crc16;
}

static uint8_t histogram_is_crc_valid(histogram_fsm_const_ptr_t p_fsm, const uint16_t histmem_offset)
{
	const uint32_t crc16 = histogram_get_crc(p_fsm, histmem_offset);
	/* The last entry in in a histogram set is the crc. */
	const uint32_t crc_hw = histogram_read(p_fsm, HISTOGRAM_BUFFER_WRODS - 1, histmem_offset);
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);

	if (crc16 != crc_hw) {
		LOG(LOG_ERR, "[hw%d][slot%d] histogram CRC mismatch 0x%x expected, 0x%x calculated",
		    hw_id,
		    slot_id,
		    crc_hw,
		    crc16);
		return 0;
	}

	return 1;
}

static uint32_t histogram_decode_bin(const uint16_t bin)
{
	const size_t shift = BF_GET(bin, 12, 4);
	const uint32_t data = BF_GET(bin, 0, 12);
	return shift ? (data | 0x1000) << (shift - 1) : data;
}

static void ae_read_full_histogram_data(histogram_fsm_ptr_t p_fsm, const uint16_t histmem_offset)
{
	size_t i;
	uint32_t sum = 0;
	const uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);
	LOG(LOG_INFO, "[hw%d][slot%d]Read ae stat from [ base %pK / histmem_offset 0x%x ]", hw_id, slot_id,
	    ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.virt_isp_base, histmem_offset);
	void *isp_virt_base = ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.virt_isp_base;

#if STATISTICS_BUFFER_DATA_LOCALLY
	system_isp_mem_read((void *)l_histogram_set_buffer[hw_id],
			    isp_virt_base +
				    ACAMERA_HISTOGRAM_MEM_BASE_ADDR +
				    histmem_offset,
			    HISTOGRAM_BUFFER_WRODS,
			    sizeof(uint32_t));

	if (p_fsm->p_fsmgr->acamera_isp_ctx_ptr->mcbe_fusa_occured == HB_FALSE)
		ae_put_stat(hw_id, (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->slot_id, l_histogram_set_buffer[hw_id]);
	else
		LOG(LOG_WARNING, "[hw%d][slot%d]ae statistics is drop for fusa occur", hw_id, slot_id);
#endif /* STATISTICS_BUFFER_DATA_LOCALLY */

	p_fsm->ae_hist_ready_mask = 0;

	if (histogram_is_crc_valid(p_fsm, histmem_offset) &&
	    (p_fsm->p_fsmgr->acamera_isp_ctx_ptr->mcbe_fusa_occured == HB_FALSE)) {
		for (i = 0; i < ISP_METERING_HISTOGRAM_SIZE_BINS; i += 2) {
			/*Layout in 32 bit registers: */
			/* |31      bin 1         16 | 15       bin 0        0|*/
			/* |31      bin 3         16 | 15       bin 2        0|*/
			const uint32_t data = histogram_read(p_fsm, i >> 1, histmem_offset);
			p_fsm->ae_fullhist[i + 0] = histogram_decode_bin(BF_GET(data, 0, 16));
			p_fsm->ae_fullhist[i + 1] = histogram_decode_bin(BF_GET(data, 16, 16));
			sum += p_fsm->ae_fullhist[i];
			sum += p_fsm->ae_fullhist[i + 1];
		}

		// Pipeline with proper histogram dgain compensation should not call function below.
		ae_histogram_dgain_compensation(p_fsm);

		p_fsm->ae_fullhist_sum = sum;
		p_fsm->ae_hist_ready_mask |= BIT(0);

#if defined(ISP_HAS_SBUF_FSM) // Send data to user-space.
		sbuf_ae_t *p_sbuf_ae;
		struct sbuf_item sbuf;

		system_memset(&sbuf, 0, sizeof(sbuf));
		sbuf.buf_type = SBUF_TYPE_AE;
		sbuf.buf_status = SBUF_STATUS_DATA_EMPTY;

		if (sbuf_get_item(hw_id, slot_id, &sbuf)) {
			LOG(LOG_ERR, "[hw%d][slot%d]Error: Failed to get sbuf, return.", hw_id, slot_id);
			return;
		}

		p_sbuf_ae = (sbuf_ae_t *)sbuf.buf_base;
		LOG(LOG_DEBUG, "[hw%d][slot%d]Get sbuf ok, idx: %u, status: %u, addr: %pK.", hw_id, slot_id, sbuf.buf_idx, sbuf.buf_status, sbuf.buf_base);

		/* NOTE: the size should match. */
		isp_get_stats_done_timestamps(hw_id, slot_id, &p_sbuf_ae->timestamps, &p_sbuf_ae->frameid);
		system_memcpy( p_sbuf_ae->stats_data, &p_fsm->ae_fullhist[0], sizeof( p_sbuf_ae->stats_data ) );
		p_sbuf_ae->histogram_sum = sum;
		LOG(LOG_DEBUG, "[hw%d][slot%d]histsum: histogram_sum: %u.", hw_id, slot_id, p_sbuf_ae->histogram_sum);

		/* Read done, set the buffer back for future using. */
		sbuf.buf_status = SBUF_STATUS_DATA_DONE;

		if (sbuf_set_item(hw_id, slot_id, &sbuf)) {
			LOG(LOG_ERR, "[hw%d][slot%d]Error: Failed to set sbuf, return.", hw_id, slot_id);
			return;
		}
		LOG(LOG_DEBUG, "[hw%d][slot%d]Set sbuf ok, idx: %u, status: %u, addr: %pK.", hw_id, slot_id, sbuf.buf_idx, sbuf.buf_status, sbuf.buf_base);
#endif // defined(ISP_HAS_SBUF_FSM)
	}
}

static void antifog_read_full_histogram_data( histogram_fsm_ptr_t p_fsm, const uint16_t histmem_offset )
{
	size_t i;
	uint32_t sum = 0;
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;

	LOG( LOG_DEBUG, "Read antifog stat ctx %d from [ base 0x%x / histmem_offset 0x%x ]",
	(int)ACAMERA_FSM2ICTX_PTR( p_fsm )->slot_id, (int)ACAMERA_FSM2ICTX_PTR( p_fsm )->settings.isp_base, histmem_offset );

#if STATISTICS_BUFFER_DATA_LOCALLY
	system_isp_mem_read( l_histogram_set_buffer[hw_id],
			ACAMERA_FSM2ICTX_PTR( p_fsm )->settings.virt_isp_base +
			ACAMERA_HISTOGRAM_MEM_BASE_ADDR +
			histmem_offset,
			HISTOGRAM_BUFFER_WRODS,
			sizeof( uint32_t ) );
#endif /* STATISTICS_BUFFER_DATA_LOCALLY */

	p_fsm->antifog_hist_ready_mask = 0;

	if ( histogram_is_crc_valid( p_fsm, histmem_offset ) ) {
		for ( i = 0; i < ISP_METERING_HISTOGRAM_SIZE_BINS; i += 2 ) {
			/*Layout in 32 bit registers: */
			/* |31      bin 1         16 | 15       bin 0        0|*/
			/* |31      bin 3         16 | 15       bin 2        0|*/
			const uint32_t data = histogram_read( p_fsm, i >> 1, histmem_offset );
			p_fsm->antifog_fullhist[i + 0] = histogram_decode_bin( BF_GET( data, 0, 16 ) );
			p_fsm->antifog_fullhist[i + 1] = histogram_decode_bin( BF_GET( data, 16, 16 ) );
			sum += p_fsm->antifog_fullhist[i];
			sum += p_fsm->antifog_fullhist[i + 1];
		}

		// Calculate histogram median
		uint32_t median = 0;
		uint32_t chist = 0;
		for ( i = 0; i < ISP_METERING_HISTOGRAM_SIZE_BINS; i++ ) {
			chist += p_fsm->antifog_fullhist[i];
			if ( ( sum >> 1 ) <= chist ) {
				median = i;
				break;
			}
		}

		p_fsm->antifog_fullhist_sum = sum;
		p_fsm->antifog_fullhist_median = median;
		p_fsm->antifog_hist_ready_mask |= BIT( 0 );

#if defined( ISP_HAS_SBUF_FSM ) // Send data to user-space.
		sbuf_antifog_t *p_sbuf_antifog;
		struct sbuf_item sbuf;
		uint32_t slot_id = ACAMERA_FSM_GET_FW_ID( p_fsm );

		system_memset( &sbuf, 0, sizeof( sbuf ) );
		sbuf.buf_type = SBUF_TYPE_ANTIFOG;
		sbuf.buf_status = SBUF_STATUS_DATA_EMPTY;

		if ( sbuf_get_item(hw_id, slot_id, &sbuf ) ) {
			LOG( LOG_ERR, "Error: Failed to get sbuf, return." );
			return;
		}

		p_sbuf_antifog = (sbuf_antifog_t *)sbuf.buf_base;
		LOG( LOG_DEBUG, "Get sbuf ok, idx: %u, status: %u, addr: %pK.", sbuf.buf_idx, sbuf.buf_status, sbuf.buf_base );

		/* NOTE: the size should match. */
#if defined( ISP_HAS_GAMMA_FSM ) || defined( ISP_HAS_GAMMA_MANUAL_FSM )
		system_memcpy( p_sbuf_antifog->stats_data, &p_fsm->antifog_fullhist[0], sizeof( p_sbuf_antifog->stats_data ) );
#endif
		p_sbuf_antifog->histogram_sum = sum;
		p_sbuf_antifog->histogram_median = median;
		isp_get_stats_done_timestamps(hw_id, slot_id, &p_sbuf_antifog->timestamps, &p_sbuf_antifog->frameid);
		LOG( LOG_DEBUG, "antifog his, histogram_sum: %u, histogram_median: %u", p_sbuf_antifog->histogram_sum, p_sbuf_antifog->histogram_median );

		/* Read done, set the buffer back for future using. */
		sbuf.buf_status = SBUF_STATUS_DATA_DONE;

		if ( sbuf_set_item(hw_id, slot_id, &sbuf ) ) {
			LOG( LOG_ERR, "Error: Failed to set sbuf, return." );
			return;
		}
		LOG( LOG_DEBUG, "Set sbuf ok, idx: %u, status: %u, addr: %pK.", sbuf.buf_idx, sbuf.buf_status, sbuf.buf_base );
#endif // defined(ISP_HAS_SBUF_FSM)
	}
}

void histogram_init( histogram_fsm_ptr_t p_fsm )
{
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;

	LOG(LOG_INFO, "[hw%d][slot%d]Ctx E", hw_id, slot_id);
	p_fsm->repeat_irq_mask = BIT( ACAMERA_IRQ_AE_STATS ) | BIT( ACAMERA_IRQ_ANTIFOG_STATS );
	p_fsm->ae_hist_is_on_sqrt = (ISP_HISTOGRAM_POSITION_IS_BE && (ISP_HISTOGRAM_BE_POSITION == AE_HISTOGRAM_TAP_AFTER_DECOMPANDER));
	histogram_request_interrupt(p_fsm, p_fsm->repeat_irq_mask);

	const uint32_t isp_base = ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base;

	/* By default, start every 3rd pixel in horizontal. */
	acamera_isp_metering_hist_1_skip_x_write(isp_base, 1);
	acamera_isp_metering_hist_2_skip_x_write(isp_base, 1);
	acamera_isp_metering_hist_3_skip_x_write(isp_base, 1);
	acamera_isp_metering_hist_4_skip_x_write(isp_base, 1);

	/* By default, start on the first row in vertical. */
	acamera_isp_metering_hist_1_skip_y_write(isp_base, 0);
	acamera_isp_metering_hist_2_skip_y_write(isp_base, 0);
	acamera_isp_metering_hist_3_skip_y_write(isp_base, 0);
	acamera_isp_metering_hist_4_skip_y_write(isp_base, 0);

	acamera_isp_antifog_hist_skip_x_write(isp_base, 1);
	acamera_isp_antifog_hist_skip_y_write(isp_base, 0);
}

void histogram_config(histogram_fsm_ptr_t p_fsm)
{
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;

	LOG(LOG_INFO, "[hw%d][slot%d]Ctx E", hw_id, slot_id);
	histogram_configure_position(p_fsm);

	ae_update_histogram_geometry(p_fsm, get_mem_hist_id(p_fsm));
	// ae_update_histogram_black_level( p_fsm, get_mem_hist_id( p_fsm ) );
	af_update_histogram_geometry(p_fsm);
}

void histogram_reload_calibration(histogram_fsm_ptr_t p_fsm)
{
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	if (calib_mgr_lut_exists(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_STATISTICS_CONFIG)) {
		stat_cfg_t *config = (stat_cfg_t *)calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_STATISTICS_CONFIG);
		uint32_t len = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_STATISTICS_CONFIG);
		if (len > 0) {
			acamera_isp_metering_black_level_awb_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, config->awb_black_level);
		}
		if (len > 1) {
			acamera_isp_metering_white_level_awb_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, config->awb_white_level);
		}
		if (len > 3) {
			acamera_isp_pipeline_awb_switch_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, config->hist_wb_tap);
		}
	} else {
		LOG(LOG_ERR, "[hw%d][slot%d]CALIBRATION_STATISTICS_CONFIG is missing, module will not be configured correctly", hw_id, slot_id);
	}

	configure_histogram_neq_lut(p_fsm, get_mem_hist_id(p_fsm));
	ae_update_histogram_shading_lut(p_fsm, get_mem_hist_id(p_fsm));
	ae_update_histogram_zone_weights(p_fsm, get_mem_hist_id(p_fsm));
	ae_update_histogram_black_level(p_fsm, get_mem_hist_id(p_fsm));
	histogram_configure_position(p_fsm);
	af_update_histogram_zone_weights(p_fsm);
}

void histogram_update_hw(histogram_fsm_ptr_t p_fsm)
{
	ae_update_histogram_wbgain(p_fsm, get_mem_hist_id(p_fsm));
}

void histogram_fsm_process_interrupt(histogram_fsm_const_ptr_t p_fsm, uint8_t irq_event)
{
	acamera_isp_t *g_isp_ptr;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;

	g_isp_ptr = (acamera_isp_t *)get_g_isp_ptr(hw_id);
	if (HB_NULL == g_isp_ptr) {
		LOG(LOG_ERR, "[hw%d][slot%d]g_isp_ptr = %pK is null pointer!\n", hw_id, slot_id, g_isp_ptr);
		return;
	}

	if (HB_TRUE != g_isp_ptr->isp_initialized) {
		LOG(LOG_ERR, "[hw%d][slot%d]acamera_isp is not init, isp_initialized = %d!\n", hw_id, slot_id, g_isp_ptr->isp_initialized);
		return;
	}

	if (0 != osal_sema_down_interruptible(&g_isp_ptr->histogram_sem)) {
		return;
	}

	switch (irq_event) {
	case ACAMERA_IRQ_ANTIFOG_STATS: {
		antifog_read_full_histogram_data( (histogram_fsm_ptr_t)p_fsm, ISP_METERING_ANTIFOG_HISTOGRAM_OFFSET );
		if ( p_fsm->antifog_hist_ready_mask ) {
			fsm_raise_event( p_fsm, event_id_isphw_stats_ready_antifog );
		}
	} break;
	case ACAMERA_IRQ_AE_STATS: {
		int mem_hist_id = get_mem_hist_id(p_fsm);
		if (mem_hist_id >= 0)
			ae_read_full_histogram_data((histogram_fsm_ptr_t)p_fsm, mem_hist_id * ISP_METERING_HISTOGRAM_STRIDE_BYTES);
		if (p_fsm->ae_hist_ready_mask) {
			// TODO do we need to have separate events for ae stats and hist stats?
			fsm_raise_event(p_fsm, event_id_isphw_stats_ready_ae);
		}
	} break;
	}

	osal_sema_up(&g_isp_ptr->histogram_sem);
}
