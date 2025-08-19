//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      ExecutionClientImpl.cpp
/// @brief     ExecutionClientImplementation Class
/// @copyright Robert Bosch GmbH  2018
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

ExecutionClientExtImpl::~ExecutionClientExtImpl() //Not covered: Only the deleting destructor is not covered. We don't use the heap.
{
}

ExecutionClientExtImpl::ExecutionClientExtImpl()
    : IExecutionClientExt(),
      executableVersion(), //Deprecated as of R20-11
      logTraceDefaultLogLevel(),
      logTraceFilePath(),
      logTraceFileSize(),
      logTraceLogMode(),
      logTraceProcessDesc(),
      logTraceProcessId(),
       processIdentifier()
{
    //Deprecated as of R20-11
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
