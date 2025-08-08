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

/** @file aid_stats_type.h
 * Stats type.
 * This contains the stats type enumeration.
 * @ingroup types
 */

#ifndef ARM_AID_STATS_TYPE_H
#define ARM_AID_STATS_TYPE_H

#ifdef __cplusplus
extern "C" {
#endif


#define AID_STATS_METERING_MAX_ZONES ( 225U )      ///< Metering histogram maximum zone count as defined by hardware.
#define AID_STATS_METERING_ZONE_SIZE_BYTES ( 8U )  ///< Metering histogram zone size in bytes.
#define AID_STATS_METERING_META_SIZE_BYTES ( 16U ) ///< meta data for statistics is 4*32bits


#define AID_STATS_METERING_ZONES_TO_BYTES( zones )                                                                     \
    ( ( (zones)*AID_STATS_METERING_ZONE_SIZE_BYTES ) +                                                                 \
      AID_STATS_METERING_META_SIZE_BYTES ) ///< Helper macro to calculate the buffer size in bytes based on number of
                                           ///< zones.

#define AID_STATS_METERING_BUFFER_MIN_SZ                                                                               \
    AID_STATS_METERING_ZONES_TO_BYTES(                                                                                 \
        2U ) ///< Minimum possible buffer size for metering histogram (2 zones configured).


#define AID_STATS_METERING_BUFFER_MAX_SZ                                                                               \
    AID_STATS_METERING_ZONES_TO_BYTES( AID_STATS_METERING_MAX_ZONES ) ///< Maximum possible buffer size in bytes for


#define AID_STATS_HISTOGRAM_BINS_SIZE ( 1024U )           ///< Number of bins in the histogram.
#define AID_STATS_HISTOGRAM_TAIL_REGS_SIZE_DWORDS ( 12U ) ///< Hisogram metadata dwords (uint32_t)
#define AID_STATS_HISTOGRAM_BUFFER_SIZE_DWORDS                                                                         \
    ( ( AID_STATS_HISTOGRAM_BINS_SIZE / 2U ) +                                                                         \
      AID_STATS_HISTOGRAM_TAIL_REGS_SIZE_DWORDS ) ///< Size of the buffer in dwords (uint32_t) required for this histogram.
#define AID_STATS_HISTOGRAM_BUFFER_SIZE_BYTES                                                                          \
    ( AID_STATS_HISTOGRAM_BUFFER_SIZE_DWORDS * 4U ) ///< Size of the histogram buffer in bytes.

/**
 * @brief  Type of statistics.
 * @ingroup types
 */
typedef enum {
    AID_STATS_TYPE_HISTOGRAM = 0, ///< Histogram stats, expected size is #AID_STATS_HISTOGRAM_BUFFER_SIZE_BYTES
    AID_STATS_TYPE_AE_METERING,   ///< Auto exposure 5-bin stats, expected size is in the range
                                  ///< (#AID_STATS_METERING_BUFFER_MIN_SZ, #AID_STATS_METERING_BUFFER_MAX_SZ)
    AID_STATS_TYPE_AWB_METERING,  ///< AWB stats, expected size is in the range
                                  ///< (#AID_STATS_METERING_BUFFER_MIN_SZ, #AID_STATS_METERING_BUFFER_MAX_SZ)
    AID_STATS_TYPE_MAX,           ///< Number of items in this enum.
} aid_stats_type_t;

/**
 * @brief Helper macro to check if the type is valid.
 */
#define AID_IS_STATS_TYPE_VALID( type )                                                                                \
    ( ( ( type ) == AID_STATS_TYPE_HISTOGRAM ) || ( ( type ) == AID_STATS_TYPE_AE_METERING ) ||                        \
      ( ( type ) == AID_STATS_TYPE_AWB_METERING ) )


#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_STATS_TYPE_H*/