//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      src/bosch/vrte/stm/ecucfg/configmanagerproject.cpp
/// @brief     Config Manager Project implementation file
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT CFG

#include "bosch/vrte/stm/ecucfg/configmanagerproject.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

// One or more headers for the configuration
#include "stm_flatcfg_generated.h"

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
}

bool CConfigManagerProject::loadDataFromEcuCfg()
{
    static_cast<void>(LOG_DEBUG());
    bool    retValue           = false;
    uint8_t cntLoadSwclSuccess = 0;

    // Set environment variable that contains the path to the configuration files
    // This might be done by ExM
    // It is assumed that either the ENV-VAR is already set,
    // or that the files are located where install puts them
    if (!getenv("ECUCFG_ENV_VAR_ROOTFOLDER"))
    {
        static_cast<void>(setenv("ECUCFG_ENV_VAR_ROOTFOLDER", "/opt/vrte/stm-project/etc/ecu-cfg", 1));
    }
    LOG_DEBUG() << "Getting configurations from " << getenv("ECUCFG_ENV_VAR_ROOTFOLDER");

    // Create a flatcfg for the function cluster stm
    flatcfg::FlatCfg myFlatCfg(flatbuffers::vrte::STM{});

    // Get the list of SWClusters that are available for the function cluster
    ara::core::Result<ara::core::Vector<ara::core::String>> listSwClusters = myFlatCfg.getSwClusterList();

    // Check that the operation was successful
    if (listSwClusters)
    {
        // Check that there is at least one SWCluster available
        if (false == listSwClusters.Value().empty())
        {
            // Load all SWClusters from configuration
            for (auto& swClusterToLoad : listSwClusters.Value())
            {
                // Load the configuration for the selected SWCluster
                ara::core::Result<std::shared_ptr<void>> configResult = myFlatCfg.load(swClusterToLoad);

                // Check that the loading was successful
                if (configResult)
                {
                    // Convert the loaded data to a usable flatbuffers-structure
                    const STMFlatBuffer::STMEcuCfg* stmFB = STMFlatBuffer::GetSTMEcuCfg(configResult.Value().get());

                    // Parse STM flatbuffer and write into function group data structure
                    loadFunctionGroupInfo(stmFB);
                    loadStmConfiguration(stmFB);
                    loadAliveSupervision(stmFB);
                    cntLoadSwclSuccess++;
                }
                else
                {
                    LOG_ERROR() << "Loading the configuration failed with error: " << configResult.Error().Message();
                }
            }
            retValue = (cntLoadSwclSuccess == listSwClusters.Value().size());
        }
        else
        {
            LOG_ERROR() << "No SW Cluster found - aborting";
        }
    }
    else
    {
        LOG_ERROR() << "Getting the list of SW Clusters failed with error: " << listSwClusters.Error().Message();
    }

    return retValue;
}

void CConfigManagerProject::loadStmConfiguration(const STMFlatBuffer::STMEcuCfg* f_buffer)
{
    static_cast<void>(LOG_DEBUG());
    if (nullptr == f_buffer)
    {
        LOG_ERROR() << "Config is null.";
        return;
    }

    std::lock_guard<std::mutex> guard(m_ecucfgMutex);
    const auto*                 machineList = f_buffer->Machine();
    if (!machineList)
    {
        LOG_ERROR() << "Machine list is null.";
        return;
    }

    for (auto machine : *machineList)
    {
        if (!machine->shortName())
        {
            LOG_ERROR() << "shortname of Machine is null.";
            continue;
        }

        m_stmConfiguration.m_shortNameOfMachine = std::string(machine->shortName()->c_str());
        const auto* stmConfigList               = machine->stmConfigManagement();
        if (!stmConfigList)
        {
            LOG_INFO() << "Machine " << m_stmConfiguration.m_shortNameOfMachine
                       << " is no existing the configuration for STM parameters";
            continue;
        }

        for (auto stmConfig : *stmConfigList)
        {
            if (!stmConfig->shortName())
            {
                LOG_ERROR() << "shortname of StM module instantiation is null.";
                continue;
            }
            m_stmConfiguration.m_shortNameOfStmModuleInstantiation = std::string(stmConfig->shortName()->c_str());

            if (stmConfig->shutdownPreventionTimeout() != nullptr)
            {
                static_cast<void>(m_stmConfiguration.m_parameter.insert(
                    {SHUTDOWN_PREVENTION_TIMEOUT_PARAMETER_NAME,
                     std::string(stmConfig->shutdownPreventionTimeout()->c_str())}));
            }
            else
            {
                LOG_ERROR() << "Parameter name of shutdownPreventionTimeout is null.";
            }
            if (stmConfig->afterRunTimer() != nullptr)
            {
                static_cast<void>(m_stmConfiguration.m_parameter.insert(
                    {AFTERRUN_TIMER_PARAMETER_NAME, std::string(stmConfig->afterRunTimer()->c_str())}));
            }
            else
            {
                LOG_ERROR() << "Parameter name of afterRunTimer is null.";
            }
            if (stmConfig->fgmResponseTimeoutDuration() != nullptr)
            {
                static_cast<void>(m_stmConfiguration.m_parameter.insert(
                    {FGM_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME,
                     std::string(stmConfig->fgmResponseTimeoutDuration()->c_str())}));
            }
            else
            {
                LOG_ERROR() << "Parameter name of fgmResponseTimeoutDuration is null.";
            }
            if (stmConfig->cmResponseTimeoutDuration() != nullptr)
            {
                static_cast<void>(m_stmConfiguration.m_parameter.insert(
                    {CM_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME,
                     std::string(stmConfig->cmResponseTimeoutDuration()->c_str())}));
            }
            else
            {
                LOG_ERROR() << "Parameter name of cmResponseTimeoutDuration is null.";
            }
            if (stmConfig->ecuresetResponseTimeoutDuration() != nullptr)
            {
                static_cast<void>(m_stmConfiguration.m_parameter.insert(
                    {ECURESET_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME,
                     std::string(stmConfig->ecuresetResponseTimeoutDuration()->c_str())}));
            }
            else
            {
                LOG_ERROR() << "Parameter name of ecuresetResponseTimeoutDuration is null.";
            }
            if (stmConfig->prepareshutdownToShutdownTimeoutDuration() != nullptr)
            {
                static_cast<void>(m_stmConfiguration.m_parameter.insert(
                    {PREPARESHUTDOWN_TO_SHUTDOWN_TIMEOUT_DURATION_PARAMETER_NAME,
                     std::string(stmConfig->prepareshutdownToShutdownTimeoutDuration()->c_str())}));
            }
            else
            {
                LOG_ERROR() << "Parameter name of prepareshutdownToShutdownTimeoutDuration is null.";
            }
            if (stmConfig->updateRequestBaseResponseTimeout())
            {
                static_cast<void>(m_stmConfiguration.m_parameter.insert(
                    {UPDATE_REQUEST_BASE_RESPONSE_TIMEOUT_PARAMETER_NAME,
                     std::string(stmConfig->updateRequestBaseResponseTimeout()->c_str())}));
            }
            else
            {
                LOG_ERROR() << "Parameter name of updateRequestBaseResponseTimeout is null.";
            }
            if (stmConfig->eventLoopTimeout())
            {
                static_cast<void>(m_stmConfiguration.m_parameter.insert(
                    {EVENTLOOP_TIMEOUT_PARAMETER_NAME, std::string(stmConfig->eventLoopTimeout()->c_str())}));
            }
            else
            {
                LOG_ERROR() << "Parameter name of eventLoopTimeout is null.";
            }
            if (stmConfig->rejectUpdateFGList() != nullptr)
            {
                static_cast<void>(m_stmConfiguration.m_parameter.insert(
                    {REJECT_UPDATE_FG_LIST_PARAMETER_NAME, std::string(stmConfig->rejectUpdateFGList()->c_str())}));
            }
            else
            {
                LOG_ERROR() << "Parameter name of rejectUpdateFGList is null.";
            }
        }
    }
}

void CConfigManagerProject::loadFGListInfo(const STMFlatBuffer::STMEcuCfg* f_buffer)
{
    if (!f_buffer)
    {
        LOG_ERROR() << "Config is null.";
        return;
    }

    // Function group list
    const auto* fgList = f_buffer->FunctionGroup();
    if (!fgList)
    {
        return;
    }

    for (auto fg : *fgList)
    {
        const auto* shortName = fg->shortName();
        if (!shortName)
        {
            LOG_ERROR() << "shortName of function group configuration is null.";
            continue;
        }

        FunctionGroupInfo fgInfo;
        fgInfo.m_fgName = std::string(shortName->c_str());
        LOG_VERBOSE() << "Found in ECU config Function Group: " << quote(fgInfo.m_fgName);

        const auto* fgStates = fg->state();

        fgInfo.m_hasTriggerInOutInterface = (0U != fg->vrte_FGStateInterfaceAvailable());

        const auto* recoveryActions = fg->recoveryActions();
        if (!recoveryActions)
        {
            LOG_ERROR() << "recoveryActions of function group configuration is null.";
            continue;
        }
        parseRecoveryActions(std::string(recoveryActions->c_str()), fgInfo);

        if (fgStates != nullptr)
        {
            // Get function group state in ECUCFG
            for (auto fgState : *fgStates)
            {
                const auto* ruleContextKey = fgState->ruleContextKey();
                if (!ruleContextKey)
                {
                    LOG_ERROR() << "ruleContextKey of function group state is null.";
                    continue;
                }
                auto state = std::string(ruleContextKey->c_str());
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

        m_fgDataInfoList.push_back(fgInfo);
    }
}

void CConfigManagerProject::loadNmHanlderToFGInfo(const STMFlatBuffer::STMEcuCfg* f_buffer)
{
    if (!f_buffer)
    {
        LOG_ERROR() << "Config is null.";
        return;
    }

    // take data from NmHandleToFunctionGroupStateMapping element
    const auto* nmHandlerToFg = f_buffer->NmHandlerToFG();
    if (!nmHandlerToFg)
    {
        return;
    }
    for (const auto& mappingFgToNmHandler : *nmHandlerToFg)
    {
        if (!mappingFgToNmHandler)
        {
            LOG_ERROR() << "nmHandle pointer is null!";
            continue;
        }
        auto networkHandlePath = mappingFgToNmHandler->nmHandle();
        if (!networkHandlePath)
        {
            LOG_ERROR() << "networkHandlePath of function group mapping is null.";
            continue;
        }
        std::vector<std::string> networkHandlePathSplit = SplitString(std::string(networkHandlePath->c_str()), '/');

        const auto* fgSet = mappingFgToNmHandler->fgSet();
        if (!fgSet)
        {
            LOG_ERROR() << "fgSet of function group mapping is null.";
            continue;
        }

        for (const auto& fgMapping : *fgSet)
        {
            if (!fgMapping)
            {
                LOG_ERROR() << "targetModeDeclaration pointer is null!";
                continue;
            }

            auto functionGroupPath = fgMapping->targetModeDeclaration();
            if (!functionGroupPath)
            {
                LOG_ERROR() << "networkHandlePath of function group mapping is null.";
                continue;
            }
            std::vector<std::string> functionGroupPathSplit = SplitString(std::string(functionGroupPath->c_str()), '/');

            if (functionGroupPathSplit.size() > 1U && networkHandlePathSplit.size() > 0U)
            {
                auto functionGroup = functionGroupPathSplit[functionGroupPathSplit.size() - 2] +
                                     FUNCTION_GROUP_STATE_ADD_DELIMITER + functionGroupPathSplit.back();
                auto networkHandle = networkHandlePathSplit.back();
                m_configStorage->addNetworkHandleToFunctionGroupStateMapping(networkHandle, functionGroup);
            }
            else
            {
                LOG_ERROR() << "FunctionGroup or network handle path vectors are empty! (function group "
                               "path: "
                            << quote(std::string(functionGroupPath->c_str()))
                            << ", network handle path: " << quote(std::string(networkHandlePath->c_str())) << ")";
            }
        }
    }
}

void CConfigManagerProject::loadMachineInfo(const STMFlatBuffer::STMEcuCfg* f_buffer)
{
    if (!f_buffer)
    {
        LOG_ERROR() << "Config is null.";
        return;
    }

    // take ADMIN_DATA information
    const auto* machines = f_buffer->Machine();
    if (!machines)
    {
        return;
    }

    for (const auto& machine : *machines)
    {
        if (!machine)
        {
            LOG_ERROR() << "Machine pointer is null!";
            continue;
        }
        const auto* networkManagement = machine->networkManagement();
        if (!networkManagement)
        {
            LOG_ERROR() << "networkManagement pointer is null!";
            continue;
        }
        for (const auto& nmInstantiation : *networkManagement)
        {
            if (!nmInstantiation)
            {
                LOG_ERROR() << "nmInstantiation pointer is null!";
                continue;
            }
            const auto* aData = nmInstantiation->aData();
            if (!aData)
            {
                LOG_ERROR() << "aData pointer is null!";
                continue;
            }
            for (const auto& adminData : *aData)
            {
                if (!adminData)
                {
                    LOG_ERROR() << "adminData pointer is null!";
                    continue;
                }

                auto networkHandlePath = adminData->mappingElementGid();
                if (!networkHandlePath)
                {
                    LOG_ERROR() << "networkHandle pointer is null.";
                    continue;
                }
                std::vector<std::string> networkHandlePathSplit =
                    SplitString(std::string(networkHandlePath->c_str()), '/');
                if (networkHandlePathSplit.size() > 0U)
                {
                    auto networkHandle = networkHandlePathSplit.back();
                    m_configStorage->addNetworkHandleToInstanceIdMapping(networkHandle, adminData->instanceId());
                }
            }
        }
    }
}

void CConfigManagerProject::loadFunctionGroupInfo(const STMFlatBuffer::STMEcuCfg* f_buffer)
{
    if (!f_buffer)
    {
        LOG_ERROR() << "Config is null.";
        return;
    }

    std::lock_guard<std::mutex> guard(m_ecucfgMutex);

    LOG_VERBOSE() << "Version of the config: " << f_buffer->versionMajor() << "." << f_buffer->versionMinor();

    loadFGListInfo(f_buffer);
    loadNmHanlderToFGInfo(f_buffer);
    loadMachineInfo(f_buffer);
}

void CConfigManagerProject::parseRecoveryActions(std::string f_configActions, FunctionGroupInfo& f_fgInfo)
{
    // Parse recovery actions from configuration in format "error_code1,action1;error_code2,action2"
    auto recoveryActions = SplitString(f_configActions, SEMICOLON_DELIMITER);

    for (auto recoveryAction : recoveryActions)
    {
        auto errToAction = SplitString(recoveryAction, COMMA_DELIMITER);
        if (2U == errToAction.size())
        {
            uint32_t errorCode;
            if (ToUint32(errToAction[0], errorCode))
            {
                f_fgInfo.m_fgRecoveryActions[errorCode] = errToAction[1];
            }
        }
    }
}

void CConfigManagerProject::loadAliveSupervision(const STMFlatBuffer::STMEcuCfg* f_buffer)
{
    if (f_buffer != nullptr)
    {
        std::lock_guard<std::mutex> guard(m_ecucfgMutex);

        const auto* aliveSupervisions = f_buffer->AliveSupervision();

        // Check if configuration for alive supervision exists.
        if ((aliveSupervisions) && (aliveSupervisions->size() > 0))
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

std::chrono::milliseconds CConfigManagerProject::getDuration(const std::string&        f_parameter,
                                                             std::chrono::milliseconds f_default) const
{
    auto ret = f_default;

    std::string durationStr;
    if (getStmConfigParameter(durationStr, f_parameter, ecucfg::SHORTNAME_MACHINE,
                              ecucfg::SHORTNAME_STM_MODULE_INSTANTIATION))
    {
        uint32_t durationInt;
        if (ToUint32(durationStr, durationInt))
        {
            LOG_DEBUG() << "Loading " << quote(f_parameter) << " from the configuration (" << durationInt << "s)";
            ret = std::chrono::seconds(static_cast<int64_t>(durationInt));
        }
        else
        {
            LOG_ERROR() << "Converting " << quote(f_parameter) << " value (" << quote(durationStr)
                        << ") to uint32_t failed. Using default value (" << f_default.count() << "ms)";
        }
    }
    else
    {
        LOG_DEBUG() << quote(f_parameter) << " value not available from ecu cfg. Using default value ("
                    << f_default.count() << "ms)";
    }

    return ret;
}

const std::vector<FunctionGroupInfo> CConfigManagerProject::getFGDataInfoList() const
{
    std::lock_guard<std::mutex> guard(m_ecucfgMutex);

    return m_fgDataInfoList;
}

bool CConfigManagerProject::getFGDataInfo(FunctionGroupInfo& f_fgInfo, const std::string& f_fgname) const
{
    bool                        result = false;
    std::lock_guard<std::mutex> guard(m_ecucfgMutex);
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

bool CConfigManagerProject::getFGRecoveryAction(std::string&       f_action,
                                                const uint32_t     f_error,
                                                const std::string& f_fgName) const
{
    std::lock_guard<std::mutex> guard(m_ecucfgMutex);

    bool result = false;
    // find the correct function group
    const auto it =
        std::find_if(m_fgDataInfoList.begin(), m_fgDataInfoList.end(),
                     [&f_fgName](const ecucfg::FunctionGroupInfo& obj) { return obj.m_fgName == f_fgName; });
    if (it != m_fgDataInfoList.end())
    {
        // find the correct action according to executionError
        const auto item = it->m_fgRecoveryActions.find(f_error);
        if (item != it->m_fgRecoveryActions.end())
        {
            f_action = item->second;
            result   = true;
        }
    }
    return result;
}

bool CConfigManagerProject::getStmConfigParameter(std::string&       f_parameterValue,
                                                  const std::string& f_parameterName,
                                                  const std::string& f_shortNameOfMachine,
                                                  const std::string& f_shortNameOfStmModuleInstantiation) const
{
    std::lock_guard<std::mutex> guard(m_ecucfgMutex);
    bool                        result = false;
    if (f_shortNameOfMachine == m_stmConfiguration.m_shortNameOfMachine &&
        f_shortNameOfStmModuleInstantiation == m_stmConfiguration.m_shortNameOfStmModuleInstantiation)
    {
        auto it = m_stmConfiguration.m_parameter.find(f_parameterName);
        if (it != m_stmConfiguration.m_parameter.end())
        {
            LOG_DEBUG() << "Loading " << quote(f_parameterName) << " from the configuration";  // for QT
            f_parameterValue = it->second;
            result           = true;
        }
    }
    LOG_DEBUG() << quote(f_parameterName) << " value not available from ecu cfg";  // for QT
    return result;
}

void CConfigManagerProject::showFGDataInfoList()
{
    std::lock_guard<std::mutex> guard(m_ecucfgMutex);

    static_cast<void>(LOG_DEBUG());
    LOG_DEBUG() << "Number of Function Groups in ECU config: " << m_fgDataInfoList.size();

    for (auto it = m_fgDataInfoList.begin(); it != m_fgDataInfoList.end(); it++)
    {
        LOG_DEBUG() << "FG name: " << it->m_fgName;

        std::string fgStateListString = "";

        for (size_t fgStateIndex = 0; fgStateIndex < (it->m_fgStateList).size(); fgStateIndex++)
        {
            if (fgStateIndex != (it->m_fgStateList.size() - 1))
            {
                fgStateListString += (it->m_fgStateList)[fgStateIndex] + ", ";
            }
            else
            {
                fgStateListString += (it->m_fgStateList)[fgStateIndex];
            }
        }

        LOG_DEBUG() << "FG state list of " << it->m_fgName << ": " << fgStateListString;

        LOG_DEBUG() << "Number of configured recovery action is " << it->m_fgRecoveryActions.size();
        for (auto recoveryAction : it->m_fgRecoveryActions)
        {
            LOG_DEBUG() << "FG recovery action: [executionErrorCode,state] = [" << recoveryAction.first << ","
                        << recoveryAction.second << "]";
        }
    }
}

bool CConfigManagerProject::reloadEcuCfg()
{
    // Clear the list before reloading the ECUCFG
    m_fgDataInfoList.clear();

    // Call method loadDataFromEcuCfg() to reload ECUCFG
    bool returnValue = loadDataFromEcuCfg();

    if (returnValue)
    {
        LOG_DEBUG() << "Reload data from ECUCFG successfully. List of FG after reloading:";

        showFGDataInfoList();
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
