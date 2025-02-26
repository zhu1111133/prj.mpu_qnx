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
/// @file      src/bosch/vrte/stm/fgm/functiongroupmanagerproject.cpp
/// @brief     State Management subcomponent FunctionGroupManager
///            Implementation of class FunctionGroupManagerProject
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT FGM
#include "bosch/vrte/stm/fgm/functiongroupmanagerproject.hpp"
#include "ara/exec/state_client.h"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/fgm/functiongroupproject.hpp"
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include <memory>
#include <thread>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

CFunctionGroupManagerProject::CFunctionGroupManagerProject(eh::CIEventHandler&            f_eh,
                                                           const ecucfg::CIConfigManager& f_ecucfg,
                                                           const String&                  f_subsystemName)
    : CFunctionGroupManager(
          f_eh,
          f_subsystemName,
          f_ecucfg.getDuration(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME, ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE))
    , m_client(std::make_shared<ara::exec::StateClient>(
          [&](const ara::exec::ExecutionErrorEvent& f_executionError) { stateClientCallback(f_executionError); }))
    , m_ecucfg(f_ecucfg)

{
    static_cast<void>(LOG_DEBUG());
}

CFunctionGroupManagerProject::~CFunctionGroupManagerProject()
{
    static_cast<void>(LOG_DEBUG());
    std::unique_lock<std::mutex> guard{m_fg_mutex};
    for (auto& it : m_functionGroups)
    {
        if (nullptr != it)
        {
            it->stopEventHandling();
        }
    }
    guard.unlock();
    m_events.stop();  // to avoid virtual method call exception, stop event processing here rather than in base class
}

void CFunctionGroupManagerProject::run()
{
    static_cast<void>(LOG_DEBUG());
    createFunctionGroups();
    CFunctionGroupManager::run();
}

void CFunctionGroupManagerProject::setReceivedShutdownFlagCallback(setShutdownFlagCallback_t f_function)
{
    m_setShutdownRequestFlagCallback = f_function;
}

void CFunctionGroupManagerProject::createFunctionGroups()
{
    static_cast<void>(LOG_DEBUG());

    for (auto it : m_ecucfg.getFGDataInfoList())
    {
        createFunctionGroup(it.m_fgName, it.m_fgARPath, it.m_fgInitState);
    }

    m_eh.acceptEvent(EV_EH_DIAGMONITOR_FINISH_INIT);
}

void CFunctionGroupManagerProject::createFunctionGroup(const String& f_name,
                                                       const String& f_arpath,
                                                       const String& f_initialState)
{
    LOG_DEBUG() << f_name << " - " << f_initialState;

    m_functionGroups.emplace_back(stm_make_shared<CFunctionGroupProject>(
        f_name, f_arpath, f_initialState, m_eh, *this, m_client,
        [&](const ara::exec::ExecutionErrorEvent& f_executionError) { stateClientCallback(f_executionError); }));
}

void CFunctionGroupManagerProject::handleEventSetFGState(uint64_t f_event, const String& f_data)
{
    LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
    Vector<String> fgNames{};
    String         state{};
    if (ParseFGRequestData(f_data, fgNames, state))
    {
        Vector<String> fgNamesFiltered{};

        fgNamesFiltered.reserve(fgNames.size());

        static_cast<void>(std::copy_if(
            fgNames.cbegin(), fgNames.cend(), std::back_inserter(fgNamesFiltered),
            [this, state](const String& fg) -> bool {
                if (!isFgStateChangeRequestAllowed(fg, state))
                {
                    LOG_DEBUG() << "Reject FG set request as it is received in invalid state : " << fg;
                    m_eh.acceptEvent(EV_FGM_SET_FG_STATE_FAIL, fg + FUNCTION_GROUP_STATE_ADD_DELIMITER + state);
                    return false;
                }

                return true;
            }));

        if (fgNamesFiltered.size() > 0U)
        {
            for (const auto& fgName : fgNames)
            {
                // #51870: function return shared_ptr
                // coverity[autosar_cpp14_a18_5_8_violation:FALSE]
                if (auto fg{getFunctionGroup(fgName)})
                {
                    fg->acceptEvent(EV_EH_SET_FG_STATE, state);
                }
            }
        }
    }
    else
    {
        LOG_ERROR() << "Could not parse data: " << quote(f_data);
    }
}

void CFunctionGroupManagerProject::handleEventResponse(uint64_t f_event, const String& f_data)
{
    LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
    auto data{SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER)};
    if (data.size() == 2U)
    {
        m_eh.acceptEvent(f_event, f_data);
    }
    else
    {
        LOG_ERROR() << "Invalid data: " << quote(f_data);
    }
}

/* RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity,
"case groups (fall-throughs) should be counted as 1, Analysed in PWI #39980", false);*/
void CFunctionGroupManagerProject::handleEvent(uint64_t f_event, const String& f_data)
{
    switch (f_event)
    {
        case EV_EH_SET_FG_STATE:
        {
            handleEventSetFGState(f_event, f_data);
        }
        break;
        case EV_FGM_SET_FG_STATE_SUCCESS:
        case EV_FGM_SET_FG_STATE_FAIL:
        case EV_FGM_SET_FG_STATE_INVALID:
        {
            handleEventResponse(f_event, f_data);
        }
        break;
        case EV_EH_SET_SM_EXEC_ERROR_EVENT_FAILED:
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            m_eh.acceptEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT, f_data);
        }
        break;
        case EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS:
        {
            m_initialMachineStateReceived = true;
        }
        break;
        default:
        {
            CFunctionGroupManager::handleEvent(f_event, f_data);
        }
        break;
    }
}

void CFunctionGroupManagerProject::stateClientCallback(const ara::exec::ExecutionErrorEvent& f_executionError)
{
    String fgName{SplitStringAndGetLast(String(f_executionError.functionGroup.GetFunctionGroupNamePath().data()), '/')};
    LOG_INFO() << "CFunctionGroupManagerProject::stateClientCallback: function group " << quote(fgName)
               << " error event: " << f_executionError.executionError; /** \note Log used for QT */

    m_eh.acceptEvent(
        EV_EH_SET_SM_EXEC_ERROR_EVENT,
        CreateFGRequestData(Vector<String>{fgName}, String(std::to_string(f_executionError.executionError))));
}

bool CFunctionGroupManagerProject::isFgStateChangeRequestAllowed(const String& f_fgName, const String& f_state) const
{
    static_cast<void>(f_state);
    // 1.allow requests for MachineFG
    // 2.reject request for all unless inital machinestate has been reached
    return (f_fgName == "MachineFG") || m_initialMachineStateReceived;
}

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
