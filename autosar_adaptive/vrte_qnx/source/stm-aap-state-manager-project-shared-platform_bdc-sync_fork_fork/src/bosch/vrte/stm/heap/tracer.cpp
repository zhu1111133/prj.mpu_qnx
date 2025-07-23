//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      src/bosch/vrte/stm/heap/tracer.cpp
/// @brief     lib to access to heap_trace library activation and deactivation
/// @copyright Robert Bosch GmbH 2023-2024
/// @author    VRTE STM Team
//
//=============================================================================

#include "bosch/vrte/stm/heap/tracer.hpp"
#include <dlfcn.h>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace heap
{

void Tracer::SetEnableValue(int value)
{
    int* _heap_trace_enabled_ptr{};
    /* RULECHECKER_comment(4, 1, check_c_style_cast,
    "RTLD_NEXT is defined as (void *)-1 from compiler headers", true); */
    /* RULECHECKER_comment(2, 1, check_reinterpret_cast,
    "Exception for reinterpret_cast: cast to void*", true); */
    _heap_trace_enabled_ptr = reinterpret_cast<int*>(::dlsym(RTLD_NEXT, "_heap_trace_enabled"));
    if (_heap_trace_enabled_ptr)
    {
        __atomic_store(_heap_trace_enabled_ptr, &value, __ATOMIC_SEQ_CST);
    }
}

void Tracer::Enable()
{
    SetEnableValue(1);
}

void Tracer::Disable()
{
    SetEnableValue(0);
}

size_t Tracer::GetTracerValue(const char* name)
{
    size_t  value{0UL};
    size_t* value_ptr{};
    /* RULECHECKER_comment(4, 1, check_c_style_cast,
    "RTLD_NEXT is defined as (void *)-1 from compiler headers", true); */
    /* RULECHECKER_comment(2, 1, check_reinterpret_cast,
    "Exception for reinterpret_cast: cast to void*", true); */
    value_ptr = reinterpret_cast<size_t*>(::dlsym(RTLD_NEXT, name));
    if (value_ptr)
    {
        __atomic_load(value_ptr, &value, __ATOMIC_SEQ_CST);
    }
    return value;
}

size_t Tracer::GetCurrentUsedMemory()
{
    return GetTracerValue("_heap_trace_memory_current");
}

size_t Tracer::GetMaxUsedMemory()
{
    return GetTracerValue("_heap_trace_memory_max");
}

}  // namespace heap
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
