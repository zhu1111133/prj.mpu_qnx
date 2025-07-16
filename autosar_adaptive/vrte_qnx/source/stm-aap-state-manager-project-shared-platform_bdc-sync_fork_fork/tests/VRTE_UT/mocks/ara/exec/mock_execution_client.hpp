//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/exec/execution_client.h
/// @brief     Header for ara::exec::ExecutionClient class
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef _EXECUTION_CLIENT_HPP_INCLUDED
#define _EXECUTION_CLIENT_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include "ara/core/result.h"
#include "ara/exec/execution_client.h"

namespace exm
{
namespace exclt
{

class ExecutionClientImpl;

}  // namespace exclt
}  // namespace exm

namespace ara
{
namespace exec
{

/// @brief: Mock implementation of exec::ExecutionClient
class ExecutionClientMock
{
public:
    MOCK_CONST_METHOD1(ReportExecutionState, ara::core::Result<void>(ara::exec::ExecutionState));
};

ExecutionClientMock* g_executionClientMockPtr = nullptr;

CREATE_MOCK_INSTANCE(ExecutionClientMock, g_executionClientMockPtr);

exm::exclt::ExecutionClientImpl* g_client = nullptr;

ara::exec::ExecutionClient::ExecutionClient() noexcept
    : client(*g_client)
{
}

ara::core::Result<void> ara::exec::ExecutionClient::ReportExecutionState(ara::exec::ExecutionState state) const noexcept
{
    return g_executionClientMockPtr->ReportExecutionState(state);
}

}  // namespace exec
}  // namespace ara

#endif  // _EXECUTION_CLIENT_HPP_INCLUDED
