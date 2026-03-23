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

/** @file aid_module.h
 * Modules.
 * This contains the module enumeration.
 * @ingroup types
 */

/**
 * @defgroup  aid Arm ISP Diagnostic Library
 */

#ifndef ARM_AID_MODULE_H
#define ARM_AID_MODULE_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  List of modules.
 * @ingroup types
 */
typedef enum {
    // Mechanisms
    AID_MOD_MOB = 0, ///< @ref mob
    AID_MOD_TLB,     ///< @ref tlb
    AID_MOD_MCC,     ///< @ref mcc
    AID_MOD_CPC,     ///< @ref cpc
    AID_MOD_FIT,     ///< @ref fit

    // Wrappers
    AID_MOD_ROW, ///< @ref row
    AID_MOD_RBC, ///< @ref rbc

    // Helpers
    AID_MOD_SCC, ///< @ref scc
    AID_MOD_RCC, ///< @ref rcc

    AID_MOD_MAX, ///< Number of items in this enum.
    AID_MOD_INVALID = 255,
} aid_module_t;

#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_MODULE_H*/
