#define private public
#include "cfgldr/ConfigLoader.hpp"
#undef private

#include "TestMacros.hpp"
#include "mocks/Mock_IConfigLoaderDriver.hpp"
#include "mocks/Mock_IFunctionDependencies.hpp"
#include "mocks/Mock_IMutex.hpp"
#include "mocks/Mock_InstanceIf.hpp"
#include "gtest/gtest.h"

using namespace std;

using ::testing::_;
using ::testing::Invoke;
using ::testing::WithArgs;
using ::testing::DoAll;
using ::testing::Return;

namespace exm
{
namespace testing
{
/// @brief Fixture for ConfigLoader testing
/// @page ConfigLoader_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigLoader_UT
///      :id: TS_UT_ConfigLoader
///      :status: accepted
///      :tests: SC_EXM_CFGLDR
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of cfgldr::ConfigLoader class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for cfgldr::ConfigLoader class.
///
///      **Test cases**
///
///      .. doxygenpage:: ConfigLoader_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureFuncGroups fails to get function groups**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureFuncGroupsFailsToGetFgs)
{
    Mock_IFunctionDependencies mfe;
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader cfgldr(mfe, ecucfg, pdbp);

    EXPECT_CALL(ecucfg, getModeGroupShortnames(::testing::_))
        .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_NE(cfgldr.ConfigureFuncGroups(), StdReturnType::OK);
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureFuncGroup invalid parameter**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureFuncGroupInvalidParam)
{
    Mock_IFunctionDependencies mfe;
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader cfgldr(mfe, ecucfg, pdbp);

    cfgldr::IConfigLoaderDriver::ShortName name;
    ASSERT_NE(cfgldr.ConfigureFuncGroup(name), StdReturnType::OK);
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureFuncGroup fails to get states**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureFuncGroupFailsToGetStates)
{
    Mock_IFunctionDependencies mfe;
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader cfgldr(mfe, ecucfg, pdbp);

    EXPECT_CALL(mfe, FuncGroup_GetOrCreate(::testing::_))
        .Times(1);

    EXPECT_CALL(ecucfg, getModeGroupShortnames(::testing::_))
        .WillRepeatedly(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(ecucfg, getModeDeclarationsOfModeGroup(::testing::_, ::testing::_))
        .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    cfgldr::IConfigLoaderDriver::ShortName name;
    name.TrySetStr("FG");
    ASSERT_NE(cfgldr.ConfigureFuncGroup(name), StdReturnType::OK);
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcesses fails to get processes**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessesFailsToGetProcesses)
{
    Mock_IFunctionDependencies mfe;
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader cfgldr(mfe, ecucfg, pdbp);

    EXPECT_CALL(ecucfg, getProcessShortnames(::testing::_))
        .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_NE(cfgldr.ConfigureProcesses(), StdReturnType::OK);
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: CreateProcess::getProcessConfig fails**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, CreateProcessgetProcessConfigFails)
{
    Mock_IFunctionDependencies mfe;
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader cfgldr(mfe, ecucfg, pdbp);

    cfgldr::IConfigLoaderDriver::ShortName pName, sName;
    bool dummy = false;

    ASSERT_OK(pName.TrySetNonEmptyStr("Process_1_A"));

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_))
        .Times(1);

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_, ::testing::_))
        .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_NE(cfgldr.CreateProcess(pName, dummy), StdReturnType::OK);
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: CreateProcess configuration of process fails**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, CreateProcessConfigureProcessFails)
{
    ::testing::NiceMock<Mock_IFunctionDependencies> mfe;
    ::testing::NiceMock<Mock_IConfigLoaderDriver> ecucfg;
    ::testing::NiceMock<Mock_InstanceIf> instance;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader cfgldr(mfe, ecucfg, pdbp);
    cfgldr::IConfigLoaderDriver::ShortName pName, sName;
    bool dummy = false;

    ASSERT_OK(pName.TrySetNonEmptyStr("Process_1_A"));

    // Simulate some default behavior

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_))
        .Times(1);

    cfgldr::ProcessConfig pConfig;

    EXPECT_CALL(ecucfg, getProcessConfig(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(ecucfg, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_NE(cfgldr.CreateProcess(pName, dummy), StdReturnType::OK);
}

//Test for CreateProcessConfigureProcessFCAffiliationFails is now removed
//Why? configureProcessFCAffiliation doesnt fail as there are only 3 possible values and validation is done from tool

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessFCAffiliation Platform Health Management**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessFCAffiliationPHM)
{
    Mock_InstanceIf instance;
    Mock_IFunctionDependencies mfe;
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader cfgldr(mfe, ecucfg, pdbp);
    cfgldr::ProcessConfig pconfig;

    pconfig.processFCAffiliation.TrySetStr("PLATFORM_HEALTH_MANAGEMENT");

    EXPECT_CALL(instance, setRoleAsPHM()).Times(1);
    EXPECT_CALL(instance, setRoleAsSM()).Times(0);
    EXPECT_CALL(instance, setRoleAsECUCFG()).Times(0);
    EXPECT_CALL(instance, setRoleAsEarlyProcess()).Times(0);

    ASSERT_OK(cfgldr.ConfigureProcessFCAffiliation(instance, pconfig));
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessFCAffiliation State Management**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessFCAffiliationSM)
{
    Mock_InstanceIf instance;
    Mock_IFunctionDependencies mfe;
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader cfgldr(mfe, ecucfg, pdbp);
    cfgldr::ProcessConfig pconfig;

    pconfig.processFCAffiliation.TrySetStr("STATE_MANAGEMENT");

    EXPECT_CALL(instance, setRoleAsPHM()).Times(0);
    EXPECT_CALL(instance, setRoleAsSM()).Times(1);
    EXPECT_CALL(instance, setRoleAsECUCFG()).Times(0);
    EXPECT_CALL(instance, setRoleAsEarlyProcess()).Times(0);

    ASSERT_OK(cfgldr.ConfigureProcessFCAffiliation(instance, pconfig));
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessFCAffiliation empty**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessFCAffiliationEmpty)
{
    Mock_InstanceIf instance;
    Mock_IFunctionDependencies mfe;
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader cfgldr(mfe, ecucfg, pdbp);
    cfgldr::ProcessConfig pconfig;

    EXPECT_CALL(instance, setRoleAsPHM()).Times(0);
    EXPECT_CALL(instance, setRoleAsSM()).Times(0);
    EXPECT_CALL(instance, setRoleAsECUCFG()).Times(0);
    EXPECT_CALL(instance, setRoleAsEarlyProcess()).Times(0);

    ASSERT_OK(cfgldr.ConfigureProcessFCAffiliation(instance, pconfig));
}

//ConfigLoader_UT, ConfigureProcessFCAffiliationInvalid test case is now removed
//Why? because the tool itself doesn't allow us to type any string
//only three options are available: empty/PHM/STM

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcess invalid CPU mask**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessInvalidCpuMask)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);
    cfgldr::ProcessConfig pConfig;

    pConfig.coreMask = static_cast<uint32_t>(0xb111111111111);

    ldr::InstanceIf* dummy = mfe->getNewInstance("Dummy", "Dummy");
    ASSERT_NE(dummy, nullptr);

    ASSERT_NE(config_loader.ConfigureProcess(*dummy, pConfig), StdReturnType::OK);

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcess pushSupplementaryGroup fails**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessPushSupplementaryGroupFails)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);
    cfgldr::ProcessConfig pConfig;
    ::testing::NiceMock<Mock_InstanceIf> instance;

    ASSERT_OK(pConfig.sgids.try_push_back(42));

    EXPECT_CALL(instance, pushSupplementaryGroup(::testing::_))
        .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_NE(config_loader.ConfigureProcess(instance, pConfig), StdReturnType::OK);

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcess pushSupplementaryGroup succeeds**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessPushSupplementaryGroupSucceeds)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);
    cfgldr::ProcessConfig pConfig;
    ::testing::NiceMock<Mock_InstanceIf> instance;

    ASSERT_OK(pConfig.sgids.try_push_back(42));

    EXPECT_CALL(instance, pushSupplementaryGroup(::testing::_))
        .WillRepeatedly(::testing::Return(StdReturnType::OK));

    ASSERT_EQ(config_loader.ConfigureProcess(instance, pConfig), StdReturnType::OK);

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcess set_qnx_secpol_type fails**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessSetQnxSecPolTypeFails)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);
    cfgldr::ProcessConfig pConfig;
    ::testing::NiceMock<Mock_InstanceIf> instance;

    ASSERT_OK(pConfig.secPolTypeName.TrySetNonEmptyStr("abc"));

    EXPECT_CALL(instance, set_qnx_secpol_type(::testing::_))
        .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_NE(config_loader.ConfigureProcess(instance, pConfig), StdReturnType::OK);

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessStartup fail getStartupConfigTimeouts**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessStartup_Fail_ConfigureProcessTimeouts)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);

    EXPECT_CALL(ecucfg, getStartupConfigTimeouts(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ldr::InstanceIf* instance = mfe->getNewInstance("Dummy", "Dummy");
    ASSERT_NE(instance, nullptr);
    //mfe->registerInstance(dummy);

    cfgldr::IConfigLoaderDriver::ShortName pName;
    cfgldr::IConfigLoaderDriver::ShortName sName;

    ASSERT_ERR(config_loader.ConfigureProcessStartup(*instance, pName, sName));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessStartup getStartupConfigShortnamesOfProcess fails**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessStartupGetStartupConfigShortnamesOfProcessFails)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);

    EXPECT_CALL(ecucfg, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
        .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    ldr::InstanceIf* dummy = mfe->getNewInstance("Dummy", "Dummy");
    ASSERT_NE(dummy, nullptr);
    mfe->registerInstance(dummy);

    cfgldr::IConfigLoaderDriver::ShortName pName;
    ASSERT_OK(pName.TrySetNonEmptyStr("Dummy"));

    ASSERT_ERR(config_loader.ConfigureProcessStartup(pName));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessStartup empty startup configs**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessStartupGetStartupConfigsNoConfig)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);
    cfgldr::IConfigLoaderDriver::ShortNames emptyNames;

    EXPECT_CALL(ecucfg, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
        .WillRepeatedly(
            DoAll(::testing::SetArgReferee<1>(emptyNames), ::testing::Return(StdReturnType::OK)));

    ldr::InstanceIf* dummy = mfe->getNewInstance("Dummy", "Dummy");
    ASSERT_NE(dummy, nullptr);

    cfgldr::IConfigLoaderDriver::ShortName pName;
    ASSERT_OK(pName.TrySetNonEmptyStr("Dummy"));

    ASSERT_OK(config_loader.ConfigureProcessStartup(pName));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessStartup multiple startup configs**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessStartupGetStartupConfigsMultipleConfigs)
{
    ::testing::NiceMock<Mock_IMutex> m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    ::testing::NiceMock<Mock_IConfigLoaderDriver> ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);

    cfgldr::IConfigLoaderDriver::ShortNames multiNames;
    cfgldr::IConfigLoaderDriver::ShortName p1AConfig;
    cfgldr::IConfigLoaderDriver::ShortName dummyConfig;
    ASSERT_OK(p1AConfig.TrySetNonEmptyStr("Process_1_A_StartupConfig"));
    ASSERT_OK(dummyConfig.TrySetNonEmptyStr("dummyConfig"));
    ASSERT_OK(multiNames.try_push_back(p1AConfig));
    ASSERT_OK(multiNames.try_push_back(dummyConfig));

    EXPECT_CALL(ecucfg, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
        .WillRepeatedly(
            DoAll(::testing::SetArgReferee<1>(multiNames), ::testing::Return(StdReturnType::OK)));

    ldr::InstanceIf* p1A = mfe->getNewInstance("Process_1_A", "Process_1_A");
    ASSERT_NE(p1A, nullptr);

    cfgldr::IConfigLoaderDriver::ShortName pName;
    ASSERT_OK(pName.TrySetNonEmptyStr("Process_1_A"));

    ASSERT_OK(config_loader.ConfigureProcessStartup(pName));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessStartup registerInstance fails**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessStartupGetStartupConfigsRegisterInstanceFails)
{
    ::testing::NiceMock<Mock_IMutex> m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    ::testing::NiceMock<Mock_IConfigLoaderDriver> ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);

    cfgldr::IConfigLoaderDriver::ShortNames configNames;
    cfgldr::IConfigLoaderDriver::ShortName p1AConfig;
    ASSERT_OK(p1AConfig.TrySetNonEmptyStr("Process_1_A_StartupConfig"));
    ASSERT_OK(configNames.try_push_back(p1AConfig));

    EXPECT_CALL(ecucfg, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
        .WillRepeatedly(
            DoAll(::testing::SetArgReferee<1>(configNames), ::testing::Return(StdReturnType::OK)));

    ldr::InstanceIf* p1A = mfe->getNewInstance("Process_1_A", "Process_1_A");
    ASSERT_NE(p1A, nullptr);
    // We already register the instance to provoke an error inside the function under test
    mfe->registerInstance(p1A);

    cfgldr::IConfigLoaderDriver::ShortName pName;
    ASSERT_OK(pName.TrySetNonEmptyStr("Process_1_A"));

    ASSERT_ERR(config_loader.ConfigureProcessStartup(pName));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessStartup getStartupConfigEnvVars fails**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessStartupGetStartupConfigEnvVarsFails)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    ::testing::NiceMock<Mock_IConfigLoaderDriver> ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);

    cfgldr::IConfigLoaderDriver::ShortNames configNames;
    cfgldr::IConfigLoaderDriver::ShortName p1AConfig;
    ASSERT_OK(p1AConfig.TrySetNonEmptyStr("Process_1_A_StartupConfig"));
    ASSERT_OK(configNames.try_push_back(p1AConfig));

    EXPECT_CALL(ecucfg, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
        .WillRepeatedly(
            DoAll(::testing::SetArgReferee<1>(configNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_, ::testing::_, ::testing::_))
        .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    ldr::InstanceIf* p1A = mfe->getNewInstance("Process_1_A", "Process_1_A");
    ASSERT_NE(p1A, nullptr);

    cfgldr::IConfigLoaderDriver::ShortName pName;
    ASSERT_OK(pName.TrySetNonEmptyStr("Process_1_A"));

    ASSERT_ERR(config_loader.ConfigureProcessStartup(pName));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessStartup getStartupConfigOptions fails**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessStartupSubFunctionArgumentsFails)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    ::testing::NiceMock<Mock_IConfigLoaderDriver> ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);

    cfgldr::IConfigLoaderDriver::ShortName pName;
    cfgldr::IConfigLoaderDriver::ShortName sName;
    ASSERT_OK(pName.TrySetNonEmptyStr("Process_1_A"));
    ASSERT_OK(sName.TrySetNonEmptyStr("DogsGoAway"));

    ldr::InstanceIf* instance = mfe->getNewInstance("Process_1_A", "Process_1_A");
    ASSERT_NE(instance, nullptr);

    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(config_loader.ConfigureProcessStartup(*instance, pName, sName));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessStartup getStartupConfigExecutionDependencies fails**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessStartupSubFunctionDependenciesFails)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    ::testing::NiceMock<Mock_IConfigLoaderDriver> ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);

    cfgldr::IConfigLoaderDriver::ShortName pName;
    cfgldr::IConfigLoaderDriver::ShortName sName;
    ASSERT_OK(pName.TrySetNonEmptyStr("Process_1_A"));
    ASSERT_OK(sName.TrySetNonEmptyStr("DogsGoAway"));

    ldr::InstanceIf* instance = mfe->getNewInstance("Process_1_A", "Process_1_A");
    ASSERT_NE(instance, nullptr);

    EXPECT_CALL(ecucfg, getStartupConfigExecutionDependencies(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(config_loader.ConfigureProcessStartup(*instance, pName, sName));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessStartup getStartupConfigModeDependencies fails**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessStartupSubFunctionStatesFails)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    ::testing::NiceMock<Mock_IConfigLoaderDriver> ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);

    cfgldr::IConfigLoaderDriver::ShortName pName;
    cfgldr::IConfigLoaderDriver::ShortName sName;
    ASSERT_OK(pName.TrySetNonEmptyStr("Process_1_A"));
    ASSERT_OK(sName.TrySetNonEmptyStr("DogsGoAway"));

    ldr::InstanceIf* instance = mfe->getNewInstance("Process_1_A", "Process_1_A");
    ASSERT_NE(instance, nullptr);

    EXPECT_CALL(ecucfg, getStartupConfigModeDependencies(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(config_loader.ConfigureProcessStartup(*instance, pName, sName));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessStartup getStartupConfigScheduling fails**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessStartupSubFunctionSchedulingFails)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    ::testing::NiceMock<Mock_IConfigLoaderDriver> ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);

    cfgldr::IConfigLoaderDriver::ShortName pName;
    cfgldr::IConfigLoaderDriver::ShortName sName;
    ASSERT_OK(pName.TrySetNonEmptyStr("Process_1_A"));
    ASSERT_OK(sName.TrySetNonEmptyStr("DogsGoAway"));

    ldr::InstanceIf* instance = mfe->getNewInstance("Process_1_A", "Process_1_A");
    ASSERT_NE(instance, nullptr);

    EXPECT_CALL(ecucfg, getStartupConfigScheduling(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(config_loader.ConfigureProcessStartup(*instance, pName, sName));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessStartup getStartupConfigLimits fails**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessStartupSubFunctionLimitsFails)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    ::testing::NiceMock<Mock_IConfigLoaderDriver> ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);

    cfgldr::IConfigLoaderDriver::ShortName pName;
    cfgldr::IConfigLoaderDriver::ShortName sName;
    ASSERT_OK(pName.TrySetNonEmptyStr("Process_1_A"));
    ASSERT_OK(sName.TrySetNonEmptyStr("DogsGoAway"));

    ldr::InstanceIf* instance = mfe->getNewInstance("Process_1_A", "Process_1_A");
    ASSERT_NE(instance, nullptr);

    EXPECT_CALL(ecucfg, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(config_loader.ConfigureProcessStartup(*instance, pName, sName));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessEnvVars getStartupConfigEnvVars fails**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessEnvVarsGetEnvVarsFails)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);

    cfgldr::IConfigLoaderDriver::ShortName p1AConfig;
    ASSERT_OK(p1AConfig.TrySetNonEmptyStr("Process_1_A_StartupConfig"));

    cfgldr::IConfigLoaderDriver::ShortName p1AName;
    ASSERT_OK(p1AName.TrySetNonEmptyStr("Process_1_A"));

    ldr::InstanceIf* p1A_instance = mfe->getNewInstance("Process_1_A", "Process_1_A");
    ASSERT_NE(p1A_instance, nullptr);

    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_, ::testing::_, ::testing::_))
        .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(config_loader.ConfigureProcessEnvVars(*p1A_instance, p1AName, p1AConfig));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcess max number of env vars exceeded**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessEnvVarsMaxNumberExceed)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);

    cfgldr::IConfigLoaderDriver::EnvVars envVars;
    cfgldr::IConfigLoaderDriver::EnvVar envVar;
    ASSERT_OK(envVar.TrySetNonEmptyStr("DummyEnvVar"));
    ASSERT_OK(envVars.try_push_back(envVar));

    cfgldr::IConfigLoaderDriver::ShortName p1AConfig;
    ASSERT_OK(p1AConfig.TrySetNonEmptyStr("Process_1_A_StartupConfig"));

    cfgldr::IConfigLoaderDriver::ShortName p1AName;
    ASSERT_OK(p1AName.TrySetNonEmptyStr("Process_1_A"));

    ldr::InstanceIf* p1A_instance = mfe->getNewInstance("Process_1_A", "Process_1_A");
    ASSERT_NE(p1A_instance, nullptr);

    // Completely fill the environment variable vector of the instance, one EnvVar is automatically added during instance initialization
    for (uint32_t i = 0; i < (utils::MAX_EFFECTIVE_ENV_VARIABLES - 1); i++)
    {
        p1A_instance->envars.add_env("key=value");
    }

    EXPECT_CALL(ecucfg, getStartupConfigEnvVars(::testing::_, ::testing::_, ::testing::_))
        .WillRepeatedly(
            DoAll(::testing::SetArgReferee<2>(envVars), ::testing::Return(StdReturnType::OK)));

    ASSERT_ERR(config_loader.ConfigureProcessEnvVars(*p1A_instance, p1AName, p1AConfig));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessArguments getStartupConfigOptions fails**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessArgumentsGetArgumentsFails)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);

    cfgldr::IConfigLoaderDriver::ShortName p1AConfig;
    ASSERT_OK(p1AConfig.TrySetNonEmptyStr("Process_1_A_StartupConfig"));

    cfgldr::IConfigLoaderDriver::ShortName p1AName;
    ASSERT_OK(p1AName.TrySetNonEmptyStr("Process_1_A"));

    ldr::InstanceIf* p1A_instance = mfe->getNewInstance("Process_1_A", "Process_1_A");
    ASSERT_NE(p1A_instance, nullptr);

    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_, ::testing::_, ::testing::_))
        .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(config_loader.ConfigureProcessArguments(*p1A_instance, p1AName, p1AConfig));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessArguments max arg count exceeded**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessArgumentsMaxNumberExceed)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);

    cfgldr::IConfigLoaderDriver::Options opts;
    cfgldr::IConfigLoaderDriver::Option opt;
    ASSERT_OK(opt.TrySetNonEmptyStr("DummyOpt"));
    ASSERT_OK(opts.try_push_back(opt));

    cfgldr::IConfigLoaderDriver::ShortName p1AConfig;
    ASSERT_OK(p1AConfig.TrySetNonEmptyStr("Process_1_A_StartupConfig"));

    cfgldr::IConfigLoaderDriver::ShortName p1AName;
    ASSERT_OK(p1AName.TrySetNonEmptyStr("Process_1_A"));

    ldr::InstanceIf* p1A_instance = mfe->getNewInstance("Process_1_A", "Process_1_A");
    ASSERT_NE(p1A_instance, nullptr);

    // Completely fill the arguments vector of the instance
    for (uint32_t i = 0; i < (utils::MAX_ARGUMENTS); i++)
    {
        p1A_instance->arguments.add_arg("-option");
    }

    EXPECT_CALL(ecucfg, getStartupConfigOptions(::testing::_, ::testing::_, ::testing::_))
        .WillRepeatedly(
            DoAll(::testing::SetArgReferee<2>(opts), ::testing::Return(StdReturnType::OK)));

    ASSERT_ERR(config_loader.ConfigureProcessArguments(*p1A_instance, p1AName, p1AConfig));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessDependencies with unknown dependency**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessDependenciesUnknowDep)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);

    cfgldr::IConfigLoaderDriver::Dependencies deps;
    cfgldr::IConfigLoaderDriver::Dependency dep;
    ASSERT_OK(dep.Process.TrySetNonEmptyStr("UnknownProc"));
    ASSERT_OK(deps.try_push_back(dep));

    cfgldr::IConfigLoaderDriver::ShortName p1AConfig;
    ASSERT_OK(p1AConfig.TrySetNonEmptyStr("Process_1_A_StartupConfig"));

    cfgldr::IConfigLoaderDriver::ShortName p1AName;
    ASSERT_OK(p1AName.TrySetNonEmptyStr("Process_1_A"));

    ldr::InstanceIf* p1A_instance = mfe->getNewInstance("Process_1_A", "Process_1_A");
    ASSERT_NE(p1A_instance, nullptr);

    EXPECT_CALL(ecucfg, getStartupConfigExecutionDependencies(::testing::_, ::testing::_, ::testing::_))
        .WillRepeatedly(
            DoAll(::testing::SetArgReferee<2>(deps), ::testing::Return(StdReturnType::OK)));

    ASSERT_ERR(config_loader.ConfigureProcessDependencies(*p1A_instance, p1AName, p1AConfig));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessDependencies with duplicated dependency**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessDependenciesDuplicatedDep)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);

    cfgldr::IConfigLoaderDriver::Dependencies deps;
    cfgldr::IConfigLoaderDriver::Dependency dep;
    ASSERT_OK(dep.Process.TrySetNonEmptyStr("DummyProc"));
    dep.type = ldr::Dependency::Type::RUNNING;
    ASSERT_OK(deps.try_push_back(dep));

    cfgldr::IConfigLoaderDriver::ShortName p1AConfig;
    ASSERT_OK(p1AConfig.TrySetNonEmptyStr("Process_1_A_StartupConfig"));

    cfgldr::IConfigLoaderDriver::ShortName p1AName;
    ASSERT_OK(p1AName.TrySetNonEmptyStr("Process_1_A"));

    ldr::InstanceIf* p1A_instance = mfe->getNewInstance("Process_1_A", "Process_1_A");
    ASSERT_NE(p1A_instance, nullptr);

    ldr::InstanceIf* dummy_instance = mfe->getNewInstance("DummyProc", "DummyProc");
    ASSERT_NE(dummy_instance, nullptr);

    p1A_instance->add_dependency(dummy_instance, ldr::Dependency::Type::RUNNING);

    EXPECT_CALL(ecucfg, getStartupConfigExecutionDependencies(::testing::_, ::testing::_, ::testing::_))
        .WillRepeatedly(
            DoAll(::testing::SetArgReferee<2>(deps), ::testing::Return(StdReturnType::OK)));

    ASSERT_ERR(config_loader.ConfigureProcessDependencies(*p1A_instance, p1AName, p1AConfig));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessDependencies with invalid dependency**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessDependenciesInvalidDep)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);

    cfgldr::IConfigLoaderDriver::Dependencies deps;
    cfgldr::IConfigLoaderDriver::Dependency dep;
    ASSERT_OK(dep.Process.TrySetNonEmptyStr("DummyProc"));
    dep.type = ldr::Dependency::Type::TERMINATED;
    ASSERT_OK(deps.try_push_back(dep));

    cfgldr::IConfigLoaderDriver::ShortName p1AConfig;
    ASSERT_OK(p1AConfig.TrySetNonEmptyStr("Process_1_A_StartupConfig"));

    cfgldr::IConfigLoaderDriver::ShortName p1AName;
    ASSERT_OK(p1AName.TrySetNonEmptyStr("Process_1_A"));

    ldr::InstanceIf* p1A_instance = mfe->getNewInstance("Process_1_A", "Process_1_A");
    ASSERT_NE(p1A_instance, nullptr);

    ldr::InstanceIf* dummy_instance = mfe->getNewInstance("DummyProc", "DummyProc");
    ASSERT_NE(dummy_instance, nullptr);

    // This will provoke an error due to invalid dependency -> TERMINATED dependency is allowed to oneshot app only
    dummy_instance->reportsProcessState(true);

    EXPECT_CALL(ecucfg, getStartupConfigExecutionDependencies(::testing::_, ::testing::_, ::testing::_))
        .WillRepeatedly(
            DoAll(::testing::SetArgReferee<2>(deps), ::testing::Return(StdReturnType::OK)));

    ASSERT_ERR(config_loader.ConfigureProcessDependencies(*p1A_instance, p1AName, p1AConfig));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessStates with unknown function group**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessStatesUnknownFg)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);

    cfgldr::IConfigLoaderDriver::FGDependencies fgDeps;
    cfgldr::IConfigLoaderDriver::FGDependency fgDep;
    ASSERT_OK(fgDep.functionGroup.TrySetNonEmptyStr("UnknownFg"));
    ASSERT_OK(fgDeps.try_push_back(fgDep));

    cfgldr::IConfigLoaderDriver::ShortName p1AConfig;
    ASSERT_OK(p1AConfig.TrySetNonEmptyStr("Process_1_A_StartupConfig"));

    cfgldr::IConfigLoaderDriver::ShortName p1AName;
    ASSERT_OK(p1AName.TrySetNonEmptyStr("Process_1_A"));

    ldr::InstanceIf* p1A_instance = mfe->getNewInstance("Process_1_A", "Process_1_A");
    ASSERT_NE(p1A_instance, nullptr);

    EXPECT_CALL(ecucfg, getStartupConfigModeDependencies(::testing::_, ::testing::_, ::testing::_))
        .WillRepeatedly(
            DoAll(::testing::SetArgReferee<2>(fgDeps), ::testing::Return(StdReturnType::OK)));

    ASSERT_ERR(config_loader.ConfigureProcessStates(*p1A_instance, p1AName, p1AConfig));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessStates with unknown function group state**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessStatesUnknownFgState)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);

    cfgldr::IConfigLoaderDriver::FGDependencies fgDeps;
    cfgldr::IConfigLoaderDriver::FGDependency fgDep;
    ASSERT_OK(fgDep.functionGroup.TrySetNonEmptyStr("DummyFg"));
    ASSERT_OK(fgDep.functionGroupState.TrySetNonEmptyStr("UnknownFgState"));
    ASSERT_OK(fgDeps.try_push_back(fgDep));

    cfgldr::IConfigLoaderDriver::ShortName p1AConfig;
    ASSERT_OK(p1AConfig.TrySetNonEmptyStr("Process_1_A_StartupConfig"));

    cfgldr::IConfigLoaderDriver::ShortName p1AName;
    ASSERT_OK(p1AName.TrySetNonEmptyStr("Process_1_A"));

    ldr::InstanceIf* p1A_instance = mfe->getNewInstance("Process_1_A", "Process_1_A");
    ASSERT_NE(p1A_instance, nullptr);

    auto fgid = mfe->FuncGroup_GetOrCreate("DummyFg");
    auto fgsid = mfe->FuncGroupState_GetOrCreate("DummyFgState", fgid);
    (void)fgsid;

    EXPECT_CALL(ecucfg, getStartupConfigModeDependencies(::testing::_, ::testing::_, ::testing::_))
        .WillRepeatedly(
            DoAll(::testing::SetArgReferee<2>(fgDeps), ::testing::Return(StdReturnType::OK)));

    ASSERT_ERR(config_loader.ConfigureProcessStates(*p1A_instance, p1AName, p1AConfig));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessStates with invalid function group ID**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessStatesInvalidFgId)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);

    cfgldr::IConfigLoaderDriver::FGDependencies fgDeps;
    cfgldr::IConfigLoaderDriver::FGDependency fgDep;
    ASSERT_OK(fgDep.functionGroup.TrySetNonEmptyStr("DummyFg"));
    ASSERT_OK(fgDep.functionGroupState.TrySetNonEmptyStr("DummyFgState"));
    ASSERT_OK(fgDeps.try_push_back(fgDep));

    cfgldr::IConfigLoaderDriver::ShortName p1AConfig;
    ASSERT_OK(p1AConfig.TrySetNonEmptyStr("Process_1_A_StartupConfig"));

    cfgldr::IConfigLoaderDriver::ShortName p1AName;
    ASSERT_OK(p1AName.TrySetNonEmptyStr("Process_1_A"));

    ldr::InstanceIf* p1A_instance = mfe->getNewInstance("Process_1_A", "Process_1_A");
    ASSERT_NE(p1A_instance, nullptr);

    auto fgid = mfe->FuncGroup_GetOrCreate("DummyFg");
    auto fgsid = mfe->FuncGroupState_GetOrCreate("DummyFgState", fgid);
    (void)fgsid;

    auto fgid2 = mfe->FuncGroup_GetOrCreate("DummyFg1");
    auto fgsid2 = mfe->FuncGroupState_GetOrCreate("DummyFgState1", fgid2);

    p1A_instance->AddToFunctionGroupState(fgid2, fgsid2);

    EXPECT_CALL(ecucfg, getStartupConfigModeDependencies(::testing::_, ::testing::_, ::testing::_))
        .WillRepeatedly(
            DoAll(::testing::SetArgReferee<2>(fgDeps), ::testing::Return(StdReturnType::OK)));

    ASSERT_ERR(config_loader.ConfigureProcessStates(*p1A_instance, p1AName, p1AConfig));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessLimits getStartupConfigLimits fails**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessLimitsGetStartupConfigLimitsFails)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    Mock_IConfigLoaderDriver ecucfg;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);

    EXPECT_CALL(ecucfg, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
        .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    Mock_InstanceIf dummy;

    cfgldr::IConfigLoaderDriver::ShortName pName;
    ASSERT_OK(pName.TrySetNonEmptyStr("Dummy"));

    cfgldr::IConfigLoaderDriver::ShortName sName;
    ASSERT_OK(pName.TrySetNonEmptyStr("Dummy"));

    ASSERT_ERR(config_loader.ConfigureProcessLimits(dummy,pName,sName));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessLimits setProcessLimit for heap fails**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessLimitsSetProcessLimitHeapFails)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    Mock_IConfigLoaderDriver ecucfg;
    Mock_InstanceIf dummy;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);
    cfgldr::IConfigLoaderDriver::Limits limits;
    limits.heap = 1;
    limits.memory = -1;
    limits.stack = -1;
    limits.cpu = -1;

    EXPECT_CALL(ecucfg, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
        .WillRepeatedly(DoAll(
                ::testing::SetArgReferee<2>(limits),
                ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(dummy, SetProcessLimit(::testing::_))
        .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    cfgldr::IConfigLoaderDriver::ShortName pName;
    ASSERT_OK(pName.TrySetNonEmptyStr("Dummy"));

    cfgldr::IConfigLoaderDriver::ShortName sName;
    ASSERT_OK(pName.TrySetNonEmptyStr("Dummy"));

    ASSERT_ERR(config_loader.ConfigureProcessLimits(dummy,pName,sName));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessLimits setProcessLimit for system memory fails**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessLimitsSetProcessLimitSysMemFails)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    Mock_IConfigLoaderDriver ecucfg;
    Mock_InstanceIf dummy;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);
    cfgldr::IConfigLoaderDriver::Limits limits;
    limits.heap = -1;
    limits.memory = 1;
    limits.stack = -1;
    limits.cpu = -1;

    EXPECT_CALL(ecucfg, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
        .WillRepeatedly(DoAll(
                ::testing::SetArgReferee<2>(limits),
                ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(dummy, SetProcessLimit(::testing::_))
        .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    cfgldr::IConfigLoaderDriver::ShortName pName;
    ASSERT_OK(pName.TrySetNonEmptyStr("Dummy"));

    cfgldr::IConfigLoaderDriver::ShortName sName;
    ASSERT_OK(pName.TrySetNonEmptyStr("Dummy"));

    ASSERT_ERR(config_loader.ConfigureProcessLimits(dummy,pName,sName));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessLimits setProcessLimit for stack memory fails**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessLimitsSetProcessLimitStackMemFails)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    Mock_IConfigLoaderDriver ecucfg;
    Mock_InstanceIf dummy;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);
    cfgldr::IConfigLoaderDriver::Limits limits;
    limits.heap = -1;
    limits.memory = -1;
    limits.stack = 1;
    limits.cpu = -1;

    EXPECT_CALL(ecucfg, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
        .WillRepeatedly(DoAll(
                ::testing::SetArgReferee<2>(limits),
                ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(dummy, SetProcessLimit(::testing::_))
        .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    cfgldr::IConfigLoaderDriver::ShortName pName;
    ASSERT_OK(pName.TrySetNonEmptyStr("Dummy"));

    cfgldr::IConfigLoaderDriver::ShortName sName;
    ASSERT_OK(pName.TrySetNonEmptyStr("Dummy"));

    ASSERT_ERR(config_loader.ConfigureProcessLimits(dummy,pName,sName));

    delete mfe;
}

/// @page ConfigLoader_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ConfigureProcessLimits setProcessLimit for CPU fails**
///
/// @endverbatim
/// @}
TEST(ConfigLoader_UT, ConfigureProcessLimitsSetProcessLimitCPUFails)
{
    Mock_IMutex m;
    mfe::ManifestFrontEnd* mfe = new mfe::ManifestFrontEnd(m);
    Mock_IConfigLoaderDriver ecucfg;
    Mock_InstanceIf dummy;
    pdbp::ProcessDataBaseProvider pdbp;
    cfgldr::ConfigLoader config_loader(*mfe, ecucfg, pdbp);
    cfgldr::IConfigLoaderDriver::Limits limits;
    limits.heap = -1;
    limits.memory = -1;
    limits.stack = -1;
    limits.cpu = 1;

    EXPECT_CALL(ecucfg, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
        .WillRepeatedly(DoAll(
                ::testing::SetArgReferee<2>(limits),
                ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(dummy, SetProcessLimit(::testing::_))
        .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    cfgldr::IConfigLoaderDriver::ShortName pName;
    ASSERT_OK(pName.TrySetNonEmptyStr("Dummy"));

    cfgldr::IConfigLoaderDriver::ShortName sName;
    ASSERT_OK(pName.TrySetNonEmptyStr("Dummy"));

    ASSERT_ERR(config_loader.ConfigureProcessLimits(dummy,pName,sName));

    delete mfe;
}
}
}
