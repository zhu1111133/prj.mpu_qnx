//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/exm/mock_thread.hpp
/// @brief     Mock for class "Thread"
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_THREAD_HPP_INCLUDED
#define MOCK_THREAD_HPP_INCLUDED

// Make sure the original header is not used.
#define VRTE_EXM_THREAD_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include "utils/StdReturnType.hpp"

#include <functional>

namespace bosch
{
namespace vrte
{
namespace exm
{

class Mock_Thread
{
public:
    MOCK_METHOD0(assertion, ::exm::StdReturnType());
    MOCK_METHOD0(join, ::exm::StdReturnType());
};

Mock_Thread* g_mockThread = nullptr;

CREATE_MOCK_INSTANCE(Mock_Thread, g_mockThread);

class Thread
{
public:
    Thread(const char* /*threadAttrRef*/, const char* /*threadNameSuffix*/, std::function<void()> /*fnc*/) {}

    ~Thread() {}

    ::exm::StdReturnType assertion()
    {
        return g_mockThread->assertion();
    }

    ::exm::StdReturnType join()
    {
        return g_mockThread->join();
    }
};

}  // namespace exm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_THREAD_HPP_INCLUDED
