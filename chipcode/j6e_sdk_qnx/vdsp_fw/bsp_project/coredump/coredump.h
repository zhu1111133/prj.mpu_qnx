/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#ifndef HB_VDSP_COREDUMP_H
#define HB_VDSP_COREDUMP_H

#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @NO{S05E03C01I}
 * @ASIL{B}
 * @brief enable coredump feature.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
void hb_enable_coredump(void);

//-----------------------------------------------------------------------------
//  Catch exception, verify that the exception type is as
//  expected and dump the thread context.
//-----------------------------------------------------------------------------

// extern void _memmap_mem_dram0_end, _memmap_mem_dram0_start; // these are symbols defined by linker


#ifdef __cplusplus
}
#endif
#endif /* HB_VDSP_COREDUMP_H */
