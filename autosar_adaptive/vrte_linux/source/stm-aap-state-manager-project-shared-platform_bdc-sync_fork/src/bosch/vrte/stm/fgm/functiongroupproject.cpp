//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      src/bosch/vrte/stm/fgm/functiongroupproject.cpp
/// @brief     Implementation of CFunctionGroupProject
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT FGM
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/fgm/functiongroupproject.hpp"
#include "bosch/vrte/stm/fgm/ifunctiongroupmanager.hpp"

#include "ara/exec/IStateClient.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

static const ara::core::ErrorDomain::CodeType g_noError = 0;

CFunctionGroupProject::CFunctionGroupProject(
    const std::string&                                         f_fgName,
    const std::string&                                         f_initstate,
    const std::string&                                         f_pluginName,
    eh::CIEventHandler&                                        f_eh,
    pluginmanager::CIPluginManager&                            f_pluginManager,
    CIFunctionGroupManager&                                    f_fgm,
    std::shared_ptr<ara::exec::IStateClient>                   f_client,
    std::function<void(const ara::exec::ExecutionErrorEvent&)> f_undefinedStateCallback)
    : CFunctionGroup(f_fgName, f_pluginName, f_eh, f_pluginManager, f_fgm)
    , m_client(f_client)
    , m_initstate(f_initstate)
    , m_laststate()
    , m_undefinedStateCallback(f_undefinedStateCallback)
{
    auto preconstruct = ara::exec::FunctionGroup::Create(ara::core::String(m_name.c_str()));
    if (preconstruct.HasValue())
    {
        m_fgroup =
            std::make_shared<ara::exec::FunctionGroup>(ara::exec::FunctionGroup(preconstruct.Value().short_name));
    }
    else
    {
        auto error = preconstruct.Error().Value();
        LOG_ERROR() << "Cannot Init ExM State Client " << quote(m_name) << " (error: " << error << ").";
        acceptEvent(EV_FGM_PRECONSTRUCT_FAILED, m_name);
    }
}

void CFunctionGroupProject::setState(const std::string& f_state)
{
    LOG_INFO() << "Set function group " << quote(m_name) << " to state " << quote(f_state);

    auto resultEvent = EV_FGM_SET_FG_STATE_FAIL;
    if (!m_fgroup)
    {
        LOG_ERROR() << "Function Group instance not created.";
    }
    else if (!m_client)
    {
        LOG_ERROR() << "IStateClient not created.";
    }
    else
    {
        ara::core::ErrorDomain::CodeType error = g_noError;
        do
        {
            auto state = createState(error, f_state);
            if (!state)
            {
                break;
            }

            error = setStateInternal(state, f_state);
            if (g_noError == error)
            {
                break;
            }

            const auto result = m_client->GetExecutionError(*m_fgroup);
            if (!result)
            {
                LOG_ERROR() << "GetExecutionError for " << quote(m_name) << " failed (error: " << result.Error() << ") "
                            << " Sending error report.";
                break;
            }
            LOG_INFO() << "calling undefined-state-callback function for FG "
                       << quote(m_name); /** \note Log used for QT */
            if (f_state != m_laststate)
            {
                m_undefinedStateCallback(result.Value());
            }
            else
            {
                LOG_ERROR() << "setState for " << quote(m_name) << " already failed, recall not done."
                            << " Sending error report.";

                // TODO : raise supervision event here .
            }
        } while (false);

        if (g_noError == error)
        {
            resultEvent = EV_FGM_SET_FG_STATE_SUCCESS;
            // Inform the FSM plugin about the result.
            acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS, f_state);
        }
        else
        {
            LOG_ERROR() << "Setting function group " << quote(m_name) << " to state " << quote(f_state)
                        << " failed (error: " << error << ") "
                        << " Sending error report.";
        }
    }
    // Inform the FGM about the result
    m_fgm.acceptEvent(resultEvent, getName() + FUNCTION_GROUP_STATE_ADD_DELIMITER + f_state);
    m_laststate = f_state;
}

std::unique_ptr<ara::exec::FunctionGroupState>
CFunctionGroupProject::createState(ara::core::ErrorDomain::CodeType& f_error, const std::string& f_state)
{
    std::unique_ptr<ara::exec::FunctionGroupState> ret;

    if (m_fgroup)
    {
        auto token = ara::exec::FunctionGroupState::Create(*m_fgroup, ara::core::String(f_state.c_str()));

        if (!token.HasValue())
        {
            f_error = token.Error().Value();
            LOG_ERROR() << "Cannot construct state " << quote(f_state) << " (" << quote(m_name) << "): " << f_error;
        }
        else
        {
            ret = std::make_unique<ara::exec::FunctionGroupState>(token.Value().short_name_fg,
                                                                  token.Value().short_name_state);
        }
    }

    return ret;
}

ara::core::ErrorDomain::CodeType
CFunctionGroupProject::setStateInternal(std::unique_ptr<ara::exec::FunctionGroupState>& f_state,
                                        const std::string&                              f_stateName)
{
    ara::core::ErrorDomain::CodeType ret = g_noError;

    if (f_state && m_client)
    {
        auto future = m_client->SetState(*f_state);
        future.wait();
        auto result = future.GetResult();

        if (result.HasValue())
        {
            LOG_INFO() << "Setting function group " << quote(m_name) << " to state " << quote(f_stateName)
                       << " succeeded.";
        }
        else
        {
            ret = result.Error().Value();
            LOG_WARN() << "Setting function group " << quote(m_name) << " to state " << quote(f_stateName)
                       << " failed (error: " << ret << ")";
        }
    }
    else
    {
        ret = static_cast<ara::core::ErrorDomain::CodeType>(ara::exec::ExecErrc::kInvalidArguments);
    }

    return ret;
}

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
