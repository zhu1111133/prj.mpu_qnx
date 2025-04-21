#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "stringutils.hpp"

#include "ecucfg/specificprojectconfig.hpp"
// fgm project
#include "fgm/functiongroupmanagerproject.hpp"

#include "fgm/ifunctiongroup.hpp"
#include "evt/message_osm.hpp"

// FunctionGroup Configuration
#include "fgm/functiongroupproject.hpp"

#include "ara/exec/state_client.h"

#include <memory>
#include <thread>

#include "EventHelper.hpp"
#include "global_config.hpp"


namespace stm
{
namespace fgm
{
/// @brief Plugins information of Function Group Manager, eg: prefix, file extension ...
///        Naming convention : librb-sm-plugin-fgm-\<fg_plugin_name lowercase\>-.so
struct FunctionGroupPluginsInfo
{
    static constexpr const char* FGM_PLUGINS_PREFIX_NAME = "librb-sm-plugin-fgm-";
    static constexpr const char* FGM_PLUGINS_FILE_EXT    = ".so";
};
constexpr const char* FunctionGroupPluginsInfo::FGM_PLUGINS_PREFIX_NAME;
constexpr const char* FunctionGroupPluginsInfo::FGM_PLUGINS_FILE_EXT;

CFunctionGroupManagerProject::CFunctionGroupManagerProject(pluginmanager::CIPluginManager& f_pluginManager,
                                                           const ecucfg::CIConfigManager &ecucfg_mgr)
    : m_previouslyHandledRecoveryAction{"InvalidFunctionGroup", "InvalidFunctionGroupState"}
    , m_functionGroups()
    , _event_helper(EventId::EventFgmManager)
    , m_pluginManager(f_pluginManager)
    , _exm_state_client{}
    , _ecucfg_mgr(ecucfg_mgr)
{
    _event_helper.RegisterEventCallback(MsgId::kInitialMachineStsReq,
                                      std::bind(&CFunctionGroupManagerProject::handleInitialMachineStsReqMsg, this, std::placeholders::_1));
    _event_helper.RegisterEventCallback(MsgId::kFgmSetFGState, 
                                      std::bind(&CFunctionGroupManagerProject::handleFGStateSetMsg, this, std::placeholders::_1));
    // Create StateClient object
    _exm_state_client = std::make_shared<ara::exec::StateClient>(std::bind(&CFunctionGroupManagerProject::stateClientCallback, this, std::placeholders::_1));
    _event_helper.Start();
}

void CFunctionGroupManagerProject::Stop() const
{
    LOG_DEBUG;
    _event_helper.Stop();
}

void CFunctionGroupManagerProject::Run()
{
    LOG_DEBUG;
    createFunctionGroups();
}

void CFunctionGroupManagerProject::createFunctionGroups()
{
    for (const auto& it : _ecucfg_mgr.getFGDataInfoList())
    {
        // TODO: use FG name instead
        const auto pluginName = FunctionGroupPluginsInfo::FGM_PLUGINS_PREFIX_NAME + ToLower(it.m_fgName) +
                            FunctionGroupPluginsInfo::FGM_PLUGINS_FILE_EXT;
    #ifdef VRTE_R2408
        createFunctionGroup(it.m_fgName, it.m_fgARPath, it.m_fgInitState, pluginName);
    #else
        createFunctionGroup(it.m_fgName, it.m_fgInitState, pluginName);
    #endif
    }
}

#ifdef VRTE_R2408
void CFunctionGroupManagerProject::createFunctionGroup(const std::string& f_name,
                                                    const std::string& f_arpath,
                                                    const std::string& f_initialState,
                                                    const std::string& f_pluginName)
{
    LOG_DEBUG << f_name << " - " << f_initialState << " - " << f_pluginName << "-" << f_arpath;

    m_functionGroups.emplace_back(std::make_shared<CFunctionGroupProject>(
        f_name, f_arpath, f_initialState, f_pluginName, _event_helper, m_pluginManager, _exm_state_client,
        std::bind(&CFunctionGroupManagerProject::stateClientCallback, this, std::placeholders::_1)));
}
#else
void CFunctionGroupManagerProject::createFunctionGroup(const std::string& f_name,
                                                    const std::string& f_initialState,
                                                    const std::string& f_pluginName)
{
    LOG_DEBUG << f_name << " - " << f_initialState << " - " << f_pluginName;

    m_functionGroups.emplace_back(std::make_shared<CFunctionGroupProject>(
        f_name, f_initialState, f_pluginName, _event_helper, m_pluginManager, _exm_state_client,
        std::bind(&CFunctionGroupManagerProject::stateClientCallback, this, std::placeholders::_1)));
}
#endif

void CFunctionGroupManagerProject::handleFGStateSetMsg(Message &msg)
{
    LOG_DEBUG;

    auto& msgFGStateSet = static_cast<evt::FgmSetFGState&>(msg);    /*PRQA S 3076*/

    const auto FGSetInfo = msgFGStateSet.getFGSetInfo();
    std::vector<std::string> fgNames;
    std::string state;
    if (ParseFGRequestData(FGSetInfo, fgNames, state))
    {
        std::vector<std::string> fgNamesFiltered;

        fgNamesFiltered.reserve(fgNames.size());

        static_cast<void>(std::copy_if(
            fgNames.cbegin(), fgNames.cend(), std::back_inserter(fgNamesFiltered),
            [this, state](const std::string& fg) -> bool
            {
                if (!isFgStateChangeRequestAllowed(fg, state))
                {
                    LOG_DEBUG << "Reject FG set request as it is received in invalid state : " << fg;
                    return false;
                }

                return true;
            }));

        if (fgNamesFiltered.size() > 0)
        {
            dispatchFGSetToPlugin(evt::EV_EH_SET_FG_STATE,CreateFGRequestData(fgNamesFiltered, state));
        }
    }
    else
    {
        LOG_ERROR << "Could not parse data: " << quote(FGSetInfo);
    }
}

void CFunctionGroupManagerProject::requestNewStateForFG(const std::string& f_fgNames, const std::string& f_state) const
{
    /// @todo: How can we ever leave this state in an error situtation?
    ///        We might need an abort event that is sent by the UpdateRequestInterface.
    LOG_INFO << "Requesting new state " << quote(f_state) << " for function groups.";
    
    const auto fg = getFunctionGroup(f_fgNames);
    if (fg != nullptr)
    {
        fg->acceptEvent(evt::EV_EH_SET_FG_STATE, f_state);
    }
    else
    {
        LOG_ERROR << "Could not find function group " << quote(f_fgNames);
    }
}

void CFunctionGroupManagerProject::handleInitialMachineStsReqMsg(Message &msg)
{
    LOG_DEBUG;

    auto& msgInitialMachineStsReq = static_cast<evt::InitialMachineStateReq&>(msg); /*PRQA S 3076*/
    std::ignore = msgInitialMachineStsReq;
    ara::core::Future<void> future = _exm_state_client->GetInitialMachineStateTransitionResult();
    future.wait();
    const auto result = future.GetResult();

    evt::MachineInitStatus init_status{evt::MachineInitStatus::MACHINESTATE_TRANSITION_FAIL};
    if (result.HasValue()) {
        m_initialMachineStateReceived = true;
        init_status = evt::MachineInitStatus::MACHINESTATE_TRANSITION_SUCCESS;

        _event_helper.SendEventTo<EventId::EventOsmState>(
            std::make_unique<evt::OsmStateMsg>(evt::OsmState::OSM_STATE_RUN));
        _event_helper.SendEventTo<EventId::EventOsmState>(
            std::make_unique<evt::OsmStateMsg>(evt::OsmState::OSM_STATE_RUN_LEGACY));

        _event_helper.SendEventTo<EventId::EventLauncher>(
            std::make_unique<evt::InitialMachineStateRsp>(init_status));
    } else {
        LOG_ERROR << "GetInitialMachineStateTransitionResult() failed (error: " << result.Error().Value() << ")";
    }

    _event_helper.SendEventTo<EventId::EventStartUpManager>(
        std::make_unique<evt::InitialMachineStateRsp>(init_status)); /*PRQA S 4126*/
}

bool CFunctionGroupManagerProject::checkFunctionGroupsExist(const std::vector<std::string>& f_fgNames)
{
    bool ret{true};

    for (const auto& fgName : f_fgNames)
    {
        const auto it = std::find_if(m_functionGroups.begin(), m_functionGroups.end(),
                               [&fgName](const std::shared_ptr<CIFunctionGroup>& obj) -> bool { return obj->getName() == fgName; }); // PRQA S 2442

        if (it == m_functionGroups.end())
        {
            ret = false;
            LOG_WARN << "Function group " << quote(fgName) << " is not known.";
            break;
        }
    }

    return ret;
}

#ifdef VRTE_R2408
void CFunctionGroupManagerProject::stateClientCallback(const ara::exec::ExecutionErrorEvent& f_executionError)
{
    LOG_INFO << "CFunctionGroupManagerProject::stateClientCallback: function group "
               << quote(std::string(f_executionError.functionGroup.GetFunctionGroupNamePath().data()))
               << " error event: " << f_executionError.executionError; /** \note Log used for QT */
    //handleExecutionError(_ecucfg_mgr, f_executionError);
}
#else
 void CFunctionGroupManagerProject::stateClientCallback(const ara::exec::ExecutionErrorEvent& f_executionError)
 {
     LOG_INFO << "CFunctionGroupManagerProject::stateClientCallback: function group "
               << quote(std::string(f_executionError.functionGroup.short_name.c_str()))
                << " error event: " << f_executionError.executionError; /** \note Log used for QT */
     handleExecutionError(_ecucfg_mgr, f_executionError);
}

#endif

void CFunctionGroupManagerProject::handleExecutionError(const ecucfg::CIConfigManager&        f_ecucfg,
                                                        const ara::exec::ExecutionErrorEvent& f_executionError)
{
#ifdef VRTE_R2408
    const std::string functionGroup = std::string(f_executionError.functionGroup.GetFunctionGroupNamePath().data());
#else
    const std::string functionGroup = std::string(f_executionError.functionGroup.short_name.data());
#endif

    if (functionGroup == FunctionGroupMachineFG::NAME)
    {
        LOG_ERROR << "Execution error for " << quote(functionGroup) << " is not handled"; /** \note Log used for QT */
        // no action for "MachineFG", sleep is way to signal it
        std::this_thread::sleep_for(std::chrono::seconds(3));
    }
    else
    {
        // set the default function-group-state to "Off"
        std::string functionGroupState = "Off";
        if (!f_ecucfg.getFGRecoveryAction(functionGroupState, static_cast<uint32_t>(f_executionError.executionError),
                                          functionGroup))
        {
            LOG_ERROR << "No recovery actions configured for execution error " << f_executionError.executionError
                        << " and function group " << quote(functionGroup) << " use default function group state "
                        << quote(functionGroupState);
        }

        // If the previously executed recovery action was done for the same function-group and
        // function-group-state then stop to participate in the alive supervision to force the
        // STM to get reset via the PHM. This is done to avoid to end up in an endless loop
        // of identical recovery actions.
        if ((functionGroup == m_previouslyHandledRecoveryAction.functionGroup) &&
            (functionGroupState == m_previouslyHandledRecoveryAction.functionGroupState))
        {
            LOG_ERROR << "Force STM reset via PHM alive supervision after two identical recovery actions with "
                            "function group "
                        << quote(functionGroup) << " and function group state "
                        << quote(functionGroupState); /** \note Log used for QT */

        }
        else
        {
            m_previouslyHandledRecoveryAction.functionGroup      = functionGroup;
            m_previouslyHandledRecoveryAction.functionGroupState = functionGroupState;

            requestNewStateForFG(functionGroup, functionGroupState);
        }
    }
}

bool CFunctionGroupManagerProject::isFgStateChangeRequestAllowed(const std::string& f_fgName,
                                                                 const std::string& /*f_state*/) const
{
    // 1.allow requests for MachineFG
    // 2.reject request for all unless inital machinestate has been reached
    // 3.reject request for the ones that are being updated
    return (f_fgName == FunctionGroupMachineFG::NAME) || (m_initialMachineStateReceived); 
}

void CFunctionGroupManagerProject::dispatchFGSetToPlugin(uint64_t f_event, const std::string& f_data) const
{
    std::vector<std::string> fgNames;
    std::string              state;
    if (ParseFGRequestData(f_data, fgNames, state))
    {
        for (const auto& fgName : fgNames)
        {
            const auto fg = getFunctionGroup(fgName);
            if (fg != nullptr)
            {
                fg->acceptEvent(f_event, state);
            }
            else
            {
                LOG_ERROR << "Could not find function group " << quote(fgName); /** \note Log used for QT */
            }
        }
    }
    else
    {
        LOG_ERROR << "Could not parse data: " << quote(f_data);
    }
}

std::shared_ptr<CIFunctionGroup> CFunctionGroupManagerProject::getFunctionGroup(const std::string& f_fgName) const
{
    std::shared_ptr<CIFunctionGroup> ret;

    for (const auto& fg : m_functionGroups)
    {
        if (fg->getName() == f_fgName)
        {
            ret = fg;
            break;
        }
    }

    return ret;
}

}  // namespace fgm
}  // namespace stm
