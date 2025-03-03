//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      src/bosch/vrte/stm/fgm/functiongroupmanagerproject.cpp
/// @brief     State Management subcomponent FunctionGroupManager
///            Implementation of class FunctionGroupManagerProject
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT FGM
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/sota.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
// fgm project
#include "bosch/vrte/stm/fgm/functiongroupmanagerproject.hpp"

// FunctionGroup Configuration
#include "bosch/vrte/stm/fgm/functiongroupproject.hpp"

#include "ara/exec/state_client.h"

#include <memory>
#include <thread>

using namespace std::chrono_literals;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{

constexpr const char* FunctionGroupPluginsInfo::FGM_PLUGINS_PREFIX_NAME;
constexpr const char* FunctionGroupPluginsInfo::FGM_PLUGINS_FILE_EXT;

CFunctionGroupManagerProject::CFunctionGroupManagerProject(eh::CIEventHandler&             f_eh,
                                                           pluginmanager::CIPluginManager& f_pluginManager,
                                                           const ecucfg::CIConfigManager&  f_ecucfg,
                                                           const std::string&              f_subsystemName)
    : CFunctionGroupManager(
          f_eh,
          f_subsystemName,
          f_ecucfg.getDuration(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME, ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE))
    , m_pluginManager(f_pluginManager)
    , m_ecucfg(f_ecucfg)
{
    static_cast<void>(LOG_DEBUG());

    m_sotaConfig = {{EV_EH_PREPARE_UPDATE_SET_FG_STATE, {EV_EH_PREPARE_UPDATE_SUCCESS, EV_EH_PREPARE_UPDATE_FAILURE}},
                    {EV_EH_VERIFY_UPDATE_SET_FG_STATE, {EV_EH_VERIFY_UPDATE_SUCCESS, EV_EH_VERIFY_UPDATE_FAILURE}},
                    {EV_EH_PREPARE_ROLLBACK_SET_FG_STATE,
                     {EV_EH_PREPARE_ROLLBACK_UPDATE_SUCCESS, EV_EH_PREPARE_ROLLBACK_UPDATE_FAILURE}},
                    {EV_EH_STOP_UPDATE_SET_FG_STATE, {EV_EH_STOP_UPDATE_SUCCESS, EV_EH_STOP_UPDATE_FAILURE}}};

    m_previouslyHandledRecoveryAction = {"InvalidFunctionGroup", "InvalidFunctionGroupState"};

    // Create StateClient object
    m_client = std::make_shared<ara::exec::StateClient>(
        std::bind(&CFunctionGroupManagerProject::stateClientCallback, this, std::placeholders::_1));
}

CFunctionGroupManagerProject::~CFunctionGroupManagerProject()
{
    m_events.stop();  // to avoid virtual method call exception, stop event processing here rather than in base class
}

void CFunctionGroupManagerProject::run()
{
    static_cast<void>(LOG_DEBUG());
    createFunctionGroups();
    CFunctionGroupManager::run();
}

void CFunctionGroupManagerProject::createFunctionGroups()
{
    static_cast<void>(LOG_DEBUG());

    for (auto it : m_ecucfg.getFGDataInfoList())
    {
        // @todo: use FG name instead
        auto pluginName = FunctionGroupPluginsInfo::FGM_PLUGINS_PREFIX_NAME + ToLower(it.m_fgName) +
                          FunctionGroupPluginsInfo::FGM_PLUGINS_FILE_EXT;

        createFunctionGroup(it.m_fgName, it.m_fgInitState, pluginName);
    }
}

void CFunctionGroupManagerProject::createFunctionGroup(const std::string& f_name,
                                                       const std::string& f_initialState,
                                                       const std::string& f_pluginName)
{
    LOG_DEBUG() << f_name << " - " << f_initialState << " - " << f_pluginName;

    m_functionGroups.emplace_back(std::make_shared<CFunctionGroupProject>(
        f_name, f_initialState, f_pluginName, m_eh, m_pluginManager, *this, m_client,
        std::bind(&CFunctionGroupManagerProject::stateClientCallback, this, std::placeholders::_1)));
}

bool CFunctionGroupManagerProject::createFunctionGroups(const std::vector<std::string>& f_fgNames)
{
    // Make sure that non of the requested FGs already exists.
    bool fgsValid{true};
    for (const auto& fgName : f_fgNames)
    {
        auto it = std::find_if(m_functionGroups.begin(), m_functionGroups.end(),
                               [&fgName](std::shared_ptr<CIFunctionGroup> obj) { return obj->getName() == fgName; });
        if (it != m_functionGroups.end())
        {
            LOG_DEBUG() << "Function group " << quote(fgName) << " already exists.";
            m_eh.acceptEvent(EV_EH_VERIFY_UPDATE_FAILURE);
            fgsValid = false;
            break;
        }
    }
    // Create the function groups
    if (!fgsValid)
    {
        return false;
    }

    bool       functionGroupsCreated{true};
    const auto config = m_ecucfg.getFGDataInfoList();

    for (const auto& fgName : f_fgNames)
    {
        LOG_INFO() << "Create function group: " << quote(fgName);
        // Get init state:
        std::string initState;
        for (const auto& c : config)
        {
            if (c.m_fgName == fgName)
            {
                initState = c.m_fgInitState;
                break;
            }
        }
        if (initState.empty())
        {
            LOG_ERROR() << "Could not find configuration for function group " << quote(fgName);
            m_eh.acceptEvent(EV_EH_VERIFY_UPDATE_FAILURE);
            functionGroupsCreated = false;
            break;
        }
        else
        {
            auto pluginName = FunctionGroupPluginsInfo::FGM_PLUGINS_PREFIX_NAME + ToLower(fgName) +
                              FunctionGroupPluginsInfo::FGM_PLUGINS_FILE_EXT;
            createFunctionGroup(fgName, initState, pluginName);
        }
    }

    return functionGroupsCreated;
}

void CFunctionGroupManagerProject::requestNewStateForFG(const std::vector<std::string>& f_fgNames,
                                                        const std::string               f_state)
{
    /// @todo: How can we ever leave this state in an error situtation?
    ///        We might need an abort event that is sent by the UpdateRequestInterface.
    LOG_INFO() << "Requesting new state " << quote(f_state) << " for function groups.";

    addToSotaFgList(f_fgNames);

    for (const auto& fgName : f_fgNames)
    {
        if (auto fg = getFunctionGroup(fgName))
        {
            fg->acceptEvent(EV_EH_SET_FG_STATE, f_state);
        }
        else
        {
            LOG_ERROR() << "Could not find function group " << quote(fgName);
        }
    }
}

void CFunctionGroupManagerProject::handleSotaSetFGStateEvent(uint64_t f_event, const std::string& f_data)
{
    LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
    // Check that we are not already in an update state.
    if (m_sota.updateState != EV_INVALID)
    {
        LOG_WARN() << "Cannot enter " << m_eh.getEventInfo(f_event) << " as we are still in "
                   << m_eh.getEventInfo(m_sota.updateState);
        m_eh.acceptEvent(m_sotaConfig[f_event].responseFailure);
        return;
    }
    std::vector<std::string> fgNames;
    std::string              state;
    if (!ParseFGRequestData(f_data, fgNames, state))
    {
        LOG_ERROR() << "Could not parse " << quote(f_data);
        m_eh.acceptEvent(m_sotaConfig[f_event].responseFailure);
        return;
    }
    // Check that all function groups exist
    if (!checkFunctionGroupsExist(fgNames))
    {
        LOG_ERROR() << "Some provided function group names are not known to the FGM.";
        m_eh.acceptEvent(m_sotaConfig[f_event].responseFailure);
        return;
    }
    if (fgNames.empty())
    {
        m_eh.acceptEvent(m_sotaConfig[f_event].responseSuccess);
    }
    else
    {
        m_sota = {m_sota.fgNamesInSession, fgNames, state, f_event};
        requestNewStateForFG(fgNames, state);
    }
}

void CFunctionGroupManagerProject::handleEvent(uint64_t f_event, const std::string& f_data)
{
    switch (f_event)
    {
    case EV_EH_PREPARE_UPDATE_SET_FG_STATE:
    case EV_EH_VERIFY_UPDATE_SET_FG_STATE:
    case EV_EH_PREPARE_ROLLBACK_SET_FG_STATE:
    case EV_EH_STOP_UPDATE_SET_FG_STATE:
    {
        handleSotaSetFGStateEvent(f_event, f_data);
    }
    break;
    case EV_EH_VERIFY_UPDATE_RELOAD_FGS:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        // Check that we are not in an update state at the moment
        if (m_sota.updateState != EV_INVALID)
        {
            LOG_WARN() << "Cannot enter VERIFY_UPDATE as we are still in " << m_eh.getEventInfo(m_sota.updateState);
            m_eh.acceptEvent(EV_EH_VERIFY_UPDATE_FAILURE);
            break;
        }
        auto fgNames               = SplitString(f_data, FUNCTION_GROUP_LIST_DELIMITER);
        auto functionGroupsCreated = createFunctionGroups(fgNames);
        if (functionGroupsCreated)
        {
            /// @todo: Should "Verify" be a constant variable used between all plugins?
            m_eh.acceptEvent(EV_EH_VERIFY_UPDATE_SET_FG_STATE, f_data + FUNCTION_GROUP_STATE_ADD_DELIMITER + "Verify");
        }
    }
    break;
    case EV_EH_STOP_UPDATE:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);

        // Check that we are not in an update state at the moment
        if (m_sota.updateState != EV_INVALID)
        {
            LOG_WARN() << "Cannot enter STOP_UPDATE as we are still in " << m_eh.getEventInfo(m_sota.updateState);
            m_eh.acceptEvent(EV_EH_STOP_UPDATE_FAILURE);
            break;
        }

        /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion,
        "False positive: vector initialization list, see PWI #39591", false);*/
        acceptEvent(EV_EH_STOP_UPDATE_SET_FG_STATE, JoinStrings({f_data, SPECIAL_FUNCTION_GROUP_STATE_AFTER_UPDATE},
                                                                FUNCTION_GROUP_STATE_ADD_DELIMITER));
    }
    break;
    case EV_EH_RESET_MACHINE_SET_FG_STATE:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);

        // Request MachineFG state to Restart
        if (auto fg = getFunctionGroup(std::string("MachineFG")))
        {
            fg->acceptEvent(EV_EH_SET_FG_STATE, std::string("Restart"));
        }
        else
        {
            LOG_ERROR() << "Could not find function group " << quote(std::string("MachineFG"));
        }
    }
    break;
    case EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        ara::core::Future<void> future = m_client->GetInitialMachineStateTransitionResult();
        future.wait();
        auto result = future.GetResult();
        if (result.HasValue())
        {
            m_initialMachineStateReceived = true;

            m_eh.acceptEvent(EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS);
        }
        else
        {
            LOG_ERROR() << "GetInitialMachineStateTransitionResult() failed (error: " << result.Error().Value() << ")";
            m_eh.acceptEvent(EV_FGM_INITIAL_MACHINESTATE_TRANSITION_FAIL);
        }
    }
    break;
    case EV_OSM_START_UPDATE_OK:
    case EV_OSM_UPDATE_EXIT:
    {
        m_sota.fgNamesInSession.clear();
    }
    break;
    case EV_EH_PERSISTED_VERIFY_UPDATE_FGS:
    {
        auto fgNames = SplitString(f_data, FUNCTION_GROUP_LIST_DELIMITER);

        addToSotaFgList(fgNames);
    }
    break;
    case EV_EH_SET_FG_STATE:
    {
        std::vector<std::string> fgNames;
        std::string              state;
        if (ParseFGRequestData(f_data, fgNames, state))
        {
            std::vector<std::string> fgNamesFiltered;

            fgNamesFiltered.reserve(fgNames.size());

            static_cast<void>(std::copy_if(
                fgNames.cbegin(), fgNames.cend(), std::back_inserter(fgNamesFiltered),
                [this, state](const std::string& fg) -> bool {
                    if (!isFgStateChangeRequestAllowed(fg, state))
                    {
                        LOG_DEBUG() << "Reject FG set request as it is received in invalid state : " << fg;
                        m_eh.acceptEvent(EV_FGM_SET_FG_STATE_FAIL, fg + FUNCTION_GROUP_STATE_ADD_DELIMITER + state);
                        return false;
                    }

                    return true;
                }));

            if (fgNamesFiltered.size() > 0)
            {
                CFunctionGroupManager::handleEvent(EV_EH_SET_FG_STATE, CreateFGRequestData(fgNamesFiltered, state));
            }
        }
        else
        {
            LOG_ERROR() << "Could not parse data: " << quote(f_data);
        }
    }
    break;
    // Events received from the state machine plugins.
    case EV_FGM_SET_FG_STATE_SUCCESS:
    case EV_FGM_SET_FG_STATE_FAIL:
    case EV_FGM_SET_FG_STATE_INVALID:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        auto data = SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER);
        if (data.size() == 2)
        {
            handleSotaStateChange(data[0], data[1], EV_FGM_SET_FG_STATE_SUCCESS == f_event);
            m_eh.acceptEvent(f_event, f_data);
        }
        else
        {
            LOG_ERROR() << "Invalid data: " << quote(f_data);
        }
    }
    break;

    case EV_FGM_EXECUTION_ERROR:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);

        auto eventDataDeserialized = SplitString(f_data, SEMICOLON_DELIMITER);

        auto numberOfDataParameters = eventDataDeserialized.size();

        if (2 == numberOfDataParameters)
        {
            ara::exec::FunctionGroup fg(ara::core::String(eventDataDeserialized[0].c_str()));

            ara::exec::ExecutionError executionError;

            if (ToUint32(eventDataDeserialized[1], executionError))
            {
                ara::exec::ExecutionErrorEvent executionErrorEvent(executionError, std::move(fg));

                handleExecutionError(m_eh, m_ecucfg, executionErrorEvent);
            }
            else
            {
                LOG_ERROR() << "Handling of EV_FGM_EXECUTION_ERROR failed due conversion error of "
                            << quote(eventDataDeserialized[1]) << " to UInt32";
            }
        }
        else
        {
            LOG_ERROR() << "Handling of EV_FGM_EXECUTION_ERROR failed due invalid number of data parameters = "
                        << numberOfDataParameters << " but should be 2";
        }
    }
    break;
    default:
    {
        // Hotfix PWI: 41255, 41256 - Avoid handle EV_SH_ALIVE_TOKEN while FGM is not registered to Alive Supervision
        if (f_event != EV_SH_ALIVE_TOKEN)
        {
            CFunctionGroupManager::handleEvent(f_event, f_data);
        }
    }
    break;
    }
}

void CFunctionGroupManagerProject::handleSotaStateChange(const std::string& f_fgName,
                                                         const std::string& f_state,
                                                         bool               f_success)
{
    LOG_DEBUG() << quote(f_fgName) << " now in state " << quote(f_state); /** \note Log used for QT */
    if (m_sota.updateState == EV_INVALID)
    {
        LOG_DEBUG() << "UpdateState is equal invalid";
        return;
    }

    if (!InList(f_fgName, m_sota.fgNames))
    {
        LOG_DEBUG() << "Function group name:" << f_fgName << " is not in list";
        return;
    }

    bool correctState = f_state == m_sota.requestState;

    // On StopUpdate we requested a special AfterUpdate state and we do not know what that maps too.
    // Therefore we accept any state name for StopUpdate.
    if (EV_EH_STOP_UPDATE_SET_FG_STATE == m_sota.updateState)
    {
        correctState = true;
    }

    if (!correctState)
    {
        if (f_success)
        {
            LOG_WARN() << "Function group " << quote(f_fgName) << " changed to " << quote(f_state) << " but "
                       << quote(m_sota.requestState) << " was requested";
            m_sota = {m_sota.fgNamesInSession, {}, {}, EV_INVALID};  // abort update
        }
        else
        {
            // We ignore failed state changes if the state was not our requested state.
        }
    }
    else
    {
        static_cast<void>(RemoveFromList(f_fgName, m_sota.fgNames));

        bool updateStepFailed{false};

        // Check which update state the FGM is in at the moment.
        switch (m_sota.updateState)
        {
        case EV_EH_PREPARE_UPDATE_SET_FG_STATE:
        case EV_EH_PREPARE_ROLLBACK_SET_FG_STATE:
        {
            if (!f_success)
            {
                LOG_ERROR() << "FG " << quote(f_fgName) << " could not changed to " << quote(f_state) << ".";
                updateStepFailed = true;
                break;
            }
            LOG_INFO() << "FG " << quote(f_fgName) << " successfully changed to " << quote(f_state) << ".";
            LOG_INFO() << "Deleting and unloading FG state machine plugin";

            auto it =
                std::find_if(m_functionGroups.begin(), m_functionGroups.end(),
                             [&f_fgName](std::shared_ptr<CIFunctionGroup> obj) { return obj->getName() == f_fgName; });

            if (it != m_functionGroups.end())
            {
                // ~CFunctionGroup() takes care of unloading the plugin.
                static_cast<void>(m_functionGroups.erase(it));
            }
            else
            {
                LOG_ERROR() << "Cannot unload " << quote(f_fgName)
                            << ". This function group is not present in the ecucfg.";
                updateStepFailed = true;
            }
        }
        break;

        case EV_EH_VERIFY_UPDATE_SET_FG_STATE:
        case EV_EH_STOP_UPDATE_SET_FG_STATE:
        {
            if (f_success)
            {
                LOG_INFO() << "FG " << quote(f_fgName) << " successfully changed to " << quote(f_state) << ".";
            }
            else
            {
                LOG_ERROR() << "FG " << quote(f_fgName) << " could not change to " << quote(f_state) << ".";
                updateStepFailed = true;
            }
        }
        break;

        default:
            LOG_WARN() << "Unhandled update step: " << m_eh.getEventInfo(m_sota.updateState);
            break;  // noop
        }

        if (updateStepFailed)
        {
            LOG_INFO() << "Update state failed";
            uint64_t event = m_sotaConfig[m_sota.updateState].responseFailure;
            m_sota         = {m_sota.fgNamesInSession, {}, {}, EV_INVALID};
            m_eh.acceptEvent(event);
        }
        else if (m_sota.fgNames.empty())
        {
            // If the last fg changed state successfully PrepareUpdate is finished.
            LOG_INFO() << "Update state finished.";
            uint64_t event = m_sotaConfig[m_sota.updateState].responseSuccess;
            m_sota         = {m_sota.fgNamesInSession, {}, {}, EV_INVALID};
            m_eh.acceptEvent(event);
        }
        else
        {
            // There are more function groups that have not yet successfully changed state.
        }
    }
}

bool CFunctionGroupManagerProject::checkFunctionGroupsExist(const std::vector<std::string>& f_fgNames)
{
    bool ret{true};

    for (const auto& fgName : f_fgNames)
    {
        auto it = std::find_if(m_functionGroups.begin(), m_functionGroups.end(),
                               [&fgName](std::shared_ptr<CIFunctionGroup> obj) { return obj->getName() == fgName; });

        if (it == m_functionGroups.end())
        {
            ret = false;
            LOG_WARN() << "Function group " << quote(fgName) << " is not known.";
            break;
        }
    }

    return ret;
}

void CFunctionGroupManagerProject::stateClientCallback(const ara::exec::ExecutionErrorEvent& f_executionError)
{
    LOG_INFO() << "CFunctionGroupManagerProject::stateClientCallback: function group "
               << quote(std::string(f_executionError.functionGroup.short_name.c_str()))
               << " error event: " << f_executionError.executionError; /** \note Log used for QT */
    handleExecutionError(m_eh, m_ecucfg, f_executionError);
}

void CFunctionGroupManagerProject::handleExecutionError(eh::CIEventHandler&                   f_eh,
                                                        const ecucfg::CIConfigManager&        f_ecucfg,
                                                        const ara::exec::ExecutionErrorEvent& f_executionError)
{
    std::string functionGroup = std::string(f_executionError.functionGroup.short_name.data());

    if (functionGroup == "MachineFG")
    {
        LOG_ERROR() << "Execution error for " << quote(functionGroup) << " is not handled"; /** \note Log used for QT */
        // no action for "MachineFG", sleep is way to signal it
        std::this_thread::sleep_for(3s);
    }
    else
    {
        // set the default function-group-state to "Off"
        std::string functionGroupState = "Off";
        if (!f_ecucfg.getFGRecoveryAction(functionGroupState, static_cast<uint32_t>(f_executionError.executionError),
                                          functionGroup))
        {
            LOG_ERROR() << "No recovery actions configured for execution error " << f_executionError.executionError
                        << " and function group " << quote(functionGroup) << " use default function group state "
                        << quote(functionGroupState);
        }

        // Only execute the recovery action if we not yet stopped to participate in the alive supervision.
        if (isSendAliveTokenResponse())
        {
            // If the previously executed recovery action was done for the same function-group and
            // function-group-state then stop to participate in the alive supervision to force the
            // STM to get reset via the PHM. This is done to avoid to end up in an endless loop
            // of identical recovery actions.
            if ((functionGroup == m_previouslyHandledRecoveryAction.functionGroup) &&
                (functionGroupState == m_previouslyHandledRecoveryAction.functionGroupState))
            {
                LOG_ERROR() << "Force STM reset via PHM alive supervision after two identical recovery actions with "
                               "function group "
                            << quote(functionGroup) << " and function group state "
                            << quote(functionGroupState); /** \note Log used for QT */

                stopSendingAliveTokenResponse();
            }
            else
            {
                m_previouslyHandledRecoveryAction.functionGroup      = functionGroup;
                m_previouslyHandledRecoveryAction.functionGroupState = functionGroupState;

                f_eh.acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({functionGroup}, functionGroupState));
            }
        }
    }
}

bool CFunctionGroupManagerProject::isFgStateChangeRequestAllowed(const std::string& f_fgName,
                                                                 const std::string& /*f_state*/) const
{
    // 1.allow requests for MachineFG
    // 2.reject request for all unless inital machinestate has been reached
    // 3.reject request for the ones that are being updated
    return (f_fgName == "MachineFG") || (m_initialMachineStateReceived && !m_sota.fgNamesInSession.count(f_fgName));
}

void CFunctionGroupManagerProject::addToSotaFgList(const std::vector<std::string>& f_fgNames)
{
    static_cast<void>(std::copy(f_fgNames.cbegin(), f_fgNames.cend(),
                                std::inserter(m_sota.fgNamesInSession, m_sota.fgNamesInSession.end())));
}

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
