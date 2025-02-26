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
/// @file      src/bosch/vrte/stm/ecucfg/configmanagerproject.cpp
/// @brief     Config Manager Project implementation file
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT CFG

#include <sstream>

#include "bosch/vrte/stm/ecucfg/configmanagerproject.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace ecucfg
{

CConfigManagerProject::CConfigManagerProject()
    : CConfigManager()
    , m_configStorage(std::make_shared<CNMConfig>())
{
    // Set environment variable that contains the path to the configuration files
    // This might be done by ExM
    // It is assumed that either the ENV-VAR is already set,
    // or that the files are located where install puts them

    // RULECHECKER_comment(1, 1, check_stdlib_use_getenv, "analyzed by PWI #31732", false);
    if (nullptr == getenv("ECUCFG_ENV_VAR_ROOTFOLDER"))
    {
        static_cast<void>(setenv("ECUCFG_ENV_VAR_ROOTFOLDER", "/opt/vrte/stm-project/etc/ecu-cfg", 1));
    }
}

// RULECHECKER_comment(1, 1, check_member_function_missing_static, "Function has been already const", false);
bool CConfigManagerProject::loadStmFlatBuffer(std::vector<std::shared_ptr<void>>& f_swClBufferList) const
{
    // Create a flatcfg for the function cluster stm
    flatcfg::FlatCfg myFlatCfg{(flatbuffers::vrte::STM{})};
    // Get the list of SWClusters that are available for the function cluster
    ara::core::Result<ara::core::Vector<ara::core::String>> listSwClusters{myFlatCfg.getSwClusterList()}; // HEAP_DOCUMENTATION: https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-EcuConfiguration/flatcfg-lib/latest/docs/product_doc/product_doc.html

    if (!listSwClusters)
    {
        LOG_ERROR() << "Getting the list of SW Clusters failed with error: " << listSwClusters.Error().Message();
        return false;
    }
    if (true == listSwClusters.Value().empty())
    {
        LOG_ERROR() << "No SW Cluster found - aborting";
        return false;
    }
    for (auto& swClusterToLoad : listSwClusters.Value())
    {
        // Load the configuration for the selected SWCluster
        ara::core::Result<std::shared_ptr<void>> configResult{myFlatCfg.load(swClusterToLoad)}; // HEAP_DOCUMENTATION: https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-EcuConfiguration/flatcfg-lib/latest/docs/product_doc/product_doc.html
        if (configResult)
        {
            f_swClBufferList.push_back(configResult.Value());
        }
        else
        {
            LOG_ERROR() << "Loading the configuration failed with error: " << configResult.Error().Message();
        }
    }
    return (f_swClBufferList.size() == listSwClusters.Value().size());
}

size_t CConfigManagerProject::getStmSafeMemoryPoolSize() const
{
    size_t                             result{stm::ecucfg::SAFE_MEMORY_IN_MB_DEFAULT_VALUE};
    std::vector<std::shared_ptr<void>> swClBufferList{};
    std::string                        safeMemoryInMBStr{};
    if (loadStmFlatBuffer(swClBufferList) == false)
    {
        return result;
    }
    for (auto swClBuffer : swClBufferList)
    {
        // Convert the loaded data to a usable flatbuffers-structure
        const auto  stmFB{STMFlatBuffer::GetSTMEcuCfg(swClBuffer.get())};
        const auto* machineList{stmFB->Machine()};
        if (nullptr == machineList)
        {
            return result;
        }

        for (auto machine : *machineList)
        {
            if (nullptr == machine->shortName())
            {
                continue;
            }

            const auto* stmConfigList{machine->stmConfigManagement()};
            if (nullptr == stmConfigList)
            {
                return result;
            }

            for (auto stmConfig : *stmConfigList)
            {
                if (nullptr == stmConfig->shortName())
                {
                    continue;
                }
                if (nullptr != stmConfig->safeMemoryInMB())
                {
                    // coverity[cert_str51_cpp_violation] getValueResult has been checked for null above
                    safeMemoryInMBStr = stmConfig->safeMemoryInMB()->c_str();
                }
            }
        }
    }

    if (!safeMemoryInMBStr.empty())
    {
        size_t            size{};
        std::stringstream ss{safeMemoryInMBStr};
        ss >> size;
        if (ss.eof() && !ss.fail())
        {
            result = size;
        }
    }

    return result;
}

// RULECHECKER_comment(1, 1, check_member_function_missing_static, "Function has been already const", false);
bool CConfigManagerProject::getStmLogLevel(CLogger::LogLevel& logLevel) const
{
    std::vector<std::shared_ptr<void>> swClBufferList{};
    if (loadStmFlatBuffer(swClBufferList) == true)
    {
        for (auto swClBuffer : swClBufferList)
        {
            // Convert the loaded data to a usable flatbuffers-structure
            const auto stmFB{STMFlatBuffer::GetSTMEcuCfg(swClBuffer.get())};
            // stmFB is always valid, because it depends on dynamic_casts of offsets returned by
            // the pointer returned by "load". If this pointer is malformed or "nullptr",
            // the "get" method above crashes
            const auto* dltLogSinkList{stmFB->DltLogSink()};
            if (dltLogSinkList != nullptr)
            {
                for (auto logSink : *dltLogSinkList)
                {
                    logLevel = static_cast<CLogger::LogLevel>(logSink->defaultLogLevel());
                    return true;
                }
            }
        }
    }
    return false;
}

bool CConfigManagerProject::loadDataFromEcuCfg()
{
    static_cast<void>(LOG_DEBUG());
    std::vector<std::shared_ptr<void>> swClBufferList{};

    // RULECHECKER_comment(1, 1, check_stdlib_use_getenv, "analyzed by PWI #31732", false);
    // Value of ECUCFG_ENV_VAR_ROOTFOLDER is set in constructor, it cannot null here.
    // coverity[cert_err33_c_violation]
    // coverity[cert_exp34_c_violation]
    // coverity[dereference]
    LOG_DEBUG() << "Getting configurations from " << getenv("ECUCFG_ENV_VAR_ROOTFOLDER");

    if (loadStmFlatBuffer(swClBufferList) == true) // HEAP_DOCUMENTATION: https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-StateManagement/stm-project-daemon/latest/docs/architecture/Concepts/StateMachine/state_machine_update_session.html
    {
        std::lock_guard<std::mutex> guard{m_ecucfgMutex};
        m_clear_fgList = true;
        for (auto swClBuffer : swClBufferList)
        {
            auto stmFB{STMFlatBuffer::GetSTMEcuCfg(swClBuffer.get())};
            // Parse STM flatbuffer and write into function group data structure
            loadFunctionGroupInfo(stmFB);
            loadStmConfiguration(stmFB);
            loadAliveSupervision(stmFB);
        }
        return true;
    }

    LOG_ERROR() << "No STM configuration was found.";
    return false;
}

void CConfigManagerProject::loadStmConfiguration(const STMFlatBuffer::STMEcuCfg* f_buffer)
{
    static_cast<void>(LOG_DEBUG());
    if (nullptr == f_buffer)
    {
        LOG_ERROR() << "Config is null.";
        return;
    }

    const auto* machineList{f_buffer->Machine()};
    if (nullptr == machineList)
    {
        LOG_ERROR() << "Machine list is null.";
        return;
    }

    for (auto machine : *machineList)
    {
        if (nullptr == machine->shortName())
        {
            LOG_ERROR() << "shortname of Machine is null.";
            continue;
        }

        // coverity[cert_exp34_c_violation]
        // coverity[dereference] machine->shortName() was checked for null above
        m_stmConfiguration.m_shortNameOfMachine = machine->shortName()->c_str();
        const auto* stmConfigList{machine->stmConfigManagement()};
        loadConfigurationList(stmConfigList);
    }
    loadServiceInstanceSpecifiers(f_buffer);
}

void CConfigManagerProject::loadConfigurationList(
    const flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::GenericModuleInstantiation>>* f_configList)
{
    if (nullptr == f_configList)
    {
        LOG_INFO() << "Machine " << m_stmConfiguration.m_shortNameOfMachine
                   << " does not exist in the configuration for STM parameters";
        return;
    }
    for (auto stmConfig : *f_configList)
    {
        if (nullptr == stmConfig->shortName())
        {
            LOG_ERROR() << "shortname of StM module instantiation is null.";
            continue;
        }

        // coverity[cert_exp34_c_violation]
        // coverity[dereference] stmConfig->shortName() was checked for null above
        m_stmConfiguration.m_shortNameOfStmModuleInstantiation = stmConfig->shortName()->c_str();

        if (nullptr != stmConfig->shutdownPreventionTimeout())
        {
            static_cast<void>(m_stmConfiguration.m_parameter.insert(
                {SHUTDOWN_PREVENTION_TIMEOUT_PARAMETER_NAME, stmConfig->shutdownPreventionTimeout()->c_str()}));
        }
        else
        {
            LOG_ERROR() << "Parameter name of shutdownPreventionTimeout is null."; /** \note Log used for BT */
        }
        if (nullptr != stmConfig->afterRunTimer())
        {
            static_cast<void>(m_stmConfiguration.m_parameter.insert(
                {AFTERRUN_TIMER_PARAMETER_NAME, stmConfig->afterRunTimer()->c_str()}));
        }
        else
        {
            LOG_ERROR() << "Parameter name of afterRunTimer is null."; /** \note Log used for BT */
        }
        if (nullptr != stmConfig->fgmResponseTimeoutDuration())
        {
            static_cast<void>(m_stmConfiguration.m_parameter.insert(
                {FGM_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME, stmConfig->fgmResponseTimeoutDuration()->c_str()}));
        }
        else
        {
            LOG_ERROR() << "Parameter name of fgmResponseTimeoutDuration is null."; /** \note Log used for BT */
        }
#ifdef CM_ACTIVATED
        if (nullptr != stmConfig->cmResponseTimeoutDuration())
        {
            static_cast<void>(m_stmConfiguration.m_parameter.insert(
                {CM_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME, stmConfig->cmResponseTimeoutDuration()->c_str()}));
        }
        else
        {
            LOG_ERROR() << "Parameter name of cmResponseTimeoutDuration is null."; /** \note Log used for BT */
        }
#endif
        if (nullptr != stmConfig->ecuresetResponseTimeoutDuration())
        {
            static_cast<void>(
                m_stmConfiguration.m_parameter.insert({ECURESET_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME,
                                                       stmConfig->ecuresetResponseTimeoutDuration()->c_str()}));
        }
        else
        {
            LOG_ERROR() << "Parameter name of ecuresetResponseTimeoutDuration is null."; /** \note Log used for BT */
        }
        if (nullptr != stmConfig->prepareshutdownToShutdownTimeoutDuration())
        {
            static_cast<void>(m_stmConfiguration.m_parameter.insert(
                {PREPARESHUTDOWN_TO_SHUTDOWN_TIMEOUT_DURATION_PARAMETER_NAME,
                 stmConfig->prepareshutdownToShutdownTimeoutDuration()->c_str()}));
        }
        else
        {
            LOG_ERROR()
                << "Parameter name of prepareshutdownToShutdownTimeoutDuration is null."; /** \note Log used for BT */
        }
        if (nullptr != stmConfig->eventLoopTimeout())
        {
            static_cast<void>(m_stmConfiguration.m_parameter.insert(
                {EVENTLOOP_TIMEOUT_PARAMETER_NAME, stmConfig->eventLoopTimeout()->c_str()}));
        }
        else
        {
            LOG_ERROR() << "Parameter name of eventLoopTimeout is null."; /** \note Log used for BT */
        }
        if (nullptr != stmConfig->rejectUpdateFGList())
        {
            static_cast<void>(m_stmConfiguration.m_parameter.insert(
                {REJECT_UPDATE_FG_LIST_PARAMETER_NAME, stmConfig->rejectUpdateFGList()->c_str()}));
        }
        else
        {
            LOG_ERROR() << "Parameter name of rejectUpdateFGList is null."; /** \note Log used for BT */
        }
        if (nullptr != stmConfig->startupTimeout())
        {
            static_cast<void>(m_stmConfiguration.m_parameter.insert(
                {STARTUP_TIMEOUT_PARAMETER_NAME, stmConfig->startupTimeout()->c_str()}));
        }
        else
        {
            LOG_ERROR() << "Parameter name of startupTimeout is null."; /** \note Log used for BT */
        }
        if (nullptr != stmConfig->actionListTimeout())
        {
            static_cast<void>(m_stmConfiguration.m_parameter.insert(
                {ACTION_LIST_TIMEOUT_PARAMETER_NAME, stmConfig->actionListTimeout()->c_str()}));
        }
        else
        {
            LOG_ERROR() << "Parameter name of actionListTimeout is null."; /** \note Log used for QT */
        }
        if (nullptr != stmConfig->safeMemoryInMB())
        {
            static_cast<void>(
                m_stmConfiguration.m_parameter.insert({SAFE_MEMORY_IN_MB, stmConfig->safeMemoryInMB()->c_str()}));
        }
        else
        {
            LOG_ERROR() << "Parameter name of safeMemoryInMB is null."; /** \note Log used for BT */
        }
        loadStateMachines(stmConfig->stmStateMachines());
        loadStateMachineActionItemLists(stmConfig->actionItemLists());
        loadStateMachineNotifications(stmConfig->stateManagementStateNotifications());
    }
}

void CConfigManagerProject::loadStateMachines(
    const flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::StateMachineDefinitions>>* f_buffer)
{
    if (!f_buffer)
    {
        LOG_ERROR() << "StateMachineStateDefinitions config is null.";
        return;
    }

    // Clear the list before reloading the ECUCFG
    m_stmStateMachines.clear();

    for (auto stateMachineDefinition : *f_buffer)
    {
        StateMachineInfo stateMachineInfo{};

        if (!loadStateMachineName(stateMachineInfo, *stateMachineDefinition))
        {
            continue;
        }

        if (!loadStateMachineNames(stateMachineInfo, *stateMachineDefinition))
        {
            continue;
        }

        if (!loadStateMachineServiceInstance(stateMachineInfo, *stateMachineDefinition))
        {
            continue;
        }

        if (!loadStateMachineInitialMode(stateMachineInfo, *stateMachineDefinition))
        {
            continue;
        }

        if (!loadStateMachineFinalMode(stateMachineInfo, *stateMachineDefinition))
        {
            continue;
        }

        if (!loadStateMachineFunctionalityType(stateMachineInfo, *stateMachineDefinition))
        {
            continue;
        }

        if (!loadStateMachinePrepareUpdate(stateMachineInfo, *stateMachineDefinition))
        {
            continue;
        }

        if (!loadStateMachinePrepareRollback(stateMachineInfo, *stateMachineDefinition))
        {
            continue;
        }

        if (!loadStateMachineVerifyUpdate(stateMachineInfo, *stateMachineDefinition))
        {
            continue;
        }

        // RestartState shall not be present in Agents
        loadStateMachineRestartState(stateMachineInfo, *stateMachineDefinition);

        // ContinueUpdate shall not be present in Agents
        loadStateMachineContinueUpdate(stateMachineInfo, *stateMachineDefinition);
        
        // AfterUpdate shall not be present in Agents
        loadStateMachineAfterUpdate(stateMachineInfo, *stateMachineDefinition);

        if (!loadStateMachineLookUpTable(stateMachineInfo, *stateMachineDefinition))
        {
            continue;
        }

        m_stmStateMachines.push_back(stateMachineInfo);
    }
}

bool CConfigManagerProject::loadStateMachineName(StateMachineInfo&                             f_stateMachineInfo,
                                                 const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition)
{
    if (!f_stateMachineDefinition.stateMachineName())
    {
        LOG_ERROR() << "stateMachineName is null.";
        return false;
    }

    f_stateMachineInfo.m_stateMachineName = f_stateMachineDefinition.stateMachineName()->c_str();

    return true;
}

bool CConfigManagerProject::loadStateMachineNames(
    StateMachineInfo& f_stateMachineInfo, const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition)
{
    if (f_stateMachineDefinition.stmStateMachineStateNames())
    {
        auto stateNames{SplitString(f_stateMachineDefinition.stmStateMachineStateNames()->c_str(), '/')};
        std::copy(stateNames.begin(), stateNames.end(),
                  std::back_inserter(f_stateMachineInfo.m_stateMachineStateDefinitions));
        return true;
    }

    LOG_ERROR() << "stmStateMachineStateNames is null.";
    return false;
}

bool CConfigManagerProject::loadStateMachineServiceInstance(
    StateMachineInfo& f_stateMachineInfo, const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition)
{
    if (f_stateMachineDefinition.serviceInstance())
    {
        f_stateMachineInfo.m_serviceInstanceNameReferred = f_stateMachineDefinition.serviceInstance()->c_str();
        return true;
    }
    else
    {
        LOG_DEBUG() << "serviceInstance is null.";
        f_stateMachineInfo.m_serviceInstanceNameReferred = "";
    }
    return false;
}

bool CConfigManagerProject::loadStateMachineInitialMode(
    StateMachineInfo& f_stateMachineInfo, const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition)
{
    if (f_stateMachineDefinition.stmStateMachineInitialMode())
    {
        f_stateMachineInfo.m_stmStateMachineInitialMode =
            f_stateMachineDefinition.stmStateMachineInitialMode()->c_str();
        return true;
    }

    LOG_ERROR() << "stmStateMachineInitialMode is null.";
    return false;
}

bool CConfigManagerProject::loadStateMachineFinalMode(
    StateMachineInfo& f_stateMachineInfo, const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition)
{
    if (f_stateMachineDefinition.stmStateMachineFinalMode())
    {
        f_stateMachineInfo.m_stmStateMachineFinalMode = f_stateMachineDefinition.stmStateMachineFinalMode()->c_str();
        return true;
    }

    LOG_ERROR() << "stmStateMachineFinalMode is null.";
    return false;
}

bool CConfigManagerProject::loadStateMachineFunctionalityType(
    StateMachineInfo& f_stateMachineInfo, const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition)
{
    if (f_stateMachineDefinition.stmStateMachineFunctionalityType())
    {
        f_stateMachineInfo.m_stmStateMachineFunctionality_Type =
            f_stateMachineDefinition.stmStateMachineFunctionalityType()->c_str();
        return true;
    }

    LOG_ERROR() << "stmStateMachineType is null.";
    return false;
}

bool CConfigManagerProject::loadStateMachineLookUpTable(
    StateMachineInfo& f_stateMachineInfo, const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition)
{
    const auto* lookUpTable{f_stateMachineDefinition.lookUpTable()};
    if (!lookUpTable)
    {
        LOG_ERROR() << "lookUpTable is null.";
        return false;
    }

    for (auto lookUpTableItem : *lookUpTable)
    {
        #ifdef __CTC__
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ANNOTATION This branch cannot be covered in tests as flatbuffer cannot be forced to null value.
        #    pragma CTC SKIP
        #endif
        if (!lookUpTableItem)
        {
            LOG_ERROR() << "lookUpTableItem is null.";
            return false;
        }
        #ifdef __CTC__
        /* RULECHECKER_comment(1:0,1:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ENDSKIP
        #endif
        
        TransitionRequestTableItems tableItem{createRequestTableItem(*lookUpTableItem)};
        if (!tableItem.m_stmTriggerEventName.empty() && !tableItem.m_nextState.empty())
        {
            f_stateMachineInfo.m_lookUpTable.push_back(tableItem);
        }
    }
    return true;
}

bool CConfigManagerProject::loadStateMachinePrepareUpdate(
    StateMachineInfo& f_stateMachineInfo, const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition)
{
    if (f_stateMachineDefinition.stmStateMachinePrepareUpdate())
    {
        f_stateMachineInfo.m_stmStateMachinePrepareUpdate =
            f_stateMachineDefinition.stmStateMachinePrepareUpdate()->c_str();
        return true;
    }

    LOG_ERROR() << "stmStateMachinePrepareUpdate is null.";
    return false;
}

bool CConfigManagerProject::loadStateMachinePrepareRollback(
    StateMachineInfo& f_stateMachineInfo, const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition)
{
    if (f_stateMachineDefinition.stmStateMachinePrepareRollback())
    {
        f_stateMachineInfo.m_stmStateMachinePrepareRollback =
            f_stateMachineDefinition.stmStateMachinePrepareRollback()->c_str();
        return true;
    }

    LOG_ERROR() << "stmStateMachinePrepareRollback is null.";
    return false;
}

bool CConfigManagerProject::loadStateMachineVerifyUpdate(
    StateMachineInfo& f_stateMachineInfo, const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition)
{
    if (f_stateMachineDefinition.stmStateMachineVerifyUpdate())
    {
        f_stateMachineInfo.m_stmStateMachineVerifyUpdate =
            f_stateMachineDefinition.stmStateMachineVerifyUpdate()->c_str();
        return true;
    }

    LOG_ERROR() << "stmStateMachineVerifyUpdate is null.";
    return false;
}

void CConfigManagerProject::loadStateMachineRestartState(
    StateMachineInfo& f_stateMachineInfo, const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition)
{
    if (f_stateMachineDefinition.stmStateMachineRestartState())
    {
        f_stateMachineInfo.m_stmStateMachineRestartState =
            f_stateMachineDefinition.stmStateMachineRestartState()->c_str();
    }
}

void CConfigManagerProject::loadStateMachineContinueUpdate(
    StateMachineInfo& f_stateMachineInfo, const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition)
{
    if (f_stateMachineDefinition.stmStateMachineStateContinueUpdate())
    {
        f_stateMachineInfo.m_stmStateMachineContinueUpdate =
            f_stateMachineDefinition.stmStateMachineStateContinueUpdate()->c_str();
    }
}

void CConfigManagerProject::loadStateMachineAfterUpdate(
    StateMachineInfo& f_stateMachineInfo, const STMFlatBuffer::StateMachineDefinitions& f_stateMachineDefinition)
{
    if (f_stateMachineDefinition.stmStateMachineAfterUpdate())
    {
        f_stateMachineInfo.m_stmStateMachineAfterUpdate =
            f_stateMachineDefinition.stmStateMachineAfterUpdate()->c_str();
    }
}

TransitionRequestTableItems
CConfigManagerProject::createRequestTableItem(const STMFlatBuffer::LookupTable& lookUpTableItem) const
{
    TransitionRequestTableItems tableItem{};
    if (lookUpTableItem.stmTriggerEventName())
    {
        tableItem.m_stmTriggerEventName = lookUpTableItem.stmTriggerEventName()->c_str();
    }
    else
    {
        LOG_ERROR() << "stmTriggerEventName is null.";
        return tableItem;
    }

    if (lookUpTableItem.assumedCurrentState())
    {
        tableItem.m_assumedCurrentState = lookUpTableItem.assumedCurrentState()->c_str();
    }
    else
    {
        // current state can be empty when we parse an error lookup table
        LOG_DEBUG() << "assumedCurrentState is empty.";
        tableItem.m_assumedCurrentState = String("");
    }

    if (lookUpTableItem.nextState())
    {
        tableItem.m_nextState = lookUpTableItem.nextState()->c_str();
    }
    else
    {
        LOG_ERROR() << "nextState is null.";
        return tableItem;
    }

    return tableItem;
}

void CConfigManagerProject::loadStateMachineActionItemLists(
    const flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::ActionItemLists>>* f_buffer)
{
    if (!f_buffer)
    {
        LOG_ERROR() << "ActionItemLists config is null.";
        return;
    }

    // Clear the list before reloading the ECUCFG
    m_stmStateMachinesActionItemLists.clear();

    for (auto actionItemList : *f_buffer)
    {
        StateMachineActionItemList stmActionItemList{};
        if (actionItemList->actionListName())
        {
            stmActionItemList.m_actionListName = actionItemList->actionListName()->c_str();
        }
        else
        {
            LOG_ERROR() << "actionListName is null.";
            continue;
        }

        if (actionItemList->affectedState())
        {
            stmActionItemList.m_affectedState = actionItemList->affectedState()->c_str();
        }
        else
        {
            LOG_ERROR() << "affectedState is null.";
            continue;
        }

        const auto* modeDeclarationGroupReferences{actionItemList->modeDeclarationGroupReferences()};
        if (!modeDeclarationGroupReferences)
        {
            LOG_ERROR() << "modeDeclarationGroupReferences is null.";
            continue;
        }

        for (auto reference : *modeDeclarationGroupReferences)
        {
            if (reference->modeDeclarationGroupReference())
            {
                stmActionItemList.m_modeDeclarationGroupReferences.push_back(
                    reference->modeDeclarationGroupReference()->c_str());
            }
            else
            {
                LOG_ERROR() << "modeDeclarationGroupReference is null.";
                continue;
            }
        }

        if (actionItemList->currentActionListTimeout())
        {
            stmActionItemList.m_currentActionListTimeout = actionItemList->currentActionListTimeout()->c_str();
        }

        m_stmStateMachinesActionItemLists.push_back(stmActionItemList);
    }
}

void CConfigManagerProject::loadStateMachineNotifications(
    const flatbuffers::Vector<flatbuffers::Offset<STMFlatBuffer::StateManagementStateNotification>>* f_buffer)
{
    if (!f_buffer)
    {
        LOG_WARN() << "stateManagementStateNotification config is empty.";
        return;
    }

    // Clear the list before reloading the ECUCFG
    m_stmStateMachinesNotifications.clear();

    for (auto notificationList : *f_buffer)
    {
        StateMachineNotification stmNotificationList{};

        if (notificationList->serviceInstance())
        {
            stmNotificationList.m_serviceInstanceNameReferred = notificationList->serviceInstance()->c_str();
        }
        else
        {
            LOG_ERROR() << "Notification serviceInstance is null.";
            continue;
        }

        if (notificationList->stateMachineName())
        {
            stmNotificationList.m_stateMachineName = notificationList->stateMachineName()->c_str();
        }
        else
        {
            LOG_ERROR() << "Notification stateMachineName is null.";
            continue;
        }

        m_stmStateMachinesNotifications.push_back(stmNotificationList);
    }
}

void CConfigManagerProject::loadServiceInstanceSpecifiers(const STMFlatBuffer::STMEcuCfg* f_buffer)
{
    if (nullptr == f_buffer)
    {
        LOG_ERROR() << "Config is null.";
        return;
    }

    const auto* ServiceInstanceSpecifierList{f_buffer->instanceSpecifiers()};

    if (!ServiceInstanceSpecifierList)
    {
        LOG_ERROR() << "InstanceSpecifier config is null.";
        return;
    }

    // Clear the list before reloading the ECUCFG
    m_stmStateMachineServiceInstanceSpecifiers.clear();

    for (auto instanceSpecifier : *ServiceInstanceSpecifierList)
    {
        ServiceInstanceSpecifier stmServiceInstanceSpecifiers{};
        if (instanceSpecifier->ruleContextKey() && instanceSpecifier->name())
        {
            stmServiceInstanceSpecifiers.m_specifier_path = instanceSpecifier->name()->c_str();
            stmServiceInstanceSpecifiers.m_serviceId      = instanceSpecifier->serviceId();
            stmServiceInstanceSpecifiers.m_ruleContextKey = instanceSpecifier->ruleContextKey()->c_str();
            for (const auto& stateMachine : m_stmStateMachines)
            {
                if (stateMachine.m_serviceInstanceNameReferred == stmServiceInstanceSpecifiers.m_ruleContextKey)
                {
                    stmServiceInstanceSpecifiers.m_mappedStateMachine = stateMachine.m_stateMachineName;
                    break;
                }
            }

            for (auto& notification : m_stmStateMachinesNotifications)
            {
                if (notification.m_serviceInstanceNameReferred == stmServiceInstanceSpecifiers.m_ruleContextKey)
                {
                    notification.m_specifier_path = instanceSpecifier->name()->c_str();
                    notification.m_serviceId      = instanceSpecifier->serviceId();
                    break;
                }
            }
        }
        else
        {
            LOG_ERROR() << "ruleContextKey or name is null.";
            continue;
        }

        // Push item into m_stmStateMachineServiceInstanceSpecifiers only if we found a state machine name mapped to the
        // service instance specifier
        if (!stmServiceInstanceSpecifiers.m_mappedStateMachine.empty())
        {
            LOG_DEBUG() << "State machine name: " << stmServiceInstanceSpecifiers.m_mappedStateMachine
                        << " is mapped to service instance ID: " << static_cast<unsigned>(stmServiceInstanceSpecifiers.m_serviceId);
            m_stmStateMachineServiceInstanceSpecifiers.push_back(stmServiceInstanceSpecifiers);
        }
    }
}

void CConfigManagerProject::loadFGListInfo(const STMFlatBuffer::STMEcuCfg* f_buffer)
{
    if (nullptr == f_buffer)
    {
        LOG_ERROR() << "Config is null.";
        return;
    }

    // Function group list
    const auto* fgList{f_buffer->FunctionGroup()};
    if (nullptr == fgList)
    {
        return;
    }

    for (auto fg : *fgList)
    {
        const auto* shortName{fg->shortName()};
        if (nullptr == shortName)
        {
            LOG_ERROR() << "shortName of function group configuration is null.";
            continue;
        }

        FunctionGroupInfo fgInfo{};
        fgInfo.m_fgName = shortName->c_str();
        LOG_VERBOSE() << "Found in ECU config Function Group: " << quote(fgInfo.m_fgName);

        const auto* arPath{fg->stateMachine_ARPath()};
        if (nullptr == arPath)
        {
            LOG_ERROR() << "stateMachine_ARPath of function group configuration is null.";
            continue;
        }
        fgInfo.m_fgARPath = String(arPath->c_str());

        const auto* fgStates{fg->state()};

        fgInfo.m_hasTriggerInOutInterface = (0U != fg->vrte_FGStateInterfaceAvailable());

        if (nullptr != fgStates)
        {
            // Get function group state in ECUCFG
            for (auto fgState : *fgStates)
            {
                const auto* ruleContextKey{fgState->ruleContextKey()};
                if (nullptr == ruleContextKey)
                {
                    LOG_ERROR() << "ruleContextKey of function group state is null.";
                    continue;
                }
                String state{ruleContextKey->c_str()};
                fgInfo.m_fgStateList.push_back(state);

                LOG_VERBOSE() << "ECU config Function Group: " << quote(fgInfo.m_fgName) << ", state: " << quote(state);
            }
        }
        else
        {
            LOG_ERROR() << "fgStates pointer is null.";
        }

        // ISSUE: There is no way to get function group initial state from ecucfg/flatbuffer
        // WORKAROUND:
        // When FG name is MachineFG, set initial state to "Startup"
        // When FG name is other than MachineFG, set initial state to "Off"
        // TODO: Need to clarify with DATA team about this problem
        if ("MachineFG" == fgInfo.m_fgName)
        {
            fgInfo.m_fgInitState = "Startup";
        }
        else
        {
            fgInfo.m_fgInitState = "Off";
        }

        LOG_VERBOSE() << "ECU config Function Group: " << quote(fgInfo.m_fgName)
                      << ", init state: " << quote(fgInfo.m_fgInitState);

        // Clear the list before reloading the ECUCFG
        // Only clear if at least 1 fgInfo loaded successfully.
        if (m_clear_fgList)
        {
            m_fgDataInfoList.clear();
            m_clear_fgList = false;
        }
        m_fgDataInfoList.push_back(fgInfo);
    }
}

void CConfigManagerProject::loadMachineInfo(const STMFlatBuffer::STMEcuCfg* f_buffer) const
{
    if (nullptr == f_buffer)
    {
        LOG_ERROR() << "Config is null.";
        return;
    }

    // take ADMIN_DATA information
    const auto* machines{f_buffer->Machine()};
    if (nullptr == machines)
    {
        return;
    }

    for (const auto& machine : *machines)
    {
        // machine is always not "nullptr" because it depends on dynamic_cast of offset based on "machines"
        const auto* networkManagement{machine->networkManagement()};
        if (nullptr == networkManagement)
        {
            LOG_ERROR() << "networkManagement pointer is null!";
            continue;
        }
        for (const auto& nmInstantiation : *networkManagement)
        {
            // nmInstantiation is always not "nullptr" because it depends on dynamic_cast of offset based on
            // "networkManagement"
            const auto* aData{nmInstantiation->aData()};
            if (!aData)
            {
                LOG_ERROR() << "aData pointer is null!";
                continue;
            }
            for (const STMFlatBuffer::AdminDataStorage* const adminData : *aData)
            {
                processAdminData(*adminData);
            }
        }
    }
}

void CConfigManagerProject::processAdminData(const STMFlatBuffer::AdminDataStorage& adminData) const
{
    // adminData is always not "nullptr" because it depends on dynamic_cast of offset based on "aData"
    // #52378: auto type requires assignment, otherwise we get an initializer list
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE]
    const auto* nmMappingElement{adminData.nmMappingElement()};
    if (nullptr == nmMappingElement)
    {
        LOG_ERROR() << "nmMappingElement pointer is null!";
        return;
    }

    for (const auto& nmItem : *nmMappingElement)
    {
        auto networkTypeGid{nmItem->mappingTypeGid()};
        auto networkHandlePath{nmItem->mappingElementGid()};
        if (nullptr == networkTypeGid || nullptr == networkHandlePath)
        {
            LOG_ERROR() << "networkTypeGid or networkHandle pointer is null.";
            continue;
        }

        auto networkHandlePathSplit{SplitString(networkHandlePath->c_str(), '/')};
        if (networkHandlePathSplit.size() <= 0U)
        {
            LOG_ERROR() << "Invalid networkHandlePath";
            continue;
        }

        String networkHandle{networkHandlePathSplit.back()};
        if (String(networkTypeGid->c_str()) == INSTANCETONMHANDLEMAP)
        {
            m_configStorage->addNetworkHandleToInstanceIdMapping(networkHandle, nmItem->instanceId());
        }
        else if (String(networkTypeGid->c_str()) == NMHANDLETOSTATEMACHINEMAP)
        {
            m_configStorage->addNetworkHandleToStateMachineMapping(networkHandle,
                                                                   String(nmItem->stateMachineName()->c_str()));
        }
    }
}

void CConfigManagerProject::loadFunctionGroupInfo(const STMFlatBuffer::STMEcuCfg* f_buffer)
{
    if (nullptr == f_buffer)
    {
        LOG_ERROR() << "Config is null.";
        return;
    }

    LOG_VERBOSE() << "Version of the config: " << f_buffer->versionMajor() << "." << f_buffer->versionMinor();

    loadFGListInfo(f_buffer);
    loadMachineInfo(f_buffer);
}

void CConfigManagerProject::loadAliveSupervision(const STMFlatBuffer::STMEcuCfg* f_buffer)
{
    if (nullptr != f_buffer)
    {
        const auto* aliveSupervisions{f_buffer->AliveSupervision()};

        // Check if configuration for alive supervision exists.
        if ((nullptr != aliveSupervisions) && (aliveSupervisions->size() > 0U))
        {
            // Configuration for alive supervision exists. Read config items.
            m_aliveReferenceCycle = std::chrono::milliseconds(aliveSupervisions->begin()->aliveReferenceCycle());
            LOG_INFO() << "Alive-Reference-Cycle = " << m_aliveReferenceCycle.count() << " ms (configured)";

            m_expectedAliveIndications = aliveSupervisions->begin()->expectedAliveIndications();
            LOG_INFO() << "Expected-Alive-Indications = " << m_expectedAliveIndications << " (configured)";
        }
        else
        {
            // Configuration for alive supervision doesn't exist. Print value of hard coded default setting.
            LOG_INFO() << "Alive-Reference-Cycle = " << m_aliveReferenceCycle.count() << " ms (default)";
            LOG_INFO() << "Expected-Alive-Indications = " << m_expectedAliveIndications << " (default)";
        }
    }
}

std::chrono::milliseconds CConfigManagerProject::getDuration(const String&             f_parameter,
                                                             std::chrono::milliseconds f_defaultValue) const
{

    std::chrono::milliseconds ret{f_defaultValue};

    String durationStr{};
    if (getStmConfigParameter(durationStr, f_parameter, ecucfg::SHORTNAME_MACHINE,
                              ecucfg::SHORTNAME_STM_MODULE_INSTANTIATION))
    {
        uint32_t durationInt{};
        if (ToUint32(durationStr, durationInt))
        {
            LOG_DEBUG() << "Loading " << quote(f_parameter) << " from the configuration (" << durationInt << "s)";
            ret = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::seconds(durationInt));
        }
        else
        {
            LOG_ERROR() << "Converting " << quote(f_parameter) << " value (" << quote(durationStr)
                        << ") to uint32_t failed. Using default value (" << f_defaultValue.count() << "ms)";
        }
    }
    else
    {
        LOG_DEBUG() << quote(f_parameter) << " value not available from ecu cfg. Using default value ("
                    << f_defaultValue.count() << "ms)";
    }

    return ret;
}

const Vector<FunctionGroupInfo> CConfigManagerProject::getFGDataInfoList() const
{
    std::lock_guard<std::mutex> guard{m_ecucfgMutex};
    return m_fgDataInfoList;
}

const Vector<StateMachineInfo> CConfigManagerProject::getStateMachineInfoList() const
{
    std::lock_guard<std::mutex> guard{m_ecucfgMutex};

    return m_stmStateMachines;
}

const Vector<StateMachineActionItemList> CConfigManagerProject::getStateMachineActionItemList() const
{
    std::lock_guard<std::mutex> guard{m_ecucfgMutex};

    return m_stmStateMachinesActionItemLists;
}

bool CConfigManagerProject::getFGDataInfo(FunctionGroupInfo& f_fgInfo, const String& f_fgname) const
{
    bool                        result{false};
    std::lock_guard<std::mutex> guard{m_ecucfgMutex};
    for (auto& it : m_fgDataInfoList)
    {
        if (it.m_fgName == f_fgname)
        {
            f_fgInfo = it;
            result   = true;
            break;
        }
    }

    return result;
}

// RULECHECKER_comment(1, 4, check_max_parameters, "refactored with PWI #34512", false);
bool CConfigManagerProject::getStmConfigParameter(String&       f_parameterValue,
                                                  const String& f_parameterName,
                                                  const String& f_shortNameOfMachine,
                                                  const String& f_shortNameOfStmModuleInstantiation) const
{
    std::lock_guard<std::mutex> guard{m_ecucfgMutex};
    bool                        result{false};
    if ((f_shortNameOfMachine == m_stmConfiguration.m_shortNameOfMachine) &&
        (f_shortNameOfStmModuleInstantiation == m_stmConfiguration.m_shortNameOfStmModuleInstantiation))
    {
        auto it{m_stmConfiguration.m_parameter.find(f_parameterName)};
        if (it != m_stmConfiguration.m_parameter.end())
        {
            LOG_DEBUG() << "Loading " << quote(f_parameterName) << " from the configuration";  // for BT
            f_parameterValue = it->second;
            result           = true;
        }
        else
        {
            LOG_WARN() << quote(f_parameterName) << " value not available from ecu cfg";  // for BT
        }
    }
    else
    {
        LOG_WARN() << "Invalid Machine or StmModuleInstantiation name while reading "
                   << quote(f_parameterName);  // for BT
    }
    return result;
}

void CConfigManagerProject::showFGDataInfoList()
{
    std::lock_guard<std::mutex> guard{m_ecucfgMutex};

    static_cast<void>(LOG_DEBUG());
    LOG_DEBUG() << "Number of Function Groups in ECU config: " << m_fgDataInfoList.size();

    for (auto it{m_fgDataInfoList.begin()}; it != m_fgDataInfoList.end(); it++)
    {
        LOG_DEBUG() << "FG name: " << it->m_fgName;
        LOG_DEBUG() << "FG Path: " << it->m_fgARPath;

        String fgStateListString{};

        for (size_t fgStateIndex{0U}; fgStateIndex < (it->m_fgStateList).size(); fgStateIndex++)
        {
            if (fgStateIndex != (it->m_fgStateList.size() - 1U))
            {
                fgStateListString += (it->m_fgStateList)[fgStateIndex] + ", ";
            }
            else
            {
                fgStateListString += (it->m_fgStateList)[fgStateIndex];
            }
        }

        LOG_DEBUG() << "FG state list of " << it->m_fgName << ": " << fgStateListString;
    }
}

void CConfigManagerProject::showStateMachineInfo()
{
    LOG_DEBUG() << "Number of state machines: " << m_stmStateMachines.size();
    LOG_DEBUG() << "Number of action item lists: " << m_stmStateMachinesActionItemLists.size();

    for (const auto& sm : m_stmStateMachines)
    {
        LOG_DEBUG() << "StateMachine (name: " << sm.m_stateMachineName
                    << ", service Instance mapped: " << sm.m_serviceInstanceNameReferred
                    << ", lookup-table size: " << sm.m_lookUpTable.size()
                    << ", state-definition count: " << sm.m_stateMachineStateDefinitions.size()
                    << ", initial mode: " << sm.m_stmStateMachineInitialMode
                    << ", final mode: " << sm.m_stmStateMachineFinalMode
                    << ", type: " << sm.m_stmStateMachineFunctionality_Type
                    << ", prepare-update: " << sm.m_stmStateMachinePrepareUpdate
                    << ", prepare-rollback: " << sm.m_stmStateMachinePrepareRollback << ")";
    }

    for (const auto& item : m_stmStateMachinesActionItemLists)
    {
        LOG_DEBUG() << "ActionItem: (" << item.m_actionListName << ", state: " << item.m_affectedState
                    << ", num references: " << item.m_modeDeclarationGroupReferences.size() << ")";
    }

    for (const auto& item : m_stmStateMachinesNotifications)
    {
        LOG_DEBUG() << item.m_stateMachineName << " state machine is mapped to triggerOut instanceID "
                    << item.m_serviceId;
    }

    for (const auto& item : m_stmStateMachineServiceInstanceSpecifiers)
    {
        LOG_DEBUG() << "Service Instance Specifier: (" << item.m_ruleContextKey
                    << ", service instance id: " << static_cast<unsigned>(item.m_serviceId) << ", mapped SM: " << item.m_mappedStateMachine
                    << ")";
    }
}

bool CConfigManagerProject::reloadEcuCfg()
{
    // Call method loadDataFromEcuCfg() to reload ECUCFG
    bool returnValue{false};
    returnValue = loadDataFromEcuCfg();

    if (returnValue)
    {
        LOG_DEBUG() << "Reload data from ECUCFG successfully. List of FG after reloading:";

        showFGDataInfoList();
        showStateMachineInfo();
    }
    else
    {
        LOG_ERROR() << "Reload data from ECUCFG failed";
    }

    return returnValue;
}

std::shared_ptr<CNMConfig> CConfigManagerProject::getNmConfig() const
{
    return m_configStorage;
}

const Vector<ServiceInstanceSpecifier> CConfigManagerProject::getStateMachineServiceInstanceSpecifiers() const
{
    return m_stmStateMachineServiceInstanceSpecifiers;
}

const Vector<StateMachineNotification> CConfigManagerProject::getStateMachineNotifications() const
{
    return m_stmStateMachinesNotifications;
}

std::chrono::milliseconds CConfigManagerProject::getAliveReferenceCycle() const
{
    return m_aliveReferenceCycle;
}

uint32_t CConfigManagerProject::getExpectedAliveIndications() const
{
    return m_expectedAliveIndications;
}

}  // namespace ecucfg
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
