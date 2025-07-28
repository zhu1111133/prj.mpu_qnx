//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      src/bosch/vrte/stm/heap/tracer.cpp
/// @brief     lib to access to heap_trace library
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#include "tracer.hpp"
#include <dlfcn.h>

namespace bosch
{
namespace vrte
{
namespace log
{
namespace heap
{

void Tracer::SetEnableValue(int value)
{
    int* _heap_trace_enabled_ptr{};
    // RULECHECKER_comment(1,1,check_c_style_cast,"have to cast void*",true)
    _heap_trace_enabled_ptr = static_cast<int*>(::dlsym(RTLD_DEFAULT, "_heap_trace_enabled"));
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
    // RULECHECKER_comment(1,1,check_c_style_cast,"have to cast void*",true)
    value_ptr = static_cast<size_t*>(::dlsym(RTLD_NEXT, name));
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
