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

#pragma once

#include <time.h>

class ClockTimer
{
public:
    void start()
    {
        clock_gettime(CLOCK_REALTIME, &begin_);
    }

    void stop()
    {
        clock_gettime(CLOCK_REALTIME, &end_);
    }

    double timeInUs()
    {
        long seconds     = end_.tv_sec - begin_.tv_sec;
        long nanoseconds = end_.tv_nsec - begin_.tv_nsec;
        double elapsed   = seconds * 1e6 + nanoseconds * 1e-3;
        return elapsed;
    }

    double timeInNs()
    {
        long seconds     = end_.tv_sec - begin_.tv_sec;
        long nanoseconds = end_.tv_nsec - begin_.tv_nsec;
        double elapsed   = seconds * 1e9 + nanoseconds;
        return elapsed;
    }

private:
    struct timespec begin_;
    struct timespec end_;
};
