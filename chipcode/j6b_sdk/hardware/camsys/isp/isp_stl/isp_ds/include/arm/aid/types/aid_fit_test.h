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

/** @file aid_fit_test.h
 * @ingroup types
 */

#ifndef ARM_AID_FIT_TEST_H
#define ARM_AID_FIT_TEST_H

#include <arm/aid/types/aid_error.h>
#include <arm/aid/types/aid_event.h>
#include <arm/aid/types/aid_event_data.h>
#include <arm/aid/types/aid_fault.h>
#include <arm/aid/types/aid_mechanism_config.h>
#include <arm/aid/types/aid_types.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  FIT Test definition, each test needs to configure this.
 * @ingroup types
 */
// coverity[definition]
typedef struct {
    void ( *setup )( const aid_mechanism_config_t *cfg ); ///< Setup test function.
    void ( *teardown )( void );                           ///< Teardown for test, clean up any relevant state.
    aid_error_t ( *event_handler )( aid_event_t evt, uint8_t slot_id,
                                    const aid_event_data_t *evt_data ); ///< Test event handler, this allows the
    ///< test to implement its own timing.
    const bool is_recovery_required; ///< true if ISP recovery is required at the end of the test
    const aid_fault_t fault;         ///< Fault code to be raised on test failure.
} aid_fit_test_t;

#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_FIT_TEST_H*/
