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
/// @file      tests/VRTE_UT/mocks/std/mock_thread.hpp
/// @brief     Mock of std::thread
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_THREAD_HPP_INCLUDED
#define MOCK_THREAD_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include <functional>
#include <thread>

namespace std
{

class Mock_thread
{
public:
    MOCK_CONST_METHOD0(joinable, bool());
    MOCK_METHOD0(join, void());
    MOCK_METHOD0(native_handle, thread::native_handle_type());
};

Mock_thread* g_mockthread = nullptr;

class Mock_threadDelegate
{
public:
    Mock_threadDelegate() = default;

    Mock_threadDelegate(std::function<void()> /*f_fnc*/) {}

    ~Mock_threadDelegate() {}

    bool joinable() const
    {
        return g_mockthread->joinable();
    }

    void join()
    {
        g_mockthread->join();
    }

    thread::native_handle_type native_handle()
    {
        return g_mockthread->native_handle();
    }
};

CREATE_MOCK_INSTANCE(Mock_thread, g_mockthread);

}  // namespace std

#endif  // MOCK_THREAD_HPP_INCLUDED
