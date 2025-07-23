//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      CFGLDR_MFE_CT.cpp
/// @brief     Component test for the ConfigGetter.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Riho Miyake
//=====================================================================================

// clang-format off
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <mutex>
#include <condition_variable>

#include "utils/StdReturnType.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/AppInstId.hpp"
#include "utils/DaemonMemoryPool.hpp"

#include "mfe/ManifestFrontEnd.hpp"
#include "mocks/Mock_ExmFlatCfg.hpp"
#include "Mock_flatcfg.hpp"
#include <stdio.h>
#include <string.h>
// clang-format on

using ::testing::_;
using ::testing::AtLeast;
using ::testing::DoAll;
using ::testing::Expectation;
using ::testing::InvokeWithoutArgs;
using ::testing::Return;
using ::testing::SetArgPointee;
using ::testing::SetArgReferee;

extern bool s_mockFlagValidExmEcuCfg;
extern void* s_mockValidExmEcuCfg_p;

namespace exm
{

namespace testing
{

class CFGLDR_MFE_CT : public ::testing::Test
{
public:
    /*! \brief  Sets up the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::SetUpTestCase() before running the first
     * test in test case Foo.  Hence a sub-class can define its own
     * SetUpTestCase() method to shadow the one defined in the super class
     */
    static void SetUpTestCase()
    {
        utils::InitDaemonMemoryPool();
    }

    /*! \brief Tears down the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::TearDownTestCase() after running the last
     * test in test case Foo.  Hence a sub-class can define its own
     * TearDownTestCase() method to shadow the one defined in the super class
     */
    static void TearDownTestCase()
    {
        utils::DeInitDaemonMemoryPool();
    }

    void SetUp() override
    {
        EXMFlatBuffer::EXMEcuCfg exmEcuCfg;
        s_mockValidExmEcuCfg_p = &exmEcuCfg;
        s_mockFlagValidExmEcuCfg = true;

        // for FlatBufferParser ctor
        std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
        mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});
        ara::core::Vector<ara::core::String> listSwClusters;
        listSwClusters.push_back("TestSwCluster");
        EXPECT_CALL(*mockFlatCfg_p, getSwClusterList())
                .WillRepeatedly(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)));

        EXMFlatBuffer::Machine machine;
        flatBufferVectorMachine.push_back(&machine);

        EXPECT_CALL(mockExmEcuCfg, Machine()).WillRepeatedly(::testing::Return(&flatBufferVectorMachine));

        std::shared_ptr<void> ret_p;
        EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
                .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));

        EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;

        flatBufferVectorMode.push_back(&modeGroup);

        EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(&flatBufferVectorMode));

        EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;

        EXPECT_CALL(mockModeGroup, ruleContextKey()).WillRepeatedly(::testing::Return(&modeName));

        flatBufferVectorProcess.push_back(&process);
        flatBufferVectorProcess.push_back(nullptr);

        EXPECT_CALL(mockExmEcuCfg, Process()).WillRepeatedly(::testing::Return(&flatBufferVectorProcess));

        EXPECT_CALL(mockProcess, shortName()).WillRepeatedly(::testing::Return(&processName));

        EXMFlatBuffer::s_mockMachine_p = &mockMachine;
        flatBufferVectorEnvVar.push_back(&mockEnvVar);
        EXPECT_CALL(mockMachine, environmentVariable()).WillRepeatedly(::testing::Return(&flatBufferVectorEnvVar));

        EXMFlatBuffer::s_mockEnvironmentVariable_p = &mockEnvVar;
        const ara::core::String envKey = "testVar1";
        EXPECT_CALL(mockEnvVar, key()).WillRepeatedly(::testing::Return(&envKey));

        const ara::core::String envValue = "1";
        EXPECT_CALL(mockEnvVar, value()).WillRepeatedly(::testing::Return(&envValue));

        // set mock address
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;

        // instantiate ManifestFrontEnd
        mfe = std::make_unique<mfe::ManifestFrontEnd>(lock);

        // set instance
        ldr::InstanceIf* instanceif = mfe->getNewInstance();
        ldr::Instance* instance = static_cast<ldr::Instance*>(instanceif);
        cfgldr::IConfigLoaderDriver::ShortName configName;
        configName.TrySetNonEmptyStr("Process_1_A_StartupConfig");
        ASSERT_NE(instance, nullptr);
        ASSERT_EQ(instance->init("testProcess", "/path"), 0);
        ASSERT_EQ(instance->add_dependency(instance, static_cast<ldr::Dependency::Type>(10U)), 0);
        ASSERT_EQ(instance->SetCurrentStartupConfiguration(configName), StdReturnType::OK);
        const FuncGroupId funcGroupId = mfe->FuncGroup_GetOrCreate("MachineFG");
        const FuncGroupStateId funcGroupStateId = mfe->FuncGroupState_GetOrCreate("Startup", funcGroupId);
        ASSERT_EQ(instance->AddToFunctionGroupState(funcGroupId, funcGroupStateId), 0);
        ASSERT_EQ(mfe->registerInstance(instance), 0);
    }

    void TearDown() override
    {
        s_mockValidExmEcuCfg_p = nullptr;
        s_mockFlagValidExmEcuCfg = false;
    }

    utils::Mutex lock;
    std::unique_ptr<mfe::ManifestFrontEnd> mfe; // caller of target object
    AppInstId appId = AppInstId::FIRST_VALID_ID;

    // Mocks
    EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::MockMachine mockMachine;
    EXMFlatBuffer::MockEnvironmentVariable mockEnvVar;
    EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
    EXMFlatBuffer::MockModeGroup mockModeGroup;

    // for Mock return value
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Machine*> flatBufferVectorMachine;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeGroup*> flatBufferVectorMode;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Process*> flatBufferVectorProcess;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::EnvironmentVariable*> flatBufferVectorEnvVar;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;

    EXMFlatBuffer::ModeGroup modeGroup;
    EXMFlatBuffer::Process process;
    EXMFlatBuffer::ProcessStartupConfig processStartupConfig;

    const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                      't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};
    ara::core::String modeName = "testMode";
    ara::core::String processName = "testProcess";
};

TEST_F(CFGLDR_MFE_CT, GetAppDependenciesSuccess)
{
    DependenciesWithAppId dependencies;

    // for getStartupConfigShortnamesOfProcess
    mockProcessStartupConfigVec.push_back(&processStartupConfig);

    EXPECT_CALL(mockProcess, startupConfig())
            .WillRepeatedly(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                    &mockProcessStartupConfigVec)));
    // for getStartupConfigExecutionDependencies
    EXPECT_CALL(mockProcessStartupConfig, shortName()).WillRepeatedly(::testing::Return(&dummyNameProcessConfig));

    EXMFlatBuffer::ProcessExecutionDependency processExecutionDependency;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessExecutionDependency*> ProcessExecutionDependencyVec;
    ProcessExecutionDependencyVec.push_back(nullptr);
    ProcessExecutionDependencyVec.push_back(&processExecutionDependency);
    EXPECT_CALL(mockProcessStartupConfig, executionDependency()).WillRepeatedly(::testing::Return(&ProcessExecutionDependencyVec));

    // EXMFlatBuffer::Process process;
    EXMFlatBuffer::MockProcessExecutionDependency mockProcessExecutionDependency;
    EXMFlatBuffer::s_mockProcessExecutionDependency_p = &mockProcessExecutionDependency;
    EXPECT_CALL(mockProcessExecutionDependency, targetProcess()).WillRepeatedly(::testing::Return(&process));

    const ara::core::String dummyStateRunning = "Running";
    const ara::core::String dummyStateTerminated = "Terminated";
    EXPECT_CALL(mockProcessExecutionDependency, stateName())
            .WillOnce(::testing::Return(&dummyStateRunning))
            .WillOnce(::testing::Return(&dummyStateRunning))
            .WillOnce(::testing::Return(&dummyStateRunning));

    EXPECT_CALL(mockProcess, shortName()).WillRepeatedly(::testing::Return(&processName));

    EXPECT_EQ(StdReturnType::OK, mfe->GetAppDependencies(appId, dependencies));
}

TEST_F(CFGLDR_MFE_CT, GetAppResolversSuccess)
{
    ResolversWithAppId resolvers;

    // for getProcessShortnames
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});
    std::shared_ptr<void> ret_p;
    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));
    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(&flatBufferVectorMode));

    EXPECT_CALL(mockModeGroup, ruleContextKey()).WillRepeatedly(::testing::Return(&modeName));

    EXPECT_CALL(mockExmEcuCfg, Process()).WillRepeatedly(::testing::Return(&flatBufferVectorProcess));

    EXPECT_CALL(mockProcess, shortName()).WillRepeatedly(::testing::Return(&processName));

    // for getStartupConfigShortnamesOfProcess
    mockProcessStartupConfigVec.push_back(&processStartupConfig);

    EXPECT_CALL(mockProcess, startupConfig())
            .WillRepeatedly(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                    &mockProcessStartupConfigVec)));

    EXPECT_CALL(mockProcessStartupConfig, shortName()).WillRepeatedly(::testing::Return(&dummyNameProcessConfig));

    // for getStartupConfigModeDependencies
    EXMFlatBuffer::ProcessFunctionGroupStateDependency processFunctionGroupStateDependency;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessFunctionGroupStateDependency*> mocProcessFunctionGroupStateDependencyVec;
    mocProcessFunctionGroupStateDependencyVec.push_back(&processFunctionGroupStateDependency);
    EXPECT_CALL(mockProcessStartupConfig, functionGroupStateDependency())
            .WillOnce(::testing::Return(
                    const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessFunctionGroupStateDependency*>*>(
                            &mocProcessFunctionGroupStateDependencyVec)));

    EXMFlatBuffer::MockProcessFunctionGroupStateDependency mockProcessFunctionGroupStateDependency;
    EXMFlatBuffer::s_mockProcessFunctionGroupStateDependency_p = &mockProcessFunctionGroupStateDependency;

    // for stateMachine()
    EXPECT_CALL(mockProcessFunctionGroupStateDependency, stateMachine()).WillOnce(::testing::Return(&modeGroup));

    // for stateDeclaration()
    EXMFlatBuffer::ModeDeclaration modeDeclaration;
    EXPECT_CALL(mockProcessFunctionGroupStateDependency, stateDeclaration()).WillOnce(::testing::Return(&modeDeclaration));

    // Mock return of ModeDeclaration struct
    EXMFlatBuffer::MockModeDeclaration mockModeDeclaration;
    EXMFlatBuffer::s_mockModeDeclaration_p = &mockModeDeclaration;
    const ara::core::String key = "Item";

    EXPECT_CALL(mockModeDeclaration, autosarArPath()).WillRepeatedly(::testing::Return(&key));

    EXPECT_EQ(StdReturnType::OK, mfe->GetAppResolvers(appId, resolvers));
}

TEST_F(CFGLDR_MFE_CT, GetAppInfoSuccess)
{
    utils::ApplicationInfo appInfo;

    // for getStartupConfigTimeouts
    mockProcessStartupConfigVec.push_back(&processStartupConfig);

    EXPECT_CALL(mockProcess, startupConfig())
            .WillRepeatedly(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                    &mockProcessStartupConfigVec)));

    EXPECT_CALL(mockProcessStartupConfig, shortName()).WillRepeatedly(::testing::Return(&dummyNameProcessConfig));
    EXPECT_CALL(mockProcessStartupConfig, vrte_isSetEnterTimeout()).WillOnce(::testing::Return(false));
    EXPECT_CALL(mockProcessStartupConfig, vrte_isSetExitTimeout()).WillOnce(::testing::Return(false));

    // for getProcessConfig
    const ara::core::String path = "testpath/testpath/";
    EXPECT_CALL(mockProcess, vrte_path()).WillRepeatedly(::testing::Return(&path));

    const ara::core::String name = "testName";
    EXPECT_CALL(mockProcess, executable_name()).WillRepeatedly(::testing::Return(&name));

    const ara::core::String version = "1";
    EXPECT_CALL(mockProcess, executable_version()).WillOnce(::testing::Return(&version)).WillRepeatedly(::testing::Return(nullptr));

    const ara::core::String coremask = "1";
    EXPECT_CALL(mockProcess, vrte_coremask()).WillOnce(::testing::Return(&coremask)).WillRepeatedly(::testing::Return(nullptr));

    EXMFlatBuffer::ExecutionStateReportingBehaviorEnum reportsExecState =
            EXMFlatBuffer::ExecutionStateReportingBehaviorEnum::ReportsExecutionState;
    EXMFlatBuffer::ExecutionStateReportingBehaviorEnum doesNotReportsExecState =
            EXMFlatBuffer::ExecutionStateReportingBehaviorEnum::DoesNotReportExecutionState;
    EXPECT_CALL(mockProcess, executable_reportingBehavior())
            .WillOnce(::testing::Return(reportsExecState))
            .WillRepeatedly(::testing::Return(doesNotReportsExecState));

    const ara::core::String affiliation = "testAffiliation";
    EXPECT_CALL(mockProcess, functionClusterAffiliation())
            .WillOnce(::testing::Return(&affiliation))
            .WillRepeatedly(::testing::Return(nullptr));

    EXPECT_CALL(mockProcess, vrte_uid()).WillRepeatedly(::testing::Return(1));

    EXPECT_CALL(mockProcess, vrte_gid()).WillRepeatedly(::testing::Return(2));

    const ara::core::String secPolType = "testType";
    EXPECT_CALL(mockProcess, vrte_securityPolicyDetails())
            .WillOnce(::testing::Return(&secPolType))
            .WillRepeatedly(::testing::Return(nullptr));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessSgid*> flatBufferVectorProcessSgid;
    EXMFlatBuffer::ProcessSgid sgid;
    flatBufferVectorProcessSgid.push_back(nullptr);
    flatBufferVectorProcessSgid.push_back(&sgid);
    EXPECT_CALL(mockProcess, vrte_sgids()).WillRepeatedly(::testing::Return(&flatBufferVectorProcessSgid));

    EXMFlatBuffer::MockProcessSgid mockProcessSgid;
    EXMFlatBuffer::s_mockProcessSgid_p = &mockProcessSgid;

    EXPECT_CALL(mockProcessSgid, ruleContextKey()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(1));

    EXPECT_CALL(mockProcessSgid, vrte_sgid()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(1));

    EXPECT_CALL(mockProcess, vrte_isSetUid()).WillOnce(::testing::Return(true));
    EXPECT_CALL(mockProcess, vrte_isSetGid()).WillOnce(::testing::Return(true));

    // for getStartupConfigTerminationBehavior
    EXPECT_CALL(mockProcessStartupConfig, terminationBehavior())
            .WillOnce(::testing::Return(EXMFlatBuffer::TerminationBehaviorEnum::ProcessIsSelfTerminating));

    // for getNumberOfRestartAttempts
    EXPECT_CALL(mockProcess, numberOfRestartAttempts()).WillOnce(::testing::Return(0));

    // for getStartupConfigExecutionError
    const ara::core::String dummyError = {'5'};
    EXPECT_CALL(mockProcessStartupConfig, executionError()).WillOnce(::testing::Return(&dummyError));

    // call Target function
    EXPECT_EQ(StdReturnType::OK, mfe->GetAppInfo(appId, appInfo));
}

TEST_F(CFGLDR_MFE_CT, GetStaticAttrSuccess)
{
    utils::ProcessStaticAttributes attr;
    prd::ListEnvVariablesAndArguments listEnvAndArg;

    // for getProcessConfig
    const ara::core::String path = "testpath/testpath/";
    EXPECT_CALL(mockProcess, vrte_path()).WillRepeatedly(::testing::Return(&path));

    const ara::core::String name = "testName";
    EXPECT_CALL(mockProcess, executable_name()).WillRepeatedly(::testing::Return(&name));

    const ara::core::String version = "1";
    EXPECT_CALL(mockProcess, executable_version()).WillOnce(::testing::Return(&version)).WillRepeatedly(::testing::Return(nullptr));

    const ara::core::String coremask = "1";
    EXPECT_CALL(mockProcess, vrte_coremask()).WillOnce(::testing::Return(&coremask)).WillRepeatedly(::testing::Return(nullptr));

    EXMFlatBuffer::ExecutionStateReportingBehaviorEnum reportsExecState =
            EXMFlatBuffer::ExecutionStateReportingBehaviorEnum::ReportsExecutionState;
    EXMFlatBuffer::ExecutionStateReportingBehaviorEnum doesNotReportsExecState =
            EXMFlatBuffer::ExecutionStateReportingBehaviorEnum::DoesNotReportExecutionState;
    EXPECT_CALL(mockProcess, executable_reportingBehavior())
            .WillOnce(::testing::Return(reportsExecState))
            .WillRepeatedly(::testing::Return(doesNotReportsExecState));

    const ara::core::String affiliation = "testAffiliation";
    EXPECT_CALL(mockProcess, functionClusterAffiliation())
            .WillOnce(::testing::Return(&affiliation))
            .WillRepeatedly(::testing::Return(nullptr));

    EXPECT_CALL(mockProcess, vrte_uid()).WillRepeatedly(::testing::Return(1));

    EXPECT_CALL(mockProcess, vrte_gid()).WillRepeatedly(::testing::Return(2));

    const ara::core::String secPolType = "testType";
    EXPECT_CALL(mockProcess, vrte_securityPolicyDetails())
            .WillOnce(::testing::Return(&secPolType))
            .WillRepeatedly(::testing::Return(nullptr));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessSgid*> flatBufferVectorProcessSgid;
    EXMFlatBuffer::ProcessSgid sgid;
    flatBufferVectorProcessSgid.push_back(nullptr);
    flatBufferVectorProcessSgid.push_back(&sgid);
    EXPECT_CALL(mockProcess, vrte_sgids()).WillRepeatedly(::testing::Return(&flatBufferVectorProcessSgid));

    EXMFlatBuffer::MockProcessSgid mockProcessSgid;
    EXMFlatBuffer::s_mockProcessSgid_p = &mockProcessSgid;

    EXPECT_CALL(mockProcessSgid, ruleContextKey()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(1));

    EXPECT_CALL(mockProcessSgid, vrte_sgid()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(1));

    EXPECT_CALL(mockProcess, vrte_isSetUid()).WillOnce(::testing::Return(true));
    EXPECT_CALL(mockProcess, vrte_isSetGid()).WillOnce(::testing::Return(true));

    // for getStartupConfigEnvVars
    mockProcessStartupConfigVec.push_back(&processStartupConfig);

    EXPECT_CALL(mockProcess, startupConfig())
            .WillRepeatedly(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                    &mockProcessStartupConfigVec)));
    EXPECT_CALL(mockProcessStartupConfig, shortName()).WillRepeatedly(::testing::Return(&dummyNameProcessConfig));

    const ara::core::String envKey = "testVar1";
    EXPECT_CALL(mockEnvVar, key()).WillRepeatedly(::testing::Return(&envKey));

    const ara::core::String envValue = "1";
    EXPECT_CALL(mockEnvVar, value()).WillRepeatedly(::testing::Return(&envValue));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::EnvironmentVariable*> flatBufferVectorEV;
    flatBufferVectorEV.push_back(&mockEnvVar);
    EXPECT_CALL(mockProcessStartupConfig, environmentVariable()).WillRepeatedly(::testing::Return(&flatBufferVectorEV));

    // for getStartupConfigOptions
    EXMFlatBuffer::MockProcessArgument mockPorcArg;
    EXMFlatBuffer::s_mockProcessArgument_p = &mockPorcArg;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessArgument*> flatBufferVectorPA;
    flatBufferVectorPA.push_back(&mockPorcArg);
    EXPECT_CALL(mockProcessStartupConfig, processArgument()).WillOnce(::testing::Return(&flatBufferVectorPA));

    const ara::core::String argValue = "-x";
    EXPECT_CALL(mockPorcArg, argument()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&argValue));

    // for getStartupConfigScheduling
    const ara::core::String schedPri = "1";
    EXPECT_CALL(mockProcessStartupConfig, schedulingPriority()).WillOnce(::testing::Return(&schedPri));
    const ara::core::String schedPol = "SCHED_RR";
    EXPECT_CALL(mockProcessStartupConfig, schedulingPolicy()).WillOnce(::testing::Return(&schedPol));

    // for getStartupConfigLimits
    EXMFlatBuffer::MockProcessStartupConfigHeapUsage mockHeapUsage;
    EXMFlatBuffer::s_mockProcessStartupConfigHeapUsage_p = &mockHeapUsage;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfigHeapUsage*> mockProcessStartupConfigHeapUsageVec;
    mockProcessStartupConfigHeapUsageVec.push_back(&mockHeapUsage);
    EXPECT_CALL(mockProcessStartupConfig, heapUsage()).WillRepeatedly(::testing::Return(&mockProcessStartupConfigHeapUsageVec));

    const uint32_t keyValue = 20U;
    EXPECT_CALL(mockHeapUsage, memoryConsumption()).WillRepeatedly(::testing::Return(keyValue));

    EXMFlatBuffer::MockProcessStartupConfigSysMemUsage mockSysMemUsage;
    EXMFlatBuffer::s_mockProcessStartupConfigSysMemUsage_p = &mockSysMemUsage;

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfigSysMemUsage*> mockProcessStartupConfigSysMemUsageVec;
    mockProcessStartupConfigSysMemUsageVec.push_back(&mockSysMemUsage);
    EXPECT_CALL(mockProcessStartupConfig, systemMemoryUsage()).WillRepeatedly(::testing::Return(&mockProcessStartupConfigSysMemUsageVec));

    const uint32_t memValue = 20U;
    EXPECT_CALL(mockSysMemUsage, memoryConsumption()).WillRepeatedly(::testing::Return(memValue));

    EXMFlatBuffer::MockResourceGroup mockResourceGroup;
    EXMFlatBuffer::s_mockResourceGroup_p = &mockResourceGroup;
    EXPECT_CALL(mockProcessStartupConfig, resourceGroup()).WillRepeatedly(::testing::Return(&mockResourceGroup));

    EXPECT_CALL(mockResourceGroup, memUsage()).WillRepeatedly(::testing::Return(memValue));

    const uint32_t cpuValue = 2U;
    EXPECT_CALL(mockResourceGroup, cpuUsage()).WillRepeatedly(::testing::Return(cpuValue));

    // call Target function
    EXPECT_EQ(StdReturnType::OK, mfe->GetProcessStaticAttributes(appId, attr, listEnvAndArg));
}

TEST_F(CFGLDR_MFE_CT, GetEmProcessConfigSuccess)
{
    cfgldr::EmProcessConfig emProcessConfig;

    // for getEmProcessConfig
    // for FlatBufferParser::getEmProcessNode
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});
    std::shared_ptr<void> ret_p;

    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));
    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    flatBufferVectorProcess.push_back(&process);
    flatBufferVectorProcess.push_back(nullptr);

    EXPECT_CALL(mockExmEcuCfg, Process()).WillRepeatedly(::testing::Return(&flatBufferVectorProcess));

    const ara::core::String affiliation = "EXECUTION_MANAGEMENT";
    EXPECT_CALL(mockProcess, functionClusterAffiliation())
            .WillOnce(::testing::Return(&affiliation))
            .WillRepeatedly(::testing::Return(nullptr));

    flatBufferVectorMode.push_back(&modeGroup);

    EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(&flatBufferVectorMode));

    EXPECT_CALL(mockExmEcuCfg, Process()).WillRepeatedly(::testing::Return(&flatBufferVectorProcess));

    EXPECT_CALL(mockProcess, shortName()).WillRepeatedly(::testing::Return(&processName));

    EXPECT_CALL(mockModeGroup, ruleContextKey()).WillRepeatedly(::testing::Return(&modeName));

    EXPECT_CALL(mockProcess, gracefulTermination()).WillOnce(::testing::Return(true));

    // call Target function
    EXPECT_EQ(StdReturnType::OK, mfe->GetEmProcessConfig(emProcessConfig));
}

} // namespace testing
} // namespace exm