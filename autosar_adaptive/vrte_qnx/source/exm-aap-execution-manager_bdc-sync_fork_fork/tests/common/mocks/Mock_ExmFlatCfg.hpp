
//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.

//====================================================================================

#ifndef MOCK_FLAT_BUFFER_HPP_INCLUDED
#define MOCK_FLAT_BUFFER_HPP_INCLUDED

#include "ara/core/vector.h"
#include "cfgldr/ar-21-11/exm_flatcfg_generated.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace EXMFlatBuffer
{
EXMEcuCfg::EXMEcuCfg() {}
ModeGroup::ModeGroup() {}
ModeDeclaration::ModeDeclaration() {}
Machine::Machine() {}
Process::Process() {}
ProcessStartupConfig::ProcessStartupConfig() {}
ProcessFunctionGroupStateDependency::ProcessFunctionGroupStateDependency() {}
ProcessExecutionDependency::ProcessExecutionDependency() {}
EnvironmentVariable::EnvironmentVariable() {}
ProcessArgument::ProcessArgument() {}
ProcessSgid::ProcessSgid() {}
ProcessStartupConfigHeapUsage::ProcessStartupConfigHeapUsage() {}
ProcessStartupConfigSysMemUsage::ProcessStartupConfigSysMemUsage() {}
OsModuleInstantiation::OsModuleInstantiation() {}
ResourceGroup::ResourceGroup() {}
ProcessResourceNeeds::ProcessResourceNeeds() {}

class MockEXMEcuCfg : public EXMFlatBuffer::EXMEcuCfg
{
public:
    MockEXMEcuCfg() : EXMFlatBuffer::EXMEcuCfg() {}
    MOCK_METHOD((const ara::core::String*), functionCluster, (), (const));
    MOCK_METHOD((int32_t), versionMajor, (), (const));
    MOCK_METHOD((int32_t), versionMinor, (), (const));
    MOCK_METHOD((const FlatBufferVector<EXMFlatBuffer::ModeGroup*>*), ModeGroup, (), (const));
    MOCK_METHOD((const FlatBufferVector<EXMFlatBuffer::Process*>*), Process, (), (const));
    MOCK_METHOD((const FlatBufferVector<EXMFlatBuffer::Machine*>*), Machine, (), (const));
};

static MockEXMEcuCfg* s_mockEXMEcuCfg_p;

const ara::core::String* EXMEcuCfg::functionCluster() const
{
    return s_mockEXMEcuCfg_p->functionCluster();
}

int32_t EXMEcuCfg::versionMajor() const
{
    return s_mockEXMEcuCfg_p->versionMajor();
}

int32_t EXMEcuCfg::versionMinor() const
{
    return s_mockEXMEcuCfg_p->versionMinor();
}

const FlatBufferVector<EXMFlatBuffer::ModeGroup*>* EXMEcuCfg::ModeGroup() const
{
    return s_mockEXMEcuCfg_p->ModeGroup();
}

const FlatBufferVector<EXMFlatBuffer::Process*>* EXMEcuCfg::Process() const
{
    return s_mockEXMEcuCfg_p->Process();
}

const FlatBufferVector<EXMFlatBuffer::Machine*>* EXMEcuCfg::Machine() const
{
    return s_mockEXMEcuCfg_p->Machine();
}

class MockModeGroup : public EXMFlatBuffer::ModeGroup
{
public:
    MockModeGroup() : EXMFlatBuffer::ModeGroup() {}
    MOCK_METHOD((const ara::core::String*), ruleContextKey, (), (const));
    MOCK_METHOD((const ara::core::String*), shortName, (), (const));
    MOCK_METHOD((const ara::core::String*), initialMode_name, (), (const));
    MOCK_METHOD((const ara::core::String*), initialMode_value, (), (const));
    MOCK_METHOD((const FlatBufferVector<EXMFlatBuffer::ModeDeclaration*>*), modeDeclaration, (), (const));
};

static MockModeGroup* s_mockModeGroup_p;

const ara::core::String* ModeGroup::ruleContextKey() const
{
    return s_mockModeGroup_p->ruleContextKey();
}

const ara::core::String* ModeGroup::shortName() const
{
    return s_mockModeGroup_p->shortName();
}

const ara::core::String* ModeGroup::initialMode_name() const
{
    return s_mockModeGroup_p->initialMode_name();
}

const ara::core::String* ModeGroup::initialMode_value() const
{
    return s_mockModeGroup_p->initialMode_value();
}

const FlatBufferVector<EXMFlatBuffer::ModeDeclaration*>* ModeGroup::modeDeclaration() const
{
    return s_mockModeGroup_p->modeDeclaration();
}

class MockModeDeclaration : public EXMFlatBuffer::ModeDeclaration
{
public:
    MockModeDeclaration() : EXMFlatBuffer::ModeDeclaration() {}
    MOCK_METHOD((const ara::core::String*), ruleContextKey, (), (const));
    MOCK_METHOD((const ara::core::String*), modeValue, (), (const));
    MOCK_METHOD((const ara::core::String*), autosarArPath, (), (const));
};

static MockModeDeclaration* s_mockModeDeclaration_p;

const ara::core::String* ModeDeclaration::ruleContextKey() const
{
    return s_mockModeDeclaration_p->ruleContextKey();
}

const ara::core::String* ModeDeclaration::modeValue() const
{
    return s_mockModeDeclaration_p->modeValue();
}

const ara::core::String* ModeDeclaration::autosarArPath() const
{
    return s_mockModeDeclaration_p->autosarArPath();
}

class MockMachine : public EXMFlatBuffer::Machine
{
public:
    MockMachine() : EXMFlatBuffer::Machine() {}
    MOCK_METHOD((const ara::core::String*), ruleContextKey, (), (const));
    MOCK_METHOD((const ara::core::String*), shortName, (), (const));
    MOCK_METHOD((uint32_t), defaultEnterTimeoutValue, (), (const));
    MOCK_METHOD((uint32_t), defaultExitTimeoutValue, (), (const));
    MOCK_METHOD((const ara::core::String*), vrte_securityPolicy, (), (const));
    MOCK_METHOD((EXMFlatBuffer::TrustedPlatformExecutableLaunchBehaviorEnum), trustedPlatformExecutableLaunchBehavior, (), (const));
    MOCK_METHOD((const FlatBufferVector<EXMFlatBuffer::OsModuleInstantiation*>*), osModuleInstantiation, (), (const));
    MOCK_METHOD((const FlatBufferVector<EXMFlatBuffer::EnvironmentVariable*>*), environmentVariable, (), (const));
};

static MockMachine* s_mockMachine_p;

const ara::core::String* Machine::ruleContextKey() const
{
    return s_mockMachine_p->ruleContextKey();
}

const ara::core::String* Machine::shortName() const
{
    return s_mockMachine_p->shortName();
}

uint32_t Machine::defaultEnterTimeoutValue() const
{
    return s_mockMachine_p->defaultEnterTimeoutValue();
}

uint32_t Machine::defaultExitTimeoutValue() const
{
    return s_mockMachine_p->defaultExitTimeoutValue();
}

const ara::core::String* Machine::vrte_securityPolicy() const
{
    return s_mockMachine_p->vrte_securityPolicy();
}

EXMFlatBuffer::TrustedPlatformExecutableLaunchBehaviorEnum Machine::trustedPlatformExecutableLaunchBehavior() const
{
    return s_mockMachine_p->trustedPlatformExecutableLaunchBehavior();
}
const FlatBufferVector<EXMFlatBuffer::OsModuleInstantiation*>* Machine::osModuleInstantiation() const
{
    return s_mockMachine_p->osModuleInstantiation();
}
const FlatBufferVector<EXMFlatBuffer::EnvironmentVariable*>* Machine::environmentVariable() const
{
    return s_mockMachine_p->environmentVariable();
}

class MockProcess : public EXMFlatBuffer::Process
{
public:
    MockProcess() : EXMFlatBuffer::Process() {}
    MOCK_METHOD((const ara::core::String*), ruleContextKey, (), (const));
    MOCK_METHOD((const ara::core::String*), shortName, (), (const));
    MOCK_METHOD((const ara::core::String*), stateMachine_name, (), (const));
    MOCK_METHOD((const ara::core::String*), executable_name, (), (const));
    MOCK_METHOD((const ara::core::String*), stateMachine_prototypeName, (), (const));
    MOCK_METHOD((uint32_t), numberOfRestartAttempts, (), (const));
    MOCK_METHOD((bool), preMapping, (), (const));
    MOCK_METHOD((uint32_t), deterministicClient_cycleTimeValue, (), (const));
    MOCK_METHOD((uint32_t), deterministicClient_numberOfWorkers, (), (const));
    MOCK_METHOD((const ara::core::String*), functionClusterAffiliation, (), (const));
    MOCK_METHOD((const ara::core::String*), vrte_coremask, (), (const));
    MOCK_METHOD((uint32_t), vrte_uid, (), (const));
    MOCK_METHOD((uint32_t), vrte_gid, (), (const));
    MOCK_METHOD((bool), vrte_isSetUid, (), (const));
    MOCK_METHOD((bool), vrte_isSetGid, (), (const));
    MOCK_METHOD((const ara::core::String*), vrte_hashValue, (), (const));
    MOCK_METHOD((const ara::core::String*), vrte_hashAlgorithm, (), (const));
    MOCK_METHOD((bool), vrte_qnxOnly, (), (const));
    MOCK_METHOD((bool), vrte_linuxOnly, (), (const));
    MOCK_METHOD((const ara::core::String*), vrte_path, (), (const));
    MOCK_METHOD((bool), vrte_isOneShot, (), (const));
    MOCK_METHOD((uint32_t), executable_minimumTimerGranularity, (), (const));
    MOCK_METHOD((const ara::core::String*), executable_version, (), (const));
    MOCK_METHOD((uint32_t), vrte_logTraceMaxFileSize, (), (const));
    MOCK_METHOD((const ara::core::String*), vrte_securityPolicyDetails, (), (const));
    MOCK_METHOD((const ara::core::String*), autosarArPath, (), (const));
    MOCK_METHOD((const EXMFlatBuffer::ModeGroup*), stateMachine, (), (const));
    MOCK_METHOD((EXMFlatBuffer::LoggingBehaviorEnum), executable_loggingBehavior, (), (const));
    MOCK_METHOD((EXMFlatBuffer::ExecutionStateReportingBehaviorEnum), executable_reportingBehavior, (), (const));
    MOCK_METHOD((bool), gracefulTermination, (), (const));
    MOCK_METHOD((const FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*), startupConfig, (), (const));
    MOCK_METHOD((const FlatBufferVector<EXMFlatBuffer::ProcessSgid*>*), vrte_sgids, (), (const));
    MOCK_METHOD((const FlatBufferVector<EXMFlatBuffer::ProcessResourceNeeds*>*), deterministicClientResourceNeeds, (), (const));
    MOCK_METHOD((uint32_t), maxPollingTime, (), (const));
};

static MockProcess* s_mockProcess_p;

const ara::core::String* Process::shortName() const
{
    return s_mockProcess_p->shortName();
}
const ara::core::String* Process::stateMachine_name() const
{
    return s_mockProcess_p->stateMachine_name();
}
const ara::core::String* Process::executable_name() const
{
    return s_mockProcess_p->executable_name();
}
const ara::core::String* Process::stateMachine_prototypeName() const
{
    return s_mockProcess_p->stateMachine_prototypeName();
}
uint32_t Process::numberOfRestartAttempts() const
{
    return s_mockProcess_p->numberOfRestartAttempts();
}
bool Process::preMapping() const
{
    return s_mockProcess_p->preMapping();
}
uint32_t Process::deterministicClient_cycleTimeValue() const
{
    return s_mockProcess_p->deterministicClient_cycleTimeValue();
}
uint32_t Process::deterministicClient_numberOfWorkers() const
{
    return s_mockProcess_p->deterministicClient_numberOfWorkers();
}
const ara::core::String* Process::functionClusterAffiliation() const
{
    return s_mockProcess_p->functionClusterAffiliation();
}
const ara::core::String* Process::vrte_coremask() const
{
    return s_mockProcess_p->vrte_coremask();
}
uint32_t Process::vrte_uid() const
{
    return s_mockProcess_p->vrte_uid();
}
uint32_t Process::vrte_gid() const
{
    return s_mockProcess_p->vrte_gid();
}
bool Process::vrte_isSetUid() const
{
    return s_mockProcess_p->vrte_isSetUid();
}
bool Process::vrte_isSetGid() const
{
    return s_mockProcess_p->vrte_isSetGid();
}
const ara::core::String* Process::vrte_hashValue() const
{
    return s_mockProcess_p->vrte_hashValue();
}
const ara::core::String* Process::vrte_hashAlgorithm() const
{
    return s_mockProcess_p->vrte_hashAlgorithm();
}
bool Process::vrte_qnxOnly() const
{
    return s_mockProcess_p->vrte_qnxOnly();
}
bool Process::vrte_linuxOnly() const
{
    return s_mockProcess_p->vrte_linuxOnly();
}
const ara::core::String* Process::vrte_path() const
{
    return s_mockProcess_p->vrte_path();
}
bool Process::vrte_isOneShot() const
{
    return s_mockProcess_p->vrte_isOneShot();
}
uint32_t Process::executable_minimumTimerGranularity() const
{
    return s_mockProcess_p->executable_minimumTimerGranularity();
}
const ara::core::String* Process::executable_version() const
{
    return s_mockProcess_p->executable_version();
}
uint32_t Process::vrte_logTraceMaxFileSize() const
{
    return s_mockProcess_p->vrte_logTraceMaxFileSize();
}
const ara::core::String* Process::vrte_securityPolicyDetails() const
{
    return s_mockProcess_p->vrte_securityPolicyDetails();
}
const ara::core::String* Process::autosarArPath() const
{
    return s_mockProcess_p->autosarArPath();
}
const EXMFlatBuffer::ModeGroup* Process::stateMachine() const
{
    return s_mockProcess_p->stateMachine();
}
EXMFlatBuffer::LoggingBehaviorEnum Process::executable_loggingBehavior() const
{
    return s_mockProcess_p->executable_loggingBehavior();
}
EXMFlatBuffer::ExecutionStateReportingBehaviorEnum Process::executable_reportingBehavior() const
{
    return s_mockProcess_p->executable_reportingBehavior();
}
bool Process::gracefulTermination() const
{
    return s_mockProcess_p->gracefulTermination();
}
const FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>* Process::startupConfig() const
{
    return s_mockProcess_p->startupConfig();
}
const FlatBufferVector<EXMFlatBuffer::ProcessSgid*>* Process::vrte_sgids() const
{
    return s_mockProcess_p->vrte_sgids();
}
const FlatBufferVector<EXMFlatBuffer::ProcessResourceNeeds*>* Process::deterministicClientResourceNeeds() const
{
    return s_mockProcess_p->deterministicClientResourceNeeds();
}
uint32_t Process::maxPollingTime() const
{
    return s_mockProcess_p->maxPollingTime();
}

class MockProcessStartupConfig : public EXMFlatBuffer::ProcessStartupConfig
{
public:
    MockProcessStartupConfig() : EXMFlatBuffer::ProcessStartupConfig() {}
    MOCK_METHOD((int32_t), ruleContextKey, (), (const));
    MOCK_METHOD((const ara::core::String*), shortName, (), (const));
    MOCK_METHOD((uint32_t), enterTimeoutValue, (), (const));
    MOCK_METHOD((uint32_t), exitTimeoutValue, (), (const));
    MOCK_METHOD((const ara::core::String*), schedulingPriority, (), (const));
    MOCK_METHOD((const ara::core::String*), schedulingPolicy, (), (const));
    MOCK_METHOD((const ara::core::String*), executionError, (), (const));
    MOCK_METHOD((const EXMFlatBuffer::ResourceGroup*), resourceGroup, (), (const));
    MOCK_METHOD((EXMFlatBuffer::TerminationBehaviorEnum), terminationBehavior, (), (const));
    MOCK_METHOD((const FlatBufferVector<EXMFlatBuffer::ProcessExecutionDependency*>*), executionDependency, (), (const));
    MOCK_METHOD((const FlatBufferVector<EXMFlatBuffer::ProcessFunctionGroupStateDependency*>*), functionGroupStateDependency, (), (const));
    MOCK_METHOD((const FlatBufferVector<EXMFlatBuffer::EnvironmentVariable*>*), environmentVariable, (), (const));
    MOCK_METHOD((const FlatBufferVector<EXMFlatBuffer::ProcessArgument*>*), processArgument, (), (const));
    MOCK_METHOD((const FlatBufferVector<EXMFlatBuffer::ProcessStartupConfigHeapUsage*>*), heapUsage, (), (const));
    MOCK_METHOD((const FlatBufferVector<EXMFlatBuffer::ProcessStartupConfigSysMemUsage*>*), systemMemoryUsage, (), (const));
    MOCK_METHOD((bool), vrte_isSetEnterTimeout, (), (const));
    MOCK_METHOD((bool), vrte_isSetExitTimeout, (), (const));
};

static MockProcessStartupConfig* s_mockProcessStartupConfig_p;

int32_t ProcessStartupConfig::ruleContextKey() const
{
    return s_mockProcessStartupConfig_p->ruleContextKey();
}

const ara::core::String* ProcessStartupConfig::shortName() const
{
    return s_mockProcessStartupConfig_p->shortName();
}

uint32_t ProcessStartupConfig::enterTimeoutValue() const
{
    return s_mockProcessStartupConfig_p->enterTimeoutValue();
}

uint32_t ProcessStartupConfig::exitTimeoutValue() const
{
    return s_mockProcessStartupConfig_p->exitTimeoutValue();
}

const ara::core::String* ProcessStartupConfig::schedulingPriority() const
{
    return s_mockProcessStartupConfig_p->schedulingPriority();
}

const ara::core::String* ProcessStartupConfig::schedulingPolicy() const
{
    return s_mockProcessStartupConfig_p->schedulingPolicy();
}
const ara::core::String* ProcessStartupConfig::executionError() const
{
    return s_mockProcessStartupConfig_p->executionError();
}

const EXMFlatBuffer::ResourceGroup* ProcessStartupConfig::resourceGroup() const
{
    return s_mockProcessStartupConfig_p->resourceGroup();
}

EXMFlatBuffer::TerminationBehaviorEnum ProcessStartupConfig::terminationBehavior() const
{
    return s_mockProcessStartupConfig_p->terminationBehavior();
}

const FlatBufferVector<EXMFlatBuffer::ProcessExecutionDependency*>* ProcessStartupConfig::executionDependency() const
{
    return s_mockProcessStartupConfig_p->executionDependency();
}

const FlatBufferVector<EXMFlatBuffer::ProcessFunctionGroupStateDependency*>* ProcessStartupConfig::functionGroupStateDependency() const
{
    return s_mockProcessStartupConfig_p->functionGroupStateDependency();
}
const FlatBufferVector<EXMFlatBuffer::EnvironmentVariable*>* ProcessStartupConfig::environmentVariable() const
{
    return s_mockProcessStartupConfig_p->environmentVariable();
}

const FlatBufferVector<EXMFlatBuffer::ProcessArgument*>* ProcessStartupConfig::processArgument() const
{
    return s_mockProcessStartupConfig_p->processArgument();
}
const FlatBufferVector<EXMFlatBuffer::ProcessStartupConfigHeapUsage*>* ProcessStartupConfig::heapUsage() const
{
    return s_mockProcessStartupConfig_p->heapUsage();
}

const FlatBufferVector<EXMFlatBuffer::ProcessStartupConfigSysMemUsage*>* ProcessStartupConfig::systemMemoryUsage() const
{
    return s_mockProcessStartupConfig_p->systemMemoryUsage();
}
bool ProcessStartupConfig::vrte_isSetEnterTimeout() const
{
    return s_mockProcessStartupConfig_p->vrte_isSetEnterTimeout();
}
bool ProcessStartupConfig::vrte_isSetExitTimeout() const
{
    return s_mockProcessStartupConfig_p->vrte_isSetExitTimeout();
}
class MockProcessFunctionGroupStateDependency : public EXMFlatBuffer::ProcessFunctionGroupStateDependency
{
public:
    MockProcessFunctionGroupStateDependency() : EXMFlatBuffer::ProcessFunctionGroupStateDependency() {}
    MOCK_METHOD((int32_t), ruleContextKey, (), (const));
    MOCK_METHOD((const ara::core::String*), functionGroupSetName, (), (const));
    MOCK_METHOD((const ara::core::String*), stateMachine_prototypeName, (), (const));
    MOCK_METHOD((const ara::core::String*), stateMachine_name, (), (const));
    MOCK_METHOD((const ara::core::String*), stateName, (), (const));
    MOCK_METHOD((const ara::core::String*), stateValue, (), (const));
    MOCK_METHOD((const EXMFlatBuffer::ModeGroup*), stateMachine, (), (const));
    MOCK_METHOD((const EXMFlatBuffer::ModeDeclaration*), stateDeclaration, (), (const));
};

static MockProcessFunctionGroupStateDependency* s_mockProcessFunctionGroupStateDependency_p;

int32_t ProcessFunctionGroupStateDependency::ruleContextKey() const
{
    return s_mockProcessFunctionGroupStateDependency_p->ruleContextKey();
}
const ara::core::String* ProcessFunctionGroupStateDependency::functionGroupSetName() const
{
    return s_mockProcessFunctionGroupStateDependency_p->functionGroupSetName();
}
const ara::core::String* ProcessFunctionGroupStateDependency::stateMachine_prototypeName() const
{
    return s_mockProcessFunctionGroupStateDependency_p->stateMachine_prototypeName();
}
const ara::core::String* ProcessFunctionGroupStateDependency::stateMachine_name() const
{
    return s_mockProcessFunctionGroupStateDependency_p->stateMachine_name();
}
const ara::core::String* ProcessFunctionGroupStateDependency::stateName() const
{
    return s_mockProcessFunctionGroupStateDependency_p->stateName();
}
const ara::core::String* ProcessFunctionGroupStateDependency::stateValue() const
{
    return s_mockProcessFunctionGroupStateDependency_p->stateValue();
}
const EXMFlatBuffer::ModeGroup* ProcessFunctionGroupStateDependency::stateMachine() const
{
    return s_mockProcessFunctionGroupStateDependency_p->stateMachine();
}
const EXMFlatBuffer::ModeDeclaration* ProcessFunctionGroupStateDependency::stateDeclaration() const
{
    return s_mockProcessFunctionGroupStateDependency_p->stateDeclaration();
}

class MockProcessExecutionDependency : public EXMFlatBuffer::ProcessExecutionDependency
{
public:
    MockProcessExecutionDependency() : EXMFlatBuffer::ProcessExecutionDependency() {}
    MOCK_METHOD((int32_t), ruleContextKey, (), (const));
    MOCK_METHOD((const ara::core::String*), stateName, (), (const));
    MOCK_METHOD((const ara::core::String*), stateValue, (), (const));
    MOCK_METHOD((const ara::core::String*), stateMachine_prototypeName, (), (const));
    MOCK_METHOD((const ara::core::String*), stateMachine_name, (), (const));
    MOCK_METHOD((const EXMFlatBuffer::Process*), targetProcess, (), (const));
    MOCK_METHOD((const EXMFlatBuffer::ModeGroup*), stateMachine, (), (const));
    MOCK_METHOD((const EXMFlatBuffer::ModeDeclaration*), stateDeclaration, (), (const));
};

static MockProcessExecutionDependency* s_mockProcessExecutionDependency_p;

int32_t ProcessExecutionDependency::ruleContextKey() const
{
    return s_mockProcessExecutionDependency_p->ruleContextKey();
}
const ara::core::String* ProcessExecutionDependency::stateName() const
{
    return s_mockProcessExecutionDependency_p->stateName();
}
const ara::core::String* ProcessExecutionDependency::stateValue() const
{
    return s_mockProcessExecutionDependency_p->stateValue();
}
const ara::core::String* ProcessExecutionDependency::stateMachine_prototypeName() const
{
    return s_mockProcessExecutionDependency_p->stateMachine_prototypeName();
}
const ara::core::String* ProcessExecutionDependency::stateMachine_name() const
{
    return s_mockProcessExecutionDependency_p->stateMachine_name();
}
const EXMFlatBuffer::Process* ProcessExecutionDependency::targetProcess() const
{
    return s_mockProcessExecutionDependency_p->targetProcess();
}
const EXMFlatBuffer::ModeGroup* ProcessExecutionDependency::stateMachine() const
{
    return s_mockProcessExecutionDependency_p->stateMachine();
}
const EXMFlatBuffer::ModeDeclaration* ProcessExecutionDependency::stateDeclaration() const
{
    return s_mockProcessExecutionDependency_p->stateDeclaration();
}

class MockEnvironmentVariable : public EXMFlatBuffer::EnvironmentVariable
{
public:
    MockEnvironmentVariable() : EXMFlatBuffer::EnvironmentVariable() {}
    MOCK_METHOD((int32_t), ruleContextKey, (), (const));
    MOCK_METHOD((const ara::core::String*), key, (), (const));
    MOCK_METHOD((const ara::core::String*), value, (), (const));
};

static MockEnvironmentVariable* s_mockEnvironmentVariable_p;

int32_t EnvironmentVariable::ruleContextKey() const
{
    return s_mockEnvironmentVariable_p->ruleContextKey();
}
const ara::core::String* EnvironmentVariable::key() const
{
    return s_mockEnvironmentVariable_p->key();
}
const ara::core::String* EnvironmentVariable::value() const
{
    return s_mockEnvironmentVariable_p->value();
}

class MockProcessArgument : public EXMFlatBuffer::ProcessArgument
{
public:
    MockProcessArgument() : EXMFlatBuffer::ProcessArgument() {}
    MOCK_METHOD((int32_t), ruleContextKey, (), (const));
    MOCK_METHOD((const ara::core::String*), argument, (), (const));
};

static MockProcessArgument* s_mockProcessArgument_p;

int32_t ProcessArgument::ruleContextKey() const
{
    return s_mockProcessArgument_p->ruleContextKey();
}
const ara::core::String* ProcessArgument::argument() const
{
    return s_mockProcessArgument_p->argument();
}

class MockProcessSgid : public EXMFlatBuffer::ProcessSgid
{
public:
    MockProcessSgid() : EXMFlatBuffer::ProcessSgid() {}
    MOCK_METHOD((int32_t), ruleContextKey, (), (const));
    MOCK_METHOD((uint32_t), vrte_sgid, (), (const));
};

static MockProcessSgid* s_mockProcessSgid_p;

int32_t ProcessSgid::ruleContextKey() const
{
    return s_mockProcessSgid_p->ruleContextKey();
}
uint32_t ProcessSgid::vrte_sgid() const
{
    return s_mockProcessSgid_p->vrte_sgid();
}

class MockProcessStartupConfigHeapUsage : public EXMFlatBuffer::ProcessStartupConfigHeapUsage
{
public:
    MockProcessStartupConfigHeapUsage() : EXMFlatBuffer::ProcessStartupConfigHeapUsage() {}
    MOCK_METHOD((const ara::core::String*), ruleContextKey, (), (const));
    MOCK_METHOD((uint32_t), memoryConsumption, (), (const));
};

static MockProcessStartupConfigHeapUsage* s_mockProcessStartupConfigHeapUsage_p;

const ara::core::String* ProcessStartupConfigHeapUsage::ruleContextKey() const
{
    return s_mockProcessStartupConfigHeapUsage_p->ruleContextKey();
}
uint32_t ProcessStartupConfigHeapUsage::memoryConsumption() const
{
    return s_mockProcessStartupConfigHeapUsage_p->memoryConsumption();
}

class MockProcessStartupConfigSysMemUsage : public EXMFlatBuffer::ProcessStartupConfigSysMemUsage
{
public:
    MockProcessStartupConfigSysMemUsage() : EXMFlatBuffer::ProcessStartupConfigSysMemUsage() {}
    MOCK_METHOD((const ara::core::String*), ruleContextKey, (), (const));
    MOCK_METHOD((uint32_t), memoryConsumption, (), (const));
};

static MockProcessStartupConfigSysMemUsage* s_mockProcessStartupConfigSysMemUsage_p;

const ara::core::String* ProcessStartupConfigSysMemUsage::ruleContextKey() const
{
    return s_mockProcessStartupConfigSysMemUsage_p->ruleContextKey();
}
uint32_t ProcessStartupConfigSysMemUsage::memoryConsumption() const
{
    return s_mockProcessStartupConfigSysMemUsage_p->memoryConsumption();
}

class MockOsModuleInstantiation : public EXMFlatBuffer::OsModuleInstantiation
{
public:
    MockOsModuleInstantiation() : EXMFlatBuffer::OsModuleInstantiation() {}
    MOCK_METHOD((const ara::core::String*), ruleContextKey, (), (const));
    MOCK_METHOD((uint32_t), supportedTimerGranularity, (), (const));
    MOCK_METHOD((const FlatBufferVector<EXMFlatBuffer::ResourceGroup*>*), resourceGroup, (), (const));
};

static MockOsModuleInstantiation* s_mockOsModuleInstantiation_p;

const ara::core::String* OsModuleInstantiation::ruleContextKey() const
{
    return s_mockOsModuleInstantiation_p->ruleContextKey();
}
uint32_t OsModuleInstantiation::supportedTimerGranularity() const
{
    return s_mockOsModuleInstantiation_p->supportedTimerGranularity();
}
const FlatBufferVector<EXMFlatBuffer::ResourceGroup*>* OsModuleInstantiation::resourceGroup() const
{
    return s_mockOsModuleInstantiation_p->resourceGroup();
}

class MockResourceGroup : public EXMFlatBuffer::ResourceGroup
{
public:
    MockResourceGroup() : EXMFlatBuffer::ResourceGroup() {}
    MOCK_METHOD((const ara::core::String*), ruleContextKey, (), (const));
    MOCK_METHOD((uint32_t), cpuUsage, (), (const));
    MOCK_METHOD((uint32_t), memUsage, (), (const));
};

static MockResourceGroup* s_mockResourceGroup_p;

const ara::core::String* ResourceGroup::ruleContextKey() const
{
    return s_mockResourceGroup_p->ruleContextKey();
}
uint32_t ResourceGroup::cpuUsage() const
{
    return s_mockResourceGroup_p->cpuUsage();
}
uint32_t ResourceGroup::memUsage() const
{
    return s_mockResourceGroup_p->memUsage();
}

class MockProcessResourceNeeds : public EXMFlatBuffer::ProcessResourceNeeds
{
public:
    MockProcessResourceNeeds() : EXMFlatBuffer::ProcessResourceNeeds() {}
    MOCK_METHOD((const ara::core::String*), ruleContextKey, (), (const));
    MOCK_METHOD((const ara::core::String*), hardwarePlatform, (), (const));
    MOCK_METHOD((uint32_t), init_numberOfInstructions, (), (const));
    MOCK_METHOD((uint32_t), init_sequentialInstructionsBegin, (), (const));
    MOCK_METHOD((uint32_t), init_sequentialInstructionsEnd, (), (const));
    MOCK_METHOD((float), init_speedup, (), (const));
    MOCK_METHOD((uint32_t), run_numberOfInstructions, (), (const));
    MOCK_METHOD((uint32_t), run_sequentialInstructionsBegin, (), (const));
    MOCK_METHOD((uint32_t), run_sequentialInstructionsEnd, (), (const));
    MOCK_METHOD((float), run_speedup, (), (const));
};

static MockProcessResourceNeeds* s_mockProcessResourceNeeds_p;

const ara::core::String* ProcessResourceNeeds::ruleContextKey() const
{
    return s_mockProcessResourceNeeds_p->ruleContextKey();
}
const ara::core::String* ProcessResourceNeeds::hardwarePlatform() const
{
    return s_mockProcessResourceNeeds_p->hardwarePlatform();
}
uint32_t ProcessResourceNeeds::init_numberOfInstructions() const
{
    return s_mockProcessResourceNeeds_p->init_numberOfInstructions();
}
uint32_t ProcessResourceNeeds::init_sequentialInstructionsBegin() const
{
    return s_mockProcessResourceNeeds_p->init_sequentialInstructionsBegin();
}
uint32_t ProcessResourceNeeds::init_sequentialInstructionsEnd() const
{
    return s_mockProcessResourceNeeds_p->init_sequentialInstructionsEnd();
}
float ProcessResourceNeeds::init_speedup() const
{
    return s_mockProcessResourceNeeds_p->init_speedup();
}
uint32_t ProcessResourceNeeds::run_numberOfInstructions() const
{
    return s_mockProcessResourceNeeds_p->run_numberOfInstructions();
}
uint32_t ProcessResourceNeeds::run_sequentialInstructionsBegin() const
{
    return s_mockProcessResourceNeeds_p->run_sequentialInstructionsBegin();
}
uint32_t ProcessResourceNeeds::run_sequentialInstructionsEnd() const
{
    return s_mockProcessResourceNeeds_p->run_sequentialInstructionsEnd();
}
float ProcessResourceNeeds::run_speedup() const
{
    return s_mockProcessResourceNeeds_p->run_speedup();
}

} // namespace EXMFlatBuffer

#endif