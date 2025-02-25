//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/exec/execution_client.h
/// @brief     Header for ara::exec::ExecutionClient class
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef _EXECUTION_CLIENT_H_INCLUDED
#define _EXECUTION_CLIENT_H_INCLUDED

#include "ara/core/result.h"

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

enum ExecutionState
{
    kRunning
};
#if 0
/// @brief: Mock implementation of exec::ExecutionClient
class ExecutionClientMock
{
public:
    MOCK_METHOD1(ReportExecutionState, ara::core::Result<void>(ara::exec::ExecutionState));
};

extern ExecutionClientMock* executionClientMockPtr;
#endif
class ExecutionClient final
{
public:
    ExecutionClient() noexcept {}

    ~ExecutionClient() noexcept {}

    ara::core::Result<void> ReportExecutionState(ExecutionState state)
    {
        #if 0
        if (executionClientMockPtr)
        {
            return executionClientMockPtr->ReportExecutionState(state);
        }
        #endif
        return ara::core::Result<void>::FromValue();
    }
};

}  // namespace exec
}  // namespace ara

#endif  // _EXECUTION_CLIENT_H_INCLUDED
