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
/// @file      tests/VRTE_UT/mocks/utilities/mock_chrono.hpp
/// @brief     Mock for simple chrono handling
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_CHRONO_HPP_INCLUDED
#define MOCK_CHRONO_HPP_INCLUDED

#include "ara/core/steady_clock.h"

#include "bosch/vrte/stm/mock_base.hpp"

class MockChrono
{
public:
    MOCK_METHOD0(now, uint64_t());
};

MockChrono* g_MockChronoPtr = nullptr;

CREATE_MOCK_INSTANCE(MockChrono, g_MockChronoPtr);

namespace ara
{
namespace core
{
class steady_clockMock
{
public:
    using time_point = ara::core::SteadyClock::time_point;
    static std::chrono::time_point<ara::core::SteadyClock> now()
    {
        return std::chrono::duration<uint64_t>(g_MockChronoPtr->now()) +
               std::chrono::time_point<ara::core::SteadyClock>{};
    }
};
}  // namespace core
}  // namespace ara

#endif  // MOCK_CHRONO_HPP_INCLUDED
