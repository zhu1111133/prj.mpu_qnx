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
/// @file      tests/VRTE_UT/mocks/std/mock_mutex.hpp
/// @brief     Mock of std::mutex
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_MUTEX_HPP_INCLUDED
#define MOCK_MUTEX_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include <mutex>

namespace std
{

class Mock_mutex
{
public:
    MOCK_METHOD0(lock, void());
    MOCK_METHOD0(try_lock, bool());
    MOCK_METHOD0(unlock, void());
};

Mock_mutex* g_mockmutex = nullptr;

class Mock_mutexDelegate
{
public:
    void lock()
    {
        g_mockmutex->lock();
    }

    bool try_lock()
    {
        return g_mockmutex->try_lock();
    }
    void unlock()
    {
        g_mockmutex->unlock();
    }
};

CREATE_MOCK_INSTANCE(Mock_mutex, g_mockmutex);

template <typename T> class Mock_lock_guard
{
public:
};

template <typename T> class Mock_lock_guardDelegate
{
public:
    static Mock_lock_guard<T>* mock;
    Mock_lock_guardDelegate(T& m) {}

    ~Mock_lock_guardDelegate() {}
};

CREATE_MOCK_INSTANCE_T(Mock_lock_guard, Mock_lock_guardDelegate, mutex, Mock_lock_guard_mutex_t);

}  // namespace std

#endif  // MOCK_MUTEX_HPP_INCLUDED
