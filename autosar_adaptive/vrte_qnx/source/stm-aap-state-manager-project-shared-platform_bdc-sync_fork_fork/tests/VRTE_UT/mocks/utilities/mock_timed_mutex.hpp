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
/// @file      tests/VRTE_UT/mocks/utilities/mock_timed_mutex.hpp
/// @brief     Mock get/set environment variable
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_TIMED_MUTEX_HPP_INCLUDED
#define MOCK_TIMED_MUTEX_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"
#include <chrono>

namespace std
{

class MockTimedMutex
{
public:
    MOCK_METHOD0(try_lock, bool());
    MOCK_METHOD1(try_lock_for, bool(const std::chrono::duration<int>&));
    MOCK_METHOD0(lock, void());
    MOCK_METHOD0(unlock, void());
};

MockTimedMutex* mockTimedMutex = nullptr;

class DeletgateeTimesMutex
{
public:
    bool try_lock()
    {
        return mockTimedMutex->try_lock();
    }
    bool try_lock_for(const std::chrono::duration<int>& x)
    {
        return mockTimedMutex->try_lock_for(x);
    }
    void lock()
    {
        return mockTimedMutex->lock();
    }
    void unlock()
    {
        return mockTimedMutex->unlock();
    }
};

CREATE_MOCK_INSTANCE(MockTimedMutex, mockTimedMutex);

}  // namespace std

#endif  // MOCK_TIMED_MUTEX_HPP_INCLUDED
