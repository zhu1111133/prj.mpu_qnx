//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       Wait.cpp
/// @brief      Replacements for waitid
/// @copyright  Robert Bosch GmbH  2019
/// @author     Daniel Unger

#include "Wait.hpp"
#include "FunctionReplacement.hpp"

namespace exm
{
namespace testing
{

extern "C"
{
    FunctionReplacement waitid_data;
    siginfo_t siginfo_ret;

    int waitid(idtype_t __idtype, id_t __id, siginfo_t *__infop, int __options)
    {
        if (auto fn = waitid_data.GetFn<decltype(waitid)>(
                "waitid"))
        {
            switch (siginfo_ret.si_code)
            {
            case CLD_KILLED:
                __infop->si_signo = SIGSTOP;
                __infop->si_code = CLD_KILLED;
                return 0;
                break;
            case CLD_EXITED:
                __infop->si_signo = SIGCHLD;
                __infop->si_code = CLD_EXITED;
                return 0;
                break;
            case CLD_STOPPED:
                __infop->si_signo = SIGCHLD;
                __infop->si_code = CLD_STOPPED;
                return 0;
                break;
            case CLD_CONTINUED:
                __infop->si_signo = SIGCHLD;
                __infop->si_code = CLD_CONTINUED;
                return 0;
                break;
            default:
                return fn(__idtype, __id, __infop, __options);
                break;
            }
        }
        return -1;
    }
}
void SetSigInfo(siginfo_t __siginfo_ret) { siginfo_ret = __siginfo_ret; };
void FailWaitIdIn(int callCount) { waitid_data.FailsIn(callCount); }

} // namespace testing
} // namespace exm
