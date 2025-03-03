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

/** @file aid_assert.h
 * @ingroup param_check
 * @brief Internal use assert.
 * @{
 */

#ifndef ARM_AID_ASSERT_H
#define ARM_AID_ASSERT_H

#ifdef __cplusplus
extern "C" {
#endif

#ifdef UNIT_TESTING
extern void mock_assert( const int result, const char *const expression, const char *const file, const int line );
#define aid_assert( expression ) mock_assert( (int)( expression ), #expression, __FILE__, __LINE__ );
#else
#define aid_assert( expression ) (void)( ( expression ) )
#endif


#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_ASSERT_H*/

/**@}*/
