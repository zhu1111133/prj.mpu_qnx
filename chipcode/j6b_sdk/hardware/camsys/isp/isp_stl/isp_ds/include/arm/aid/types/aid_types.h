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

/** @file aid_types.h
 * @defgroup types Common data types.
 * @ingroup aid
 * @brief  This contains the types, defines and includes commonly used by the library.
 * @{
 */

#ifndef ARM_AID_TYPES_H
#define ARM_AID_TYPES_H

#ifdef __cplusplus
extern "C" {
#endif


#ifndef __KERNEL__

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#else /*__KERNEL__*/


#ifndef HOBOT_MCU_CAMSYS
#include "linux/kernel.h"
#include "linux/string.h"
#include "linux/types.h"
#endif

#endif /*ndef __KERNEL__*/

// coverity[misra_c_2012_rule_4_9_violation], part of the API
/// Indicates that an identifier is unused
#define AID_UNUSED( identifier ) ( (void)identifier )

/// Number of slots
#define AID_NUM_SLOTS 16u

#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_TYPES_H*/

/**@}*/
