//
// Created by zhangyinan on 11/4/19.
//

#ifndef HBDK_SIM_BPU_H_
#define HBDK_SIM_BPU_H_
#pragma once

#include "hbdk_error.h"
#include "hbdk_march.h"
#include "hbdk_type.h"

#ifdef __cplusplus
#include <cstddef>
extern "C" {
#else
#include <stddef.h>
#endif

/// Initialize and set the memory size (unit: byte) of memory usable by BPU.
/// If not called, the memory size is default to 1GB (1024 * 1024 * 1024)
/// Must be called before any other HBRT API, otherwise this function has no effect
/// Call this API multiple times have no effect
/// The size must be page-aligned (multiple of 4096)
HBDK_PUBLIC hbrt_error_t hbrtSimMemoryInit(size_t size);

HBDK_PUBLIC hbrt_error_t hbrtSimBpu(uint32_t* ret_interrupt_num, const void* funccall, hbrt_march_t march);

HBDK_PUBLIC hbrt_error_t hbrtSimBpuExt(uint32_t* ret_interrupt_num, const void* funccall, uint32_t core_id,
                                       hbrt_march_t march);

#ifdef __cplusplus
}
#endif

#endif  // HBDK_SIM_BPU_H_
