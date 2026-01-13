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

/** @file aid_mechanism_config_checks.h
 * Mechanism config checks.
 * This contains private mechanism config check functions.
 */

#ifndef ARM_PRIVATE_AID_MECHANISM_CONFIG_CHECKS_H
#define ARM_PRIVATE_AID_MECHANISM_CONFIG_CHECKS_H

#include <arm/aid/param_checks/aid_common_config_checks.h>
#include <arm/aid/types/aid_mechanism_config.h>

#ifdef __cplusplus
extern "C" {
#endif

// coverity[misra_c_2012_rule_8_7_violation], part of the private API
/**
 * @brief Checks if a config structure instance is valid.
 * @param cfg The config pointer.
 * @returns @ref AID_SUCCESS if valid, @ref AID_ERR_INVALID_PARAMETER otherwise.
 */
static inline aid_error_t aid_check_mechanism_config( const aid_mechanism_config_t *cfg )
{
    // Check if the parameters are valid.
    bool valid = aid_check_pointer( cfg ) == AID_SUCCESS;
    valid = valid && ( aid_check_common_config( &cfg->common ) == AID_SUCCESS );
    valid = valid && ( aid_check_pointer_aligned4( cfg->isp_base_vaddr ) == AID_SUCCESS );
    valid = valid && ( cfg->ref_slot_id < AID_NUM_SLOTS );

    for ( uint8_t i = 0; i < AID_SAFETY_SLOT_MAX_NUM; i++ ) {
        valid = valid && ( aid_check_pointer_aligned4( cfg->slots[i].slot_cdma_vaddr ) == AID_SUCCESS );
        if ( i > 0U ) {
            valid = valid && ( cfg->slots[0].slot_cdma_vaddr != cfg->slots[i].slot_cdma_vaddr );
            valid = valid && ( cfg->slots[0].slot_cdma_phy_addr != cfg->slots[i].slot_cdma_phy_addr );
        }
    }

    // valid = valid && ( cfg->out_buffer_base_addr != cfg->raw_buffer_base_addr );

    return valid ? AID_SUCCESS : AID_ERR_INVALID_PARAMETER;
}

#ifdef __cplusplus
}
#endif

#endif /*ARM_PRIVATE_AID_MECHANISM_CONFIG_CHECKS_H*/
