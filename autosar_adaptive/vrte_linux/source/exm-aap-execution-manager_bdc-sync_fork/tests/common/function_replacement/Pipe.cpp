//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      Pipe.cpp
/// @brief     Declaration/Definition of Pipe
/// @author    Bastian Baetz
//=============================================================================

#include "Pipe.hpp"
#include "FunctionReplacement.hpp"
#include <unistd.h>

namespace exm
{

namespace testing
{

extern "C"
{
FunctionReplacement pipe_data;
int pipe(
    int fds[2])
{
    if (auto fn = pipe_data.GetFn<decltype(pipe)>("pipe"))
    {
        return fn(fds);
    }
    return -1;
}
}

void FailPipeIn(int callCount)
{
    pipe_data.FailsIn(callCount);
}

}  // namespace testing

}  // namespace exm

