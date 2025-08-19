/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

/******************************************************************************
 * @file        mock_exit.h
 * @brief       mock for exit function
 *
 * @swcomponent emmc access monitor
 ********************************************************************************/

#ifndef MOCK_EXIT_H
#define MOCK_EXIT_H

#include <gmock/gmock.h>

#include <setjmp.h>

class MockExit
{
public:
    MOCK_METHOD(void, Exit, (int));
    jmp_buf env;
};

static MockExit* mockExitPtr = nullptr;

void
CallMockExit(int status)
{
    mockExitPtr->Exit(status);
    longjmp(mockExitPtr->env, status);
}

#define CATCH_EXIT(x)                      \
    {                                      \
        if (setjmp(mockExitPtr->env) == 0) \
        {                                  \
            (x);                           \
        }                                  \
    }

#define exit CallMockExit

#endif  // MOCK_EXIT_H
