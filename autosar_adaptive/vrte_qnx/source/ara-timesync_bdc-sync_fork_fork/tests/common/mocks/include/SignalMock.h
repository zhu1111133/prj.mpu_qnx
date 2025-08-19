// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_MOCK_SIGNAL_H_
#define ARA_TSYNC_MOCK_SIGNAL_H_

#include <gmock/gmock.h>
#include <iostream>

#include "signal.h"


#ifdef sa_handler
#undef sa_handler
#endif
#ifdef sa_sigaction
#undef sa_sigaction
#endif
#ifdef action
#undef action
#endif

struct Mock_sigaction
{
    void (*sa_handler)(int);
    void (*sa_sigaction)(int, siginfo_t*, void*);
    sigset_t sa_mask;
    int      sa_flags;
    void (*sa_restorer)(void);
};

class Mock_Signal
{
public:
    MOCK_METHOD1(sigemptyset, int(sigset_t*));
    MOCK_METHOD3(sigaction, int(int, const struct Mock_sigaction*, const struct Mock_sigaction*));
    MOCK_METHOD1(raise, int(int));
};

static Mock_Signal* g_mockSignalPtr = nullptr;
int Mock_sigemptyset(sigset_t* set)
{
    return g_mockSignalPtr->sigemptyset(set);
}
int Mock_raise(int signum)
{
    return g_mockSignalPtr->raise(signum);
}
int Mock_sigaction(int signum, const struct Mock_sigaction* act, struct Mock_sigaction* oldact)
{   
    return g_mockSignalPtr->sigaction(signum, act, oldact);
}
#endif  // ARA_TSYNC_MOCK_SIGNAL_H_