//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#ifndef MOCKEXECUTIONCLIENTEXT_HPP_INCLUDED
#define MOCKEXECUTIONCLIENTEXT_HPP_INCLUDED

#include <bosch/vrte/exm/ExecutionClientExt.hpp>

#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace exm
{

class MockExecutionClientExt : public ExecutionClientExt
{
public:
    MockExecutionClientExt() = default;

    ~MockExecutionClientExt() override = default;

    MockExecutionClientExt(const MockExecutionClientExt&) noexcept = default;

    MockExecutionClientExt& operator=(const MockExecutionClientExt&) noexcept = default;

    MOCK_CONST_METHOD0(MockGetExecutableVersion, const char*(void));
    MOCK_CONST_METHOD0(MockGetlogTraceDefaultLogLevel, const char*(void));
    MOCK_CONST_METHOD0(MockGetLogTraceFilePath, const char*(void));
    MOCK_CONST_METHOD0(MockGetLogTraceFileSize, const char*(void));
    MOCK_CONST_METHOD0(MockGetLogTraceLogMode, const char*(void));
    MOCK_CONST_METHOD0(MockGetLogTraceProcessDesc, const char*(void));
    MOCK_CONST_METHOD0(MockGetlogTraceProcessId, const char*(void));
    MOCK_CONST_METHOD0(MockGetProcessIdentifier, const char*(void));
};

MockExecutionClientExt* s_mockExecutionClientExt_p = new MockExecutionClientExt;

ExecutionClientExt::ExecutionClientExt()
{
}

ExecutionClientExt::~ExecutionClientExt()
{
}

ExecutionClientExt& ExecutionClientExt::operator=(const ExecutionClientExt& f_other_r) noexcept
{
    static_cast<void>(f_other_r);
    return *this;
}

const char* ExecutionClientExt::GetExecutableVersion() const noexcept
{
    return s_mockExecutionClientExt_p->MockGetExecutableVersion();
}

const char* ExecutionClientExt::GetlogTraceDefaultLogLevel() const noexcept
{
    return s_mockExecutionClientExt_p->MockGetlogTraceDefaultLogLevel();
}

const char* ExecutionClientExt::GetLogTraceFilePath() const noexcept
{
    return s_mockExecutionClientExt_p->MockGetLogTraceFilePath();
}

const char* ExecutionClientExt::GetLogTraceFileSize() const noexcept
{
    return s_mockExecutionClientExt_p->MockGetLogTraceFileSize();
}

const char* ExecutionClientExt::GetLogTraceLogMode() const noexcept
{
    return s_mockExecutionClientExt_p->MockGetLogTraceLogMode();
}

const char* ExecutionClientExt::GetLogTraceProcessDesc() const noexcept
{
    return s_mockExecutionClientExt_p->MockGetLogTraceProcessDesc();
}

const char* ExecutionClientExt::GetlogTraceProcessId() const noexcept
{
    return s_mockExecutionClientExt_p->MockGetlogTraceProcessId();
}

const char* ExecutionClientExt::GetProcessIdentifier() const noexcept
{
    return s_mockExecutionClientExt_p->MockGetProcessIdentifier();
}

}  // namespace exm
}  // namespace vrte
}  // namespace bosch

#endif
