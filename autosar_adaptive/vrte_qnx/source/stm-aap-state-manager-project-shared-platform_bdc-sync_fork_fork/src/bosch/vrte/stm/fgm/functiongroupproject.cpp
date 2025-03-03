//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      src/bosch/vrte/stm/fgm/functiongroupproject.cpp
/// @brief     Implementation of CFunctionGroupProject
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT FGM
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/fgm/functiongroupproject.hpp"
#include "bosch/vrte/stm/fgm/ifunctiongroupmanager.hpp"
#include "bosch/vrte/stm/processconfig.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include "ara/exec/IStateClient.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

static const ara::core::ErrorDomain::CodeType g_noError{0};

// RULECHECKER_comment(1, 1, check_max_parameters, "Analysed in #48045 STM", true);
CFunctionGroupProject::CFunctionGroupProject(
    const String&                                              f_fgName,
    const String&                                              f_fgARPath,
    const String&                                              f_initstate,
    eh::CIEventHandler&                                        f_eh,
    CIFunctionGroupManager&                                    f_fgm,
    std::shared_ptr<ara::exec::IStateClient>                   f_client,
    std::function<void(const ara::exec::ExecutionErrorEvent&)> f_undefinedStateCallback)
    : CFunctionGroup(f_fgName, f_eh, f_fgm)
    , m_arpath(f_fgARPath)
    , m_client(f_client)
    , m_initstate(f_initstate)
    , m_laststate()
    , m_fgroup(nullptr)
    , m_undefinedStateCallback(f_undefinedStateCallback)
    , m_diagMonitorInstanceId(JoinStrings({STM_EXECUTABLE_SHORT_NAME, ROOT_SW_COMPONENT_PROTOTYPE_SHORT_NAME,
                                           SW_COMPONENT_PROTOTYPE_DIAG_SHORT_NAME, "RP_DiagnosticMonitor_"},
                                          '/') +
                              m_name)
{
    auto preconstruct{ara::exec::FunctionGroup::Create(f_fgARPath)};
    if (preconstruct.HasValue())
    {
        m_fgroup = stm_make_shared<ara::exec::FunctionGroup>(std::move(preconstruct).Value());
    }
    else
    {
        auto error{preconstruct.Error().Value()};
        LOG_ERROR() << "Cannot Init ExM State Client " << quote(m_name) << " (error: " << error << ").";
        acceptEvent(EV_FGM_PRECONSTRUCT_FAILED, m_name);
    }

    // Register FG to DiagMonitor interface.
    /* RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion,
    "False positive: vector initialization list, see PWI #39591", false);*/
    m_eh.acceptEvent(EV_EH_DIAGMONITOR_CREATE_INSTANCE,
                     JoinStrings({m_diagMonitorInstanceId, m_name}, COMMA_DELIMITER));

    /* RULECHECKER_comment(1, 3, check_underlying_cvalue_conversion,
    "False positive: vector initialization list, see PWI #39591", false);*/
    auto eventIdFailed{
        JoinStrings({m_diagMonitorInstanceId, "failEvent", String(std::to_string(EV_FGM_PRECONSTRUCT_FAILED)), m_name},
                    COMMA_DELIMITER)};
    m_eh.acceptEvent(EV_EH_DIAGMONITOR_REGISTER_EVENT, eventIdFailed);
}

void CFunctionGroupProject::stopEventHandling()
{
    m_events.ignoreEvents();
    m_events.stop();

    // Unregister FG from DIagMonitor interface.
    m_eh.acceptEvent(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, m_diagMonitorInstanceId);
}

CFunctionGroupProject::~CFunctionGroupProject()
{
    static_cast<void>(LOG_DEBUG());
    stopEventHandling();
}

void CFunctionGroupProject::setState(const String& f_state)
{
    LOG_INFO() << "Set function group " << quote(m_name) << " to state " << quote(f_state);

    uint64_t resultEvent{EV_FGM_SET_FG_STATE_FAIL};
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
        ara::core::ErrorDomain::CodeType error{g_noError};
        do
        {
            auto state{createState(error, f_state)};
            if (!state)
            {
                break;
            }

            error = setStateInternal(state, f_state);
            if (g_noError == error)
            {
                break;
            }

            const auto result{m_client->GetExecutionError(*m_fgroup)}; // HEAP_FALSE_POSITIVE: Analyzed in PWI#72730
            if (!result)
            {
                LOG_ERROR() << "GetExecutionError for " << quote(m_name)
                            << " failed (Execution Manager reported error: " << result.Error() << ") "
                            << " Sending error report.";
                break;
            }
            LOG_INFO() << "calling undefined-state-callback function for FG "
                       << quote(m_name); /** \note Log used for BT */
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
        }
        else
        {
            LOG_WARN() << "Setting function group " << quote(m_name) << " to state " << quote(f_state)
                       << " failed (Execution Manager reported error: " << error << ") "
                       << " Sending error report.";
        }
    }
    // Inform the FGM about the result
    m_fgm.acceptEvent(resultEvent, getName() + FUNCTION_GROUP_STATE_ADD_DELIMITER + f_state);
    m_laststate = f_state;
}

UniquePtr<ara::exec::FunctionGroupState> CFunctionGroupProject::createState(ara::core::ErrorDomain::CodeType& f_error,
                                                                            const String& f_state) const
{
    UniquePtr<ara::exec::FunctionGroupState> ret{};

    if (m_fgroup)
    {
        String stateWithPath{m_arpath + "/" + f_state};
        auto   token{ara::exec::FunctionGroupState::Create(*m_fgroup, stateWithPath)};

        if (!token.HasValue())
        {
            f_error = token.Error().Value();
            LOG_WARN() << "Cannot construct state " << quote(f_state) << " (" << quote(m_name) << "): " << f_error;
        }
        else
        {
            ret = stm_make_unique<ara::exec::FunctionGroupState>(std::move(token).Value());
        }
    }

    return ret;
}

ara::core::ErrorDomain::CodeType  // coverity[autosar_cpp14_a8_4_11_violation] f_state isn't end during this function
CFunctionGroupProject::setStateInternal(UniquePtr<ara::exec::FunctionGroupState>& f_state,
                                        const String&                             f_stateName) const
{
    ara::core::ErrorDomain::CodeType ret{g_noError};

    if (f_state && m_client)
    {
        LOG_INFO() << "StateClient->SetState(" << quote(m_name) << ", " << quote(f_stateName) << ")";

        auto future{m_client->SetState(*f_state)};
        if (!future.valid())
        {
            LOG_ERROR() << "Invalid future response";
            return ret;
        }

        future.wait();
        auto result{future.GetResult()};

        if (result.HasValue())
        {
            LOG_INFO() << "Setting function group " << quote(m_name) << " to state " << quote(f_stateName)
                       << " succeeded.";
        }
        else
        {
            // If SetState() fails with an error then check if this happens due to the attempt to change into a FG we
            // are already in. If this is the case then the FGM shall not treat this as an error and return with
            // success.
            ara::core::ErrorCode kAlreadyInState{
                static_cast<ara::core::ErrorCode>(ara::exec::ExecErrc::kAlreadyInState)};
            ara::core::ErrorCode kFailed{static_cast<ara::core::ErrorCode>(ara::exec::ExecErrc::kFailed)};
            if ((result.Error() == kAlreadyInState) || ((result.Error() == kFailed) && (f_stateName == m_laststate)))
            {
                LOG_INFO() << "Function group " << quote(m_name) << " is already in state " << quote(f_stateName)
                           << ". Sending succeeded. EXM (error: " << result.Error().Value() << ")";
                return ret;
            }

            ret = result.Error().Value();
        }
    }
    else
    {
        ret = static_cast<ara::core::ErrorDomain::CodeType>(ara::exec::ExecErrc::kInvalidArguments);
    }

    return ret;
}

void CFunctionGroupProject::handleEventSMGetInitialMachineTransitionResult(uint64_t f_event, const String& f_data)
{
    if (m_name == "MachineFG")
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        ara::core::Future<void> future{m_client->GetInitialMachineStateTransitionResult()}; // HEAP_DOCUMENTATION: https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-Communication/com-communication-manager/latest/docs/product_documentation/howTos/user_interaction/proxy_skeleton_heapfree_methods.html
        // Have to check valid before calling wait to avoid exception
        if (!future.valid())
        {
            LOG_ERROR() << "Invalid future response";
            return;
        }

        future.wait();
        auto result{future.GetResult()};
        if (result.HasValue())
        {
            m_eh.acceptEvent(EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS);
            /* RULECHECKER_comment(3, 1, check_underlying_cvalue_conversion,
            "False positive: vector initialization list, see PWI #39591", false);*/
            m_eh.acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS,
                             JoinStrings({"MachineFG", "Startup"}, FUNCTION_GROUP_STATE_ADD_DELIMITER));
        }
        else
        {
            LOG_ERROR() << "GetInitialMachineStateTransitionResult() failed (error: " << result.Error().Value() << ")";
            m_eh.acceptEvent(EV_FGM_INITIAL_MACHINESTATE_TRANSITION_FAIL);
        }
    }
}

void CFunctionGroupProject::handleEvent(const uint64_t f_event, const String& f_data)
{
    switch (f_event)
    {
    case EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT:
    {
        handleEventSMGetInitialMachineTransitionResult(f_event, f_data);
    }
    break;
    case EV_EH_SET_FG_STATE:
    {
        setState(f_data);
    }
    break;
    default:
    {
        CFunctionGroup::handleEvent(f_event, f_data);
    }
    break;
    }
}

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
