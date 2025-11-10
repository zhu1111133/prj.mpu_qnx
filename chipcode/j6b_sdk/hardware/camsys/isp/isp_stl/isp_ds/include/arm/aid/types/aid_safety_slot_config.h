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

/** @file aid_safety_slot_config.h
 * Safety slot configuration.
 * This contains the safety slot configuration structures and helpers.
 * @ingroup types
 */

#ifndef ARM_AID_SAFETY_SLOT_CONFIG_H
#define ARM_AID_SAFETY_SLOT_CONFIG_H

#include <arm/aid/types/aid_types.h>

#ifdef __cplusplus
extern "C" {
#endif

#define AID_SAFETY_SLOT_MAX_NUM ( 4U )
#define AID_SAFETY_SLOT_START_ID ( 12U )

/**
 * @brief Returns safety slot id based on safety slot index.
 * @param slot_index Safety slot index (0-3).
 * @returns Safety slot id if slot_index within range (0-3), AID_SAFETY_SLOT_START_ID otherwise.
 * @ingroup types
 */
static inline uint8_t aid_get_safety_slot_id( uint8_t slot_index )
{
    return ( slot_index < AID_SAFETY_SLOT_MAX_NUM ) ? ( slot_index + AID_SAFETY_SLOT_START_ID )
                                                    : AID_SAFETY_SLOT_START_ID;
}


static inline bool aid_is_safety_slot_id( uint8_t slot_id )
{
    return ( (slot_id < ( AID_SAFETY_SLOT_START_ID + AID_SAFETY_SLOT_MAX_NUM )) && (slot_id >= AID_SAFETY_SLOT_START_ID) );
}

static inline uint8_t aid_get_safety_slot_index( uint8_t slot_id )
{
    return slot_id - AID_SAFETY_SLOT_START_ID;
}

/**
 * @brief Safety slot config type.
 * @ingroup types
 */
typedef struct {
    uint32_t slot_cdma_phy_addr; ///< Safety slot CDMA address on the ISP (Slot cfg base).
    void *slot_cdma_vaddr;           ///< Safety slot virtual address for mapped CDMA memory region.
} aid_safety_slot_config_t;

#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_SAFETY_SLOT_CONFIG_H*/