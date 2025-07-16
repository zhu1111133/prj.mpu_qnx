//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      STM_App.hpp
/// @brief     State Manager daemon mock
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    EXM PiNTeam
//====================================================================================

#ifndef STM_APP_HPP_INCLUDED
#define STM_APP_HPP_INCLUDED

#include "ara/exec/IStateClient.hpp"
#include "ara/exec/exec_error_domain.h"
#include "ara/exec/state_client.h"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>

namespace ara
{
namespace exec
{
class MyStateClient
{
public:
    MyStateClient(std::string functionGroupName, ara::log::Logger& logger);

    int ChangeStateTo(const std::string&);

    virtual ara::core::ErrorDomain::CodeType setState(StateClient& f_client, std::unique_ptr<ara::exec::FunctionGroupState>& f_state);

    std::unique_ptr<FunctionGroupState>
    CreateState(StateClient& f_client, ara::core::ErrorDomain::CodeType& f_error, const std::string& f_stateName);

protected:
    std::shared_ptr<FunctionGroup> m_fgroup;
    static const ara::core::ErrorDomain::CodeType g_noError = 0;
    ara::log::Logger& logger;
};

// override setState to wait
class MyStateClientWait : public MyStateClient
{
    using MyStateClient::MyStateClient;

public:
    ara::core::ErrorDomain::CodeType setState(StateClient& f_client, std::unique_ptr<ara::exec::FunctionGroupState>& f_state) override;
};
} // namespace exec
} // namespace ara
#endif