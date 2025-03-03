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
/// @file      tests/VRTE_UT/mocks/utilities/mock_clock.hpp
/// @brief     Mock for clock_gettime
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_CLOCK_HPP_INCLUDED
#define MOCK_CLOCK_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"
#include <ctime>

class MockClock
{
public:
    MOCK_METHOD0(seconds, time_t());
    MOCK_METHOD0(nanoseconds, long());
};

MockClock* g_MockClockPtr = nullptr;

CREATE_MOCK_INSTANCE(MockClock, g_MockClockPtr);

int clock_gettimeMock(clockid_t, struct timespec* tp)
{
    tp->tv_sec  = g_MockClockPtr->seconds();
    tp->tv_nsec = g_MockClockPtr->nanoseconds();
    return 0;
}

#endif  // MOCK_CLOCK_HPP_INCLUDED
