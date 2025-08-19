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
/// @file      LDR_CFGLDR_CT.cpp
/// @brief     Component test for the InstanceIf.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Cristian Filip
//=====================================================================================

// clang-format off
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "cfgldr/FlatBufferParser.hpp" // this is a mock
#include "cfgldr/ConfigGetter.hpp" // this is a mock
#include "Mock_ExmFlatCfg.hpp"
#include "Mock_IConfigLoaderDriver.hpp"
#include "Mock_IProcessDataBaseProvider.hpp"
#include "Mock_IAppInstanceFuncGroupRegistration.hpp"
#include "Mock_IMutex.hpp"

#include "cfgldr/ConfigLoader.hpp"
#include "mfe/ManifestFrontEnd.hpp"
#include "utils/StdReturnType.hpp"
// clang-format on

using ::testing::_;
using ::testing::DoAll;
using ::testing::Expectation;
using ::testing::Ref;
using ::testing::Return;
using ::testing::SetArgReferee;

namespace exm
{
namespace cfgldr
{
std::unique_ptr<ConfigGetter> g_mockConfigGetter{nullptr};
std::unique_ptr<exm::cfgldr::FlatBufferParser> g_mockFlatBufferParser{nullptr};
} // namespace cfgldr

namespace testing
{

class LDR_CFGLDR_CT : public ::testing::Test
{
public:
    LDR_CFGLDR_CT() {}

    ~LDR_CFGLDR_CT() {}

    void SetUp() override
    {
        // FlatBufferParser mock pointer for redirecting real method calls to mocks
        exm::cfgldr::g_mockFlatBufferParser = std::make_unique<exm::cfgldr::FlatBufferParser>();
        // ConfigGetter mock pointer for redirecting real method calls to mocks
        exm::cfgldr::g_mockConfigGetter = std::make_unique<exm::cfgldr::ConfigGetter>(mockConfigLoaderDriver);

        // ManifestFrontEnd Ctor -> FlatCfgUtils Ctor -> FlatBufferParser unique_ptr instance is created in
        // real code (but will contain the "mocked" type, since the FlatBufferParser mock class has the same name, namespace, include guard,
        // etc. as the real one -> its methods are overloaded and the real calls are redirected to the mocks using the
        // g_mockFlatBufferParser unique_ptr) -> FlatCfgUtils::LoadConfiguration
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, reloadConfigurationMock()).WillOnce(Return(StdReturnType::OK));

        // FlatCfgUtils::LoadConfiguration -> FlatCfgUtils::getGlobalEnvVars
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, isOperationalMock()).WillOnce(Return(StdReturnType::OK));
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, getMachineNodeMock()).WillOnce(Return(nullptr));

        // real ManifestFrontEnd unique_ptr instance
        manifestFrontEnd = std::make_unique<mfe::ManifestFrontEnd>(mockMutex);

        // ConfigLoader Ctor
        EXPECT_CALL(mockConfigLoaderDriver, UnLoadConfiguration()).Times(1);
        EXPECT_CALL(mockConfigLoaderDriver, LoadConfiguration()).Times(1);
        EXPECT_CALL(mockProvider, Init()).Times(1);

        // real ConfigLoader unique_ptr instance
        configLoader = std::make_unique<cfgldr::ConfigLoader>(*manifestFrontEnd, mockConfigLoaderDriver, mockProvider);
    }

    void TearDown() override
    {
        exm::cfgldr::g_mockFlatBufferParser = nullptr;
        exm::cfgldr::g_mockConfigGetter = nullptr;
        manifestFrontEnd = nullptr;
        configLoader = nullptr;
    }

    // mocks
    Mock_IConfigLoaderDriver mockConfigLoaderDriver;
    Mock_IProcessDataBaseProvider mockProvider;
    Mock_IMutex mockMutex;

    // real class for the component under test
    std::unique_ptr<mfe::ManifestFrontEnd> manifestFrontEnd;
    std::unique_ptr<cfgldr::ConfigLoader> configLoader;
};

TEST_F(LDR_CFGLDR_CT, InstanceIf_methods_called_from_ConfigLoader)
{
    // __________ helpful variables __________

    // processConfig used for getProcessConfig mock call
    exm::cfgldr::ProcessConfig processConfig;
    processConfig.exeArPath.TrySetNonEmptyStr("/dummyAppexeArPathB");
    processConfig.isOneShot = true;
    processConfig.secPolTypeName.TrySetNonEmptyStr("Secpol_t");
    processConfig.gid = 1;
    processConfig.sgids.try_push_back(processConfig.gid);
    processConfig.processFCAffiliation = exm::utils::String<100>();
    processConfig.processFCAffiliation.TrySetStr("PLATFORM_HEALTH_MANAGEMENT");

    // arPathFGs/arPathFGSs used for getModeGroupARPaths/getModeDeclarationsOfModeGroup mock calls
    exm::cfgldr::IConfigLoaderDriver::AutosarArPath arPathAu;
    exm::cfgldr::IConfigLoaderDriver::FGsArPathList arPathFGs;
    exm::cfgldr::IConfigLoaderDriver::FGSsArPathList arPathFGSs;
    arPathAu.TrySetNonEmptyStr("/dummyAppexeArPathB");
    ASSERT_EQ(arPathFGs.Push_back(arPathAu), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu), true);

    // shortNames used for getProcessShortnames mock call
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName;
    shortName.TrySetNonEmptyStr("dummyAppInstB");
    utils::vector<exm::cfgldr::IConfigLoaderDriver::ShortName, exm::cfgldr::IConfigLoaderDriver::SHORTNAME_LIST_MAX_SIZE> shortNames;
    ASSERT_EQ(shortNames.Push_back(shortName), true);

    // startupCfgName/startupCfgNames used for getStartupConfigShortnamesOfProcess mock call
    exm::cfgldr::IConfigLoaderDriver::ShortName startupCfgName;
    utils::vector<exm::cfgldr::IConfigLoaderDriver::ShortName, exm::cfgldr::IConfigLoaderDriver::SHORTNAME_LIST_MAX_SIZE> startupCfgNames;
    startupCfgName.TrySetNonEmptyStr("dummyAppInstB");
    ASSERT_EQ(startupCfgNames.Push_back(startupCfgName), true);

    // deps used for getStartupConfigModeDependencies mock call
    exm::cfgldr::IConfigLoaderDriver::FGDependency dep;
    exm::cfgldr::IConfigLoaderDriver::FGDependencies deps;
    dep.functionGroupState.TrySetNonEmptyStr("/dummyAppexeArPathB");
    dep.functionGroup.TrySetNonEmptyStr("/dummyAppexeArPathB");
    ASSERT_EQ(deps.Push_back(dep), true);

    // startupConfigDeps used for getStartupConfigExecutionDependencies mock call
    cfgldr::IConfigLoaderDriver::ShortName process;
    cfgldr::IConfigLoaderDriver::Dependencies startupConfigDeps;
    cfgldr::IConfigLoaderDriver::Dependency startupConfigDep;
    process.TryAppendStr("dummyAppInstB");
    startupConfigDep.Process = process;
    startupConfigDep.type = ldr::Dependency::Type::RUNNING;
    startupConfigDeps.try_push_back(startupConfigDep);

    // ________________________________________________________________________________
    //      EXPECT_CALLs which occur while executing ConfigLoader::Configure method
    // ________________________________________________________________________________

    // ConfigLoader::Configure
    EXPECT_CALL(mockConfigLoaderDriver, isOperational()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(mockProvider, CleanProcessDataBase()).Times(1);
    EXPECT_CALL(mockProvider, WriteProcessDataBase()).Times(1);

    // ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups
    EXPECT_CALL(mockConfigLoaderDriver, getModeGroupARPaths(_))
            .Times(1)
            .WillOnce(DoAll(SetArgReferee<0>(arPathFGs), Return(StdReturnType::OK)));

    // ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups -> ConfigLoader::ConfigureFuncGroup
    EXPECT_CALL(mockConfigLoaderDriver, getModeDeclarationsOfModeGroup(_, _))
            .Times(2)
            .WillRepeatedly(DoAll(SetArgReferee<1>(arPathFGSs), Return(StdReturnType::OK)));

    // ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups -> ConfigLoader::ConfigureFuncGroup ->
    // ConfigLoader::ConfigureFuncGroupState
    EXPECT_CALL(mockConfigLoaderDriver, getModeDeclarationArPath(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockProvider, AppendFuncGroupStateWithId(_, _)).Times(1).WillOnce(Return(true));

    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses
    EXPECT_CALL(mockConfigLoaderDriver, getProcessShortnames(_))
            .Times(1)
            .WillOnce(DoAll(SetArgReferee<0>(shortNames), Return(StdReturnType::OK)));

    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses -> ConfigLoader::CreateProcess
    EXPECT_CALL(mockConfigLoaderDriver, getProcessConfig(_, _)).WillOnce(DoAll(SetArgReferee<1>(processConfig), Return(StdReturnType::OK)));
    EXPECT_CALL(mockConfigLoaderDriver, getStartupConfigShortnamesOfProcess(_, _))
            .Times(2)
            .WillRepeatedly(DoAll(SetArgReferee<1>(startupCfgNames), Return(StdReturnType::OK)));
    EXPECT_CALL(mockConfigLoaderDriver, getStartupConfigTerminationBehavior(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockConfigLoaderDriver, getProcessArPath(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockProvider, AppendProcessWithId(_, _)).Times(1).WillOnce(Return(false));

    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses -> ConfigLoader::ConfigureProcessStartup(1)
    EXPECT_CALL(mockConfigLoaderDriver, getStartupConfigModeDependencies(_, _, _))
            .WillRepeatedly(DoAll(SetArgReferee<2>(deps), Return(StdReturnType::OK)));
    EXPECT_CALL(mockConfigLoaderDriver, getNumberOfRestartAttempts(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));

    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses ->ConfigLoader::ConfigureProcessStartup(1) ->
    // ConfigLoader::ConfigureProcessStartup(1,2,3) -> (1)
    // (1) -> ConfigLoader::ConfigureProcessDependencies
    EXPECT_CALL(mockConfigLoaderDriver, getStartupConfigExecutionDependencies(_, _, _))
            .Times(1)
            .WillOnce(DoAll(SetArgReferee<2>(startupConfigDeps), Return(StdReturnType::OK)));

    // __________________________________________________________________________________________________________________________________
    // ConfigLoader::Configure method call will trigger the methods needed for testing from InstanceIf
    // The methods are: reportsProcessState, setTimeout, setOneShot, setRoleAsPHM, add_dependency, AddToFunctionGroupState,
    // setCredentials, pushSupplementaryGroup, set_qnx_secpol_type, SetProcessLimit, does_dependency_exist, SetProcessExecutionError,
    // IsAssignedMoreThanOneFg. They are checked via logs.
    // __________________________________________________________________________________________________________________________________
    ASSERT_EQ(StdReturnType::OK, configLoader->Configure());
}

TEST_F(LDR_CFGLDR_CT, setRoleAsSM)
{
    // __________ helpful variables __________

    // processConfig used for getProcessConfig mock call
    exm::cfgldr::ProcessConfig processConfig;
    processConfig.exeArPath.TrySetNonEmptyStr("/dummyAppexeArPath");
    processConfig.processFCAffiliation.TrySetStr("STATE_MANAGEMENT");

    // arPathFGs/arPathFGSs used for getModeGroupARPaths/getModeDeclarationsOfModeGroup mock calls
    exm::cfgldr::IConfigLoaderDriver::AutosarArPath arPathAu;
    exm::cfgldr::IConfigLoaderDriver::FGsArPathList arPathFGs;
    exm::cfgldr::IConfigLoaderDriver::FGSsArPathList arPathFGSs;
    arPathAu.TrySetNonEmptyStr("/dummyAppexeArPath");
    ASSERT_EQ(arPathFGs.Push_back(arPathAu), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu), true);

    // shortNames used for getProcessShortnames mock call
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName;
    shortName.TrySetNonEmptyStr("dummyAppInstA");
    utils::vector<exm::cfgldr::IConfigLoaderDriver::ShortName, exm::cfgldr::IConfigLoaderDriver::SHORTNAME_LIST_MAX_SIZE> shortNames;
    ASSERT_EQ(shortNames.Push_back(shortName), true);

    // startupCfgName/startupCfgNames used for getStartupConfigShortnamesOfProcess mock call
    exm::cfgldr::IConfigLoaderDriver::ShortName startupCfgName;
    utils::vector<exm::cfgldr::IConfigLoaderDriver::ShortName, exm::cfgldr::IConfigLoaderDriver::SHORTNAME_LIST_MAX_SIZE> startupCfgNames;
    startupCfgName.TrySetNonEmptyStr("dummyAppInstA");
    ASSERT_EQ(startupCfgNames.Push_back(startupCfgName), true);

    // ___________________________________________________________________________
    //   EXPECT_CALLs which occur while executing ConfigLoader::Configure method
    // ___________________________________________________________________________

    // ConfigLoader::Configure
    EXPECT_CALL(mockConfigLoaderDriver, isOperational()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(mockProvider, CleanProcessDataBase()).Times(1);
    EXPECT_CALL(mockProvider, WriteProcessDataBase()).Times(1);

    // ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups
    EXPECT_CALL(mockConfigLoaderDriver, getModeGroupARPaths(_))
            .Times(1)
            .WillOnce(DoAll(SetArgReferee<0>(arPathFGs), Return(StdReturnType::OK)));

    // ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups -> ConfigLoader::ConfigureFuncGroup
    EXPECT_CALL(mockConfigLoaderDriver, getModeDeclarationsOfModeGroup(_, _))
            .Times(2)
            .WillRepeatedly(DoAll(SetArgReferee<1>(arPathFGSs), Return(StdReturnType::OK)));

    // ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups -> ConfigLoader::ConfigureFuncGroup ->
    // ConfigLoader::ConfigureFuncGroupState
    EXPECT_CALL(mockConfigLoaderDriver, getModeDeclarationArPath(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockProvider, AppendFuncGroupStateWithId(_, _)).Times(1).WillOnce(Return(true));

    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses
    EXPECT_CALL(mockConfigLoaderDriver, getProcessShortnames(_))
            .Times(1)
            .WillOnce(DoAll(SetArgReferee<0>(shortNames), Return(StdReturnType::OK)));

    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses -> ConfigLoader::CreateProcess
    EXPECT_CALL(mockConfigLoaderDriver, getProcessConfig(_, _))
            .Times(1)
            .WillOnce(DoAll(SetArgReferee<1>(processConfig), Return(StdReturnType::OK)));
    Expectation getStartupConfigShortnamesOfProcessFirst =
            EXPECT_CALL(mockConfigLoaderDriver, getStartupConfigShortnamesOfProcess(_, _))
                    .Times(1)
                    .WillOnce(DoAll(SetArgReferee<1>(startupCfgNames), Return(StdReturnType::OK)));

    EXPECT_CALL(mockConfigLoaderDriver, getStartupConfigTerminationBehavior(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockConfigLoaderDriver, getProcessArPath(_, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockProvider, AppendProcessWithId(_, _)).Times(1).WillOnce(Return(false));

    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses -> ConfigLoader::ConfigureProcessStartup(1)
    EXPECT_CALL(mockConfigLoaderDriver, getStartupConfigShortnamesOfProcess(_, _))
            .Times(1)
            .After(getStartupConfigShortnamesOfProcessFirst)
            .WillOnce(Return(StdReturnType::OK));

    // _____________________________________________________________________________________________________________
    //  ConfigLoader::Configure method call will trigger setRoleAsSM - the method needed for testing from InstanceIf
    // _____________________________________________________________________________________________________________
    ASSERT_EQ(StdReturnType::OK, configLoader->Configure());
}

} // namespace testing
} // namespace exm