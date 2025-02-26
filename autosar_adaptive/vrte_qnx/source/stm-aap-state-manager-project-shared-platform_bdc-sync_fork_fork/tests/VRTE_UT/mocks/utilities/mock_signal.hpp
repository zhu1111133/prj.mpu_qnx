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
/// @file      tests/VRTE_UT/mocks/utilities/mock_signal.hpp
/// @brief     Mock for signal handling
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_SIGNAL_HPP_INCLUDED
#define MOCK_SIGNAL_HPP_INCLUDED

namespace trash
{
#include "signal.h"
}

#include "bosch/vrte/stm/mock_base.hpp"

#ifdef sa_handler
#undef sa_handler
#endif
#ifdef sa_sigaction
#undef sa_sigaction
#endif
#ifdef action
#undef action
#endif

struct sigactionMock
{
    void (*sa_handler)(int);
    void (*sa_sigaction)(int, siginfo_t*, void*);
    sigset_t sa_mask;
    int      sa_flags;
    void (*sa_restorer)(void);
};

class MockSignal
{
public:
    MOCK_METHOD1(sigemptyset, int(sigset_t*));
    MOCK_METHOD3(sigaction, int(int, const struct sigactionMock*, const struct sigactionMock*));
};

MockSignal* g_MockSignalPtr = nullptr;

CREATE_MOCK_INSTANCE(MockSignal, g_MockSignalPtr);

int sigemptysetMock(sigset_t* set)
{
    return g_MockSignalPtr->sigemptyset(set);
}

int sigactionMock(int signum, const struct sigactionMock* act, struct sigactionMock* oldact)
{
    return g_MockSignalPtr->sigaction(signum, act, oldact);
}

#endif  // MOCK_SIGNAL_HPP_INCLUDED
