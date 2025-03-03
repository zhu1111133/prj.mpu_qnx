//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKEXECUTIONCLIENT_HPP_INCLUDED
#define MOCKEXECUTIONCLIENT_HPP_INCLUDED

#include "ara/exec/execution_client.h"
#include "gmock/gmock.h"

namespace exm
{
namespace exclt
{
class ExecutionClientImpl
{
public:
    ExecutionClientImpl() = default;
    virtual ~ExecutionClientImpl() = default;
};

ExecutionClientImpl gclient;
}  // namespace exclt
}  // namespace exm

namespace ara
{
namespace exec
{

class MockExecutionClient : public IExecutionClient
{
public:
    virtual ~MockExecutionClient() = default;

    MOCK_CONST_METHOD1(ReportExecutionState, ara::core::Result<void>(ExecutionState state));
};

MockExecutionClient* s_mockExecutionClient_p = new MockExecutionClient();

ExecutionClient::ExecutionClient() noexcept : client(exm::exclt::gclient)
{
}

ExecutionClient::~ExecutionClient() noexcept
{
}

ara::core::Result<void> ExecutionClient::ReportExecutionState(ara::exec::ExecutionState state) const noexcept
{
    return s_mockExecutionClient_p->ReportExecutionState(state);
}

}  // namespace exec
}  // namespace ara

#endif
