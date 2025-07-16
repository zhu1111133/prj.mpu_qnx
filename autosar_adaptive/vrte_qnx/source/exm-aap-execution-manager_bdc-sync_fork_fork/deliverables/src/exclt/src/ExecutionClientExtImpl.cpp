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

/// @file      ExecutionClientImpl.cpp
/// @brief     ExecutionClientImplementation Class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Jyothi Kuntegowda

#include "exclt/ExecutionClientExtImpl.hpp"
#include "utils/c/stdio.hpp"  //wrapper to prevent direct inclusion of libc headers
#include "utils/c/stdlib.hpp" //wrapper to prevent direct inclusion of libc headers
#include <unistd.h>

namespace bosch
{
namespace vrte
{
namespace exm
{

ExecutionClientExtImpl::ExecutionClientExtImpl() noexcept
        : IExecutionClientExt(),
          executableVersion(), // Deprecated as of R20-11
          logTraceDefaultLogLevel(),
          logTraceFilePath(),
          logTraceFileSize(),
          logTraceLogMode(),
          logTraceProcessDesc(),
          logTraceProcessId(),
          processIdentifier()
{
    // Deprecated as of R20-11
    (void)executableVersion.TrySetNonEmptyStr(getenv(::exm::utils::EXECUTABLE_VERSION_ENV_VAR));
    (void)logTraceDefaultLogLevel.TrySetNonEmptyStr(getenv(::exm::utils::LOGTRACE_DEFAULTLOGLEVEL_ENV_VAR));
    (void)logTraceFilePath.TrySetNonEmptyStr(getenv(::exm::utils::LOGTRACE_FILEPATH_ENV_VAR));
    (void)logTraceFileSize.TrySetNonEmptyStr(getenv(::exm::utils::LOGTRACE_FILESIZE_ENV_VAR));
    (void)logTraceLogMode.TrySetNonEmptyStr(getenv(::exm::utils::LOGTRACE_LOGMODE_ENV_VAR));
    (void)logTraceProcessDesc.TrySetNonEmptyStr(getenv(::exm::utils::LOGTRACE_PROCESSDESC_ENV_VAR));
    (void)logTraceProcessId.TrySetNonEmptyStr(getenv(::exm::utils::LOGTRACE_PROCESSID_ENV_VAR));
    (void)processIdentifier.TrySetNonEmptyStr(getenv(::exm::utils::PROCESS_IDENTIFIER_ENV_VAR));
}
//################################### Deprecated as of R20-11############################
const char* ExecutionClientExtImpl::GetExecutableVersion() const noexcept
{
    return executableVersion.AsStr();
}

const char* ExecutionClientExtImpl::GetlogTraceDefaultLogLevel() const noexcept
{
    return logTraceDefaultLogLevel.AsStr();
}

const char* ExecutionClientExtImpl::GetLogTraceFilePath() const noexcept
{
    return logTraceFilePath.AsStr();
}

const char* ExecutionClientExtImpl::GetLogTraceFileSize() const noexcept
{
    return logTraceFileSize.AsStr();
}

const char* ExecutionClientExtImpl::GetLogTraceLogMode() const noexcept
{
    return logTraceLogMode.AsStr();
}

const char* ExecutionClientExtImpl::GetLogTraceProcessDesc() const noexcept
{
    return logTraceProcessDesc.AsStr();
}

const char* ExecutionClientExtImpl::GetlogTraceProcessId() const noexcept
{
    return logTraceProcessId.AsStr();
}

const char* ExecutionClientExtImpl::GetProcessIdentifier() const noexcept
{
    return processIdentifier.AsStr();
}

} /* namespace exm */
} /* namespace vrte */
} /* namespace bosch */
