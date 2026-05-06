/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2026-2026, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file hb_vdsp_stl_loop.h
 *
 * @NO{S05E02C06}
 * @ASIL{B}
 */
#ifndef HB_VDSP_STL_LOOP_H
#define HB_VDSP_STL_LOOP_H

#include "hb_vdsp_stl.h"

/**
 * @NO{S05E02C06I}
 * @ASIL{B}
 * @brief stl loop
 *
 * @param[in] stl_dram0_p: stl dram0 layout ptr
 * @param[in] stl_dram1_p: stl dram1 layout ptr
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
void hb_vdsp_stl_loop(stl_dram_layout_t *stl_dram0_p, stl_dram_layout_t *stl_dram1_p);

#endif //HB_VDSP_STL_LOOP_H
