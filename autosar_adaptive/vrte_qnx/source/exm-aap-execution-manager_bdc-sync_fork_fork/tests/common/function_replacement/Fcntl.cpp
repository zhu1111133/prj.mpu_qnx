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
/// @file      Fcntl.cpp
/// @brief     Declaration/Definition of Fcntl
/// @author    Bastian Baetz
//====================================================================================

#include "Pipe.hpp"
#include "FunctionReplacement.hpp"
#include <fcntl.h>
#include <stdarg.h>
namespace exm
{

namespace testing
{

extern "C"
{
    FunctionReplacement fcntl_data;
    int fcntl(int fildes, int cmd, ...)
    {

        if (auto fn = fcntl_data.GetFn<decltype(fcntl)>("fcntl"))
        {
            switch (cmd)
            {
                case F_GETFD:
                    return fn(fildes, cmd);
                case F_SETFD:
                {
                    va_list args;
                    va_start(args, cmd);
                    int res = fn(fildes, cmd, va_arg(args, int));
                    va_end(args);
                    return res;
                }
                case F_GETFL:
                    return fn(fildes, cmd);
                case F_SETFL:
                {
                    va_list args;
                    va_start(args, cmd);
                    int res = fn(fildes, cmd, va_arg(args, int));
                    va_end(args);
                    return res;
                }
                default:
                    return -1;
            }
        }
        return -1;
    }
}

void FailFcntlIn(int callCount)
{
    fcntl_data.FailsIn(callCount);
}

} // namespace testing

} // namespace exm
