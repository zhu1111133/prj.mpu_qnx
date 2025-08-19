//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      AppB.cpp
/// @brief     Simple dummy application
/// @copyright Robert Bosch GmbH 2018
/// @author    Daniel Unger
//=============================================================================

#include "ara/exec/execution_client.h"
#include "log/Debug.hpp"
#include "test_support.hpp"
#include "FileSync.hpp"
#include "AraExecMacros.hpp"

#include <signal.h>
#include <iostream>
#include <fstream>

#include "exm_config/src/Semaphore.hpp"

static const int32_t timeout = 5;

Semaphore ErrorSemaphore("/ExmErrorSem");
int32_t g_test_failed = 1;
timer_t g_timer_id;

void
timer_handler(union sigval signal)
{
    (void)signal;
    printf("SigStopAppB: no error signalled from EXMD after %d seconds\n", timeout);
    g_test_failed = 0;
    ErrorSemaphore.post();
}

static int32_t
set_timer()
{
    struct sigevent     event;
    struct itimerspec   timer_spec;
    struct itimerspec   timer_spec_saved;
    int32_t             rc;

    /* Create a timer resource. */
    memset(&event, 0, sizeof(event));

    event.sigev_notify = SIGEV_THREAD;
    event.sigev_signo = SIGRTMIN;
    event.sigev_value.sival_ptr = NULL;
    event.sigev_notify_attributes = NULL;
    event.sigev_notify_function = timer_handler;

    rc = timer_create(CLOCK_REALTIME, &event, &g_timer_id);
    if (rc < 0)
    {
        return -1;
    }

    /* Configure and fire the timer. */
    timer_spec.it_interval.tv_sec = timeout;
    timer_spec.it_value.tv_sec = timeout;
    timer_spec.it_interval.tv_nsec = 0;
    timer_spec.it_value.tv_nsec = 0;

    rc = timer_settime(g_timer_id, 0, &timer_spec, &timer_spec_saved);
    if (rc < 0)
    {
        return -1;
    }

    return 0;
}

int main()
{
    TEST_START("SigStopAppB");

    TEST_REPORT_STATE_OK(kRunning);

    std::string line;
    std::ifstream myfile ("SigStopAppA_pid.txt");
    std::getline(myfile, line);
    pid_t SigStopAppA_pid = std::stoi(line, nullptr);

    TEST_PRINTF("SigStopAppB: SigStopAppA has pid %d\n", SigStopAppA_pid);

    if (set_timer() < 0)
    {
        TEST_FAILED("Cannot start timer");
        return -1;
    }

    // send SIGCONT
    if(kill(SigStopAppA_pid, SIGCONT) != 0)
    {
        TEST_FAILED("kill(SIGCONT) failed");
        return -1;
    }

    ErrorSemaphore.wait();

    #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif

    if (g_test_failed)
    {
        timer_delete(g_timer_id);
        TEST_FAILED("exmd has reported an error!");
        FileSync::LockIfPossible("test_finished.log");
        return -1;
    }
    else
    {
        timer_delete(g_timer_id);
        TEST_PASSED();
        FileSync::LockIfPossible("test_finished.log");
    }

    return 0;
}
