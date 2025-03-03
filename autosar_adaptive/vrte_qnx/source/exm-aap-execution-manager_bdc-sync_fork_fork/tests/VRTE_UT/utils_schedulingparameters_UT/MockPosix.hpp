//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      MockPosix.hpp
/// @brief     Mock class for system calls
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Alin Maris
//====================================================================================

#ifndef MOCK_POSIX
#define MOCK_POSIX

#include <gmock/gmock.h>

#include <pthread.h>

class MockPosix
{
public:
    MOCK_METHOD(int, PthreadGetSchedParam, (pthread_t, int *, struct sched_param *));
};

static MockPosix* mock_posix = nullptr;

#define pthread_getschedparam(x, y, z) mock_posix->PthreadGetSchedParam((x), (y), (z))

#endif  // MOCK_POSIX
