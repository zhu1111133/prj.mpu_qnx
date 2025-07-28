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
/// @file      tests/VRTE_UT/mocks/utilities/mock_exit.hpp
/// @brief     Mock for exit
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_EXIT_HPP_INCLUDED
#define MOCK_EXIT_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"
#include <setjmp.h>

class MockExit
{
public:
    MockExit()
        : exitCatchable(false){};
    MOCK_METHOD1(exit, void(int));
    bool CatchExit()
    {
        exitCatchable = true;
        return setjmp(env) != 0;
    }
    void PerformExit()
    {
        if (exitCatchable)
        {
            exitCatchable = false;
            longjmp(env, 1);
        }
    }
    jmp_buf env;
    bool    exitCatchable;
};

MockExit* g_MockExitPtr = nullptr;

CREATE_MOCK_INSTANCE(MockExit, g_MockExitPtr);

void exitMock(int retValue)
{
    g_MockExitPtr->exit(retValue);
    g_MockExitPtr->PerformExit();
}

namespace std
{
void exitMock(int retValue)
{
    ::exitMock(retValue);
}
}  // namespace std

// if this macro is called before calling function to test, exit will be simulated
// if not, "exit" will be treated as normal mocked method

#define CATCH_EXIT                                                                                                     \
    if (g_MockExitPtr->CatchExit())                                                                                    \
        return;

#endif  // MOCK_EXIT_HPP_INCLUDED
