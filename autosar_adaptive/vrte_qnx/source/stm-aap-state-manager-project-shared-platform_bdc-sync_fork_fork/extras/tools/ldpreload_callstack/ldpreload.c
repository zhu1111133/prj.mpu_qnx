/*=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
*/

/******************************************************************************
 * @file        ldpreload.c
 * @brief       Implementation of preloading algorithm. This inserts own
 *              functions between the caller and the "glic c library"
 *              without recompiling, just with setting the "LD_PRELOAD"
 *              variable.
 *
 *******************************************************************************/

#define _GNU_SOURCE
#define __EXT_QNX
#include <stdio.h>
#include <dlfcn.h>
#include <string.h>
#include <signal.h>
#include <sched.h>
#include "backtrace.h"

/**
 * @brief put string to console
 *
 */

static void putstring(const char *str)
{
    fputs(str, stdout);
    fputs("\n", stdout);
    fflush(stdout);
}

/**
 * @brief collect and print backtrace
 *
 */

static void printBacktrace(void)
{
    static _Atomic(int) lock = 0;
    static BacktraceEntry backtraceEntries[MAX_BACKTRACE_ENTRIES];
    /* use buffer and puts instead of "printf", because "printf" can use malloc internally
     * and this may be broken at this point
     */
    static char tracebuffer[65536];

    /* simple lockout mechanism to protect the static arrays against racing conditions. */
    while (1 == __atomic_exchange_n(&lock, 1, __ATOMIC_SEQ_CST))
    {
        /* another thread holds the lock, let it finish */
        sched_yield();
    }
    uint32_t collected = collectAddresses(backtraceEntries, MAX_BACKTRACE_ENTRIES);
    interpretAddresses(backtraceEntries, collected, tracebuffer, sizeof(tracebuffer));
    putstring(tracebuffer);
    /* release lock */
    __atomic_store_n(&lock, 0, __ATOMIC_SEQ_CST);
}

/**
 * @brief new signal handler
 *
 */

static void sighandler(int sig)
{
    static char signal_string[256];

    strncpy(signal_string, "**** signal ", sizeof(signal_string));
    /* spaceLeft will be > 0 because first string length is constant and also the size of the buffer */
    size_t spaceLeft = sizeof(signal_string) - strlen(signal_string) -1;
    strncat(signal_string, strsignal(sig), spaceLeft);
    size_t consumedSpace = strlen(signal_string);
    if (consumedSpace < sizeof(signal_string) -1)
    {
        spaceLeft = sizeof(signal_string) - consumedSpace -1;
        strncat(signal_string, " ******* \n", spaceLeft);
    }
    /* terminate string unconditionally */
    signal_string[sizeof(signal_string)-1] = '0';

    putstring(signal_string);
    printBacktrace();
    /* continue with old signal handler */
    raise(sig);
}

/**
 * @brief struct used to install the new sighandler
 *
 */

static struct sigaction sigseg  = {
    /* SA_RESETHAND : install old signal handler after the new one is called
     * SA_NODEFER : handle signals also in the signal handler itself
     */
    .sa_flags = (int)(SA_RESETHAND | SA_NODEFER),
    .sa_handler = sighandler
};

/**
 * @brief pointer of the original abort function of the clib
 *
 */
static void (*_ld_preload_abort)(void)  __attribute__((noreturn))  = NULL;

/**
 * @brief overloaded abort function to call backtrace
 */

void abort(void)
{
    putstring("******** abort called *******\n");
    printBacktrace();
    _ld_preload_abort();
}

/**
 * @brief load "abort" pointer from the Clib to the function pointer
 *        and init the signal handlers
 *
 */

__attribute__((constructor)) static void ld_preload(void)
{
    _ld_preload_abort  = dlsym(RTLD_NEXT, "abort");
    sigaction(SIGSEGV, &sigseg, NULL);
    sigaction(SIGBUS, &sigseg, NULL);
    sigaction(SIGFPE, &sigseg, NULL);
    sigaction(SIGILL, &sigseg, NULL);
    sigaction(SIGPIPE, &sigseg, NULL);
    sigaction(SIGPWR, &sigseg, NULL);
    sigaction(SIGSYS, &sigseg, NULL);
#ifndef __QNX__
    sigaction(SIGSTKFLT, &sigseg, NULL);
#endif
    putstring("ldpreload exc callstack installed");
}
