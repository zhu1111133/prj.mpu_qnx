//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2024, ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "bosch/vrte/saf/heap/tracer.hpp"

#include <dlfcn.h>

namespace bosch
{
namespace vrte
{
namespace saf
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

}  // namespace heap
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
