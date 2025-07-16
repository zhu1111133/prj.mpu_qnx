//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef TESTS_COMMON_THREAD_UTILS_HPP
#define TESTS_COMMON_THREAD_UTILS_HPP

#ifdef __QNX__
#    include "qnx/ThreadUtils.hpp"
#else

#include <sched.h>

int CurrentThreadSetRunmask(unsigned int cpu)
{
    cpu_set_t cpu_set;
    CPU_ZERO(&cpu_set);
    CPU_SET(cpu, &cpu_set);
    return sched_setaffinity(0, sizeof(cpu_set_t), &cpu_set) == 0;
}
#endif

#endif // TESTS_COMMON_THREAD_UTILS_HPP
