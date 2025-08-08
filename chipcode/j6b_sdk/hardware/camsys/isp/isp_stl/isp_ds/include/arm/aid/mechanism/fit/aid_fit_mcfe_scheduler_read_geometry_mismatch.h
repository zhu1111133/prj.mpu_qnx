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

/** @file aid_fit_mcfe_scheduler_read_geometry_mismatch.h
 * @ingroup fit
 * @brief FIT test to trigger AID_SW_FAULT_FIT_MCFE_SCHEDULER_READ_GEOMETRY_MISMATCH
 * @{
 */

#ifndef AID_FIT_MCFE_SCHEDULER_READ_GEOMETRY_MISMATCH_H
#define AID_FIT_MCFE_SCHEDULER_READ_GEOMETRY_MISMATCH_H

#include <arm/aid/types/aid_fit_test.h>

#ifdef __cplusplus
extern "C" {
#endif

const aid_fit_test_t *aid_fit_get_mcfe_scheduler_read_geometry_mismatch( void );

#ifdef __cplusplus
}
#endif

#endif /*AID_FIT_MCFE_SCHEDULER_READ_GEOMETRY_MISMATCH_H*/

/**@}*/