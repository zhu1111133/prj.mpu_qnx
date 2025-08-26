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
/// @file         Thread.cpp
/// @brief        Thread utility provides simplified interfaces to create threads.

#include "utils/Thread.hpp"
#include "log/Debug.hpp"
#include "ara/core/string.h"
namespace exm
{
namespace utils
{
Thread::Thread() : pthread(0), threadRunning(false)
{
    // left empty
}

Thread::~Thread()
{
    if (threadRunning)
    {
        // Abort thread if no one has done it yet.
        if (0 != pthread_cancel(pthread))
        {
            // error
            // we won't throw an error
        }
        if (0 != pthread_join(pthread, nullptr))
        {
            // error
            // we won't throw an error
        }
    }
} // Not covered: Only the deleting destructor is not covered. We don't use the heap.

extern "C"
{
    static void* c_start_routine(void* arg)

    {
        if (nullptr != arg)
        {
            IThread* const start_routine = static_cast<IThread*>(arg);

            start_routine->routine();
        }

        return nullptr;
    }
}

StdReturnType Thread::create(IThread& start_routine, const char* name)
{
    if (threadRunning)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (nullptr == name)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    // Create attributes for pthread_create()
    /* RULECHECKER_comment(1, 1, check_union_object, "Union type defined in external library is used.", true) */
    pthread_attr_t attr;
    if (pthread_attr_init(&attr) != 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (pthread_create(&pthread, &attr, &c_start_routine, &start_routine) != 0)
    {
        if (0 != pthread_attr_destroy(&attr))
        {
            // error
            // do nothing
        }

        return StdReturnType::GENERAL_ERROR;
    }
    else
    {
        // The thread name is only set for debug purpose.
        // We won't check for error here.
        if (0 != pthread_setname_np(pthread, name))
        {
            // error
            // do nothing
        }

        threadRunning = true;
    }

    if (0 != pthread_attr_destroy(&attr))
    {
        (void)attr;
        // error
        // do nothing
    }

    return StdReturnType::OK;
}

StdReturnType Thread::join()
{
    if (!threadRunning)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (pthread_join(pthread, nullptr) != 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    threadRunning = false;
    return StdReturnType::OK;
}

StdReturnType Thread::cancel()
{

    if (!threadRunning)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (pthread_cancel(pthread) != 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}
} // namespace utils
} // namespace exm
