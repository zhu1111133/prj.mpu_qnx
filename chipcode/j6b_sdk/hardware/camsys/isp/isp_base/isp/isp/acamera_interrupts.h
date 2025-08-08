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

/** @file acamera_interrupts.h
    @addtogroup   acamera_interrupts ISP Interrupts
    @{
*/

#ifndef __ACAMERA_INTERRUPTS_H__
#define __ACAMERA_INTERRUPTS_H__

#include "system_types.h"
#include "acamera_isp_core_settings.h"
#include "acamera_configuration.h"

#ifdef ISP_J6
#define ACAMERA_FRONTEND_INTERRUPTS_INPUT_WRITER_1_MASK 0x100000
#define ACAMERA_FRONTEND_INTERRUPTS_INPUT_WRITER_2_MASK 0x200000
#define ACAMERA_FRONTEND_INTERRUPTS_INPUT_WRITER_3_MASK 0x400000
#define ACAMERA_FRONTEND_INTERRUPTS_INPUT_WRITER_4_MASK 0x800000

#define ACAMERA_FRONTEND_INTERRUPTS_INPUT_WRITER_FIELD_MASK 0x100000
#endif

#if (ISP_RTL_VERSION_R >= 1)
#ifdef ISP_J6
#define IRQ_MASK_MCFE (ACAMERA_FRONTEND_INTERRUPTS_SLOT_1_FIELD_MASK |  \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_2_FIELD_MASK |  \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_3_FIELD_MASK |  \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_4_FIELD_MASK |  \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_5_FIELD_MASK |  \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_6_FIELD_MASK |  \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_7_FIELD_MASK |  \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_8_FIELD_MASK |  \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_9_FIELD_MASK |  \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_10_FIELD_MASK | \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_11_FIELD_MASK | \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_12_FIELD_MASK | \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_13_FIELD_MASK | \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_14_FIELD_MASK | \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_15_FIELD_MASK | \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_16_FIELD_MASK | \
		       ACAMERA_FRONTEND_INTERRUPTS_INPUT_WRITER_1_MASK | \
		       ACAMERA_FRONTEND_INTERRUPTS_INPUT_WRITER_2_MASK | \
		       ACAMERA_FRONTEND_INTERRUPTS_INPUT_WRITER_3_MASK | \
		       ACAMERA_FRONTEND_INTERRUPTS_INPUT_WRITER_4_MASK)
#else /*j5*/
#define IRQ_MASK_MCFE (ACAMERA_FRONTEND_INTERRUPTS_SLOT_1_FIELD_MASK |  \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_2_FIELD_MASK |  \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_3_FIELD_MASK |  \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_4_FIELD_MASK |  \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_5_FIELD_MASK |  \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_6_FIELD_MASK |  \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_7_FIELD_MASK |  \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_8_FIELD_MASK |  \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_9_FIELD_MASK |  \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_10_FIELD_MASK | \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_11_FIELD_MASK | \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_12_FIELD_MASK | \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_13_FIELD_MASK | \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_14_FIELD_MASK | \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_15_FIELD_MASK | \
		       ACAMERA_FRONTEND_INTERRUPTS_SLOT_16_FIELD_MASK)
#endif
#else
#define IRQ_MASK_MCFE (0U)
#endif

/**
 * @brief      stores the interrupt register state
 * @note       not all bits are used but the ISP registers are 32 bits.
 */
typedef struct _acamera_interrupt_regs_t {
	uint32_t stats; /**< statstical interrupts */
	uint32_t mcfe; /**< mcfe interrupts @note MALI-C71 only*/
	uint16_t sof; /**< start of frame interrupts */
	uint16_t eof; /**< end of frame interrupts */
	uint8_t buff_status[ISP_INPUT_RAW_BUFFERS];
} acamera_interrupt_regs_t;

typedef struct irq_masks_S {
	uint32_t irq;

	uint8_t buff_status[ISP_INPUT_RAW_BUFFERS];
} irq_masks_t;

/** Contains data which time critical to be read during interrupt and passed to a
 * handler. */
typedef struct _isr_data_t {
	acamera_interrupt_regs_t regs; /**<  register status*/
	uint8_t slot; /**< active slot */
	uint32_t hw_id;
} isr_data_t;

/**
 * @brief      Reads & acknowledges interrupt status
 *
 * @return     #acamera_interrupt_regs_t
 *
 */
acamera_interrupt_regs_t acamera_interrupt_read_acknowledge(uint32_t hw_id);

/**
 * @brief      Reads currently active slot
 *
 * @return     Slot id
 */
uint8_t acamera_interrupt_read_current_slot(uint32_t hw_id);

/**
 * @brief      Inits the ISP interrupts
 *
 */
void acamera_interrupt_init(uint32_t hw_id);

/**
 * @brief      Enables the ISP interrupts
 *
 */
void acamera_interrupt_enable(uint32_t hw_id);

/**
 * @brief      Disables the ISP interrupts
 *
 * @details    Disables ALL interrupts.
 */
void acamera_interrupt_disable(uint32_t hw_id);

/**
 * @brief      De-inits the ISP interrupts
 *
 * @details    Masks and disables all interrupts.
 */
void acamera_interrupt_deinit(uint32_t hw_id);

/**
 * @brief      Single context handler
 *
 * @param      param  Pointer to #isr_data_t structure which contains registers
 *                    and slot information.
 *
 * @details    This handler reads the registers and translates hardware
 *             interrupts to logical IRQs defined by #acamera_irq_t
 * @warning    This function *may* run from ISR context. On Linux this will be
 *             called from bottom half handler. It is still recommended to apply
 *             ISR best practises.
 */
void acamera_interrupt_handler(void *param);

int is_power_of_two(const uint32_t mask);

#endif /* __ACAMERA_INTERRUPTS_H__ */
/** @} */
