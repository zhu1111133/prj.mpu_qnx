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

#ifndef _EXECUTION_CLIENT_R2111_H_INCLUDED
#define _EXECUTION_CLIENT_R2111_H_INCLUDED

#include "mocks/ara/exec/Mock_execution_client.h"

namespace ara
{
namespace exec
{
inline namespace mockin
{
std::unique_ptr<Mock_ExecutionClient> Mock_ExecutionClient_ptr;

class ExecutionClient
{
public:
    ara::core::Result<void> ReportExecutionState(ara::exec::ExecutionState state)
    {
        return Mock_ExecutionClient_ptr->ReportExecutionState(state);
    }
};
} // namespace mockin
} // namespace exec
} // namespace ara

#endif // _EXECUTION_CLIENT_R2111_H_INCLUDED
