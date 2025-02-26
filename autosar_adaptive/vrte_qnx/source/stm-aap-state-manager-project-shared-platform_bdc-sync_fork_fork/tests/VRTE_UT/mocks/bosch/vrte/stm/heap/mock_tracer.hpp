//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/heap/mock_tracer.hpp
/// @brief     Mock get/set environment variable
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_TRACER_HPP_INCLUDED
#define MOCK_TRACER_HPP_INCLUDED

#include "bosch/vrte/stm/heap/tracer.hpp"
#include "mocks/bosch/vrte/stm/mock_base.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace heap
{

class MockTracer
{
public:
    MOCK_METHOD0(GetCurrentUsedMemory, size_t());
    MOCK_METHOD0(GetMaxUsedMemory, size_t());
};

MockTracer* g_MockTracerPtr = nullptr;

CREATE_MOCK_INSTANCE(MockTracer, g_MockTracerPtr);

size_t Tracer::GetCurrentUsedMemory()
{
    return g_MockTracerPtr->GetCurrentUsedMemory();
}

size_t Tracer::GetMaxUsedMemory()
{
    return g_MockTracerPtr->GetMaxUsedMemory();
}

void Tracer::Enable() {}

void Tracer::Disable() {}

}  // namespace heap
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_TRACER_HPP_INCLUDED
