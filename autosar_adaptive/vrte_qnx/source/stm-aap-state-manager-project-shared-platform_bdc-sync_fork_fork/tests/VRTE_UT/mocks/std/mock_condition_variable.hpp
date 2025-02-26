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
/// @file      tests/VRTE_UT/mocks/std/mock_condition_variable.hpp
/// @brief     Mock of std::condition_variable
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_CONDITION_VARIABLE_HPP_INCLUDED
#define MOCK_CONDITION_VARIABLE_HPP_INCLUDED

#include "ara/core/steady_clock.h"
#include "bosch/vrte/stm/mock_base.hpp"

#include <condition_variable>
#include <mutex>

namespace std
{

template <typename T> class Mock_condition_variable
{
public:
    MOCK_METHOD0_T(notify_one, void());
    MOCK_METHOD0_T(notify_all, void());

    MOCK_METHOD1_T(wait, void(std::unique_lock<T>&));

    // We use a little hack here, by assuming that the Predicate template argument
    // can always be boiled down to an std::function.
    // Since the original methods are all templated (duration type, clock type, predicate type)
    // the definitions given here might not suffice for all STM usecases. They can however always be
    // extended.
    MOCK_METHOD2_T(wait, void(std::unique_lock<T>&, std::function<void()>));
    MOCK_METHOD3_T(wait_for, bool(std::unique_lock<T>&, const std::chrono::milliseconds&, std::function<void()>));
    MOCK_METHOD2_T(wait_until, std::cv_status(std::unique_lock<T>&, const ara::core::SteadyClock::time_point&));
    MOCK_METHOD3_T(wait_until,
                   bool(std::unique_lock<T>&, const ara::core::SteadyClock::time_point&, std::function<void()>));
};

template <typename T> class Mock_condition_variableDelegate
{
public:
    static Mock_condition_variable<T>* mock;

    void notify_one()
    {
        mock->notify_one();
    }

    void notify_all()
    {
        mock->notify_all();
    }

    void wait(std::unique_lock<T>& lock)
    {
        mock->wait(lock);
    }

    void wait(std::unique_lock<T>& lock, std::function<void()> stop_waiting)
    {
        mock->wait(lock, stop_waiting);
    }

    bool
    wait_for(std::unique_lock<T>& lock, const std::chrono::milliseconds& rel_time, std::function<void()> stop_waiting)
    {
        return mock->wait_for(lock, rel_time, stop_waiting);
    }

    std::cv_status wait_until(std::unique_lock<T>& lock, const ara::core::SteadyClock::time_point& timeout_time)
    {
        return mock->wait_until(lock, timeout_time);
    }

    bool wait_until(std::unique_lock<T>&                      lock,
                    const ara::core::SteadyClock::time_point& timeout_time,
                    std::function<void()>                     stop_waiting)
    {
        return mock->wait_until(lock, timeout_time, stop_waiting);
    }
};

}  // namespace std

#endif  // MOCK_CONDITION_VARIABLE_HPP_INCLUDED
