//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      FlatCfgUtils.cpp
/// @brief     Implementation for the FlatCfg utils class
/// @copyright DENSO Corporation 2022
/// @author    Andreea Matis
//=============================================================================
#include "cfgldr/FlatCfgUtils.hpp"

namespace exm
{
namespace cfgldr
{

using namespace EXMFlatBuffer;
using namespace ara::core;

FlatCfgUtils::FlatCfgUtils()
    : IConfigLoaderDriver()
{

    LoadConfiguration();
}

FlatCfgUtils::~FlatCfgUtils(){
    UnLoadConfiguration();
}

void FlatCfgUtils::LoadConfiguration(){
    if(flatBufferParser.reloadConfiguration() != StdReturnType::OK){
        log::Log(Severity::ERROR, "FlatCfgUtils::getGloblEnvVars() - Could not load the configuration");
    } 

    // The method is called right after the initialization of the root node
    // So the global environment will be initialized before any process can start.
    if(getGlobalEnvVars(globalEnvironment) != StdReturnType::OK){
        log::Log(Severity::ERROR, "FlatCfgUtils::getGloblEnvVars() - Could not retrieve the global environment variables from machine config.");
    }
}

void FlatCfgUtils::UnLoadConfiguration() {
    if(globalEnvironment.size() != 0){
        globalEnvironment.clear();
    }
}

bool FlatCfgUtils::isOperational(){
    return (assertion() == StdReturnType::OK);
}

StdReturnType FlatCfgUtils::assertion(){
    return flatBufferParser.isOperational();
}

StdReturnType FlatCfgUtils::getGlobalEnvVars(EnvVars& envVars){
    TRY_MSG(assertion(), "config loader not initialized");

    const Machine* machineNode = flatBufferParser.getMachineNode();

    if(!machineNode){
        // No machine node, no problem
        return StdReturnType::OK;
    }

    const flatbuffers::Vector<flatbuffers::Offset<EnvironmentVariable>>* container = machineNode->environmentVariable();
    
    if(container != nullptr){
        for(unsigned i = 0 ; i < container->size(); i++) {
            const EnvironmentVariable* envVar = container->Get(i);

            if (envVar == nullptr){
                return StdReturnType::GENERAL_ERROR;
            }

            const flatbuffers::String* attrKey = envVar->key();
            const flatbuffers::String* attrValue = envVar->value();

            TRY(TryPushEnvVarAttr(attrKey, attrValue, envVars));
        }
    }

    return StdReturnType::OK;
} 

StdReturnType FlatCfgUtils::getModeGroupShortnames(ShortNames& modeGroupShortnames)
{
    return flatBufferParser.getModeGroupShortNames(modeGroupShortnames);
}

StdReturnType FlatCfgUtils::getModeDeclarationsOfModeGroup(const ShortName& modeGroupShortname, ShortNames& container){
    TRY_MSG(assertion(), "config loader not initialized");

    const ModeGroup* modeGroupNode = flatBufferParser.getModeGroupNode(modeGroupShortname);
    if ((modeGroupNode == nullptr) || (modeGroupNode->modeDeclaration() == nullptr)){
        log::Log(Severity::ERROR, "FlatCfgUtils::getModeDeclarationsOfModeGroup() - Failed getting mode group");
        return StdReturnType::GENERAL_ERROR;
    }

    for(unsigned i = 0; i < modeGroupNode->modeDeclaration()->size(); i++) {
        const ModeDeclaration* modeDeclarationNode = modeGroupNode->modeDeclaration()->Get(i);

        if(modeDeclarationNode != nullptr) {
            ShortName name;

            if(modeDeclarationNode->ruleContextKey() != nullptr){
                TRY_MSG(name.TrySetNonEmptyStr(modeDeclarationNode->ruleContextKey()->c_str()), "FlatCfgUtils::getModeDeclarationsOfModeGroup() - Failed setting mode decl string.");
                TRY_MSG(container.try_push_back(name), "FlatCfgUtils::getModeDeclarationsOfModeGroup() - Failed appending mode decl to container.");
            }
        }
        else {
            log::Log(Severity::ERROR, "FlatCfgUtils::getModeDeclarationsOfModeGroup() - Failed getting mode decl node");
            return StdReturnType::GENERAL_ERROR;
        }
    }

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getModeDeclarationArPath(const ShortName& modeGroupShortname, const ShortName& modeGroupDeclarationShortname, ShortName& modeDeclarationsArPath)
{
    TRY_MSG(assertion(), "config loader not initialized");

    const ModeGroup* modeGroupNode = flatBufferParser.getModeGroupNode(modeGroupShortname);
    if ((modeGroupNode == nullptr) || (modeGroupNode->modeDeclaration() == nullptr)){
        log::Log(Severity::ERROR, "FlatCfgUtils::getModeDeclarationArPath() - Failed getting mode group");
        return StdReturnType::GENERAL_ERROR;
    }


    for(unsigned i = 0; i < modeGroupNode->modeDeclaration()->size(); i++) {
        const ModeDeclaration* modeDeclarationNode = modeGroupNode->modeDeclaration()->Get(i);

        if(modeDeclarationNode != nullptr) {
            ShortName name;

            if(modeDeclarationNode->ruleContextKey() != nullptr){
                TRY_MSG(name.TrySetNonEmptyStr(modeDeclarationNode->ruleContextKey()->c_str()), "FlatCfgUtils::getModeDeclarationArPath() - Failed setting mode decl string.");

                if(name.Eq(modeGroupDeclarationShortname))
                {
                    if(modeDeclarationNode->autosarArPath() != nullptr) {
                        TRY_MSG(modeDeclarationsArPath.TrySetNonEmptyStr(modeDeclarationNode->autosarArPath()->c_str()), "FlatCfgUtils::getModeDeclarationArPath() - Failed setting ar path");
                    }
                    else {
                        log::Log(Severity::ERROR, "FlatCfgUtils::getModeDeclarationArPath() - Failed setting ArPath. ArPath is null.");
                        return StdReturnType::GENERAL_ERROR;
                    }
                }
            }
        }
        else {
            log::Log(Severity::ERROR, "FlatCfgUtils::getModeDeclarationArPath() - Failed getting mode decl node");
            return StdReturnType::GENERAL_ERROR;
        }
    }
    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getProcessShortnames(ShortNames& processShortnames)
{
    return flatBufferParser.getProcessShortNames(processShortnames);
}

StdReturnType FlatCfgUtils::getProcessConfig(const ShortName& processShortname, ProcessConfig& processConfig)
{
    TRY_MSG(assertion(), "config loader not initialized");

    log::Log(Severity::DEBUG, "Get process config for: %s", processShortname.AsStr());  

    const Process* processNode = flatBufferParser.getProcessNode(processShortname);

    if(processNode == nullptr){
        log::Log(Severity::ERROR, "FlatCfgUtils::getProcessConfig() - No process node found");
        return StdReturnType::INVALID_STATE;
    }
   
    TRY_MSG(getProcessConfigExecInfo(processNode, processConfig), "FlatCfgUtils::getProcessConfig - Failed reading in process execution config");

    TRY_MSG(getProcessConfigExecClientInfo(processNode, processConfig), "FlatCfgUtils::getProcessConfig - Failed reading in process execution client config");

    TRY_MSG(getProcessConfigSecurity(processNode, processConfig), "FlatCfgUtils::getProcessConfig - Failed reading in process security config");

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getProcessArPath(const ShortName& processShortname, ShortName& processArPath)
{
    TRY_MSG(assertion(), "config loader not initialized");

    log::Log(Severity::DEBUG, "Get process ar path for: %s", processShortname.AsStr());  

    const Process* processNode = flatBufferParser.getProcessNode(processShortname);

    if(processNode == nullptr){
        log::Log(Severity::ERROR, "FlatCfgUtils::getProcessConfig() - No process node found");
        return StdReturnType::INVALID_STATE;
    }

    const flatbuffers::String *attribute = processNode->autosarArPath();
    if (attribute != nullptr){
        const std::string arPath = attribute->c_str();
        TRY_MSG(processArPath.TrySetNonEmptyStr(attribute->c_str()), "failed to read AR path; please check the size or the value"); 
        return StdReturnType::OK;
    }
    return StdReturnType::GENERAL_ERROR;
}

StdReturnType FlatCfgUtils::getProcessConfigExecInfo(const Process* processNode, ProcessConfig& processConfig){   
    const flatbuffers::String *attribute = processNode->vrte_path(); 

    if (attribute != nullptr){
        const std::string processPath = attribute->c_str();
        uint32_t maxLen = processConfig.exeArPath.MaxLen();   

        if(processPath.length() > maxLen){
            log::Log(Severity::ERROR, "The executable path is longer than is allowed.");
            return StdReturnType::GENERAL_ERROR;
        }

        TRY_MSG(processConfig.exeArPath.TrySetNonEmptyStr(attribute->c_str()), "failed to read executable path; please check the size or the value");
    }
    else{
        log::Log(Severity::WARN, "path attribute not available");
        return StdReturnType::GENERAL_ERROR;
    }

    attribute = processNode->executable_name();
    if (attribute != nullptr){
        TRY(processConfig.exeName.TrySetNonEmptyStr(attribute->c_str()));
    }
    else{
        return StdReturnType::GENERAL_ERROR;
    }

    attribute = processNode->executable_version();
    if (attribute != nullptr){
        TRY(processConfig.exeVersion.TrySetStr(attribute->c_str()));
    }

    attribute = processNode->vrte_coremask();
    if (attribute != nullptr){
        uint32_t coremask = std::stoi(attribute->c_str());
        if (0 >= coremask){
            return StdReturnType::INVALID_STATE;
        }

        processConfig.coreMask = coremask;
    }

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getProcessConfigExecClientInfo(const Process* processNode, ProcessConfig& processConfig){
    TRY_MSG(assertion(), "config loader not initialized");
    
    auto reportingBehavior = processNode->executable_reportingBehavior();

    if (reportingBehavior == 0){
        processConfig.reportsProcessState = true;
    }
    else if (reportingBehavior == 1){
        processConfig.reportsProcessState = false;
    }
    else{
        log::Log(Severity::WARN, "unexpected reporting behavior: '%d'", reportingBehavior);
        return StdReturnType::GENERAL_ERROR;
    }
    log::Log(Severity::DEBUG, "reporting behavior: '%d' ", reportingBehavior);

    const flatbuffers::String *attribute = processNode->functionClusterAffiliation();
    if (attribute != nullptr){
        TRY(processConfig.processFCAffiliation.TrySetNonEmptyStr(attribute->c_str()));
    }

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getProcessConfigSecurity(const Process* processNode, ProcessConfig& processConfig){
    processConfig.uid = processNode->vrte_uid();
    processConfig.gid = processNode->vrte_gid();

    // Security Type
    const flatbuffers::String *attribute = processNode->vrte_securityPolicyDetails();
    if (attribute != nullptr){
        TRY(processConfig.secPolTypeName.TrySetNonEmptyStr(attribute->c_str()));
    }

    // Security Groups
    TRY_MSG(getProcessConfigSecurityGroups(processNode, processConfig), "FlatCfgUtils::getProcessConfigSecurity - Failed reading in process security groups");

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getProcessConfigSecurityGroups(const Process* processNode, ProcessConfig& processConfig){
     TRY_MSG(assertion(), "config loader not initialized");

    const flatbuffers::Vector<flatbuffers::Offset<ProcessSgid>>* container = processNode->vrte_sgids();
    
    if(container != nullptr){
        for(unsigned i = 0 ; i < container->size(); i++) {
           const ProcessSgid* sgidsNode = container->Get(i);

            if(sgidsNode != nullptr) {
                uint32_t attribute = sgidsNode->vrte_sgid();

                TRY(processConfig.sgids.try_push_back(attribute));
            }
        }    
    }

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getStartupConfigEnvVars(const char* const processShortname, const char* const startupConfigShortname, EnvVars& envVars){
    TRY_MSG(assertion(), "config loader not initialized");

    const ProcessStartupConfig* processStartupConfigNode = nullptr;
    TRY_MSG(getStartupConfigNodeFromStrings(processShortname, startupConfigShortname, processStartupConfigNode), "FlatCfgUtils - Couldn't receive startup config node");

    const flatbuffers::Vector<flatbuffers::Offset<EnvironmentVariable>>* container = processStartupConfigNode->environmentVariable();

    if(container != nullptr){
        for(unsigned i = 0 ; i < container->size(); i++) {
            const EnvironmentVariable* envVar = container->Get(i);

            if (envVar == nullptr){
                return StdReturnType::GENERAL_ERROR;
            }

            const flatbuffers::String* attrKey = envVar->key();
            const flatbuffers::String* attrValue = envVar->value();

            TRY(TryPushEnvVarAttr(attrKey, attrValue, envVars));
        }      
    }

    TRY(buildStartupConfigEnvVars(envVars));

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getStartupConfigNodeFromStrings(const char* const processShortname, const char* const startupConfigShortname, const ProcessStartupConfig*& startupConfig){
    ShortName processShortnameInternal;
    TRY(processShortnameInternal.TrySetNonEmptyStr(processShortname));
    ShortName startupConfigShortnameInternal;
    TRY(startupConfigShortnameInternal.TrySetNonEmptyStr(startupConfigShortname));
    
    TRY(getStartupConfigNodeFromShortnames(processShortnameInternal, startupConfigShortnameInternal, startupConfig));

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getStartupConfigNodeFromShortnames(const ShortName& processShortName, const ShortName& startupConfigShortname, const ProcessStartupConfig*& startupConfig){
    // we assume rootNode was checked by the caller!
    if (processShortName.IsEmpty() || startupConfigShortname.IsEmpty()){
        return StdReturnType::INVALID_ARGUMENTS;
    }
    
    const Process* processNode = flatBufferParser.getProcessNode(processShortName);

    if(processNode == nullptr){
        log::Log(Severity::ERROR, "FlatCfgUtils::getStartupConfigNodeFromShortnames() - No process node found");
        return StdReturnType::INVALID_STATE;
    }

    const flatbuffers::Vector<flatbuffers::Offset<ProcessStartupConfig>>* container = processNode->startupConfig();
    
    if(container != nullptr){
        for(unsigned i = 0 ; i < container->size(); i++) {
            const ProcessStartupConfig* startupConfigNode = container->Get(i);

            if(startupConfigNode != nullptr) {
                const flatbuffers::String* attribute = startupConfigNode->shortName();
                if(attribute == nullptr){
                    log::Log(Severity::ERROR, "FlatCfgUtils::getStartupConfigNodeFromShortnames() - Failed getting ProcessStartupConfig(%u).shortName.", i);
                    return StdReturnType::GENERAL_ERROR;
                }

                IConfigLoaderDriver::ShortName name;
                if(name.TrySetNonEmptyStr(attribute->c_str()) != StdReturnType::OK) {
                    // Could not convert short name, skip process.
                    continue;
                }

                if (name.Compare(startupConfigShortname) == 0){
                    startupConfig = startupConfigNode;
                    return StdReturnType::OK;
                }       
            }
            else{
                return StdReturnType::GENERAL_ERROR;
            }
        }
    }
    else{
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::GENERAL_ERROR;
}

StdReturnType FlatCfgUtils::TryPushEnvVarAttr(const flatbuffers::String* nodeAttrKey, const flatbuffers::String* nodeAttrVal, EnvVars& envVars){
    if (nodeAttrKey != nullptr)
    {
        EnvVar var;
        TRY(var.TrySetNonEmptyStr(nodeAttrKey->c_str()));
        TRY(var.TryAppendChar('='));

        if (nodeAttrVal != nullptr){
            TRY(var.TryAppendStr(nodeAttrVal->c_str()));
        }

        bool uniqueVar { true };
        // As the machine variables are found both in SOTA and PLATFORM manifests
        // this is necessary as to ensure there are no duplicates.
        for(const EnvVar& Evar : envVars){
            if(Evar.Eq(var)) {
                uniqueVar = false;
                break;
            }
        }

        if (uniqueVar)
        {
            TRY(envVars.try_push_back(var));
        }
    }
    else{
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::buildStartupConfigEnvVars(EnvVars& envVars){
    size_t index = 0;
    bool varFound = false;
    EnvVar globalKey;
    EnvVar localKey;

    for(EnvVar env : globalEnvironment){
        TRY_MSG(env.TryGetCharIndex('=', index), "FlatCfgUtils::buildStartupConfigEnv Encountered an invalid environment variable.");
        TRY_MSG(env.TryGetSubString(0, index, globalKey), "FlatCfgUtils::buildStartupConfigEnv Couldn't get key of environment variable.");

        varFound = false;

        for(EnvVar var : envVars){
            TRY_MSG(var.TryGetCharIndex('=', index), "FlatCfgUtils::buildStartupConfigEnv Encountered an invalid environment variable.");
            TRY_MSG(var.TryGetSubString(0, index, localKey), "FlatCfgUtils::buildStartupConfigEnv Couldn't get key of environment variable.");

            if(localKey.Eq(globalKey)){
                varFound = true;
                break;
            }
        }

        if(!varFound){
            TRY(envVars.try_push_back(env));
        }    
    }

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getStartupConfigExecutionDependencies(const char* const processShortname, const char* const startupConfigShortname, Dependencies& deps){
    TRY_MSG(assertion(), "config loader not initialized");

    const ProcessStartupConfig* startupConfigNode = nullptr;
    TRY_MSG(getStartupConfigNodeFromStrings(processShortname, startupConfigShortname, startupConfigNode), "FLatCfgUtils - Couldn't receive startup config node");

    const flatbuffers::Vector<flatbuffers::Offset<ProcessExecutionDependency>>* container = startupConfigNode->executionDependency();

    if(container != nullptr){
        for(unsigned i = 0 ; i < container->size(); i++) {
            const ProcessExecutionDependency* dep = container->Get(i);

            if (dep != nullptr){
                TRY(TryPushExecDepAttr(dep, deps));
            }
        }        
    }  
    else{
        // If the container is NULL, then we have no dependencies
        // Therefore no problem.
        return StdReturnType::OK;
    }  

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::TryPushExecDepAttr(const ProcessExecutionDependency* depNode, Dependencies& execDeps){
    if ((depNode->stateName() == nullptr) || (depNode->targetProcess() == nullptr)){
        return StdReturnType::GENERAL_ERROR;
    }

    ShortName processName; 

    const Process* processNode = depNode->targetProcess();
    const flatbuffers::String* shortNameAttribute = processNode->shortName();

    if(shortNameAttribute == nullptr){
        return StdReturnType::GENERAL_ERROR;
    }    

    TRY(processName.TrySetNonEmptyStr(shortNameAttribute->c_str()));

    utils::String<10> runDepString;
    utils::String<10> termDepString;
    (void)runDepString.TrySetNonEmptyStr("Running");
    (void)termDepString.TrySetNonEmptyStr("Terminated");

    ldr::Dependency::Type depType = ldr::Dependency::Type::RUNNING;

    if (runDepString.Eq(depNode->stateName()->c_str())){
        depType = ldr::Dependency::Type::RUNNING;
    }
    else if (termDepString.Eq(depNode->stateName()->c_str())){
        depType = ldr::Dependency::Type::TERMINATED;
    }
    else{
        return StdReturnType::GENERAL_ERROR;
    }

    Dependency dependency = {processName, depType};

    TRY(execDeps.try_push_back(dependency));

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getStartupConfigLimits(const ShortName& processShortname, const ShortName& startupConfigShortname, Limits& limits){
    TRY_MSG(assertion(), "config loader not initialized");

    const ProcessStartupConfig* startupConfig = nullptr;
    TRY_MSG(getStartupConfigNodeFromShortnames(processShortname, startupConfigShortname, startupConfig), "FLatCfgUtils - Couldn't receive startup config node");

    const flatbuffers::Vector<flatbuffers::Offset<ProcessStartupConfigHeapUsage>>* containerCHU = startupConfig->heapUsage();

    if(containerCHU != nullptr){
        const ProcessStartupConfigHeapUsage* heapUsage = containerCHU->Get(0);

        if(heapUsage != nullptr){
            Integer heapSize = heapUsage->memoryConsumption();
            if(heapSize < 0){
                log::Log(Severity::WARN, "Invalid heap memory limit configured for process %s", processShortname.AsStr());
            }
            else{
                limits.heap = heapSize;
            }
        }
        else{
            log::Log(Severity::WARN, "FlatCfgUtils::getStartupConfigLimits heap usage nullptr returned %s", processShortname.AsStr());
        }
    }

    const flatbuffers::Vector<flatbuffers::Offset<ProcessStartupConfigSysMemUsage>>* containerSMU = startupConfig->systemMemoryUsage();
    
    if(containerSMU != nullptr){
        const ProcessStartupConfigSysMemUsage* sysMemUsage = containerSMU->Get(0);

        if(sysMemUsage != nullptr){
            Integer memSize = sysMemUsage->memoryConsumption();
            if(memSize < 0){
                log::Log(Severity::WARN, "Invalid system memory limit configured for process %s", processShortname.AsStr());
            }
            else{
                limits.memory = memSize;
            }
        }
        else{
            log::Log(Severity::WARN, "FlatCfgUtils::getStartupConfigLimits sysMemUsage nullptr returned %s", processShortname.AsStr());
        }    
    }

    const ResourceGroup* resourceGroup = startupConfig->resourceGroup();

    if(resourceGroup != nullptr) {
        Integer stackSize = resourceGroup->memUsage();
        Integer cpuSize = resourceGroup->cpuUsage();
        if(stackSize < 0){
            log::Log(Severity::WARN, "Invalid stack memory limit configured for process %s", processShortname.AsStr());
        }
        else{
            limits.stack = stackSize;
        }

        if(cpuSize < 0){
            log::Log(Severity::WARN, "Invalid cpu limit configured for process %s", processShortname.AsStr());
        }
        else{
            limits.cpu = cpuSize;
        }

    }
    else{
        log::Log(Severity::WARN, "FlatCfgUtils::getStartupConfigLimits resource group nullptr returned %s", processShortname.AsStr());
    }
    
    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getStartupConfigModeDependencies(const char* const processShortname, const char* const startupConfigShortname, FGDependencies& deps){
    TRY_MSG(assertion(), "config loader not initialized");

    const ProcessStartupConfig* startupConfigNode = nullptr;
    TRY_MSG(getStartupConfigNodeFromStrings(processShortname, startupConfigShortname, startupConfigNode), "FlatCfgUtils - Couldn't receive startup config node");
    
    const flatbuffers::Vector<flatbuffers::Offset<ProcessFunctionGroupStateDependency>>* container = startupConfigNode->functionGroupStateDependency();

    if(container != nullptr){
        for(unsigned i = 0 ; i < container->size(); i++) {
            const ProcessFunctionGroupStateDependency* fgsDependency = container->Get(i);

            if (fgsDependency != nullptr){
                const ModeGroup* modeGroup = fgsDependency->stateMachine();
                const ModeDeclaration* modeDeclaration = fgsDependency->stateDeclaration();
                TRY(TryPushFgDepNode(modeGroup, modeDeclaration, deps));
            }
        } 
    } 

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::TryPushFgDepNode(const ModeGroup* modeGroup, const ModeDeclaration* modeDeclaration, FGDependencies& fgDeps){
    if ((modeGroup != nullptr) && (modeDeclaration != nullptr)){
        const flatbuffers::String* attrModeGroupNode = modeGroup->shortName();

        if (attrModeGroupNode != nullptr){
            ShortName fgName;
            ShortName fgStateName;
            TRY(fgName.TrySetNonEmptyStr(attrModeGroupNode->c_str()));
            if(modeDeclaration->ruleContextKey() != nullptr){
                TRY(fgStateName.TrySetNonEmptyStr(modeDeclaration->ruleContextKey()->c_str()));
            }
            else{
                log::Log(Severity::ERROR, "FlatCfgUtils::TryPushFgDepNode() - Failed getting mode decl string.");
                return StdReturnType::GENERAL_ERROR;
            }
            FGDependency dependency = {fgName, fgStateName};
            TRY(fgDeps.try_push_back(dependency));
        }
        else{
            log::Log(Severity::WARN, "FlatCfgUtils::TryPushFgDepNode() - Failed getting mode group attribute");
        }
    }
    else{
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getStartupConfigOptions(const char* const processShortname, const char* const startupConfigShortname, Options& options){
    TRY_MSG(assertion(), "config loader not initialized");

    const ProcessStartupConfig* startupConfigNode = nullptr;
    TRY_MSG(getStartupConfigNodeFromStrings(processShortname, startupConfigShortname, startupConfigNode), "FlatCfgUtils - Couldn't receive startup config node");

    const flatbuffers::Vector<flatbuffers::Offset<ProcessArgument>>* container = startupConfigNode->processArgument();

    if(container != nullptr){
        for(unsigned i = 0 ; i < container->size(); i++) {
            const ProcessArgument* option = container->Get(i);
        
            if (option != nullptr){
                const flatbuffers::String* attribute = option->argument();
                if(attribute != nullptr){
                    Option buffer;
                    // improve return value handling.
                    static_cast<void>(buffer.TrySetNonEmptyStr(attribute->c_str()));
                    TRY(options.try_push_back(buffer));                
                }
            }
        }
    }    

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getStartupConfigScheduling(const ShortName& processShortname, const ShortName& startupConfigShortname, Scheduling& scheduling){
    TRY_MSG(assertion(), "config loader not initialized");

    const ProcessStartupConfig* startupConfig = nullptr;
    TRY(getStartupConfigNodeFromShortnames(processShortname, startupConfigShortname, startupConfig));

    const flatbuffers::String* attribute = startupConfig->schedulingPriority();
    
    if (attribute != nullptr){
        const Integer prio = std::stoi(attribute->c_str());
        scheduling.isSetPrio = true;
        scheduling.prio = prio;
    }
    else
    {
        // default value
        log::Log(Severity::WARN, "Scheduling priority could not be retrieved, default value will be used");
    }

    ShortName policyString;
    attribute = startupConfig->schedulingPolicy();

    if (!attribute) {
        log::Log(Severity::WARN, "Scheduling policy could not be retrieved, default value will be used");
        return StdReturnType::OK;
    }

    // improve return value handling.
    static_cast<void>(policyString.TrySetStr(attribute->c_str()));

    if (!policyString.IsEmpty()){
        scheduling.isSetPolicy = true;
        if (policyString.Eq("SCHED_FIFO")){
            scheduling.policy = SCHED_FIFO;
        }
        else if (policyString.Eq("SCHED_RR")){
            scheduling.policy = SCHED_RR;
        }
        else if (policyString.Eq("SCHED_OTHER")){
            scheduling.policy = SCHED_OTHER;
        }
        else{
            log::Log(Severity::WARN, "scheduling policy '%s' not supported", policyString.AsStr());
            // set invalid value
            scheduling.policy = -1;
        }
    }

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getStartupConfigTerminationBehavior(const ShortName& processShortname, const ShortName& startupConfigShortname, ProcessConfig& processConfig){
    TRY_MSG(assertion(), "config loader not initialized");

    const ProcessStartupConfig* startupConfigNode = nullptr;
    TRY(getStartupConfigNodeFromShortnames(processShortname, startupConfigShortname, startupConfigNode));
    
    ShortName terminationBehaviourStr;
    TerminationBehaviorEnum terminationBehavior = startupConfigNode->terminationBehavior();
    if (terminationBehavior == 0){
        processConfig.isOneShot = false;
    }
    else if (terminationBehavior == 1){
        processConfig.isOneShot = true;
    }
    else{
        log::Log(Severity::WARN, "terminationBehaviourStr '%s' not supported", terminationBehaviourStr.AsStr());
        return StdReturnType::GENERAL_ERROR;
    }
    
    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getStartupConfigShortnamesOfProcess(const ShortName& processShortname, ShortNames& startupConfigShortnames){
    TRY_MSG(assertion(), "config loader not initialized");
    
    const Process* processNode = flatBufferParser.getProcessNode(processShortname);

    if(processNode != nullptr){
        const flatbuffers::Vector<flatbuffers::Offset<ProcessStartupConfig>>* container = processNode->startupConfig(); 

        if(container != nullptr){
            for(unsigned i = 0 ; i < container->size(); i++) {
                const ProcessStartupConfig* startupConfigNode = container->Get(i);

                if (startupConfigNode != nullptr){
                    const flatbuffers::String* attribute = startupConfigNode->shortName();
                    TRY_MSG(TryPushShortNameAttr(attribute, startupConfigShortnames), "FlatCfgUtils::getStartupConfigShortnamesOfProcess() - Failed to add StartupConfig short name");
                }
                else{
                    return StdReturnType::GENERAL_ERROR;
                }
            }
        } 
    }
    else {
        log::Log(Severity::ERROR, "FlatCfgUtils::getStartupConfigShortnamesOfProcess() - Failed to get the process node.");
        return StdReturnType::GENERAL_ERROR;
    }
    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::TryPushShortNameAttr(const flatbuffers::String* stringAttribute, ShortNames& shortnames){
    TRY_MSG(assertion(), "config loader not initialized");

    if (stringAttribute != nullptr){
        ShortName name;
        TRY_MSG(name.TrySetNonEmptyStr(stringAttribute->c_str()), "failed to initialize function group name");
        TRY(shortnames.try_push_back(name));
    }
    else{
        log::Log(Severity::WARN, "node attribute is null");
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getStartupConfigTimeouts(const ShortName& processShortname, const ShortName& startupConfigShortname, Timeout& timeouts){
    TRY_MSG(assertion(), "config loader not initialized");

    const ProcessStartupConfig* startupConfig = nullptr;
    TRY_MSG(getStartupConfigNodeFromShortnames(processShortname, startupConfigShortname, startupConfig), "FlatCfgUtils - Couldn't receive startup config node");

    timeouts.exitTimeoutMs = startupConfig->exitTimeoutValue();
    timeouts.enterTimeoutMs = startupConfig->enterTimeoutValue();

    log::Log(Severity::DEBUG, "timeout (%d, %d)", timeouts.enterTimeoutMs, timeouts.exitTimeoutMs);

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getNumberOfRestartAttempts(const ShortName& processShortname, uint32_t& numberOfRestartAttempts) {
    TRY_MSG(assertion(), "config loader not initialized");

    const Process* processNode = flatBufferParser.getProcessNode(processShortname);
    
    if(processNode != nullptr){
        numberOfRestartAttempts = processNode->numberOfRestartAttempts();
    }
    else {
        log::Log(Severity::ERROR, "FlatCfgUtils::getNumberOfRestartAttempts - Failed to get the process node.");
            return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::getStartupConfigExecutionError(const ShortName& processShortname, const ShortName& startupConfigShortname, uint32_t& executionError){
    TRY_MSG(assertion(), "config loader not initialized");

    const ProcessStartupConfig* startupConfigNode = nullptr;
    TRY_MSG(getStartupConfigNodeFromShortnames(processShortname, startupConfigShortname, startupConfigNode), "FlatCfgUtils - Couldn't receive startup config node");

    const flatbuffers::String* attribute = startupConfigNode->executionError();

    if (attribute != nullptr){
        executionError = std::stoi(attribute->c_str());
    }
    else{
        executionError = 1U;
        log::Log(Severity::DEBUG, "executionError not set"); //set default value
    }
    
    return StdReturnType::OK;
}

StdReturnType FlatCfgUtils::parseAndSplitArguments(const char* input, Options& output){
    if (input == nullptr ){
        return StdReturnType::INVALID_ARGUMENTS;
    }

    enum parse_state{
        NO_ARG,
        QUOTED,
        UNQUOTED
    };

    parse_state ps = NO_ARG;
    Option buffer;

    bool escaped = false;
    while (*input != '\0'){
        if ((*input == '\\') && !escaped){
            escaped = true;
        }
        else{
            switch (ps){
                case NO_ARG:
                    if ((*input == '"') && !escaped){
                        ps = QUOTED;
                    }
                    else if (*input != ' '){
                        TRY(buffer.TryAppendChar(*input));
                        ps = UNQUOTED;
                    }
                    break;
                case QUOTED:
                    if ((*input == '"') && !escaped){
                        ps = NO_ARG;
                        TRY(output.try_push_back(buffer));
                        buffer.Clear();
                    }
                    else{
                        TRY(buffer.TryAppendChar(*input));
                    }
                    break;

                case UNQUOTED:
                    if (*input == ' '){
                        ps = NO_ARG;
                        TRY(output.try_push_back(buffer));
                        buffer.Clear();
                    }
                    else if ((*input == ' ') && !escaped){
                        ps = QUOTED;
                        TRY(output.try_push_back(buffer));
                        buffer.Clear();
                    }
                    else{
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

    if (!buffer.IsEmpty()){
        TRY(output.try_push_back(buffer));
    }

    return StdReturnType::OK;
}






}
}
