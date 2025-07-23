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
/// @file      Pipe.cpp
/// @brief     Declaration/Definition of Pipe
/// @author    Bastian Baetz
//====================================================================================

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
    int pipe(int fds[2])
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

} // namespace testing

} // namespace exm
