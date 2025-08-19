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
/// @file      tests/VRTE_UT/mocks/mock_pthread.hpp
/// @brief     Mock of pthread functions
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_PTHREAD_HPP_INCLUDED
#define MOCK_PTHREAD_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include <chrono>

class Mock_pthread
{
public:
    MOCK_METHOD2(pthread_setname_np, int(pthread_t, const char*));
};

Mock_pthread* g_mockpthread = nullptr;

int Mock_pthread_setname_np(pthread_t __target_thread, const char* __name)
{
    return g_mockpthread->pthread_setname_np(__target_thread, __name);
}

CREATE_MOCK_INSTANCE(Mock_pthread, g_mockpthread);

#endif  // MOCK_PTHREAD_HPP_INCLUDED
