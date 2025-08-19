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
/// @file      STM_AppSource.cpp
/// @brief     State Manager daemon mock implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    EXM PiNTeam
//====================================================================================

#include "include/STM_App.hpp"
#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <unistd.h>
namespace ara
{
namespace exec
{

MyStateClient::MyStateClient(std::string functionGroupName, ara::log::Logger& logger) : logger{logger}
{
    auto functionGroup = FunctionGroup::Create(ara::core::StringView(functionGroupName.c_str()));
    m_fgroup = std::make_shared<FunctionGroup>(std::move(functionGroup).Value());
}

int MyStateClient::ChangeStateTo(const std::string& f_state)
{
    logger.LogInfo()
            << "MyStateClient::ChangeStateTo - Set function group " << m_fgroup->GetFunctionGroupNamePath().data() << " to " << f_state;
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
                auto resultString = state->GetFunctionGroupStateNamePath();
                if (resultString.compare(f_state) == 0)
                {
                    logger.LogInfo() << "MyStateClient::ChangeStateTo - Successfully set function group "
                                     << m_fgroup->GetFunctionGroupNamePath().data() << " to " << f_state;
                    // success
                    return 0;
                }
            }
        }
    }
    // fail
    return -1;
}

std::unique_ptr<FunctionGroupState>
MyStateClient::CreateState(StateClient& f_client, ara::core::ErrorDomain::CodeType& f_error, const std::string& f_stateName)
{
    // Consume unused parameters
    static_cast<void>(f_client);
    static_cast<void>(f_error);

    std::unique_ptr<FunctionGroupState> ret;

    if (m_fgroup)
    {
        auto fgState = FunctionGroupState::Create(*m_fgroup, ara::core::StringView(f_stateName.c_str()));

        if (!fgState.HasValue())
        {
            logger.LogError() << "MyStateClient::CreateState - Cannot construct state for function group "
                              << m_fgroup->GetFunctionGroupNamePath().data();
        }
        else
        {
            ret = std::make_unique<FunctionGroupState>(std::move(fgState).Value());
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
            std::chrono::milliseconds span(101);
            while (future.wait_for(span) == ara::core::future_status::kTimeout)
            {
                sleep(5);
                logger.LogInfo() << "Still waiting..";
            }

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

} // namespace exec
} // namespace ara