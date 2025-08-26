//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      ExecutionClientExt.cpp
/// @brief     ExecutionClientExt Class
/// @copyright Robert Bosch GmbH  2019
/// @author
//=============================================================================

#include "exclt/ExecutionClientExtImpl.hpp"

#include "utils/c/stdlib.hpp" //wrapper to prevent direct inclusion of libc headers

namespace bosch
{
namespace vrte
{
namespace exm
{

ExecutionClientExtImpl ExecClientImpl;

ExecutionClientExt::ExecutionClientExt()
    :
    IExecutionClientExt()
{
}

ExecutionClientExt& ExecutionClientExt::operator=(const ExecutionClientExt&) noexcept
{
    //Nothing to do here, fix for undefined extern SCA warning
    return *this;
}

ExecutionClientExt::~ExecutionClientExt()
{
} //Not covered: Only the deleting destructor is not covered. We don't use the heap.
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
