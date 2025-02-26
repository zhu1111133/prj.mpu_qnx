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
#ifndef _EXECUTION_CLIENT_H_INCLUDED
#define _EXECUTION_CLIENT_H_INCLUDED

#include "ara/exec/IExecutionClient.hpp"
#include "ara/core/core_error_domain.h"

namespace ara
{
namespace exec
{

class ExecutionClient
{
public:
    ExecutionClient(){};
    ~ExecutionClient(){};

    ara::core::Result<void> ReportExecutionState(ara::exec::ExecutionState)
    {
        if(m_ReportExecutionStateWillReturnError)
        {
            return ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0));
        }
        return ara::core::Result<void>::FromValue();
    }

    static bool m_ReportExecutionStateWillReturnError;
};

} // namespace exec
} // namespace ara

#endif // _EXECUTION_CLIENT_H_INCLUDED
