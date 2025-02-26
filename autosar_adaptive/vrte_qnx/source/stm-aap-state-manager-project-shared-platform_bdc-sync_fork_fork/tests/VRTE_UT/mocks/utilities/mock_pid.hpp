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
/// @file      tests/VRTE_UT/mocks/utilities/mock_pid.hpp
/// @brief     Mock get/set environment variable
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_PID_HPP_INCLUDED
#define MOCK_PID_HPP_INCLUDED

#include "mocks/bosch/vrte/stm/mock_base.hpp"

class MockPid
{
public:
    MOCK_METHOD0(getppid, pid_t());
};

MockPid* g_MockPidPtr = nullptr;

CREATE_MOCK_INSTANCE(MockPid, g_MockPidPtr);

pid_t getppidMock()
{
    return g_MockPidPtr->getppid();
}

#endif  // MOCK_PID_HPP_INCLUDED
