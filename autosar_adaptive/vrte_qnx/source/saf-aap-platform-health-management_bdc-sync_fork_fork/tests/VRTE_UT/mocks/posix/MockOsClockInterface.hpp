//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKOSCLOCKINTERFACE_HPP_INCLUDED
#define MOCKOSCLOCKINTERFACE_HPP_INCLUDED

#include "bosch/vrte/saf/timers/OsClockInterface.hpp"

/// @brief Mock class for units that have dependencies to clock_ system calls.
class MockOsClockInterface : public bosch::vrte::saf::timers::OsClockInterface
{
public:
    MOCK_CONST_METHOD3(clockNanosleep, int(int, const struct timespec*, struct timespec*));
    MOCK_CONST_METHOD1(clockGetTime, int(struct timespec*));
    MOCK_CONST_METHOD1(clockGetRes, int(struct timespec*));
};

#endif  // MOCKOSCLOCKINTERFACE_HPP_INCLUDED
