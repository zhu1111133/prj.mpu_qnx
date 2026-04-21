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

/** @file aid_fit_test_common.h
 * @ingroup fit
 * @{
 */

#ifndef AID_FIT_TEST_COMMON_H
#define AID_FIT_TEST_COMMON_H

#ifdef __cplusplus
extern "C" {
#endif

#define AID_FIT_DEFAULT_SAFETY_SLOT_ID 0U          ///< Slot ID to be used in FIT tests
#define AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD 1U ///< The default frame threshold afterwhich a fault is raised
#define AID_FIT_RAW_BUFFER_INDEX ( 0U )            ///< The POST scheduler uses raw buffer 0
#define AID_FIT_OUT_BUFFER_INDEX ( 0U )
#define AID_FIT_PORT_COUNT ( 4U )

#ifdef __cplusplus
}
#endif

#endif /*AID_FIT_TEST_COMMON_H*/

/**@}*/
