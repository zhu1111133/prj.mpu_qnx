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
//
/// @file      ExecutionClientExt.cpp
/// @brief     ExecutionClientExt Class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author
//====================================================================================

#include "exclt/ExecutionClientExtImpl.hpp"

#include "utils/c/stdlib.hpp" //wrapper to prevent direct inclusion of libc headers

namespace bosch
{
namespace vrte
{
namespace exm
{
/* RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This implementation is safe because it does not depend on the order in which constructors and initializers are called.", true); */
ExecutionClientExtImpl ExecClientImpl;

ExecutionClientExt::ExecutionClientExt() : IExecutionClientExt() {}

//################################### Deprecated as of R20-11############################
const char* ExecutionClientExt::GetExecutableVersion() const noexcept
{
    return ExecClientImpl.GetExecutableVersion();
}

const char* ExecutionClientExt::GetlogTraceDefaultLogLevel() const noexcept
{
    return ExecClientImpl.GetlogTraceDefaultLogLevel();
}

const char* ExecutionClientExt::GetLogTraceFilePath() const noexcept
{
    return ExecClientImpl.GetLogTraceFilePath();
}

const char* ExecutionClientExt::GetLogTraceFileSize() const noexcept
{
    return ExecClientImpl.GetLogTraceFileSize();
}

const char* ExecutionClientExt::GetLogTraceLogMode() const noexcept
{
    return ExecClientImpl.GetLogTraceLogMode();
}

const char* ExecutionClientExt::GetLogTraceProcessDesc() const noexcept
{
    return ExecClientImpl.GetLogTraceProcessDesc();
}

const char* ExecutionClientExt::GetlogTraceProcessId() const noexcept
{
    return ExecClientImpl.GetlogTraceProcessId();
}

const char* ExecutionClientExt::GetProcessIdentifier() const noexcept
{
    return ExecClientImpl.GetProcessIdentifier();
}
//################################### Deprecated as of R20-11############################
} // namespace exm
} // namespace vrte
} // namespace bosch
