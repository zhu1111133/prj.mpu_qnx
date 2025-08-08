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

/** @file aid_util_copy.h
 * Copy utils.
 * This contains private copy util functions.
 */

#ifndef ARM_PRIVATE_AID_UTIL_COPY_H
#define ARM_PRIVATE_AID_UTIL_COPY_H

#include <arm/aid/types/aid_types.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 *  Wrapper to memmove to suppress MISRA-C warnings.
 * @param dst Destination buffer.
 * @param dst_offset Offset in the destination buffer.
 * @param src Source buffer.
 * @param src_offset Offset in the source buffer.
 * @param size Size to copy.
 * @warning Assumes size is aligned to 4 byte boundary.
 */
// coverity[misra_c_2012_rule_8_7_violation], part of the private API
// coverity[misra_c_2012_rule_8_13_violation], false postive, dst is not const here
static inline void aid_util_copy_u32( void *dst, size_t dst_offset, const void *src, size_t src_offset, size_t size )
{
    // Naive loop, no alignment checks, no optimizations
    {
        size_t size_u32 = size >> 2U; // Number of 32 bit words

        // coverity[misra_c_2012_rule_11_6_violation], needed
        uintptr_t src_addr = (uintptr_t)src;

        // coverity[misra_c_2012_rule_11_6_violation], needed
        uintptr_t dst_addr = (uintptr_t)dst;

        // coverity[misra_c_2012_rule_11_4_violation], needed
        const uint32_t *p_src_u32 = (const uint32_t *)( src_addr + src_offset );

        // coverity[misra_c_2012_rule_11_4_violation], needed
        volatile uint32_t *p_dst_u32 = (volatile uint32_t *)( dst_addr + dst_offset );

        while ( size_u32 > 0U ) {
            *p_dst_u32 = *p_src_u32;
            ++p_dst_u32;
            ++p_src_u32;
            --size_u32;
        }
    }
}

#ifdef __cplusplus
}
#endif

#endif /*ARM_PRIVATE_AID_UTIL_COPY_H*/