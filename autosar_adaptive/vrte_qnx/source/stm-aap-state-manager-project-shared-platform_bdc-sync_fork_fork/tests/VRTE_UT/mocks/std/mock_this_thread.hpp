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
/// @file      tests/VRTE_UT/mocks/std/mock_this_thread.hpp
/// @brief     Mock of std::this_thread
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_THIS_THREAD_HPP_INCLUDED
#define MOCK_THIS_THREAD_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include <chrono>

namespace std
{

class Mock_this_thread
{
public:
    MOCK_METHOD1(sleep_for, void(const std::chrono::milliseconds&));
};

Mock_this_thread* g_mockthis_thread = nullptr;

namespace Mock_this_threadDelegate
{
void sleep_for(const std::chrono::milliseconds& sleep_duration)
{
    g_mockthis_thread->sleep_for(sleep_duration);
}
}  // namespace Mock_this_threadDelegate

CREATE_MOCK_INSTANCE(Mock_this_thread, g_mockthis_thread);

}  // namespace std

#endif  // MOCK_THIS_THREAD_HPP_INCLUDED
