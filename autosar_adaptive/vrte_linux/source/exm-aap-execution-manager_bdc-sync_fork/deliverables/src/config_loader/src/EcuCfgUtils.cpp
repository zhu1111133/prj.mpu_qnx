//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       ExmEcuCfgMinimalPluginUtil.cpp
/// @brief
/// @copyright  Robert Bosch GmbH  2019
/// @author     Arnaud Riess

#include "cfgldr/EcuCfgUtils.hpp"

#ifdef EXM_AR_VERSION_R2111
#include "gen/ar-21-11/DataNodeStructure4EXM_constexpr.h"
const char* ar_version = "ar-21-11";
#elif defined EXM_AR_VERSION_R2011
#include "ar-20-11/DataNodeStructure4EXM_constexpr.h"
const char* ar_version = "ar-20-11";
#endif

namespace exm
{
namespace cfgldr
{

EcuCfgUtils::EcuCfgUtils()
    : IConfigLoaderDriver(), modelFactory(nullptr), dataModel(nullptr), rootNode(nullptr)
{
    init();
}

EcuCfgUtils::~EcuCfgUtils()
{
    UnLoadConfiguration();
}

void EcuCfgUtils::LoadConfiguration() {
    modelFactory = bosch::vrte::ecucfg::DataNodeModelProxyFactoryProvider::reserveDataNodeModelProxyFactory(ar_version);
    if (modelFactory)
    {
        dataModel = modelFactory->reserveDataNodeModel("EXM");

        if (dataModel)
        {
            rootNode = dataModel->getRootDataNode();

            //
            // The method is called right after the initialization of the root node
            // So the global environment will be initialized before any process can start.
            //
            if(StdReturnType::OK != getGlobalEnvVars(globalEnvironment))
            {
                log::Log(Severity::ERROR, "EcuCfgUtils::getGloblEnvVars could not retrieve the global environment variables from machine config.");
            }
        }
    }
}

void EcuCfgUtils::UnLoadConfiguration() {
    if (dataModel)
    {
        (void)dataModel->releaseDataNodeModel();
    }

    if (modelFactory)
    {
        (void)modelFactory->releaseDataNodeModelProxyFactory();
    }

    if(globalEnvironment.size() != 0)
    {
        globalEnvironment.clear();
    }
}


void EcuCfgUtils::init()
{
    LoadConfiguration();
}

StdReturnType EcuCfgUtils::assertion()
{
    if (nullptr == rootNode)
    {
        return StdReturnType::INVALID_STATE;
    }

    return StdReturnType::OK;
}

bool EcuCfgUtils::isOperational()
{
    return (assertion() == StdReturnType::OK);
}

StdReturnType EcuCfgUtils::GetEnumSubString(ShortName& enumString)
{
    const char* slashFinder = enumString.TryFind('/');
    if (slashFinder != nullptr)
    {
        auto& startPos = exm::utils::PtrToArrayRef(slashFinder);
        static_cast<void>(enumString.TrySetStr(&startPos[1U])); // Cannot fail: startPos[1U] is always a shorter string
        return StdReturnType::OK;
    }
    else
    {
        return StdReturnType::GENERAL_ERROR;
    }
}

StdReturnType EcuCfgUtils::getModeGroupShortnames(ShortNames& modeGroupShortnames)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const Integer numModeGroups = rootNode->containerChildCount(EXM_constexpr::C_ROOT_ModeGroup);
    for (Integer i = 0; i < numModeGroups; i++)
    {
        const bosch::vrte::ecucfg::IDataNode* const modeGroup = rootNode->getContainerChildNode(EXM_constexpr::C_ROOT_ModeGroup, i);
        if (nullptr != modeGroup)
        {
            const bosch::vrte::ecucfg::IDataNodeAttribute* const attr = modeGroup->getAttribute(EXM_constexpr::A_ModeGroup_shortName);
            TRY_MSG(TryPushShortNameAttr(attr, modeGroupShortnames), "EcuCfgUtils::getModeGroupShortnames - Failed reading in FunctionGroup short names");
        }
        else
        {
            return StdReturnType::GENERAL_ERROR;
        }
    }

    return StdReturnType::OK;
}

const bosch::vrte::ecucfg::IDataNode* EcuCfgUtils::getModeGroupNodeFromShortname(const ShortName& shortname)
{
    // We assume rootNode was checked by the caller!

    if (shortname.IsEmpty())
    {
        return nullptr;
    }

    const int32_t numModeGroups = rootNode->containerChildCount(EXM_constexpr::C_ROOT_ModeGroup);
    for (int32_t i = 0; i < numModeGroups; i++)
    {
        const bosch::vrte::ecucfg::IDataNode* const modeGroup = rootNode->getContainerChildNode(EXM_constexpr::C_ROOT_ModeGroup, i);
        if (nullptr != modeGroup)
        {
            const bosch::vrte::ecucfg::IDataNodeAttribute* const attr = modeGroup->getAttribute(EXM_constexpr::A_ModeGroup_shortName);
            if (ShortNameEqualsAttrValue(shortname, attr))
            {
                return modeGroup;
            }
        }
    }
    return nullptr;
}

StdReturnType EcuCfgUtils::getModeDeclarationsOfModeGroup(const ShortName& modeGroupShortname, ShortNames& modeDeclarations)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const bosch::vrte::ecucfg::IDataNode* const modeGroup = getModeGroupNodeFromShortname(modeGroupShortname);
    if (nullptr == modeGroup)
    {
        log::Log(Severity::ERROR, "EcuCfgUtils::getModeDeclarationsOfModeGroup() - Failed getting mode group");
        return StdReturnType::GENERAL_ERROR;
    }

    const int32_t numModeDeclarations = modeGroup->containerChildCount(EXM_constexpr::C_ModeGroup_modeDeclaration);
    for (int32_t i = 0; i < numModeDeclarations; i++)
    {
        const bosch::vrte::ecucfg::IDataNode* const modeDeclaration = modeGroup->getContainerChildNode(EXM_constexpr::C_ModeGroup_modeDeclaration, i);
        if (nullptr != modeDeclaration)
        {
            ShortName name;
            TRY_MSG(name.TrySetNonEmptyStr(modeDeclaration->getContextKey()), "EcuCfgUtils::getModeDeclarationsOfModeGroup() - Failed setting mode decl string");
            TRY_MSG(modeDeclarations.try_push_back(name), "EcuCfgUtils::getModeDeclarationsOfModeGroup() - Failed appending mode decl to vector"); // delivers the shortname
        }
        else
        {
            log::Log(Severity::ERROR, "EcuCfgUtils::getModeDeclarationsOfModeGroup() - Failed getting mode decl node");
            return StdReturnType::GENERAL_ERROR;
        }
    }
    return StdReturnType::OK;
}

StdReturnType EcuCfgUtils::getModeDeclarationArPath(const ShortName& modeGroupShortname, const ShortName& modeGroupDeclarationShortname, ShortName& modeDeclarationsArPath)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const bosch::vrte::ecucfg::IDataNode* const modeGroup = getModeGroupNodeFromShortname(modeGroupShortname);
    if (nullptr == modeGroup)
    {
        log::Log(Severity::ERROR, "EcuCfgUtils::getModeDeclarationsOfModeGroup() - Failed getting mode group");
        return StdReturnType::GENERAL_ERROR;
    }
    const int32_t numModeDeclarations = modeGroup->containerChildCount(EXM_constexpr::C_ModeGroup_modeDeclaration);
    for (int32_t i = 0; i < numModeDeclarations; i++)
    {
        const bosch::vrte::ecucfg::IDataNode* const modeDeclaration = modeGroup->getContainerChildNode(EXM_constexpr::C_ModeGroup_modeDeclaration, i);
        if (nullptr != modeDeclaration)
        {
            ShortName name;
            TRY_MSG(name.TrySetNonEmptyStr(modeDeclaration->getContextKey()), "EcuCfgUtils::getModeDeclarationsOfModeGroup() - Failed setting mode decl string");
            if(name.eq(modeGroupDeclarationShortname))
            {
                TRY_MSG(name.TrySetNonEmptyStr(modeDeclaration->modeDeclarationsArPath()), "EcuCfgUtils::getModeDeclarationsOfModeGroup() - Failed setting mode decl string");
            }
        }
        else
        {
            log::Log(Severity::ERROR, "EcuCfgUtils::getModeDeclarationsOfModeGroup() - Failed getting mode decl node");
            return StdReturnType::GENERAL_ERROR;
        }
    }
    return StdReturnType::OK;
}

StdReturnType EcuCfgUtils::getProcessShortnames(ShortNames& processShortnames)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const int32_t numProcesses = rootNode->containerChildCount(EXM_constexpr::C_ROOT_Process);
    for (int32_t i = 0; i < numProcesses; i++)
    {
        const bosch::vrte::ecucfg::IDataNode* const process = rootNode->getContainerChildNode(EXM_constexpr::C_ROOT_Process, i);
        if (nullptr != process)
        {
            const bosch::vrte::ecucfg::IDataNodeAttribute* const attr = process->getAttribute(EXM_constexpr::A_Process_shortName);
            TRY_MSG(TryPushShortNameAttr(attr, processShortnames), "EcuCfgUtils::getProcessShortnames - Failed reading in process short names");
        }
        else
        {
            return StdReturnType::GENERAL_ERROR;
        }
    }
    return StdReturnType::OK;
}

StdReturnType EcuCfgUtils::getProcessNodeFromShortname(const ShortName& shortname, const bosch::vrte::ecucfg::IDataNode*& processNode)
{
    // we assume rootNode was checked by the caller!
    
    if (shortname.IsEmpty())
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    const int32_t numProcesses = rootNode->containerChildCount(EXM_constexpr::C_ROOT_Process);
    for (int32_t i = 0; i < numProcesses; i++)
    {
        const bosch::vrte::ecucfg::IDataNode* const process = rootNode->getContainerChildNode(EXM_constexpr::C_ROOT_Process, i);
        if (nullptr != process)
        {
            const bosch::vrte::ecucfg::IDataNodeAttribute* const attr = process->getAttribute(EXM_constexpr::A_Process_shortName);
            if (ShortNameEqualsAttrValue(shortname, attr))
            {
                processNode = process;
                return StdReturnType::OK;
            }
        }
    }
    return StdReturnType::GENERAL_ERROR;
}

StdReturnType EcuCfgUtils::getStartupConfigShortnamesOfProcess(const ShortName& processShortname, ShortNames& startupConfigShortnames)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const bosch::vrte::ecucfg::IDataNode* process = nullptr;
    
    TRY(getProcessNodeFromShortname(processShortname, process));

    const int32_t numStartupConfigs = process->containerChildCount(EXM_constexpr::C_Process_startupConfig);
    for (int32_t i = 0; i < numStartupConfigs; i++)
    {
        const bosch::vrte::ecucfg::IDataNode* const startupConfig = process->getContainerChildNode(EXM_constexpr::C_Process_startupConfig, i);
        if (nullptr != startupConfig)
        {
            const bosch::vrte::ecucfg::IDataNodeAttribute* const attr = startupConfig->getAttribute(EXM_constexpr::A_ProcessStartupConfig_shortName);
            TRY_MSG(TryPushShortNameAttr(attr, startupConfigShortnames), "EcuCfgUtils::getStartupConfigShortnamesOfProcess() - Failed to add StartupConfig short name");
        }
        else
        {
            return StdReturnType::GENERAL_ERROR;
        }
    }
    return StdReturnType::OK;
}


StdReturnType EcuCfgUtils::getProcessConfig(const ShortName& processShortname, ProcessConfig& processConfig)
{
    TRY_MSG(assertion(), "config loader not initialized");

    log::Log(Severity::DEBUG, "Get process config for: %s", processShortname.AsStr());

    const bosch::vrte::ecucfg::IDataNode* processNode = nullptr;
    TRY_MSG(getProcessNodeFromShortname(processShortname, processNode), "EcuCfgUtils::getProcessConfig() - No process node found");

    TRY_MSG(getProcessConfigExecInfo(*processNode, processConfig), "EcuCfgUtils::getProcessConfig - Failed reading in process execution config");

    TRY_MSG(getProcessConfigExecClientInfo(*processNode, processConfig), "EcuCfgUtils::getProcessConfig - Failed reading in process execution client config");

    TRY_MSG(getProcessConfigSecurity(*processNode, processConfig), "EcuCfgUtils::getProcessConfig - Failed reading in process security config");
  

    return StdReturnType::OK;
}

virtual StdReturnType EcuCfgUtils::getProcessArPath(const ShortName& processShortname, ShortName& processArPath)
{
    const bosch::vrte::ecucfg::IDataNode* processNode = nullptr;
    TRY_MSG(getProcessNodeFromShortname(processShortname, processNode), "EcuCfgUtils::getProcessConfig() - No process node found");

    const bosch::vrte::ecucfg::IDataNodeAttribute* attr = processNode.getAttribute(EXM_constexpr::A_ModeGroup_autosarArPath);

    if (nullptr != attr)
    {
        TRY_MSG(processArPath.TrySetNonEmptyStr(attr->getValue()), "failed to read ar path");
    }
    else
    {
        log::Log(Severity::WARN, "ar path attribute not available");
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType EcuCfgUtils::getProcessConfigExecInfo(const bosch::vrte::ecucfg::IDataNode& processNode, ProcessConfig& processConfig)
{
    const bosch::vrte::ecucfg::IDataNodeAttribute* attr = processNode.getAttribute(EXM_constexpr::A_Process_vrte_path);
    if (nullptr != attr)
    {
        TRY_MSG(processConfig.exeArPath.TrySetNonEmptyStr(attr->getValue()), "failed to read executable path");
    }
    else
    {
        log::Log(Severity::WARN, "path attribute not available");
        return StdReturnType::GENERAL_ERROR;
    }
    attr = processNode.getAttribute(EXM_constexpr::A_Process_executable_name);
    if (nullptr != attr)
    {
        TRY(processConfig.exeName.TrySetNonEmptyStr(attr->getValue()));
    }
    else
    {
        return StdReturnType::GENERAL_ERROR;
    }

    attr = processNode.getAttribute(EXM_constexpr::A_Process_vrte_coremask);
    if (nullptr != attr)
    {
        Integer coremask = attr->getIntValue();
        if (0 >= coremask)
        {
            return StdReturnType::INVALID_STATE;
        }

        processConfig.coreMask = static_cast<uint32_t>(coremask);
    }
    else
    {
        // default value
    }

    attr = processNode.getAttribute(EXM_constexpr::A_Process_executable_version);
    if (nullptr != attr)
    {
        TRY(processConfig.exeVersion.TrySetStr(attr->getValue()));
    }
    else
    {
        // default value
    }

    return StdReturnType::OK;
}

StdReturnType EcuCfgUtils::getProcessConfigExecClientInfo(const bosch::vrte::ecucfg::IDataNode& processNode, ProcessConfig& processConfig)
{
    TRY_MSG(assertion(), "config loader not initialized");
    
    auto reportingBehaviorCStr = processNode.getAssociationTargetKey(EXM_constexpr::R_Process_executable_reportingBehavior);
    if (nullptr != reportingBehaviorCStr)
    {
        utils::String<200> reportingBehavior;
        TRY_MSG(reportingBehavior.TrySetStr(reportingBehaviorCStr), "invalid reporting behavior");

        if (reportingBehavior.Eq("reportsExecutionState"))
        {
            processConfig.reportsProcessState = true;
        }
        else if (reportingBehavior.Eq("doesNotReportExecutionState"))
        {
            processConfig.reportsProcessState = false;
        }
        else if (reportingBehavior.Eq(""))
        {
            log::Log(Severity::DEBUG, "empty reporting behavior: taking default");
        }
        else
        {
            log::Log(Severity::WARN, "unexpected reporting behavior: '%s', len=%d", reportingBehavior.AsStr(), reportingBehavior.Len());
            return StdReturnType::GENERAL_ERROR;
        }
        log::Log(Severity::DEBUG, "reporting behavior: '%s' ", reportingBehavior.AsStr());
    }
    else
    {
        log::Log(Severity::DEBUG, "no reporting behavior: taking default");
    }

    const bosch::vrte::ecucfg::IDataNodeAttribute* attr = processNode.getAttribute(EXM_constexpr::A_Process_functionClusterAffiliation);
    if ((nullptr != attr) && (nullptr != attr->getValue()))
    {
        TRY(processConfig.processFCAffiliation.TrySetNonEmptyStr(attr->getValue()));
    }
    else
    {
        // default value
    }

    return StdReturnType::OK;
}

StdReturnType EcuCfgUtils::getStartupConfigTerminationBehavior(const ShortName& processShortname, const ShortName& startupConfigShortname, ProcessConfig& processConfig)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const bosch::vrte::ecucfg::IDataNode* startupConfig = nullptr;
    TRY(getStartupConfigNodeFromShortnames(processShortname, startupConfigShortname, startupConfig));
    
    ShortName terminationBehaviourStr;
    TRY_MSG(terminationBehaviourStr.TrySetStr(startupConfig->getAssociationTargetKey(EXM_constexpr::R_ProcessStartupConfig_terminationBehavior)), "not possible to format the termination Behaviour");
    if (!terminationBehaviourStr.IsEmpty())
    {
        if (terminationBehaviourStr.Eq("processIsSelfTerminating"))
        {
            processConfig.isOneShot = true;        }
        else if (terminationBehaviourStr.Eq("processIsNotSelfTerminating"))
        {
            processConfig.isOneShot = false;
        }
        else
        {
            log::Log(Severity::WARN, "terminationBehaviourStr '%s' not supported", terminationBehaviourStr.AsStr());
            return StdReturnType::GENERAL_ERROR;
        }
    }
    else
    {
        // default value is processConfig.isOneShot = false;
        // @traceid{SWS_EM_01314}@tracestatus{draft}
        // @uptrace{RS_EM_00103}
    }
    
    return StdReturnType::OK;
}


StdReturnType EcuCfgUtils::getProcessConfigSecurity(const bosch::vrte::ecucfg::IDataNode& processNode, ProcessConfig& processConfig)
{
    // UID
    const bosch::vrte::ecucfg::IDataNodeAttribute* attr = processNode.getAttribute(EXM_constexpr::A_Process_vrte_uid);
    if (nullptr != attr)
    {
        const int32_t value = attr->getIntValue();
        if (value < 0)
        {
            return StdReturnType::INVALID_STATE;
        }
        else
        {
            processConfig.uid = value;
        }
    }
    else
    {
        // default value
    }

    // GID
    attr = processNode.getAttribute(EXM_constexpr::A_Process_vrte_gid);
    if (nullptr != attr)
    {
        const int32_t value = attr->getIntValue();
        if (value < 0)
        {
            return StdReturnType::INVALID_STATE;
        }
        else
        {
            processConfig.gid = value;
        }
    }
    else
    {
        // default value
    }

    // Security Type
    attr = processNode.getAttribute(EXM_constexpr::A_Process_vrte_securityPolicyDetails);
    if (nullptr != attr)
    {
        TRY(processConfig.secPolTypeName.TrySetNonEmptyStr(attr->getValue()));
    }
    else
    {
        // default value
    }

    // Security Groups
    TRY_MSG(getProcessConfigSecurityGroups(processNode, processConfig), "EcuCfgUtils::getProcessConfigSecurity - Failed reading in process security groups");

    return StdReturnType::OK;
}

StdReturnType EcuCfgUtils::getProcessConfigSecurityGroups(const bosch::vrte::ecucfg::IDataNode& processNode, ProcessConfig& processConfig)
{
    const int32_t numSecurityGroupContainer = processNode.containerChildCount(EXM_constexpr::C_Process_vrte_sgids);

    // We expect all group ids to be provided within one container element
    if (numSecurityGroupContainer > 1)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    const bosch::vrte::ecucfg::IDataNode* const gidsNode = processNode.getContainerChildNode(EXM_constexpr::C_Process_vrte_sgids, 0);
    if (nullptr != gidsNode)
    {
        const bosch::vrte::ecucfg::IDataNodeAttribute* const attr = gidsNode->getAttribute(EXM_constexpr::A_ProcessSgid_vrte_sgid);
        if (attr != nullptr)
        {
            TRY(StringToInts(attr->getValue(), ',', processConfig.sgids));
        }
    }

    return StdReturnType::OK;
}

StdReturnType EcuCfgUtils::getStartupConfigNodeFromShortnames(const ShortName& processShortname, const ShortName& startupConfigShortname, const bosch::vrte::ecucfg::IDataNode*& startupConfig)
{
    // we assume rootNode was checked by the caller!

    if (startupConfigShortname.IsEmpty())
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    const bosch::vrte::ecucfg::IDataNode* process = nullptr;
    TRY_MSG(getProcessNodeFromShortname(processShortname, process), "EcuCfgUtils::getStartupConfigNodeFromShortnames() - No process node found");
    
    const int32_t numStartupConfigs = process->containerChildCount(EXM_constexpr::C_Process_startupConfig);
    for (int32_t i = 0; i < numStartupConfigs; i++)
    {
        const bosch::vrte::ecucfg::IDataNode* const startupConfig_ = process->getContainerChildNode(EXM_constexpr::C_Process_startupConfig, i);
        if (nullptr != startupConfig_)
        {
            const bosch::vrte::ecucfg::IDataNodeAttribute* const attr = startupConfig_->getAttribute(EXM_constexpr::A_ProcessStartupConfig_shortName);
            if (ShortNameEqualsAttrValue(startupConfigShortname, attr))
            {
                startupConfig = startupConfig_;
                return StdReturnType::OK;
            }
        }
    }
    return StdReturnType::GENERAL_ERROR;
}

StdReturnType EcuCfgUtils::getStartupConfigNodeFromStrings(const char* const processShortname, const char* const startupConfigShortname, const bosch::vrte::ecucfg::IDataNode*& startupConfig)
{
    ShortName processShortnameInternal;
    TRY(processShortnameInternal.TrySetNonEmptyStr(processShortname));
    ShortName startupConfigShortnameInternal;
    TRY(startupConfigShortnameInternal.TrySetNonEmptyStr(startupConfigShortname));
    
    TRY(getStartupConfigNodeFromShortnames(processShortnameInternal, startupConfigShortnameInternal, startupConfig));

    return StdReturnType::OK;
}



StdReturnType EcuCfgUtils::getStartupConfigScheduling(const ShortName& processShortname, const ShortName& startupConfigShortname, Scheduling& scheduling)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const bosch::vrte::ecucfg::IDataNode* startupConfig = nullptr;
    TRY(getStartupConfigNodeFromShortnames(processShortname, startupConfigShortname, startupConfig));

    const bosch::vrte::ecucfg::IDataNodeAttribute* attr = startupConfig->getAttribute(EXM_constexpr::A_ProcessStartupConfig_schedulingPriority);
    if (nullptr != attr)
    {
        const Integer prio = attr->getIntValue();
        scheduling.isSetPrio = true;
        scheduling.prio = prio;
    }
    else
    {
        // default value
        log::Log(Severity::WARN, "Scheduling priority could not be retrieved, default value will be used");
    }

    ShortName policyString;
    attr = startupConfig->getAttribute(EXM_constexpr::A_ProcessStartupConfig_schedulingPolicy);

    if (!attr) {
        log::Log(Severity::WARN, "Scheduling policy could not be retrieved, default value will be used");
        return StdReturnType::OK;
    }

    policyString.TrySetStr(attr->getValue());

    if (!policyString.IsEmpty())
    {
        scheduling.isSetPolicy = true;

        if (policyString.Eq("SCHED_FIFO"))
        {
            scheduling.policy = SCHED_FIFO;
        }
        else if (policyString.Eq("SCHED_RR"))
        {
            scheduling.policy = SCHED_RR;
        }
        else if (policyString.Eq("SCHED_OTHER"))
        {
            scheduling.policy = SCHED_OTHER;
        }
        else
        {
            log::Log(Severity::WARN, "scheduling policy '%s' not supported", policyString.AsStr());
            // set invalid value
            scheduling.policy = -1;
        }
    }
    else
    {
        // default
    }

    return StdReturnType::OK;
}

StdReturnType EcuCfgUtils::getStartupConfigTimeouts(const ShortName& processShortname, const ShortName& startupConfigShortname, Timeout& timeouts)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const bosch::vrte::ecucfg::IDataNode* startupConfig = nullptr;
    TRY_MSG(getStartupConfigNodeFromShortnames(processShortname, startupConfigShortname, startupConfig), "EcuCfgUtils - Couldn't receive startup config node");

    const bosch::vrte::ecucfg::IDataNodeAttribute* attr1 = startupConfig->getAttribute(EXM_constexpr::A_ProcessStartupConfig_exitTimeoutValue);

    if (nullptr != attr1)
    {
        int32_t timeoutValue = attr1->getIntValue();
        if (timeoutValue >= 0)
        {
            timeouts.exitTimeoutMs = timeoutValue;
        }
        else
        {
            return StdReturnType::INVALID_STATE;
        }
    }
    else
    {
        log::Log(Severity::DEBUG, "exit timeout attribute is null");
    }

    const bosch::vrte::ecucfg::IDataNodeAttribute* attr2 = startupConfig->getAttribute(EXM_constexpr::A_ProcessStartupConfig_enterTimeoutValue);

    if (nullptr != attr2)
    {
        int32_t timeoutValue = attr2->getIntValue();
        if (timeoutValue >= 0)
        {
            timeouts.enterTimeoutMs = timeoutValue;
        }
        else
        {
            return StdReturnType::INVALID_STATE;
        }
    }
    else
    {
        log::Log(Severity::DEBUG, "enter timeout attribute is null");
    }


    log::Log(Severity::DEBUG, "timeout (%d, %d)", timeouts.enterTimeoutMs, timeouts.exitTimeoutMs);

    return StdReturnType::OK;
}

StdReturnType EcuCfgUtils::getStartupConfigExecutionError(const ShortName& processShortname, const ShortName& startupConfigShortname, uint32_t& executionError)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const bosch::vrte::ecucfg::IDataNode* startupConfig = nullptr;
    TRY_MSG(getStartupConfigNodeFromShortnames(processShortname, startupConfigShortname, startupConfig), "EcuCfgUtils - Couldn't receive startup config node");

    const bosch::vrte::ecucfg::IDataNodeAttribute* attr1 = startupConfig->getAttribute(EXM_constexpr::A_ProcessStartupConfig_executionError);

    if (nullptr != attr1)
    {
        executionError = attr1->getIntValue();
    }
    else
    {
        executionError = 1U;
        log::Log(Severity::DEBUG, "executionError not set"); //set default value
    }
    
    return StdReturnType::OK;
}


StdReturnType EcuCfgUtils::buildStartupConfigEnvVars(EnvVars& envVars)
{
    size_t index = 0;
    bool varFound = false;
    EnvVar globalKey, localKey;

    for(EnvVar env : globalEnvironment)
    {
        TRY_MSG(env.TryGetCharIndex('=', index), "EcuCfgUtils::buildStartupConfigEnv Encountered an invalid environment variable.");
        TRY_MSG(env.TryGetSubString(0, index, globalKey), "EcuCfgUtils::buildStartupConfigEnv Couldn't get key of environment variable.");

        varFound = false;

        for(EnvVar var : envVars)
        {
            TRY_MSG(var.TryGetCharIndex('=', index), "EcuCfgUtils::buildStartupConfigEnv Encountered an invalid environment variable.");
            TRY_MSG(var.TryGetSubString(0, index, localKey), "EcuCfgUtils::buildStartupConfigEnv Couldn't get key of environment variable.");

            if(localKey.Eq(globalKey))
            {
                varFound = true;
                break;
            }
        }

        if(!varFound)
        {
            TRY(envVars.try_push_back(env));
        }    
    }

    return StdReturnType::OK;
}

StdReturnType EcuCfgUtils::getStartupConfigEnvVars(const char* const processShortname, const char* const startupConfigShortname, EnvVars& envVars)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const bosch::vrte::ecucfg::IDataNode* startupConfig = nullptr;
    TRY_MSG(getStartupConfigNodeFromStrings(processShortname, startupConfigShortname, startupConfig), "EcuCfgUtils - Couldn't receive startup config node");

    const int32_t numEnvVars = startupConfig->containerChildCount(EXM_constexpr::C_ProcessStartupConfig_environmentVariable);
    for (int32_t i = 0; i < numEnvVars; i++)
    {
        const bosch::vrte::ecucfg::IDataNode* const envVar = startupConfig->getContainerChildNode(EXM_constexpr::C_ProcessStartupConfig_environmentVariable, i);
        if (envVar == nullptr)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        
        const bosch::vrte::ecucfg::IDataNodeAttribute* const attrKey = envVar->getAttribute(EXM_constexpr::A_EnvironmentVariable_key);
        const bosch::vrte::ecucfg::IDataNodeAttribute* const attrValue = envVar->getAttribute(EXM_constexpr::A_EnvironmentVariable_value);

        TRY(TryPushEnvVarAttr(attrKey, attrValue, envVars));
    }

    TRY(buildStartupConfigEnvVars(envVars));

    return StdReturnType::OK;
}

StdReturnType EcuCfgUtils::getGlobalEnvVars(EnvVars& envVars)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const bosch::vrte::ecucfg::IDataNode* machineNode = rootNode->getContainerChildNode(EXM_constexpr::C_ROOT_Machine, 0);
    if(!machineNode){
        // NOTE(Sarmis) no machine node, no problem
        return StdReturnType::OK;
    }
    const int32_t numEnvVars = machineNode->containerChildCount(EXM_constexpr::C_ProcessStartupConfig_environmentVariable);
 
    for (int32_t i = 0; i < numEnvVars; i++)
    {
        const bosch::vrte::ecucfg::IDataNode* const envVar = machineNode->getContainerChildNode(EXM_constexpr::C_ProcessStartupConfig_environmentVariable, i);
        if (envVar == nullptr)
        {
            return StdReturnType::GENERAL_ERROR;
        }

        const bosch::vrte::ecucfg::IDataNodeAttribute* const attrKey = envVar->getAttribute(EXM_constexpr::A_EnvironmentVariable_key);
        const bosch::vrte::ecucfg::IDataNodeAttribute* const attrValue = envVar->getAttribute(EXM_constexpr::A_EnvironmentVariable_value);
        TRY(TryPushEnvVarAttr(attrKey, attrValue, envVars));
    }

    return StdReturnType::OK;
} 

StdReturnType EcuCfgUtils::getStartupConfigOptions(const char* const processShortname, const char* const startupConfigShortname, Options& options)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const bosch::vrte::ecucfg::IDataNode* startupConfig = nullptr;
    TRY_MSG(getStartupConfigNodeFromStrings(processShortname, startupConfigShortname, startupConfig), "EcuCfgUtils - Couldn't receive startup config node");

    const int32_t numOptions = startupConfig->containerChildCount(EXM_constexpr::C_ProcessStartupConfig_processArgument);
    for (int32_t i = 0; i < numOptions; i++)
    {
        const bosch::vrte::ecucfg::IDataNode* const option = startupConfig->getContainerChildNode(EXM_constexpr::C_ProcessStartupConfig_processArgument, i);
        if (nullptr != option)
        {
            const bosch::vrte::ecucfg::IDataNodeAttribute* const attr = option->getAttribute(EXM_constexpr::A_ProcessArgument_argument);
            if (nullptr != attr)
            {
                //passing what the tooling has generated [20-11] , no parseAndSplitArguments usage now
                Option buffer;
                buffer.TrySetNonEmptyStr(attr->getValue());
                TRY(options.try_push_back(buffer));
            }
        }
    }
    return StdReturnType::OK;
}

StdReturnType EcuCfgUtils::getStartupConfigModeDependencies(const char* const processShortname, const char* const startupConfigShortname, FGDependencies& deps)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const bosch::vrte::ecucfg::IDataNode* startupConfig = nullptr;
    TRY_MSG(getStartupConfigNodeFromStrings(processShortname, startupConfigShortname, startupConfig), "EcuCfgUtils - Couldn't receive startup config node");
    
    const int32_t numDeps = startupConfig->containerChildCount(EXM_constexpr::C_ProcessStartupConfig_functionGroupStateDependency);
    for (int32_t i = 0; i < numDeps; i++)
    {
        const bosch::vrte::ecucfg::IDataNode* const dep = startupConfig->getContainerChildNode(EXM_constexpr::C_ProcessStartupConfig_functionGroupStateDependency, i);
        if (nullptr != dep)
        {
            const bosch::vrte::ecucfg::IDataNode* const modeGroup = dep->getAssociationTargetNode(EXM_constexpr::R_ProcessFunctionGroupStateDependency_stateMachine);
            const bosch::vrte::ecucfg::IDataNode* const modeDeclaration = dep->getAssociationTargetNode(EXM_constexpr::R_ProcessFunctionGroupStateDependency_stateDeclaration);
            TRY(TryPushFgDepNode(modeGroup, modeDeclaration, deps));
        }
    }
    return StdReturnType::OK;
}

StdReturnType EcuCfgUtils::getStartupConfigExecutionDependencies(const char* const processShortname, const char* const startupConfigShortname, Dependencies& deps)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const bosch::vrte::ecucfg::IDataNode* startupConfig = nullptr;
    TRY_MSG(getStartupConfigNodeFromStrings(processShortname, startupConfigShortname, startupConfig), "EcuCfgUtils - Couldn't receive startup config node");

    const int32_t numDeps = startupConfig->containerChildCount(EXM_constexpr::C_ProcessStartupConfig_executionDependency);
    for (int32_t i = 0; i < numDeps; i++)
    {
        const bosch::vrte::ecucfg::IDataNode* const dep = startupConfig->getContainerChildNode(EXM_constexpr::C_ProcessStartupConfig_executionDependency, i);
        if (nullptr != dep)
        {
            TRY(TryPushExecDepAttr(dep, deps));
        }
    }
    return StdReturnType::OK;
}

StdReturnType EcuCfgUtils::getNumberOfRestartAttempts(const ShortName& processShortname, uint32_t& numberOfRestartAttempts) {
    const bosch::vrte::ecucfg::IDataNode* processNode = nullptr;
    TRY_MSG(getProcessNodeFromShortname(processShortname, processNode), "EcuCfgUtils::getNumberOfRestartAttempts() - No process node found");

    const bosch::vrte::ecucfg::IDataNodeAttribute* attribute = processNode->getAttribute(EXM_constexpr::A_Process_numberOfRestartAttempts);

    if (attribute == nullptr) {
        numberOfRestartAttempts = 0;
        return StdReturnType::GENERAL_ERROR;
    }

    numberOfRestartAttempts = attribute->getIntValue();

    return StdReturnType::OK;
}

StdReturnType EcuCfgUtils::getStartupConfigLimits(const ShortName& processShortname, const ShortName& startupConfigShortname, Limits& limits)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const bosch::vrte::ecucfg::IDataNode* startupConfig = nullptr;
    TRY(getStartupConfigNodeFromShortnames(processShortname, startupConfigShortname, startupConfig));

    const int32_t numHeapLimit = startupConfig->containerChildCount(EXM_constexpr::C_ProcessStartupConfig_heapUsage);

    // We expect only one heap limit
    if (numHeapLimit > 1)
    {
        log::Log(Severity::WARN, "EcuCfgUtils::getStartupConfigLimits More than one heap limit configured for process %s", processShortname.AsStr());
        return StdReturnType::GENERAL_ERROR;
    }

    if (numHeapLimit == 1)
    {
        const bosch::vrte::ecucfg::IDataNode* dataNode = startupConfig->getContainerChildNode(EXM_constexpr::C_ProcessStartupConfig_heapUsage,0);

        if(dataNode != nullptr)
        {
            Integer heapSize = dataNode->getAttributeIntValue(EXM_constexpr::A_ProcessStartupConfigHeapUsage_memoryConsumption);
            if(heapSize < 0)
            {
                log::Log(Severity::WARN, "Invalid heap limit configured for process %s", processShortname.AsStr());
            }
            else
            {
                limits.heap = heapSize;
            }    
        }
    }

    const int32_t numMemLimit = startupConfig->containerChildCount(EXM_constexpr::C_ProcessStartupConfig_systemMemoryUsage);

    // We expect only one system memory limit
    if (numMemLimit > 1)
    {
        log::Log(Severity::WARN, "EcuCfgUtils::getStartupConfigLimits More than one system memory limit configured for process %s", processShortname.AsStr());
        return StdReturnType::GENERAL_ERROR;
    }

    if (numMemLimit == 1)
    {
        const bosch::vrte::ecucfg::IDataNode* dataNode = startupConfig->getContainerChildNode(EXM_constexpr::C_ProcessStartupConfig_systemMemoryUsage,0);

        if(dataNode != nullptr)
        {
            Integer memSize = dataNode->getAttributeIntValue(EXM_constexpr::A_ProcessStartupConfigSysMemUsage_memoryConsumption);
            if(memSize < 0)
            {
                log::Log(Severity::WARN, "Invalid system memory limit configured for process %s", processShortname.AsStr());
            }
            else
            {
                limits.memory = memSize;
            }     
        }
    }
    const bosch::vrte::ecucfg::IDataNode* dataNode = startupConfig->getAssociationTargetNode(EXM_constexpr::R_ProcessStartupConfig_resourceGroup);

    if(dataNode != nullptr)
    {

        const bosch::vrte::ecucfg::IDataNodeAttribute* dataNodeAttr = dataNode->getAttribute(EXM_constexpr::A_ResourceGroup_memUsage);  //SWS_EM_02102

        if(dataNodeAttr != nullptr)
        {
            Integer stackSize = dataNodeAttr->getIntValue();

            if(stackSize < 0)
            {
                log::Log(Severity::WARN, "Invalid stack memory limit configured for process %s", processShortname.AsStr());
            }
            else
            {
                limits.stack = stackSize;
            }
        }
        else
        {
            log::Log(Severity::WARN, "EcuCfgUtils::getStartupConfigLimits getAttribute nullptr returned %s", processShortname.AsStr());
        }
    }
    
    if(dataNode != nullptr)
    {

        const bosch::vrte::ecucfg::IDataNodeAttribute* dataNodeAttr = dataNode->getAttribute(EXM_constexpr::A_ResourceGroup_cpuUsage);  //SWS_EM_02103

        if(dataNodeAttr != nullptr)
        {
            Integer cpuSize = dataNodeAttr->getIntValue();

            if(cpuSize < 0)
            {
                log::Log(Severity::WARN, "Invalid stack memory limit configured for process %s", processShortname.AsStr());
            }
            else
            {
                limits.cpu = cpuSize;
            }
        }
        else
        {
            log::Log(Severity::WARN, "EcuCfgUtils::getStartupConfigLimits getAttribute nullptr returned %s", processShortname.AsStr());
        }
    }
    
    return StdReturnType::OK;
}


StdReturnType EcuCfgUtils::parseAndSplitArguments(const char* input, Options& output)
{
    if (nullptr == input)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    enum parse_state
    {
        NO_ARG,
        QUOTED,
        UNQUOTED
    };

    parse_state ps = NO_ARG;
    Option buffer;

    bool escaped = false;
    while (*input != '\0')
    {
        if ('\\' == *input && !escaped)
        {
            escaped = true;
        }
        else
        {
            switch (ps)
            {
                case NO_ARG:
                    if ('"' == *input && !escaped)
                    {
                        ps = QUOTED;
                    }
                    else if (' ' != *input)
                    {
                        TRY(buffer.TryAppendChar(*input));
                        ps = UNQUOTED;
                    }
                    else
                    {
                    }
                    break;
                case QUOTED:
                    if ('"' == *input && !escaped)
                    {
                        ps = NO_ARG;
                        TRY(output.try_push_back(buffer));
                        buffer.Clear();
                    }
                    else
                    {
                        TRY(buffer.TryAppendChar(*input));
                    }
                    break;

                case UNQUOTED:
                    if (' ' == *input)
                    {
                        ps = NO_ARG;
                        TRY(output.try_push_back(buffer));
                        buffer.Clear();
                    }
                    else if ('"' == *input && !escaped)
                    {
                        ps = QUOTED;
                        TRY(output.try_push_back(buffer));
                        buffer.Clear();
                    }
                    else
                    {
                        TRY(buffer.TryAppendChar(*input));
                    }
                    break;
                default:
                    break;
            }

            escaped = false;
        }
        input++; // PRQA S 3707 # Increment of pointer required to parse the input string.
    }

    if (!buffer.IsEmpty())
    {
        TRY(output.try_push_back(buffer));
    }

    return StdReturnType::OK;
}

StdReturnType EcuCfgUtils::StringToInts(const char* str, const char separator, utils::vector<Integer, ATTR_INT_LIST_MAX_LENGTH>& vInt)
{
    // The maximum size of the string is equal to the max number of integer values multiplied by the max number of digits per integer value plus the separator
    utils::String<ATTR_INT_LIST_MAX_LENGTH * 11UL> inputString;
    TRY_MSG(inputString.TrySetNonEmptyStr(str), "EcuCfgUtils::StringToInts - Failed initializing string");
    Integer currInt = -1;
    while (inputString.Contains(separator))
    {
        utils::String<11> subString;
        char tmpChar = '\0';
        TRY(subString.TrySetNonEmptyStr(inputString.TryFindReverse(separator)));
        // We still have to remove the prepending separator
        TRY(subString.TryRemove(tmpChar, 0U));
        // We don't have to check the removed character, String class is considered to work properly (tested in separate unit test)
        (void)tmpChar;
        // Now the string contains the plain integer
        TRY_MSG(subString.ToInt(currInt), "EcuCfgUtils::StringToInts - Failed converting string to integer");
        TRY_MSG(vInt.try_push_back(currInt), "EcuCfgUtils::StringToInts - Failed pushing integer");
        // We cut off the processed substring
        TRY_MSG(inputString.TryTruncate(inputString.Len() - (subString.Len() + 1U)), "EcuCfgUtils::StringToInts - Failed cutting off processed substring");
    };
    // If the string does not contain any separator, we can simply push the remaining integer
    TRY_MSG(inputString.ToInt(currInt), "EcuCfgUtils::StringToInts - Failed converting string to integer");
    TRY_MSG(vInt.try_push_back(currInt), "EcuCfgUtils::StringToInts - Failed pushing last integer");
    return StdReturnType::OK;
}

/// This method is needed by other calls in this same class in Linux.
StdReturnType EcuCfgUtils::StringToInts(const char* str, const char separator, exm::utils::vector<unsigned int, ATTR_INT_LIST_MAX_LENGTH>& vInt)
{
    // The maximum size of the string is equal to the max number of integer values multiplied by the max number of digits per integer value plus the separator
    utils::String<ATTR_INT_LIST_MAX_LENGTH * 11UL> inputString;
    TRY_MSG(inputString.TrySetNonEmptyStr(str), "EcuCfgUtils::StringToInts - Failed initializing string");
    Integer currInt = -1;
    while (inputString.Contains(separator))
    {
        utils::String<11> subString;
        char tmpChar = '\0';
        TRY(subString.TrySetNonEmptyStr(inputString.TryFindReverse(separator)));
        // We still have to remove the prepending separator
        TRY(subString.TryRemove(tmpChar, 0U));
        // We don't have to check the removed character, String class is considered to work properly (tested in separate unit test)
        (void)tmpChar;
        // Now the string contains the plain integer
        TRY_MSG(subString.ToInt(currInt), "EcuCfgUtils::StringToInts - Failed converting string to integer");
        TRY_MSG(vInt.try_push_back(currInt), "EcuCfgUtils::StringToInts - Failed pushing integer");
        // We cut off the processed substring
        TRY_MSG(inputString.TryTruncate(inputString.Len() - (subString.Len() + 1U)), "EcuCfgUtils::StringToInts - Failed cutting off processed substring");
    };
    // If the string does not contain any separator, we can simply push the remaining integer
    TRY_MSG(inputString.ToInt(currInt), "EcuCfgUtils::StringToInts - Failed converting string to integer");
    TRY_MSG(vInt.try_push_back(currInt), "EcuCfgUtils::StringToInts - Failed pushing last integer");
    return StdReturnType::OK;
}

StdReturnType EcuCfgUtils::TryPushShortNameAttr(const bosch::vrte::ecucfg::IDataNodeAttribute* nodeAttr, ShortNames& shortnames)
{
    if (nullptr != nodeAttr)
    {
        ShortName name;
        TRY_MSG(name.TrySetNonEmptyStr(nodeAttr->getValue()), "failed to initialize founction group name");
        TRY(shortnames.try_push_back(name));
    }
    else
    {
        log::Log(Severity::WARN, "node attribute is null");
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType EcuCfgUtils::TryPushEnvVarAttr(const bosch::vrte::ecucfg::IDataNodeAttribute* nodeAttrKey, const bosch::vrte::ecucfg::IDataNodeAttribute* nodeAttrVal, EnvVars& envVars)
{
    if ((nullptr != nodeAttrKey))
    {
        EnvVar var;
        TRY(var.TrySetNonEmptyStr(nodeAttrKey->getValue()));
        TRY(var.TryAppendChar('='));

        if (nullptr != nodeAttrVal)
        {
            TRY(var.TryAppendStr(nodeAttrVal->getValue()));
        }

        char uniqueVar = 1;
        //
        // As the machine variables are found both in SOTA and PLATFORM manifests
        // this is necessary as to ensure there are no duplicates.
        //
        for(const EnvVar& Evar : envVars)
        {
            if(Evar.Eq(var)) 
            {
                uniqueVar = 0;
                break;
            }
        }

        if(uniqueVar == 1)
            TRY(envVars.try_push_back(var));
    }
    else
    {
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType EcuCfgUtils::TryPushFgDepNode(const bosch::vrte::ecucfg::IDataNode* modeGroup, const bosch::vrte::ecucfg::IDataNode* modeDeclaration, FGDependencies& fgDeps)
{
    if ((nullptr != modeGroup) && (nullptr != modeDeclaration))
    {
        const bosch::vrte::ecucfg::IDataNodeAttribute* const attrModeGroup = modeGroup->getAttribute(EXM_constexpr::A_ModeGroup_shortName);

        if (nullptr != attrModeGroup)
        {
            ShortName fgName;
            ShortName fgStateName;
            TRY(fgName.TrySetNonEmptyStr(attrModeGroup->getValue()));
            TRY(fgStateName.TrySetNonEmptyStr(modeDeclaration->getContextKey()));
            FGDependency dependency = { fgName, fgStateName };
            TRY(fgDeps.try_push_back(dependency));
        }
        else
        {
            log::Log(Severity::WARN, "EcuCfgUtils::TryPushFgDepNode() - Failed getting mode group attribute");
        }
    }
    else
    {
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType EcuCfgUtils::TryPushExecDepAttr(const bosch::vrte::ecucfg::IDataNode* depNode, Dependencies& execDeps)
{

#ifdef EXM_AR_VERSION_R2011
    if (nullptr == depNode->getAttribute(EXM_constexpr::A_ProcessExecutionDependency_stateName) || nullptr == depNode->getContextKey())
    {
        return StdReturnType::GENERAL_ERROR;
    }

    ShortName processName;
    TRY(processName.TrySetNonEmptyStr(depNode->getContextKey()));
#elif defined EXM_AR_VERSION_R2111
    if (nullptr == depNode->getAttribute(EXM_constexpr::A_ProcessExecutionDependency_stateName) || nullptr == depNode->getAssociationTargetNode(EXM_constexpr::R_ProcessExecutionDependency_targetProcess))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    ShortName processName;

    const bosch::vrte::ecucfg::IDataNode* processNode = depNode->getAssociationTargetNode(EXM_constexpr::R_ProcessExecutionDependency_targetProcess);
    const bosch::vrte::ecucfg::IDataNodeAttribute* shortNameAttr = processNode->getAttribute(EXM_constexpr::A_Process_shortName);

    if(shortNameAttr == nullptr)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    TRY(processName.TrySetNonEmptyStr(shortNameAttr->getValue()));
#endif

    utils::String<10> runDepString;
    utils::String<10> termDepString;
    (void)runDepString.TrySetNonEmptyStr("Running");
    (void)termDepString.TrySetNonEmptyStr("Terminated");

    ldr::Dependency::Type depType = ldr::Dependency::Type::RUNNING;
    if (runDepString.Eq(depNode->getAttributeValue(EXM_constexpr::A_ProcessExecutionDependency_stateName)))
    {
        depType = ldr::Dependency::Type::RUNNING;
    }
    else if (termDepString.Eq(depNode->getAttributeValue(EXM_constexpr::A_ProcessExecutionDependency_stateName)))
    {
        depType = ldr::Dependency::Type::TERMINATED;
    }
    else
    {
        return StdReturnType::GENERAL_ERROR;
    }

    Dependency dependency = { processName, depType };

    TRY(execDeps.try_push_back(dependency));

    return StdReturnType::OK;
}

bool EcuCfgUtils::ShortNameEqualsAttrValue(const ShortName& shortname, const bosch::vrte::ecucfg::IDataNodeAttribute* const attr)
{
    // Check first validity of passed attr
    if (nullptr == attr)
    {
        return false;
    }
    if (nullptr == attr->getValue())
    {
        return false;
    }

    // Comparison to given ShortName
    if (shortname.Eq(attr->getValue()))
    {
        return true;
    }

    return false;
}
}
}
