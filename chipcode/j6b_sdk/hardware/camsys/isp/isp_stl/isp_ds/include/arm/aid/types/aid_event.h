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

/** @file aid_event.h
 * Events.
 * This contains the event enumeration.
 * @ingroup types
 */

#ifndef ARM_AID_EVENT_H
#define ARM_AID_EVENT_H

#include "acamera_interrupt_numbers.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  List of event types.
 * @ingroup types
 */
typedef enum {
    AID_EVT_SOF_FE = 0, ///< Frontend start-of-frame event.
    AID_EVT_EOF_FE,     ///< Frontend end-of-frame event.

    AID_EVT_SOF_BE, ///< Backend start-of-frame event.
    AID_EVT_EOF_BE, ///< Backend end-of-frame event.

    AID_EVT_MCC_QUEUE_FLUSH, ///< MCC queue flush event.

    AID_EVT_MAX, ///< Number of items in this enum.
} aid_event_t;

#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_EVENT_H*/