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

/**
 @file acamera_interrupts.c
 @todo       Figure out how how to better enable/disable interrupts used for the
             given use case.
 @addtogroup acamera_interrupts ISP Interrupts
 @{
*/

#include "acamera_interrupts.h"
#include "system_assert.h"
#include "acamera.h"
#include "acamera_configuration.h"
#include "acamera_frontend_config.h"
#include "acamera_interrupt_numbers.h"
#include "acamera_isp_core_settings.h"
#include "acamera_isp_ctx.h"
#include "acamera_logger.h"
#include "acamera_faults_cfg_config.h"
#include "acamera_raw_buffers_config.h"
#include "isp_drv.h"

#if DEBUG_FRAME_COUNT
#include "system_timer.h" // Used to get system ticks for counters.
#endif

#if defined(ISP_HAS_MCFE_FSM)
#include "module_mcfe_common.h" // Needed for module_mcfe_get_slot_id_for_input
#endif

#ifdef CMD_QUEUE_DEBUG
#include "acamera_cmd_queues_config.h" // Microblaze only. Used for logging.
#endif

#if ISP_HAS_HISTOGRAM_FSM
#include "histogram_fsm.h" //Required for interrupt sources based on histogram tap points.
#endif

#ifdef ISP_STL
#include "aid_event_data.h"
#include "isp_stl_common.h"
#include "aid_safety_slot_config.h"
#endif

/** For MALI-C71 only. Allows the choice of using CDMA as the BE EOF event.  */
#define CDMA_AS_BE_EOF (1)

/*----------  IRQ MASK FRAME START  ----------*/
/** Bit mask of sof interrupts in use */
#define IRQ_MASK_FRAME_START (ACAMERA_FRONTEND_INTERRUPTS_ISP_START1_FIELD_MASK | \
			      ACAMERA_FRONTEND_INTERRUPTS_ISP_START2_FIELD_MASK | \
			      ACAMERA_FRONTEND_INTERRUPTS_ISP_START3_FIELD_MASK | \
			      ACAMERA_FRONTEND_INTERRUPTS_ISP_START4_FIELD_MASK | \
			      ACAMERA_FRONTEND_INTERRUPTS_ISP_START_FIELD_MASK)

/*----------  IRQ MASK FRAME END  ----------*/
/** Bit mask of eof interrupts in use */
#ifdef ISP_J6
#define IRQ_MASK_FRAME_END (0)
#else
#define IRQ_MASK_FRAME_END (ACAMERA_FRONTEND_INTERRUPTS_ISP_START1_FIELD_MASK | \
			    ACAMERA_FRONTEND_INTERRUPTS_ISP_START2_FIELD_MASK | \
			    ACAMERA_FRONTEND_INTERRUPTS_ISP_START3_FIELD_MASK | \
			    ACAMERA_FRONTEND_INTERRUPTS_ISP_START4_FIELD_MASK)
#endif

/*----------  IRQ MASK STATS  ----------*/
/** Bit mask of stats interrupts in use */
#define IRQ_MASK_STATS ACAMERA_FRONTEND_INTERRUPTS_FAULT_COLLECTOR_STATUS_FIELD_MASK


/*----------  MCFE ----------*/
/** Bit mask of mcfe interrupts in use */

/**
 * @brief      Reads the interrupt registers.
 *
 * @return     Returns the mask of interrupts which have been triggered.
 *
 */
static inline acamera_interrupt_regs_t acamera_read_masked_status(uint32_t hw_id)
{
	acamera_interrupt_regs_t mask = { 0 };

	mask.sof = acamera_frontend_interrupts_frame_start_status_read(phy_addr_isp(hw_id)) & acamera_frontend_interrupts_frame_start_mask_read(phy_addr_isp(hw_id));
	mask.eof = acamera_frontend_interrupts_frame_end_status_read(phy_addr_isp(hw_id)) & acamera_frontend_interrupts_frame_end_mask_read(phy_addr_isp(hw_id));
#if (ISP_RTL_VERSION_R >= 1) //TODO: Figure out the behaviour for R2, for now assume same as R1
	mask.mcfe = acamera_frontend_interrupts_mcfe_status_read(phy_addr_isp(hw_id)) & acamera_frontend_interrupts_mcfe_mask_read(phy_addr_isp(hw_id));
#else
	mask.mcfe = 0;
#endif

	mask.buff_status[0] = acamera_raw_buffers_raw_buffers_status_0_read(phy_addr_isp(hw_id));
	mask.buff_status[1] = acamera_raw_buffers_raw_buffers_status_1_read(phy_addr_isp(hw_id));

	mask.buff_status[2] = acamera_raw_buffers_raw_buffers_status_2_read(phy_addr_isp(hw_id));
	mask.buff_status[3] = acamera_raw_buffers_raw_buffers_status_3_read(phy_addr_isp(hw_id));

	mask.buff_status[4] = acamera_raw_buffers_raw_buffers_status_4_read(phy_addr_isp(hw_id));
	mask.buff_status[5] = acamera_raw_buffers_raw_buffers_status_5_read(phy_addr_isp(hw_id));

	mask.buff_status[6] = acamera_raw_buffers_raw_buffers_status_6_read(phy_addr_isp(hw_id));
	mask.buff_status[7] = acamera_raw_buffers_raw_buffers_status_7_read(phy_addr_isp(hw_id));

	mask.buff_status[8] = acamera_raw_buffers_raw_buffers_status_8_read(phy_addr_isp(hw_id));
	mask.buff_status[9] = acamera_raw_buffers_raw_buffers_status_9_read(phy_addr_isp(hw_id));

	mask.buff_status[10] = acamera_raw_buffers_raw_buffers_status_10_read(phy_addr_isp(hw_id));
	mask.buff_status[11] = acamera_raw_buffers_raw_buffers_status_11_read(phy_addr_isp(hw_id));

	mask.buff_status[12] = acamera_raw_buffers_raw_buffers_status_12_read(phy_addr_isp(hw_id));
	mask.buff_status[13] = acamera_raw_buffers_raw_buffers_status_13_read(phy_addr_isp(hw_id));

	mask.buff_status[14] = acamera_raw_buffers_raw_buffers_status_14_read(phy_addr_isp(hw_id));
	mask.buff_status[15] = acamera_raw_buffers_raw_buffers_status_15_read(phy_addr_isp(hw_id));

	mask.buff_status[16] = acamera_raw_buffers_raw_buffers_status_16_read(phy_addr_isp(hw_id));
	mask.buff_status[17] = acamera_raw_buffers_raw_buffers_status_17_read(phy_addr_isp(hw_id));

	mask.buff_status[18] = acamera_raw_buffers_raw_buffers_status_18_read(phy_addr_isp(hw_id));
	mask.buff_status[19] = acamera_raw_buffers_raw_buffers_status_19_read(phy_addr_isp(hw_id));

	mask.buff_status[20] = acamera_raw_buffers_raw_buffers_status_20_read(phy_addr_isp(hw_id));
	mask.buff_status[21] = acamera_raw_buffers_raw_buffers_status_21_read(phy_addr_isp(hw_id));

	mask.buff_status[22] = acamera_raw_buffers_raw_buffers_status_22_read(phy_addr_isp(hw_id));
	mask.buff_status[23] = acamera_raw_buffers_raw_buffers_status_23_read(phy_addr_isp(hw_id));

	mask.buff_status[24] = acamera_raw_buffers_raw_buffers_status_24_read(phy_addr_isp(hw_id));
	mask.buff_status[25] = acamera_raw_buffers_raw_buffers_status_25_read(phy_addr_isp(hw_id));

	mask.buff_status[26] = acamera_raw_buffers_raw_buffers_status_26_read(phy_addr_isp(hw_id));
	mask.buff_status[27] = acamera_raw_buffers_raw_buffers_status_27_read(phy_addr_isp(hw_id));

	mask.buff_status[28] = acamera_raw_buffers_raw_buffers_status_28_read(phy_addr_isp(hw_id));
	mask.buff_status[29] = acamera_raw_buffers_raw_buffers_status_29_read(phy_addr_isp(hw_id));

	mask.buff_status[30] = acamera_raw_buffers_raw_buffers_status_30_read(phy_addr_isp(hw_id));
	mask.buff_status[31] = acamera_raw_buffers_raw_buffers_status_31_read(phy_addr_isp(hw_id));

	return mask;
}

/**
 * @brief      Reads the interrupt mask.
 *
 * @return     Interrupt mask structure
 */
static inline acamera_interrupt_regs_t acamera_read_interrupt_mask(uint32_t hw_id)
{
	acamera_interrupt_regs_t mask = { 0 };
	mask.sof = acamera_frontend_interrupts_frame_start_mask_read(phy_addr_isp(hw_id));
	mask.eof = acamera_frontend_interrupts_frame_end_mask_read(phy_addr_isp(hw_id));
	mask.stats = acamera_frontend_interrupts_stats_mask_read(phy_addr_isp(hw_id));
#if (ISP_RTL_VERSION_R >= 1) //TODO: Figure out the behaviour for R2, for now assume same as R1
	mask.mcfe = acamera_frontend_interrupts_mcfe_mask_read(phy_addr_isp(hw_id));
#else
	mask.mcfe = 0;
#endif
	return mask;
}

/**
 * @brief      Reads level0 registers for all sources.
 *
 * @return     Interrupt mask structure
 */
static inline acamera_interrupt_regs_t acamera_read_level0(uint32_t hw_id)
{
	acamera_interrupt_regs_t mask = { 0 };
	mask.sof = acamera_frontend_interrupts_frame_start_level0_read(phy_addr_isp(hw_id));
	mask.eof = acamera_frontend_interrupts_frame_end_level0_read(phy_addr_isp(hw_id));
	mask.stats = acamera_frontend_interrupts_stats_level0_read(phy_addr_isp(hw_id));
#if (ISP_RTL_VERSION_R >= 1) //TODO: Figure out the behaviour for R2, for now assume same as R1
	mask.mcfe = acamera_frontend_interrupts_mcfe_level0_read(phy_addr_isp(hw_id));
#else
	mask.mcfe = 0;
#endif
	return mask;
}

/**
 * @brief      Reads level1 registers for all sources.
 *
 * @return     Interrupt mask structure
 *
 */
static inline acamera_interrupt_regs_t acamera_read_level1(uint32_t hw_id)
{
	acamera_interrupt_regs_t mask= {0};
	mask.sof = acamera_frontend_interrupts_frame_start_level1_read(phy_addr_isp(hw_id));
	mask.eof = acamera_frontend_interrupts_frame_end_level1_read(phy_addr_isp(hw_id));
	mask.stats = acamera_frontend_interrupts_stats_level1_read(phy_addr_isp(hw_id));

#if (ISP_RTL_VERSION_R >= 1) //TODO: Figure out the behaviour for R2, for now assume same as R1
	mask.mcfe = acamera_frontend_interrupts_mcfe_level1_read(phy_addr_isp(hw_id));
#else
	mask.mcfe = 0;
#endif
	return mask;
}

/**
 * @brief      Writes to level0 registers.
 *
 * @param[in]  mask  Interrupt mask structure
 *
 */
static inline void acamera_write_level0(uint32_t hw_id, const acamera_interrupt_regs_t mask)
{
	acamera_frontend_interrupts_frame_start_level0_write(phy_addr_isp(hw_id), mask.sof);
	acamera_frontend_interrupts_frame_end_level0_write(phy_addr_isp(hw_id), mask.eof);
	acamera_frontend_interrupts_stats_level0_write(phy_addr_isp(hw_id), mask.stats);
#if (ISP_RTL_VERSION_R >= 1) //TODO: Figure out the behaviour for R2, for now assume same as R1
	acamera_frontend_interrupts_mcfe_level0_write(phy_addr_isp(hw_id), mask.mcfe);
#endif
}

/**
 * @brief      Writes to level1 registers.
 *
 * @param[in]  mask  Interrupt mask structure
 *
 */
static inline void acamera_write_level1(uint32_t hw_id, const acamera_interrupt_regs_t mask)
{
	acamera_frontend_interrupts_frame_start_level1_write(phy_addr_isp(hw_id), mask.sof);
	acamera_frontend_interrupts_frame_end_level1_write(phy_addr_isp(hw_id), mask.eof);
	acamera_frontend_interrupts_stats_level1_write(phy_addr_isp(hw_id), mask.stats);
#if (ISP_RTL_VERSION_R >= 1) //TODO: Figure out the behaviour for R2, for now assume same as R1
	acamera_frontend_interrupts_mcfe_level1_write(phy_addr_isp(hw_id), mask.mcfe);
#endif
}

/**
 * @brief      Writes to the masks registers to enable/disable interrupts.
 *
 * @param[in]  mask  Interrupt mask structure
 *
 */
static inline void acamera_write_interrupt_mask(uint32_t hw_id, const acamera_interrupt_regs_t mask)
{
	acamera_frontend_interrupts_frame_start_mask_write(phy_addr_isp(hw_id), mask.sof);
	acamera_frontend_interrupts_frame_end_mask_write(phy_addr_isp(hw_id), mask.eof);
	acamera_frontend_interrupts_stats_mask_write(phy_addr_isp(hw_id), mask.stats);
#if (ISP_RTL_VERSION_R >= 1) //TODO: Figure out the behaviour for R2, for now assume same as R1
	acamera_frontend_interrupts_mcfe_mask_write(phy_addr_isp(hw_id), mask.mcfe);
#endif
}

/**
 * @brief      Writes to the status registers to clear the interrupt.
 *
 * @param[in]  mask  Interrupt mask structure
 *
 */
static inline void acamera_clear_interrupt(uint32_t hw_id, const acamera_interrupt_regs_t mask)
{
	acamera_frontend_interrupts_frame_start_clear_write(phy_addr_isp(hw_id), mask.sof);
	acamera_frontend_interrupts_frame_end_clear_write(phy_addr_isp(hw_id), mask.eof);

#if (ISP_RTL_VERSION_R >= 1) //TODO: Figure out the behaviour for R2, for now assume same as R1
	acamera_frontend_interrupts_mcfe_clear_write(phy_addr_isp(hw_id), mask.mcfe);
#endif
}

/**
 * @brief      Enables the interrupts specified by mask without clearing existing values.
 *
 * @param[in]  mask  Interrupt mask structure
 *
 */
static inline void acamera_enable_interrupts(uint32_t hw_id, const acamera_interrupt_regs_t mask)
{
	acamera_interrupt_regs_t current_mask = acamera_read_interrupt_mask(hw_id);
	current_mask.sof |= mask.sof;
	current_mask.eof |= mask.eof;
	current_mask.stats |= mask.stats;
	current_mask.mcfe |= mask.mcfe;
	acamera_write_interrupt_mask(hw_id, current_mask);
}

/**
 * @brief      Clears given interrupts from the mask, disabling them.
 *
 * @param[in]  mask  Interrupt mask structure
 *
 */
static inline void acamera_disable_interrupts(uint32_t hw_id, const acamera_interrupt_regs_t mask)
{
	acamera_interrupt_regs_t current_mask = acamera_read_interrupt_mask(hw_id);
	current_mask.sof &= ~mask.sof;
	current_mask.eof &= ~mask.eof;
	current_mask.stats &= ~mask.stats;
	current_mask.mcfe &= ~mask.mcfe;
	acamera_write_interrupt_mask(hw_id, current_mask);
}

/**
 * @brief      Sets given level0 bits.
 *
 * @param[in]  mask  Interrupt mask structure
 *
 */
static inline void acamera_set_level0(uint32_t hw_id, const acamera_interrupt_regs_t mask)
{
	acamera_interrupt_regs_t current_mask = acamera_read_level0(hw_id);
	current_mask.sof |= mask.sof;
	current_mask.eof |= mask.eof;
	current_mask.stats |= mask.stats;
	current_mask.mcfe |= mask.mcfe;
	acamera_write_level0(hw_id, current_mask);
}

/**
 * @brief      Clears given level0 bits.
 *
 * @param[in]  mask  Interrupt mask structure
 *
 */
static inline void acamera_clear_level0(uint32_t hw_id, const acamera_interrupt_regs_t mask)
{
	acamera_interrupt_regs_t current_mask = acamera_read_level0(hw_id);
	current_mask.sof &= ~mask.sof;
	current_mask.eof &= ~mask.eof;
	current_mask.stats &= ~mask.stats;
	current_mask.mcfe &= ~mask.mcfe;
	acamera_write_level0(hw_id, current_mask);
}

/**
 * @brief      Sets given level1 bits.
 *
 * @param[in]  mask  Interrupt mask structure
 *
 */
static inline void acamera_set_level1(uint32_t hw_id, const acamera_interrupt_regs_t mask)
{
	acamera_interrupt_regs_t current_mask = acamera_read_level1(hw_id);
	current_mask.sof |= mask.sof;
	current_mask.eof |= mask.eof;
	current_mask.stats |= mask.stats;
	current_mask.mcfe |= mask.mcfe;
	acamera_write_level1(hw_id, current_mask);
}

/**
 * @brief      Clears given level1 bits.
 *
 * @param[in]  mask  Interrupt mask structure
 *
 */
static inline void acamera_clear_level1(uint32_t hw_id, const acamera_interrupt_regs_t mask)
{
	acamera_interrupt_regs_t current_mask = acamera_read_level1(hw_id);
	current_mask.sof &= ~mask.sof;
	current_mask.eof &= ~mask.eof;
	current_mask.stats &= ~mask.stats;
	current_mask.mcfe &= ~mask.mcfe;
	acamera_write_level1(hw_id, current_mask);
}

/**
 * @brief      Writes to the manual trigger register.
 *
 * @param[in]  trigger  The trigger
 *
 */
static inline void acamera_write_manual_trigger(uint32_t hw_id, const uint32_t trigger)
{
	acamera_frontend_interrupts_interrupt_trigger_write(phy_addr_isp(hw_id), trigger);
}

acamera_interrupt_regs_t acamera_interrupt_read_acknowledge(uint32_t hw_id)
{
	const acamera_interrupt_regs_t mask = acamera_read_masked_status(hw_id);

	/* Here we are assuming that all triggered interrupts will be serviced.
	* This is to clear the status so that the IRQ line is not kept asserted.
	* If there is a possibility that the handler fails to service an interrupt,
	* then perhaps we need to return a mask of interrupts that have been
	* serviced. */
	acamera_clear_interrupt(hw_id, mask);

	return mask;
}

uint8_t acamera_interrupt_read_current_slot(uint32_t hw_id)
{
	return acamera_frontend_mcfe_current_slot_read(phy_addr_isp(hw_id));
}

#ifdef CMD_QUEUE_DEBUG
static inline void acamera_cmd_queues_debug(uint32_t hw_id, const size_t index)
{
	/* Since the function is marked inline, this should be optimized out when
	* CMD_QUEUE_DEBUG is not defined */
	const uint32_t dbg_num = acamera_cmd_queues_array_data_read(phy_addr_isp(hw_id), index);
	acamera_cmd_queues_array_data_write(phy_addr_isp(hw_id), index, dbg_num + 1);
}

static inline void acamera_cmd_queues_debug_with_ctx(uint32_t hw_id, const size_t index, const size_t ctx)
{
	/* Since the function is marked inline, this should be optimized out when
	* CMD_QUEUE_DEBUG is not defined */
	const uint32_t dbg_num = acamera_cmd_queues_array_data_read(phy_addr_isp(hw_id), index);
	acamera_cmd_queues_array_data_write(phy_addr_isp(hw_id), index, dbg_num + 1);
	acamera_cmd_queues_array_data_write(phy_addr_isp(hw_id), (index + 1), ctx);
}

static void acamera_cmd_queues_debug_mask(uint32_t hw_id, const size_t slot, const size_t mask)
{
	if (BIT(ACAMERA_IRQ_BE_FRAME_END) & mask) {
		acamera_cmd_queues_debug_with_ctx(2, slot);
	}
	if (BIT(ACAMERA_IRQ_FE_FRAME_END) & mask) {
		acamera_cmd_queues_debug(6 + (slot % 4));
	}
	if (BIT(ACAMERA_IRQ_BE_FRAME_START) & mask) {
		acamera_cmd_queues_debug_with_ctx(10, slot);
	}
	if (BIT(ACAMERA_IRQ_FE_FRAME_START) & mask) {
		acamera_cmd_queues_debug(12 + (slot % 4));
	}
}

#endif

#if (ISP_RTL_VERSION_R >= 1) //TODO: Figure out the behaviour for R2, for now assume same as R1

/**
 * @brief      Determines if power of two.
 *
 * @param[in]  mask  The mask
 *
 * @return     True if power of two, False otherwise.
 *
 * @details    Used to check if any MCFE interrupts have been missed. If so,
 *             something seriously wrong is going on with ISR handling.
 */
int is_power_of_two(const uint32_t mask)
{
	return (mask && !(mask & (mask - 1))) ? 1 : 0;
}
#endif /* ISP_RTL_VERSION_R */

#if DEBUG_FRAME_COUNT
static void count_frame_end(const uint32_t slot)
{
	static size_t last_stamps[ISP_MCFE_MAX_SLOT] = { 0 };
	static size_t counters[ISP_MCFE_MAX_SLOT] = { 0 };
	const size_t fps = 30;

	if (slot >= ISP_MCFE_MAX_SLOT)
		return;

	if ((++counters[slot] % fps) == 0) {
		const size_t this_stamp = system_timer_timestamp();
		const size_t elapsed_stamp = this_stamp - last_stamps[slot];
		const size_t elapsed_ms = (elapsed_stamp * 1000) / system_timer_frequency();
		const size_t current_fps = (fps * system_timer_frequency()) / elapsed_stamp;
		const size_t average_frame_time = elapsed_ms / fps;

		last_stamps[slot] = this_stamp;

		LOG(LOG_NOTICE, "frame end irq, slot %d, count %zu, ftime %zums, fps: %zu",
		    slot,
		    counters[slot],
		    average_frame_time,
		    current_fps);
	}
}
#endif

#ifdef ISP_DEBUG
static void isp_manual_sched_elapsed_time(uint32_t hw_id, uint32_t slot_id)
{
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null!\n", hw_id, slot_id);
		return;
	}

	osal_time_get_real(&p_isp_ctx->be_end_tv);

	if ((p_isp_ctx->be_end_tv.tv_sec * 1000000 + p_isp_ctx->be_end_tv.tv_nsec/1000)
		> (p_isp_ctx->trigger_start_tv.tv_sec * 1000000  +  p_isp_ctx->trigger_start_tv.tv_nsec / 1000)) {
		p_isp_ctx->cur_ustime = (p_isp_ctx->be_end_tv.tv_sec * 1000000 + p_isp_ctx->be_end_tv.tv_nsec/1000)
					- (p_isp_ctx->trigger_start_tv.tv_sec* 1000000
					+ p_isp_ctx->trigger_start_tv.tv_nsec / 1000);
	} else {
		LOG(LOG_NOTICE, "[hw%d][slot%d]be_end_tv_sec = %lld, nsec = %lld, trigger_tv_sec = %lld, nsec = %lld\n",
		    hw_id, slot_id, p_isp_ctx->be_end_tv.tv_sec,
		    p_isp_ctx->be_end_tv.tv_nsec,
		    p_isp_ctx->trigger_start_tv.tv_sec,
		    p_isp_ctx->trigger_start_tv.tv_nsec);
	}

	if (p_isp_ctx->min_ustime == 0 && p_isp_ctx->max_ustime == 0) {
		p_isp_ctx->max_ustime = p_isp_ctx->cur_ustime;
		p_isp_ctx->min_ustime = p_isp_ctx->cur_ustime;
	}

	if (p_isp_ctx->cur_ustime > p_isp_ctx->max_ustime) {
		p_isp_ctx->max_ustime = p_isp_ctx->cur_ustime;
	} else if (p_isp_ctx->cur_ustime < p_isp_ctx->min_ustime) {
		p_isp_ctx->min_ustime = p_isp_ctx->cur_ustime;
	}

	p_isp_ctx->total_ustime += p_isp_ctx->cur_ustime;
	p_isp_ctx->cnt += 1;

	p_isp_ctx->avg_ustime = p_isp_ctx->total_ustime / p_isp_ctx->cnt;

	if (p_isp_ctx->total_ustime > 0xff00000000000000) {
		p_isp_ctx->total_ustime = 0;
		p_isp_ctx->cnt = 0;
	}
}
#endif


/**
 *
 * @details    This function is responsible for mapping between hard interrupt
 *             bits as set in the registers and logical IRQs (#acamera_irq_t).
 *             The function determines what IRQs to set to which context. There
 *             are a few possibilities:
 *             - Hardcoded slot id in the register, example includes
 *               #ACAMERA_FRONTEND_INTERRUPTS_ISP_START1_FIELD_MASK. These interrupts may
 *               need to be remapped with #module_mcfe_get_slot_id_for_input
 *             - Current slot id. The current active slot can be read with
 *               #acamera_frontend_mcfe_current_slot_read. These interrupts
 *               correspond to the backend.
 *             - Last slot id, because of timing when we detect a new frame
 *               enters the backend we store that information in the
 *               #last_isp_slot variable so that end of frame interrupts for
 *               that context can be processed without worrying about current
 *               active slot.
 *
 *             Here is an example on how to map an interrupt should you wish to
 *             add more functionality:
 *
 * @code
 * @endcode
 * @details    The IRQ bitmask together with slot id will then be passed to
 *             #acamera_process_interrupt
 */
void acamera_interrupt_handler(void *param)
{
	assert(param); // This function should *not* be called with NULL parameters.

	/* Extract IRQ information, these are the inputs to the handler. */
	const acamera_interrupt_regs_t mask = ((isr_data_t *)param)->regs;
	const uint8_t curr_slot = ((isr_data_t *)param)->slot;
	const uint32_t hw_id = ((isr_data_t *)param)->hw_id;

	//static uint8_t last_isp_slot = ISP_MCFE_MAX_SLOT;
	irq_masks_t irq_masks[ISP_MCFE_MAX_SLOT] = { 0 }; // Stores the IRQ mask for each of the slots. This should be
	// relatively low, since max slot number is 16 so stack size
	// shouldn't be a problem.

	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_hw_ctx is = %pK null!\n", hw_id, curr_slot, p_hw_ctx);
		return;
	}

#ifdef CMD_QUEUE_DEBUG
	static int cnt = 0;
	acamera_cmd_queues_array_data_write(phy_addr_isp(hw_id), 0, ++cnt);
	acamera_cmd_queues_debug(1);
#endif

	/*
	* ########### BACK END : FRAME END ###########
	*
	*  - For MALI_C71 if CDMA_AS_BE_EOF is set we use the MCFE slot done interrupt
	*    to trigger the back end-end of frame. We check which slot is set in the
	*    MCFE register and set the #ACAMERA_IRQ_BE_FRAME_END IRQ for that slot.
	*  - For MALI_C71 if CDMA_AS_BE_EOF is not set and for non MALI_C71 builds we
	*    use the #ACAMERA_FRONTEND_INTERRUPTS_ISP_OUT_FIELD_MASK in the EoF register.
	*    We rely on the logical flow of frames and make the assumption that the
	*    last read active slot to trigger SoF will also be the slot id to trigger
	*    EoF.
	*/
#if (ISP_RTL_VERSION_R >= 1) //TODO: Figure out the behaviour for R2, for now assume same as R1
	if (CDMA_AS_BE_EOF) {
		// ----------- ISP MCFE CDMA out ------------
		if (mask.mcfe & IRQ_MASK_MCFE) {
			// Shift the mask so that the first bit corresponds to SLOT1 field.
			const uint32_t mcfe_slot_mask = mask.mcfe >> ACAMERA_FRONTEND_INTERRUPTS_SLOT_1_FIELD_OFFSET;

			if (!is_power_of_two(mcfe_slot_mask)) {
				LOG(LOG_DEBUG, "[hw%d][slot%d]More than one MCFE slot done, failed to proccess previous slot (MCFE:0x%x).",
				    hw_id, curr_slot, mcfe_slot_mask);
			}

			uint8_t slot;
			/* coverity[same_on_both_sides] */
			for (slot = 0; slot < MIN(ISP_MCFE_MAX_SLOT, FIRMWARE_CONTEXT_NUMBER); ++slot) {
				if (mcfe_slot_mask & (1u << slot)) {
					if (slot != p_hw_ctx->last_isp_slot) {
						LOG(LOG_DEBUG, "[hw%d][slot%d]BE_FS last_isp_slot %u doesn't match CDMA out slot %u",
						    hw_id, slot, p_hw_ctx->last_isp_slot, slot);
					}

					// No need for range check, it has to be correct due to
					// loop constraint.
					irq_masks[slot].irq |= BIT(ACAMERA_IRQ_BE_FRAME_END);

					irq_masks[slot].irq |= BIT(ACAMERA_IRQ_ANTIFOG_STATS) | BIT(ACAMERA_IRQ_AWB_STATS) | BIT(ACAMERA_IRQ_AE_METERING_STATS);

#if ISP_HISTOGRAM_POSITION_IS_BE
					irq_masks[slot].irq |= BIT(ACAMERA_IRQ_AE_STATS);
#endif

#ifdef ISP_DEBUG
					if (SCHED_MODE_MANUAL == p_hw_ctx->sched_mode) {
						isp_manual_sched_elapsed_time(hw_id,slot);
					}
#endif

#if DEBUG_FRAME_COUNT
					count_frame_end(slot);
#endif
				}
			}
		}
	}
#endif /* ISP_RTL_VERSION_R */

	/*
	* ########### FRONT END: FRAME START/END ###########
	*
	* Loop over #ISP_MCFE_MAX_INPUT slots corresponding to the register bits and
	* figure out the interrupt mask for SoF and EoF (shared bit layout). Since
	* this is a front end hard slot id it may be remapped in the  firmware. We
	* can look up the correct slot id with #module_mcfe_get_slot_id_for_input
	*
	* 1. If EoF is set for the slot then trigger #ACAMERA_IRQ_FE_FRAME_END.
	* 2. If SoF is set for the slot then trigger #ACAMERA_IRQ_FE_FRAME_START
	*/
	{
		uint8_t slot;
		for (slot = 0; slot < ISP_MCFE_MAX_INPUT; ++slot) {

			#if defined(ISP_HAS_MCFE_FSM)
			const int remapped_slot_id =
				module_mcfe_get_slot_id_for_input(hw_id, slot, MODULE_MCFE_SLOT_INPUT_FIRST_ONLY);

			// If this is -1 then it has not been mapped. If it is larger than
			// ISP_MCFE_MAX_SLOT then something is horribly wrong.
			if (remapped_slot_id < 0 || remapped_slot_id >= ISP_MCFE_MAX_SLOT)
				continue;
			#endif

			/* SOF bitmask */
			const uint32_t sof_mask = ACAMERA_FRONTEND_INTERRUPTS_ISP_START1_FIELD_MASK << slot;

			/* EOF bitmask */
			const uint32_t eof_mask = ACAMERA_FRONTEND_INTERRUPTS_INPUT_WRITER_FIELD_MASK << slot;

			uint32_t irq_mask = 0; // Stores IRQ events for this slot.

			if (mask.mcfe & eof_mask) {
				irq_mask |= BIT(ACAMERA_IRQ_FE_FRAME_END);

				system_memcpy(irq_masks[remapped_slot_id].buff_status, mask.buff_status,
					      sizeof(uint8_t) * ISP_INPUT_RAW_BUFFERS);
			}

			if (mask.sof & sof_mask) {
				irq_mask |= BIT(ACAMERA_IRQ_FE_FRAME_START);
				system_memcpy(irq_masks[remapped_slot_id].buff_status, mask.buff_status,
					      sizeof(uint8_t) * ISP_INPUT_RAW_BUFFERS);
			}
			#if defined(ISP_HAS_MCFE_FSM)
			irq_masks[remapped_slot_id].irq |= irq_mask;
			#else
			irq_masks[slot].irq |= irq_mask;
			#endif

		}
	}

	/*
	* ########### BACK END : FRAME START ###########
	* 1. Frame enters back end, trigger #ACAMERA_IRQ_BE_FRAME_START for the new frame slot id.
	* 2. By *implication* the stats for previous slot id must be ready so trigger stat IRQs.
	*/
	if (mask.sof & ACAMERA_FRONTEND_INTERRUPTS_ISP_START_FIELD_MASK) {
		irq_masks[curr_slot].irq |= BIT(ACAMERA_IRQ_BE_FRAME_START);
		system_memcpy(irq_masks[curr_slot].buff_status, mask.buff_status,
				  sizeof(uint8_t) * ISP_INPUT_RAW_BUFFERS);

		p_hw_ctx->last_isp_slot = curr_slot;
	}

	/*
	* ########### Per context logical IRQ handler ###########
	*/
	{
		uint8_t slot;
		for (slot = 0; slot < ISP_MCFE_MAX_SLOT; ++slot) {
			if (irq_masks[slot].irq)
				acamera_process_interrupt(hw_id, slot, irq_masks[slot]);
		}
	}
}

void acamera_interrupt_init(uint32_t hw_id)
{
	const acamera_interrupt_regs_t mask = { .sof = IRQ_MASK_FRAME_START,
						.eof = IRQ_MASK_FRAME_END,
						.stats = IRQ_MASK_STATS,
						.mcfe = IRQ_MASK_MCFE };
	/* Ensure all interrupts are off. */
	acamera_interrupt_disable(hw_id);
	acamera_write_manual_trigger(hw_id, 0);

	acamera_clear_interrupt(hw_id, mask);

	/* Set up register values. */
	acamera_clear_level0(hw_id, mask);
	acamera_clear_level1(hw_id, mask);

	/* set fusa interrupt level-1*/
	acamera_frontend_interrupts_stats_level0_write(phy_addr_isp(hw_id), IRQ_MASK_STATS);
}

void acamera_interrupt_enable(uint32_t hw_id)
{
	const acamera_interrupt_regs_t mask = { .sof = IRQ_MASK_FRAME_START,
						.eof = IRQ_MASK_FRAME_END,
						.stats = IRQ_MASK_STATS,
						.mcfe = IRQ_MASK_MCFE };
	acamera_enable_interrupts(hw_id, mask);
}

void acamera_interrupt_disable(uint32_t hw_id)
{
	const acamera_interrupt_regs_t mask = { .sof = -1,
						.eof = -1,
						.stats = -1,
						.mcfe = -1 };
	acamera_disable_interrupts(hw_id, mask);
}
void acamera_interrupt_deinit(uint32_t hw_id)
{
	const acamera_interrupt_regs_t mask = { .sof = -1,
						.eof = -1,
						.stats = -1,
						.mcfe = -1 };
	acamera_interrupt_disable(hw_id);
	acamera_clear_interrupt(hw_id, mask);
}

/** @} */
