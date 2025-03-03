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
#ifndef _SIGNAL_H
#define _SIGNAL_H

#ifdef __QNX__
#include <sys/siginfo.h>
#endif
#include "gmock/gmock.h"

#define SIGINT  2  /* interrupt */
#define	SIGILL  4  /* illegal instruction (not reset when caught) */
#define	SIGTERM 15 /* software termination signal from kill */

typedef int sig_atomic_t;
void (*signal(int, void (*)(int)))(int);
int raise(int)
{
    return 0;
}

struct sigaction
{
    void         (*sa_handler)(int);
    unsigned int sa_mask;
    int          sa_flags;
};

struct _sigemptyset
{
    int operator()(unsigned int*)
    {
        return apply_internal();
    }

    MOCK_METHOD0(apply_internal, int(void));
} sigemptyset;

struct _sigaction
{
    int operator()(int, const struct sigaction*, struct sigaction*)
    {
        return apply_internal();
    }

    MOCK_METHOD0(apply_internal, int(void));
} sigaction;

#endif // _SIGNAL_H