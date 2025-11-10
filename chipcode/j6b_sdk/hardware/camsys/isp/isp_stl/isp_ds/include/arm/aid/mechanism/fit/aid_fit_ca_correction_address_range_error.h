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

/** @file aid_fit_ca_correction_address_range_error.h
 * @ingroup fit
 * @brief FIT test to trigger CA_CORRECTION_ADDRESS_RANGE_ERROR
 * @{
 */

#ifndef AID_FIT_CA_CORRECTION_ADDRESS_RANGE_ERROR_H
#define AID_FIT_CA_CORRECTION_ADDRESS_RANGE_ERROR_H

#include <arm/aid/types/aid_fit_test.h>

#ifdef __cplusplus
extern "C" {
#endif

const aid_fit_test_t *aid_fit_get_ca_corr_address_range_error( void );

#ifdef __cplusplus
}
#endif

#endif /*AID_FIT_CA_CORRECTION_ADDRESS_RANGE_ERROR_H*/

/**@}*/