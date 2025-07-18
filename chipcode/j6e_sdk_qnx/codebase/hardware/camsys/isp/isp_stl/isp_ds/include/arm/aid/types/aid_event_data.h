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

/** @file aid_event_data.h
 * Event data.
 * This contains the event data structure.
 * @ingroup types
 */

#ifndef ARM_AID_EVENT_DATA_H
#define ARM_AID_EVENT_DATA_H

#include <arm/aid/types/aid_types.h>

#ifdef __cplusplus
extern "C" {
#endif


#define AID_MAX_CRC_VALID_COUNT 4u
typedef struct {
    uint8_t valid_mask;
    uint32_t crc_array[AID_MAX_CRC_VALID_COUNT];
} aid_event_crc_data_t;

/**
 * @brief  Data corresponding to an event.
 * @ingroup types
 */
// coverity[definition]
typedef struct {
    uint8_t port_id;
    aid_event_crc_data_t crc_data;
} aid_event_data_t;

#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_CONFIG_H*/