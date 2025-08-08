/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2022 ARM or its affiliates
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

/** @file aid_mechanism_config.h
 * Mechanism configuration.
 * This contains the mechanism configuration structure.
 * @ingroup types
 */

#ifndef ARM_AID_MECHANISM_CONFIG_H
#define ARM_AID_MECHANISM_CONFIG_H

#include <arm/aid/types/aid_common_config.h>
#include <arm/aid/types/aid_safety_slot_config.h>

#include "vio_mem.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  Mechanism library configuration structure type.
 * @ingroup types
 */
// coverity[definition]
typedef struct {
	bool aid_mec_init;
	aid_common_config_t common;                              ///< Callbacks, etc.
	aid_safety_slot_config_t slots[AID_SAFETY_SLOT_MAX_NUM]; ///< Safety slots configuration
	uint32_t ref_slot_id;           ///< Reference mission slot id. Safety slots are scheduled after it
	void *isp_base_vaddr;          ///< Virtual address for mapped ISP memory region.

	struct vio_buffer cdma_buffer;
	phys_addr_t phy_addr_u64;
	dma_addr_t phy_addr_map_u32;

	uint32_t raw_buffer_base_addr; ///< Physical base address for raw buffer (TLB POST requirement)
	uint32_t out_buffer_base_addr; ///< Physical base address for out buffer (TLB POST requirement)
} aid_mechanism_config_t;

#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_MECHANISM_CONFIG_H*/
