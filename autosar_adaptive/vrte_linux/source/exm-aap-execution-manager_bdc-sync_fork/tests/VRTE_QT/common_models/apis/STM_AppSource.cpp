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
/// @file      STM_AppSource.cpp
/// @brief     State Manager daemon mock implementation
/// @copyright DENSO Corporation 2022
/// @author    EXM PiNTeam
//=============================================================================

#include "include/STM_App.hpp"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
namespace ara
{
namespace exec
{

MyStateClient::MyStateClient(std::string functionGroupName, ara::log::Logger& logger)
    : logger { logger }
{
    auto functionGroup = FunctionGroup::Create(ara::core::StringView(functionGroupName.c_str()));
    m_fgroup = std::make_shared<FunctionGroup>(FunctionGroup(functionGroup.Value().short_name));
}

int MyStateClient::ChangeStateTo(const std::string& f_state)
{
    logger.LogInfo() << "MyStateClient::ChangeStateTo - Set function group " << m_fgroup->short_name.c_str() << " to " << f_state;
    std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback;
    StateClient m_client(undefinedStateCallback);

    if (!m_fgroup)
    {
        logger.LogError() << "MyStateClient::ChangeStateTo - Function Group instance not created";
    }
    else
    {
        ara::core::ErrorDomain::CodeType error = g_noError;

        if (auto state = CreateState(m_client, error, f_state))
        {
            if (setState(m_client, state) != g_noError)
            {
                logger.LogError() << "MyStateClient::ChangeStateTo - Cannot construct state for function group";
            }
            else
            {
                auto resultString = state->short_name_state;
                if (resultString.c_str() == f_state)
                {
                    logger.LogInfo() << "MyStateClient::ChangeStateTo - Successfully set function group " << m_fgroup->short_name.c_str() << " to " << f_state;
                    // success
                    return 0;
                }
            }
        }
    }
    // fail
    return -1;
}

std::unique_ptr<FunctionGroupState> MyStateClient::CreateState(StateClient& m_client, ara::core::ErrorDomain::CodeType& f_error, const std::string& f_stateName)
{
    std::unique_ptr<FunctionGroupState> ret;

    if (m_fgroup)
    {
        auto token = FunctionGroupState::Create(*m_fgroup, ara::core::StringView(f_stateName.c_str()));

        if (!token.HasValue())
        {
            logger.LogError() << "MyStateClient::CreateState - Cannot construct state for function group " << m_fgroup->short_name.c_str();
        }
        else
        {
            ret = std::make_unique<FunctionGroupState>(token.Value().short_name_fg, token.Value().short_name_state);
        }
    }

    return ret;
}

ara::core::ErrorDomain::CodeType MyStateClient::setState(StateClient& m_client, std::unique_ptr<ara::exec::FunctionGroupState>& f_state)
{
    ara::core::ErrorDomain::CodeType ret = g_noError;

    if (f_state)
    {
        auto future = m_client.SetState(*f_state);
        if (!future.valid())
        {
            ret = static_cast<ara::core::ErrorDomain::CodeType>(ara::exec::ExecErrc::kFailed);
        }
    }
    else
    {
        ret = static_cast<ara::core::ErrorDomain::CodeType>(ara::exec::ExecErrc::kInvalidArguments);
    }

    return ret;
}

// override setState to wait
ara::core::ErrorDomain::CodeType MyStateClientWait::setState(StateClient& m_client, std::unique_ptr<ara::exec::FunctionGroupState>& f_state)
{
    ara::core::ErrorDomain::CodeType ret = g_noError;

    logger.LogInfo() << "MyStateClientWait::setState is called.";

    if (f_state)
    {
        auto future = m_client.SetState(*f_state);
        if (!future.valid())
        {
            ret = static_cast<ara::core::ErrorDomain::CodeType>(ara::exec::ExecErrc::kFailed);
        }
        else
        {
            future.wait();
            auto result = future.GetResult();
            if (!result.HasValue())
            {
                logger.LogError() << "MyStateClientWait::setState - StateClient::SetState returned error";
                ret = result.Error().Value();
            }
        }
    }
    else
    {
        ret = static_cast<ara::core::ErrorDomain::CodeType>(ara::exec::ExecErrc::kInvalidArguments);
    }

    return ret;
}

} // exec
} // ara
