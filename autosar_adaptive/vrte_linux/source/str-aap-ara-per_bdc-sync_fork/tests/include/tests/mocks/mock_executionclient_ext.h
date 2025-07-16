/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_EXECUTIONCLIENT_EXT_H
#define MOCK_EXECUTIONCLIENT_EXT_H

#include "bosch/vrte/exm/ExecutionClientExt.hpp"

#include <gmock/gmock.h>

class MockExecutionClientExt
{
public:
    MOCK_METHOD(const char*, GetExecutableVersion, (), (const, noexcept));
    MOCK_METHOD(const char*, GetProcessIdentifier, (), (const, noexcept));

    MOCK_METHOD(const char*, GetlogTraceDefaultLogLevel, (), (const, noexcept));
    MOCK_METHOD(const char*, GetlogTraceProcessId, (), (const, noexcept));

    MOCK_METHOD(const char*, GetLogTraceFilePath, (), (const, noexcept));
    MOCK_METHOD(const char*, GetLogTraceFileSize, (), (const, noexcept));
    MOCK_METHOD(const char*, GetLogTraceLogMode, (), (const, noexcept));
    MOCK_METHOD(const char*, GetLogTraceProcessDesc, (), (const, noexcept));
};

MockExecutionClientExt* mockExecutionClientExt = nullptr;

namespace bosch
{
namespace vrte
{
namespace exm
{

ExecutionClientExt::ExecutionClientExt()
{ }

ExecutionClientExt::~ExecutionClientExt()
{ }

ExecutionClientExt&
ExecutionClientExt::operator=(const ExecutionClientExt&) noexcept
{
    return *this;
}

const char*
ExecutionClientExt::GetExecutableVersion() const noexcept
{
    return mockExecutionClientExt->GetExecutableVersion();
}

const char*
ExecutionClientExt::GetlogTraceDefaultLogLevel() const noexcept
{
    return mockExecutionClientExt->GetlogTraceDefaultLogLevel();
}

const char*
ExecutionClientExt::GetLogTraceFilePath() const noexcept
{
    return mockExecutionClientExt->GetLogTraceFilePath();
}

const char*
ExecutionClientExt::GetLogTraceFileSize() const noexcept
{
    return mockExecutionClientExt->GetLogTraceFileSize();
}

const char*
ExecutionClientExt::GetLogTraceLogMode() const noexcept
{
    return mockExecutionClientExt->GetLogTraceLogMode();
}

const char*
ExecutionClientExt::GetLogTraceProcessDesc() const noexcept
{
    return mockExecutionClientExt->GetLogTraceProcessDesc();
}

const char*
ExecutionClientExt::GetlogTraceProcessId() const noexcept
{
    return mockExecutionClientExt->GetlogTraceProcessId();
}

const char*
ExecutionClientExt::GetProcessIdentifier() const noexcept
{
    return mockExecutionClientExt->GetProcessIdentifier();
}

}  // namespace exm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_EXECUTIONCLIENT_EXT_H
