/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2023 ARM or its affiliates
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

#if !defined( __ACAMERA_FSM_LIST_H__ )
#define __ACAMERA_FSM_LIST_H__

#include "system_types.h"


enum {
    MAIN_IRQ_PERF_SECTION,
    GENERAL_PERF_SECTION,
    SENSOR_PERF_SECTION,
    CONTROL_PERF_SECTION,
    DECOMPANDER_PERF_SECTION,
    FRAME_STITCH_PERF_SECTION,
    OUTPUT_FORMATTER_PERF_SECTION,
    RAW_SCALER_PERF_SECTION,
    RGB_SCALER_PERF_SECTION,
    CROP_PERF_SECTION,
    CMOS_PERF_SECTION,
    AE_PERF_SECTION,
    HISTOGRAM_PERF_SECTION,
    AWB_PERF_SECTION,
    GAMMA_MANUAL_PERF_SECTION,
    COLOR_MATRIX_PERF_SECTION,
    MESH_SHADING_PERF_SECTION,
    IRIDIX_PERF_SECTION,
    MCFE_PERF_SECTION,
    FRAME_CHECK_PERF_SECTION,
    METADATA_PERF_SECTION,
    SHARPENING_PERF_SECTION,
    NOISE_REDUCTION_PERF_SECTION,
    DEFECT_PIXEL_PERF_SECTION,
    SBUF_PERF_SECTION,
    ISP_WRAPPER_PERF_SECTION,
    CAC_PERF_SECTION,
    RADIAL_SHADING_PERF_SECTION,
    NOISE_PROFILE_PERF_SECTION,
    DEMOSAIC_PERF_SECTION,
    RAW_FE_PERF_SECTION,
    PURPLE_FRINGE_PERF_SECTION,
    CNR_PERF_SECTION,
    PERF_SECTION_COUNT
};

#define FSM_NAMES                                                                                                                                                                                                                                                                                                                                                                                                                                         \
    {                                                                                                                                                                                                                                                                                                                                                                                                                                                     \
        "main_irq_handler", "general", "sensor", "control", "decompander", "frame_stitch", "output_formatter", "raw_scaler", "rgb_scaler", "crop", "cmos", "ae", "histogram", "awb", "gamma_manual", "color_matrix", "mesh_shading", "iridix", "mcfe", "frame_check", "metadata", "sharpening", "noise_reduction", "defect_pixel", "sbuf", "isp_wrapper", "cac", "radial_shading", "noise_profile", "demosaic", "raw_fe", "purple_fringe", "cnr", "total" \
    }

#endif // __ACAMERA_FSM_LIST_H__
