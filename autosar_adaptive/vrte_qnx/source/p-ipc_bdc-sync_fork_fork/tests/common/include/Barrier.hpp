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

#ifndef TESTS_COMMON_BARRIER_HPP
#define TESTS_COMMON_BARRIER_HPP

#include <assert.h>
#include <errno.h>
#include <fcntl.h>
#include <iostream>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <thread>
#include <unistd.h>

/** @brief Intra-Process barrier. */
class Barrier
{
public:
    Barrier(unsigned int count)
    {
        int result = pthread_barrier_init(&barrier_, nullptr, count);
        static_cast<void>(result);
    }

    ~Barrier()
    {
        pthread_barrier_destroy(&barrier_);
    }

    void wait()
    {
        int result = pthread_barrier_wait(&barrier_);
        static_cast<void>(result);
    }

private:
    pthread_barrier_t barrier_;
};

#endif // TESTS_COMMON_BARRIER_HPP
