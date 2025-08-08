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

/** @file aid_version.h
 * @defgroup version Version
 * @ingroup aid
 * @{
 */

#ifndef ARM_AID_VERSION_H
#define ARM_AID_VERSION_H

#ifdef __cplusplus
extern "C" {
#endif


#define AID_VERSION_MAJOR (0u)
#define AID_VERSION_MINOR (1u)
#define AID_VERSION ( ( AID_VERSION_MAJOR * 100u ) + AID_VERSION_MINOR )

#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_VERSION_H*/

/**@}*/
