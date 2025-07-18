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

/** @file aid_helper.c
 * Helper API functions.
 * This contains the top-level helper API function definitions.
 */

#include <arm/aid/aid_helper.h>

#include <arm/aid/helper/aid_scc.h>
#include <arm/aid/param_checks/aid_pointer_checks.h>
#include <arm/aid/param_checks/aid_stats_type_checks.h>

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_hlp_chk_stats_crc( aid_stats_type_t type, const uint32_t *buffer, const size_t sz )
{
    return aid_check_statistics_crc( type, buffer, sz );
}
