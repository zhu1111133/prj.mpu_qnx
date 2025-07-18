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

/** @file aid_wrapper_config.h
 * @brief This contains the wrapper configuration structure.
 * @ingroup types
 */

#ifndef ARM_AID_WRAPPER_CONFIG_H
#define ARM_AID_WRAPPER_CONFIG_H

#include <arm/aid/types/aid_common_config.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  Wrapper library configuration structure type.
 * @ingroup types
 */
// coverity[definition]
typedef struct {
    bool aid_wrapper_cfg_init;
    aid_common_config_t common; ///< Callbacks, etc.
    void *reg_base_addr;        ///< Register base address.
} aid_wrapper_config_t;

#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_WRAPPER_CONFIG_H*/