// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
//  This file is property of DENSO Corporation. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file      STM_App.hpp
/// @brief     State Manager daemon mock
/// @copyright DENSO Corporation 2022
/// @author    EXM PiNTeam
//=============================================================================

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

    virtual ara::core::ErrorDomain::CodeType setState(StateClient& m_client, std::unique_ptr<ara::exec::FunctionGroupState>& f_state);

    std::unique_ptr<FunctionGroupState> CreateState(StateClient& m_client, ara::core::ErrorDomain::CodeType& f_error, const std::string& f_stateName);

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
    ara::core::ErrorDomain::CodeType setState(StateClient& m_client, std::unique_ptr<ara::exec::FunctionGroupState>& f_state) override;
};
}
}
#endif