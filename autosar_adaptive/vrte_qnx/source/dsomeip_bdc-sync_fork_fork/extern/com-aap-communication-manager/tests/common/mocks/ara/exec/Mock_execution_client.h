//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef ARA_EXEC_MOCK_EXECUTION_CLIENT_H
#define ARA_EXEC_MOCK_EXECUTION_CLIENT_H

#include "ara/core/result.h"

#include "gmock/gmock.h"
#include <iostream>

namespace ara
{
namespace exec
{
inline namespace mock
{

enum class ExecutionState : uint8_t
{
    kRunning = 0,
};

class Mock_ExecutionClient
{
public:
    MOCK_METHOD(ara::core::Result<void>, ReportExecutionState, (ara::exec::ExecutionState state), (const, noexcept)){};
};
} // namespace mock
} // namespace exec
} // namespace ara
#endif // ARA_EXEC_MOCK_EXECUTION_CLIENT_H
