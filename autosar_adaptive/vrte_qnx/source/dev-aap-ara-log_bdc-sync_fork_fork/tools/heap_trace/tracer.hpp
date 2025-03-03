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
/// @file      include/bosch/vrte/stm/heap/tracer.hpp
/// @brief     lib to access to heap_trace library
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_HEAP_TRACER_HPP_INCLUDED
#define BOSCH_VRTE_STM_HEAP_TRACER_HPP_INCLUDED

#include <cstddef>

namespace bosch
{
namespace vrte
{
namespace log
{
namespace heap
{

class Tracer
{
public:
    static void   Enable();
    static void   Disable();
    static size_t GetCurrentUsedMemory();
    static size_t GetMaxUsedMemory();

private:
    static void   SetEnableValue(int value);
    static size_t GetTracerValue(const char* name);
};

}  // namespace heap
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_HEAP_TRACER_HPP_INCLUDED
