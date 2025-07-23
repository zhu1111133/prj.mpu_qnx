//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKSIGNALLIBRARY_HPP_INCLUDED
#define MOCKSIGNALLIBRARY_HPP_INCLUDED

#include <csignal>

#define MOCKUNUSED(var) (void)(var)

int s_mockSigEmptySetReturnCode;
int s_mockRaiseErrorCode;
int s_mockRaiseGivenSignalCode;
int s_mockSigactionSimulateErrorForSignal;
struct sigaction s_passedSigaction
{
};

int sigemptyset(sigset_t* set)
{
    MOCKUNUSED(set);
    return s_mockSigEmptySetReturnCode;
}

int raise(int condition)
{
    s_mockRaiseGivenSignalCode = condition;
    return s_mockRaiseErrorCode;
}

int sigaction(int sig, const struct sigaction* act, struct sigaction* oact)
{
    MOCKUNUSED(oact);
    s_passedSigaction = *act;
    // if it is triggered with the signal where the mock should simulate an error,
    // return error value and vice versa
    return (s_mockSigactionSimulateErrorForSignal == sig) ? -1 : 0;
}

#endif
