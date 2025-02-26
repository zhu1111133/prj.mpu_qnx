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
/// @file      tests/VRTE_UT/mocks/utilities/mock_conditional_variable.hpp
/// @brief     Mock for signal handling
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_CONDITIONAL_VARIABLE_HPP_INCLUDED
#define MOCK_CONDITIONAL_VARIABLE_HPP_INCLUDED

#include "ara/core/steady_clock.h"
#include "bosch/vrte/stm/mock_base.hpp"
#include <condition_variable>

namespace std
{

class Mockcondition_variable
{
public:
    MOCK_CONST_METHOD0(wait, void());
    MOCK_CONST_METHOD0(timeout, bool());
    MOCK_METHOD0(notify_one, void());
};

Mockcondition_variable* g_Mockcondition_variablePtr = nullptr;

CREATE_MOCK_INSTANCE(Mockcondition_variable, g_Mockcondition_variablePtr);

class Mockcondition_variable_delegatee
{
public:
    void notify_one()
    {
        g_Mockcondition_variablePtr->notify_one();
    }
    void wait(std::unique_lock<std::mutex>&)
    {
        g_Mockcondition_variablePtr->wait();
    }
    bool wait_for(std::unique_lock<std::mutex>&, const std::chrono::milliseconds&, std::function<bool()> stop_waiting)
    {
        do
        {
            if (g_Mockcondition_variablePtr->timeout())
            {
                return false;
            }
        } while (!stop_waiting());
        return true;
    }
};

};  // namespace std

#endif  // MOCK_CONDITIONAL_VARIABLE_HPP_INCLUDED
