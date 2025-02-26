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
/// @file      ManifestFrontEnd_UT.cpp
/// @brief     Unit tests for the ManifestFrontEnd class
/// @author    Denis Gurita
//====================================================================================

#include "TestMacros.hpp"
#include "gtest/gtest.h"

#define private public

#include "mfe/ManifestFrontEnd.hpp"
#include "mocks/Mock_InstanceIf.hpp"
#include "utils/Mutex.hpp"

namespace exm
{

namespace mfe
{
class ManifestFrontEnd_test : public ManifestFrontEnd
{
public:
    ManifestFrontEnd_test(utils::IMutex& fdLock_) : ManifestFrontEnd::ManifestFrontEnd(fdLock_)
    {
        // left empty
    }

    StdReturnType GetProcessName(AppInstId appId, char** processName) override
    {
        (void)appId;
        *processName = param2_GetProcessName;
        return result_GetProcessName;
    }

    StdReturnType
    GetAppCurrentStartupConfigurationName(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName& configurationName) override
    {
        // Consume unused parameters
        static_cast<void>(appId);
        static_cast<void>(configurationName);

        return result_GetAppCurrentStartupConfigurationName;
    }

    // change for tests
    StdReturnType result_GetProcessName = StdReturnType::OK;
    char* param2_GetProcessName = nullptr;
    StdReturnType result_GetAppCurrentStartupConfigurationName = StdReturnType::OK;
};
} // namespace mfe
namespace testing
{

/// @class    ManifestFrontEnd_UT
/// @brief   Fixture for testing the mfe_unit - StateMachine
///
/// @page ManifestFrontEnd_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ManifestFrontEnd_UT
///      :id: TS_UT_ManifestFrontEnd
///      :status: accepted
///      :tests: SC_EXM_MFE
///      :tags:
///         test_equi_class,
///         no_test_boundary,
///         test_fault_inj
///
///      **Test Environment**
///         The script `ut_setup.py` is used to build the unit tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls the script `ut_run.py` to handle the test execution.
///         The build artifacts are the test executables and various dynamic and static libraries.
///         The target image for the Unit tests downloads the required libraries from conan packages.
///
///      **Test Preparation**
///         The Unit Tests are run via the `ut_run.py` script. Once the tests are built, they are copied over to the QEMU machine.
///         Each test is run sequentially due to various system calls which may affect the results if run parallelly. The test script opens a SSH connection to the QEMU machine and runs the test executable.
///         The script collects both the manner in which the test finishes and its output for creating the test reports which will be available as artifacts and also for generating the documentation.
///
///      **Test Scope**
///
///         This unit test case is to verify the functionalities of ManifestFrontEnd_UT class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for ManifestFrontEnd_UT class.
///         This implementation (the "original" one) creates a new instance
///         of the MFE for each test.
///
///      **Test Method Rationales**
///
///         The methods do not use the numeric input values, but rather pass them to other functions, or they are not directly included
///         in any mathematical operations or array accesing, so therefore boundary testing is not applicable.
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: ManifestFrontEnd_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class ManifestFrontEnd_UT : public ::testing::Test
{
public:
    ManifestFrontEnd_UT() {}
    virtual ~ManifestFrontEnd_UT() {}

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        mfe = new mfe::ManifestFrontEnd(lock);
    }
    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown()
    {
        delete mfe;
    }

    utils::Mutex lock;
    mfe::ManifestFrontEnd* mfe;
};

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetExecutableName fails due to invalid AppInstId**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetExecutableName_InvalidAppId)
{
    AppInstId appId = AppInstId::INVALID;
    utils::exeString executableName;
    executableName.TrySetNonEmptyStr("TestName");

    ASSERT_EQ(mfe->GetExecutableName(appId, executableName), StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: est for GetExecutableName fails due to executableName being nullptr**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetExecutableName_nullptr)
{
    AppInstId appId = AppInstId::FIRST_VALID_ID;
    utils::exeString exename;
    exename.TrySetStr(nullptr);
    ASSERT_EQ(mfe->GetExecutableName(appId, exename), StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: registerInstance invalid param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, registerInstance_InvalidParam)
{
    ASSERT_EQ(mfe->registerInstance(nullptr), -1);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: registerInstance Instance not part of the db**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, registerInstance_InstanceNotInDb)
{
    ldr::Instance instance;
    ASSERT_EQ(mfe->registerInstance(&instance), -1);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: registerInstance fails due to invalid ResourceGroupId**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, registerInstance_Fail)
{
    ldr::InstanceIf* instance = mfe->getNewInstance();
    Mock_InstanceIf mock_instance;
    (void)instance;

    EXPECT_CALL(mock_instance, GetResourceGroupId()).Times(1).WillRepeatedly(::testing::Return(ResourceGroupId::INVALID));
    ASSERT_EQ(mfe->registerInstance(&mock_instance), -1);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: unregisterInstance invalid param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, unregisterInstance_InvalidParam)
{
    ASSERT_EQ(mfe->unregisterInstance(nullptr), -1);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: unregisterInstance Instance not part of the db**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, unregisterInstance_InstanceNotInDb)
{
    ldr::Instance instance;
    ASSERT_EQ(mfe->unregisterInstance(&instance), -1);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: unregisterInstance fails due to invalid ResourceGroupId**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, unregisterInstance_Fail)
{
    ldr::InstanceIf* instance = mfe->getNewInstance();
    Mock_InstanceIf mock_instance;
    (void)instance;

    EXPECT_CALL(mock_instance, GetResourceGroupId()).Times(1).WillRepeatedly(::testing::Return(ResourceGroupId::INVALID));
    ASSERT_EQ(mfe->unregisterInstance(&mock_instance), -1);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for unregister_instance passing**
///
/// @endverbatim
/// @}
// Test for unregister_instance passing
TEST_F(ManifestFrontEnd_UT, unregisterInstance_Pass)
{
    ldr::InstanceIf* instance = mfe->getNewInstance();
    ASSERT_NE(instance, nullptr);
    ASSERT_EQ(mfe->registerInstance(instance), 0);
    ASSERT_EQ(mfe->unregisterInstance(instance), 0);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for unregister_instance passing**
///
/// @endverbatim
/// @}
// Test for unregister_instance passing
TEST_F(ManifestFrontEnd_UT, unregisterInstance_FailUninstall)
{
    ldr::InstanceIf* instance = mfe->getNewInstance();
    ASSERT_NE(instance, nullptr);
    ASSERT_EQ(mfe->registerInstance(instance), 0);

    // Artificially scupper the uninstall_instance() call by changing the DB state
    mfe->db.instanceObj[0].staticData.state_machine.set_state(exm::ldr::InstanceState::PREVIOUSLY_REMOVED);
    ASSERT_EQ(mfe->unregisterInstance(instance), -1);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Get too much new instance**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, getNewInstance_TooMuch)
{
    for (uint32_t i = 0; i < mfe::MAX_INSTANCES; i++)
    {
        ASSERT_NE(mfe->getNewInstance(), nullptr);
    }

    ASSERT_EQ(mfe->getNewInstance(), nullptr);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case:  call GetAppDependencies with a wrong id**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetAppDependencies_WrongId)
{
    StdReturnType ret;
    DependenciesWithAppId dependencies;

    ret = mfe->GetAppDependencies(static_cast<AppInstId>(-1), dependencies);
    ASSERT_NE(ret, StdReturnType::OK);

    ret = mfe->GetAppDependencies(static_cast<AppInstId>(500), dependencies);
    ASSERT_NE(ret, StdReturnType::OK);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case:  call GetListOfAppByRole and GetFullListOfApps with a full list**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetListOfApps_fullLists)
{
    StdReturnType ret;
    AppInstIds appList;

    for (ldr::id_t i = 0; i < static_cast<int32_t>(mfe::MAX_INSTANCES); i++)
    {
        ASSERT_EQ(appList.try_push_back(app_inst_id::FromId(i)), StdReturnType::OK);
    }

    ldr::InstanceIf* instance = mfe->getNewInstance();
    ASSERT_NE(instance, nullptr);

    ASSERT_EQ(instance->init("name", "/path"), 0);
    instance->setRoleAsSM();
    ASSERT_EQ(mfe->registerInstance(instance), 0);

    ret = mfe->GetFullListOfApps(appList);
    ASSERT_NE(ret, StdReturnType::OK);

    ret = mfe->GetListOfAppByRole(utils::AppRole(utils::AppRole::SM), appList);
    ASSERT_NE(ret, StdReturnType::OK);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call GetAppDependencies on an instance with an invalid dependency type**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetAppDependencies_InvalidDependencyType)
{
    ldr::InstanceIf* instance = mfe->getNewInstance();
    ASSERT_NE(instance, nullptr);
    ASSERT_EQ(instance->init("name", "/path"), 0);
    ASSERT_EQ(instance->add_dependency(instance, static_cast<ldr::Dependency::Type>(10U)), 0);
    ASSERT_EQ(mfe->registerInstance(instance), 0);

    DependenciesWithAppId dependencies;

    EXPECT_ERR(mfe->GetAppDependencies(static_cast<AppInstId>(0), dependencies));
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call GetAppDependencies when list of dependencies is full**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetAppDependencies_ListFull)
{
    ldr::InstanceIf* instance = mfe->getNewInstance();
    ASSERT_NE(instance, nullptr);
    ASSERT_EQ(instance->init("name", "/path"), 0);
    ASSERT_EQ(instance->add_dependency(instance, ldr::Dependency::Type::RUNNING), 0);
    ASSERT_EQ(mfe->registerInstance(instance), 0);

    DependenciesWithAppId dependencies;
    utils::Dependency<AppInstId> AplDependency(AppInstId::INVALID, utils::DependencyType::RUNNING);

    for (int32_t id = 0; id < static_cast<int32_t>(utils::MAX_PROCESS_DEPENDENCY); id++)
    {
        AplDependency.app = app_inst_id::FromId(id);
        ASSERT_EQ(dependencies.try_push_back(AplDependency), StdReturnType::OK);
    }

    EXPECT_ERR(mfe->GetAppDependencies(static_cast<AppInstId>(0), dependencies));
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call GetAppResolvers with a wrong id**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetAppResolvers_WrongId)
{
    ResolversWithAppId resolvers;
    StdReturnType ret;

    ret = mfe->GetAppResolvers(static_cast<AppInstId>(-1), resolvers);
    ASSERT_NE(ret, StdReturnType::OK);

    ret = mfe->GetAppResolvers(static_cast<AppInstId>(500), resolvers);
    ASSERT_NE(ret, StdReturnType::OK);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Calling FuncGroup_Remove with invalid params**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, FuncGroup_Remove_invalid)
{
    ResolversWithAppId resolvers;

    ASSERT_EQ(mfe->FuncGroup_Remove(""), StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Calling FuncGroupState_Remove with invalid params**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, FuncGroupState_Remove_invalid)
{
    ResolversWithAppId resolvers;

    ASSERT_EQ(mfe->FuncGroupState_Remove("", FuncGroupId::INVALID), StdReturnType::GENERAL_ERROR);
    ASSERT_EQ(mfe->FuncGroupState_Remove("", FuncGroupId::FIRST_VALID_ID), StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call GetAppResolver on an instance with an invalid resolver dependency type**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetAppResolver_InvalidDependencyType)
{
    ldr::InstanceIf* instanceIf = mfe->getNewInstance();
    ASSERT_NE(instanceIf, nullptr);
    instanceIf->init("someName", "SomePath");

    ldr::id_t id = mfe->getDb().instance_getter.id_by_name("someName");
    ldr::Instance* instance = &mfe->getDb().instance_getter.obj_by_id(id)->staticData;
    ASSERT_EQ(instance->add_resolver(instance->dbid, static_cast<ldr::Dependency::Type>(10U)), 0);
    ASSERT_EQ(mfe->registerInstance(instance), 0);

    ResolversWithAppId resolvers;

    EXPECT_ERR(mfe->GetAppResolvers(static_cast<AppInstId>(0), resolvers));
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call GetAppResolver when list of resolvers is full**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetAppResolver_ListFull)
{
    ldr::InstanceIf* instanceIf = mfe->getNewInstance();
    ASSERT_NE(instanceIf, nullptr);
    instanceIf->init("someName", "SomePath");

    ldr::id_t id = mfe->getDb().instance_getter.id_by_name("someName");
    ldr::Instance* instance = &mfe->getDb().instance_getter.obj_by_id(id)->staticData;
    ASSERT_EQ(instance->add_resolver(instance->dbid, ldr::Dependency::Type::RUNNING), 0);
    ASSERT_EQ(mfe->registerInstance(instance), 0);

    ResolversWithAppId resolvers;
    utils::Dependency<AppInstId> AplResolver(AppInstId::INVALID, utils::DependencyType::RUNNING);

    for (int32_t id = 0; id < static_cast<int32_t>(utils::MAX_PROCESS_RESOLVER); id++)
    {
        AplResolver.app = app_inst_id::FromId(id);
        ASSERT_EQ(resolvers.try_push_back(AplResolver), StdReturnType::OK);
    }

    EXPECT_ERR(mfe->GetAppResolvers(static_cast<AppInstId>(0), resolvers));
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call GetAppInfo with a wrong id**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetAppInfo_WrongId)
{
    utils::ApplicationInfo appInfo;
    StdReturnType ret;

    ret = mfe->GetAppInfo(static_cast<AppInstId>(-1), appInfo);
    ASSERT_NE(ret, StdReturnType::OK);

    ret = mfe->GetAppInfo(static_cast<AppInstId>(500), appInfo);
    ASSERT_NE(ret, StdReturnType::OK);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call GetAppInfo with no processName**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetAppInfo_noProcessName)
{

    ldr::InstanceIf* instanceIf = mfe->getNewInstance();
    ASSERT_NE(instanceIf, nullptr);
    ASSERT_EQ(mfe->registerInstance(instanceIf), 0);
    ldr::Instance* instance = static_cast<ldr::Instance*>(instanceIf);

    utils::ApplicationInfo appInfo;
    StdReturnType ret;

    ret = mfe->GetAppInfo(static_cast<AppInstId>(instance->get_dbid()), appInfo);
    ASSERT_NE(ret, StdReturnType::OK);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call GetProcessRegisteredFuncGroup with a wrong id**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetProcessRegisteredFuncGroup_WrongId)
{

    exm::FuncGroupId fgId;
    StdReturnType ret;

    ret = mfe->GetProcessRegisteredFuncGroup(static_cast<AppInstId>(-1), fgId);
    ASSERT_NE(ret, StdReturnType::OK);

    ret = mfe->GetProcessRegisteredFuncGroup(static_cast<AppInstId>(500), fgId);
    ASSERT_NE(ret, StdReturnType::OK);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call GetProcessState with a wrong id**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetProcessState_WrongId)
{

    exm::FuncGroupStateId fgsId;
    StdReturnType ret;

    ret = mfe->GetProcessState(static_cast<AppInstId>(-1), fgsId);
    ASSERT_NE(ret, StdReturnType::OK);

    ret = mfe->GetProcessState(static_cast<AppInstId>(500), fgsId);
    ASSERT_NE(ret, StdReturnType::OK);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call GetNumberOfRestartAttempts success**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetNumberOfRestartAttempts_Success)
{
    // create instance
    ldr::InstanceIf* instanceIf = mfe->getNewInstance();
    ASSERT_NE(instanceIf, nullptr);
    instanceIf->init("PROCESS_A", "PROCESS_A_PATH");

    ldr::id_t id = mfe->getDb().instance_getter.id_by_name("PROCESS_A");
    ldr::Instance* instance = &mfe->getDb().instance_getter.obj_by_id(id)->staticData;
    // set number of numberOfRestartAttempts to something
    instance->SetNumberOfRestartAttempts(234);
    // add instance to database
    ASSERT_EQ(mfe->registerInstance(instance), 0);
    // retrieve the numberOfRestartAttempts correctly

    uint32_t numberOfRestartAttempts;
    StdReturnType ret;
    ret = mfe->GetNumberOfRestartAttempts(static_cast<AppInstId>(id), numberOfRestartAttempts);
    ASSERT_EQ(ret, StdReturnType::OK);

    ASSERT_EQ(numberOfRestartAttempts, 234);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call GetNumberOfRestartAttempts with a wrong id**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetNumberOfRestartAttempts_WrongId)
{
    uint32_t numberOfRestartAttempts;
    StdReturnType ret;

    ret = mfe->GetNumberOfRestartAttempts(static_cast<AppInstId>(50000), numberOfRestartAttempts);
    ASSERT_NE(ret, StdReturnType::OK);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call GetExecutableName with a wrong id**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetExecutableName_WrongId)
{
    utils::exeString name;
    StdReturnType ret;

    ret = mfe->GetExecutableName(static_cast<AppInstId>(-1), name);
    ASSERT_NE(ret, StdReturnType::OK);

    ret = mfe->GetExecutableName(static_cast<AppInstId>(500), name);
    ASSERT_NE(ret, StdReturnType::OK);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Simple test for SetAppCurrentStartupConfigurationNameFromStateId**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, SetAppCurrentStartupConfigurationNameFromStateId_Basic)
{
    ldr::InstanceIf* instanceIf = mfe->getNewInstance();
    ASSERT_NE(instanceIf, nullptr);
    instanceIf->init("someName", "SomePath");
    ldr::id_t id = mfe->getDb().instance_getter.id_by_name("someName");
    ldr::Instance* instance = &mfe->getDb().instance_getter.obj_by_id(id)->staticData;
    ASSERT_NE(instance, nullptr);

    // Create a startup configuration item...
    cfgldr::IConfigLoaderDriver::ShortName configurationName;
    cfgldr::IConfigLoaderDriver::AutosarArPath state;
    FuncGroupStateId stateId;
    stateId = static_cast<exm::FuncGroupStateId>(1);
    cfgldr::IConfigLoaderDriver::PStartupConfiguration startupConfiguration;
    startupConfiguration.configurationName.TrySetNonEmptyStr("cfgName1");
    state.TrySetNonEmptyStr("State1a");
    startupConfiguration.statesId.try_push_back(stateId);
    EXPECT_EQ(instance->AddStartupConfiguration(startupConfiguration), StdReturnType::OK);

    ASSERT_EQ(mfe->SetAppCurrentStartupConfigurationNameFromStateId(exm::AppInstId::FIRST_VALID_ID, stateId), exm::StdReturnType::OK);

    // Also call CheckDependencyError while all the data has been instantiated
    // (not as a unit test of functionality, just for code coverage).
    ASSERT_EQ(
            mfe->CheckDependencyError(
                    exm::FuncGroupId::FIRST_VALID_ID, exm::FuncGroupStateId::FIRST_VALID_ID, exm::AppInstId::FIRST_VALID_ID),
            exm::StdReturnType::INVALID_ARGUMENTS);

    // invalid id
    ASSERT_NE(mfe->SetAppCurrentStartupConfigurationNameFromStateId(exm::AppInstId::INVALID, stateId), exm::StdReturnType::OK);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Simple test for SetAppCurrentState**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, SetAppCurrentState_Basic)
{
    // Invalid parameters
    EXPECT_EQ(mfe->SetAppCurrentState(exm::AppInstId::INVALID, FuncGroupStateId::FIRST_VALID_ID), exm::StdReturnType::GENERAL_ERROR);
    EXPECT_EQ(mfe->SetAppCurrentState(static_cast<AppInstId>(500), FuncGroupStateId::FIRST_VALID_ID), exm::StdReturnType::GENERAL_ERROR);

    // Valid parameters
    EXPECT_EQ(mfe->SetAppCurrentState(exm::AppInstId::FIRST_VALID_ID, FuncGroupStateId::FIRST_VALID_ID), exm::StdReturnType::OK);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Simple test for SetAppCurrentStartupConfigurationName with a invalid id**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, SetAppCurrentStartupConfigurationName_invalidId)
{
    cfgldr::IConfigLoaderDriver::ShortName configurationName;

    // Invalid parameters
    EXPECT_NE(mfe->SetAppCurrentStartupConfigurationName(exm::AppInstId::INVALID, configurationName), exm::StdReturnType::OK);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call getFdGuard and perform basic tests on returned lock variable**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetFdGuard_BasicTest)
{
    utils::IMutex& test_guard = mfe->getFdGuard();

    // Perform basic Mutex operations on returned lock variable, detailed testing of Mutex mechanism is done in a dedicated unit test
    ASSERT_EQ(test_guard.Lock(), StdReturnType::OK);
    ASSERT_EQ(test_guard.Unlock(), StdReturnType::OK);

    // Check that the returned lock variable corresponds to the expected one
    ASSERT_EQ(&(lock), &(test_guard));
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call AddFuncGroupState and perform basic tests on adding FGS successfully**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, AddFuncGroupState_BasicTest)
{
    ldr::InstanceIf* instance = mfe->getNewInstance();
    auto funcGroupId = mfe->FuncGroup_GetOrCreate("MachineFG");
    auto funcGroupStateId = mfe->FuncGroupState_GetOrCreate("Startup", funcGroupId);
    ASSERT_NE(instance, nullptr);
    ASSERT_NE(funcGroupId, FuncGroupId::INVALID);
    ASSERT_NE(funcGroupStateId, FuncGroupStateId::INVALID);

    ASSERT_EQ(instance->init("name", "/path"), 0);
    ASSERT_EQ(mfe->registerInstance(instance), 0);
    ASSERT_EQ(mfe->AddFuncGroupState(instance, funcGroupId, funcGroupStateId), 0);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call AddFuncGroupState and check invalid parameter **
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, AddFuncGroupState_InvalidTest)
{
    // instance pointer is nullptr
    ASSERT_NE(mfe->AddFuncGroupState(nullptr, FuncGroupId::FIRST_VALID_ID, FuncGroupStateId::FIRST_VALID_ID), 0);

    ldr::InstanceIf* instance = mfe->getNewInstance();
    ASSERT_NE(instance, nullptr);
    ASSERT_EQ(instance->init("name", "/path"), 0);
    ASSERT_EQ(mfe->registerInstance(instance), 0);

    // dbid is -1
    ldr::Instance* pInstance = static_cast<ldr::Instance*>(instance);
    auto dbid = pInstance->get_dbid();
    pInstance->set_dbid(-1);
    ASSERT_NE(mfe->AddFuncGroupState(instance, FuncGroupId::FIRST_VALID_ID, FuncGroupStateId::FIRST_VALID_ID), 0);
    // restore dbid
    pInstance->set_dbid(dbid);

    // functionGroupId is invalid
    ASSERT_NE(mfe->AddFuncGroupState(instance, FuncGroupId::INVALID, FuncGroupStateId::FIRST_VALID_ID), 0);

    // resourceGroupId is invalid
    Mock_InstanceIf mock_instance;
    EXPECT_CALL(mock_instance, GetResourceGroupId()).Times(1).WillRepeatedly(::testing::Return(ResourceGroupId::INVALID));
    ASSERT_EQ(mfe->AddFuncGroupState(&mock_instance, FuncGroupId::FIRST_VALID_ID, FuncGroupStateId::FIRST_VALID_ID), -1);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Bad case for getNewInstance, where no of instances more then MAX_INSTANCES**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, getNewInstance_invalidInstance)
{
    for (uint32_t i = 0; i < mfe::MAX_INSTANCES; i++)
    {
        ASSERT_NE(mfe->getNewInstance(), nullptr);
    }

    // getNewInstance returns nullptr as it crossed MAX_INSTANCES value
    ASSERT_EQ(mfe->getNewInstance("Dummy", "Dummy"), nullptr);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Bad case for getNewInstance, where process name is nullptr**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, getNewInstance_invalidProcessName)
{
    // getNewInstance returns nullptr as provided process name is nullptr
    ASSERT_EQ(mfe->getNewInstance(nullptr, "Dummy"), nullptr);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Bad case for UnlinkApplicationsFromState, where the funcgroupid is invalid**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, UnlinkApplicationsFromState_InvalidFGId)
{
    FuncGroupId fgId = FuncGroupId::INVALID;
    FuncGroupStateId fgStateId = FuncGroupStateId::FIRST_VALID_ID;
    ASSERT_NE(mfe->UnlinkApplicationsFromState(fgId, fgStateId), StdReturnType::OK);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Calling UnlinkApplicationsFromState appropriately**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, UnlinkApplicationsFromState_Pass)
{
    AppInstId application = AppInstId::FIRST_VALID_ID;
    FuncGroupId A = mfe->FuncGroup_GetOrCreate("A");
    FuncGroupStateId S = mfe->FuncGroupState_GetOrCreate("State0", A);

    mfe->fgData.AddApplicationToState(A, S, application);

    ASSERT_EQ(mfe->UnlinkApplicationsFromState(A, S), StdReturnType::OK);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Returning cfgldr::FlatCfgUtils member from call to GetFlatcfgUtils**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, FlatCfgUtilsGetter)
{
    cfgldr::FlatCfgUtils& flatCfgUtils = mfe->GetFlatcfgUtils();
    ASSERT_EQ(&flatCfgUtils, &(mfe->flatCfgUtils));
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Returning pdbp::ProcessDataBaseProvider member from call to GetProcessDataBaseProvider**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, ProcessDatabaseProviderGetter)
{
    pdbp::ProcessDataBaseProvider& provider = mfe->GetProcessDataBaseProvider();
    ASSERT_EQ(&provider, &(mfe->provider));
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call IsAssignedMoreThanOneFg. This test verifies the pattern that can be obtained normally and the pattern that the
/// instance is invalid **
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, IsAssignedMoreThanOneFg)
{
    // instance is invalid
    ASSERT_EQ(mfe->IsAssignedMoreThanOneFg(AppInstId::INVALID), false);

    ldr::InstanceIf* instance = mfe->getNewInstance();
    ASSERT_NE(instance, nullptr);
    ASSERT_EQ(instance->init("process_A", "/path"), 0);

    // register /FunctionGroups/MachineFG/Startup
    const FuncGroupId funcGroupId = mfe->FuncGroup_GetOrCreate("MachineFG");
    const FuncGroupStateId funcGroupStateId = mfe->FuncGroupState_GetOrCreate("Startup", funcGroupId);
    ASSERT_EQ(instance->AddToFunctionGroupState(funcGroupId, funcGroupStateId), 0);
    // register /FunctionGroups/DefaultFG/On. assigned to more than oneFG.
    const FuncGroupId funcGroupId2 = mfe->FuncGroup_GetOrCreate("DefaultFG");
    const FuncGroupStateId funcGroupStateId2 = mfe->FuncGroupState_GetOrCreate("On", funcGroupId);
    ASSERT_NE(instance->AddToFunctionGroupState(funcGroupId2, funcGroupStateId2), 0);
    ASSERT_EQ(mfe->registerInstance(instance), 0);

    ASSERT_EQ(mfe->IsAssignedMoreThanOneFg(AppInstId::FIRST_VALID_ID), true);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call mfe methods when procname is nullptr **
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, mfeProcnameNull)
{
    utils::Mutex lockOverride;
    mfe::ManifestFrontEnd* mfeTest = new mfe::ManifestFrontEnd_test(lockOverride);

    ldr::InstanceIf* instanceIf = mfeTest->getNewInstance();
    ASSERT_NE(instanceIf, nullptr);
    instanceIf->init("someName", "SomePath");

    ldr::id_t id = mfeTest->getDb().instance_getter.id_by_name("someName");
    ldr::Instance* instance = &mfeTest->getDb().instance_getter.obj_by_id(id)->staticData;
    ASSERT_EQ(mfeTest->registerInstance(instance), 0);

    DependenciesWithAppId dependencies;
    ASSERT_NE(mfeTest->GetAppDependencies(exm::AppInstId::FIRST_VALID_ID, dependencies), StdReturnType::OK);

    ResolversWithAppId resolvers;
    ASSERT_NE(mfeTest->GetAppResolvers(exm::AppInstId::FIRST_VALID_ID, resolvers), StdReturnType::OK);

    utils::ApplicationInfo appInfo;
    ASSERT_NE(mfeTest->GetAppInfo(exm::AppInstId::FIRST_VALID_ID, appInfo), StdReturnType::OK);

    utils::ProcessStaticAttributes attr;
    prd::ListEnvVariablesAndArguments listEnvAndArg;

    ASSERT_NE(mfeTest->GetProcessStaticAttributes(exm::AppInstId::FIRST_VALID_ID, attr, listEnvAndArg), StdReturnType::OK);

    delete mfeTest;
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call mfe methods when GetAppCurrentStartupConfigurationName returns error **
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, mfeGetAppCurrentStartupConfigurationNameError)
{
    utils::Mutex lockOverride;
    mfe::ManifestFrontEnd_test* mfeTest = new mfe::ManifestFrontEnd_test(lockOverride);

    ldr::InstanceIf* instanceIf = mfeTest->getNewInstance();
    ASSERT_NE(instanceIf, nullptr);
    instanceIf->init("someName", "SomePath");

    ldr::id_t id = mfeTest->getDb().instance_getter.id_by_name("someName");
    ldr::Instance* instance = &mfeTest->getDb().instance_getter.obj_by_id(id)->staticData;
    ASSERT_EQ(mfeTest->registerInstance(instance), 0);

    char procname[10] = "someName";
    mfeTest->param2_GetProcessName = procname;
    mfeTest->result_GetAppCurrentStartupConfigurationName = StdReturnType::INVALID_ARGUMENTS;

    DependenciesWithAppId dependencies;
    ASSERT_NE(mfeTest->GetAppDependencies(exm::AppInstId::FIRST_VALID_ID, dependencies), StdReturnType::OK);

    utils::ApplicationInfo appInfo;
    ASSERT_NE(mfeTest->GetAppInfo(exm::AppInstId::FIRST_VALID_ID, appInfo), StdReturnType::OK);

    utils::ProcessStaticAttributes attr;
    prd::ListEnvVariablesAndArguments listEnvAndArg;

    ASSERT_NE(mfeTest->GetProcessStaticAttributes(exm::AppInstId::FIRST_VALID_ID, attr, listEnvAndArg), StdReturnType::OK);

    delete mfeTest;
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call mfe methods when GetAppInfo returns error **
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, mfeGetAppInfoError)
{
    utils::Mutex lockOverride;
    mfe::ManifestFrontEnd_test* mfeTest = new mfe::ManifestFrontEnd_test(lockOverride);

    ldr::InstanceIf* instanceIf = mfeTest->getNewInstance();
    ASSERT_NE(instanceIf, nullptr);
    instanceIf->init("someName", "SomePath");

    ldr::id_t id = mfeTest->getDb().instance_getter.id_by_name("someName");
    ldr::Instance* instance = &mfeTest->getDb().instance_getter.obj_by_id(id)->staticData;
    ASSERT_EQ(mfeTest->registerInstance(instance), 0);

    char procname[10] = "someName";
    mfeTest->param2_GetProcessName = procname;
    mfeTest->result_GetAppCurrentStartupConfigurationName = StdReturnType::OK;

    DependenciesWithAppId dependencies;
    ASSERT_NE(mfeTest->GetAppDependencies(exm::AppInstId::FIRST_VALID_ID, dependencies), StdReturnType::OK);

    utils::ApplicationInfo appInfo;
    ASSERT_NE(mfeTest->GetAppInfo(exm::AppInstId::FIRST_VALID_ID, appInfo), StdReturnType::OK);

    utils::ProcessStaticAttributes attr;
    prd::ListEnvVariablesAndArguments listEnvAndArg;

    ASSERT_NE(mfeTest->GetProcessStaticAttributes(exm::AppInstId::FIRST_VALID_ID, attr, listEnvAndArg), StdReturnType::OK);

    delete mfeTest;
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: reloadregisterInstance passes**
///
/// @endverbatim
/// @}
// reloadregisterInstance passes
TEST_F(ManifestFrontEnd_UT, reloadregisterInstance_passes)
{
    mfe->fgData.m_usedFunctionGroups = 1;
    mfe->fgData.data[0].usedStates = 1;
    mfe->fgData.data[0].states[0].usedAppInstances = 0;

    ASSERT_EQ(mfe->fgData.data[0].states[0].AddApplication(AppInstId::FIRST_VALID_ID), StdReturnType::OK);

    ldr::InstanceIf* instanceIf = mfe->getNewInstance();
    const char* name = "testName";
    const char* path = "/testPath";

    ASSERT_NE(instanceIf, nullptr);
    ASSERT_EQ(instanceIf->init(name, path), 0);
    ASSERT_EQ(mfe->registerInstance(instanceIf), 0);
    ASSERT_EQ(mfe->reloadregisterInstance(instanceIf, name, path), 0);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: reloadregisterInstance fails with nullptr*
///
/// @endverbatim
/// @}
// reloadregisterInstance fails with nullptr
TEST_F(ManifestFrontEnd_UT, reloadregisterInstance_failsWithNullptr)
{
    const char* name = "testName";
    const char* path = "/testPath";

    ASSERT_EQ(mfe->reloadregisterInstance(nullptr, name, path), -1);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: reloadregisterInstance fails with invalid dbid*
///
/// @endverbatim
/// @}
// reloadregisterInstance fails with invalid dbid
TEST_F(ManifestFrontEnd_UT, reloadregisterInstance_failsWithInvalidDbid)
{
    ldr::InstanceIf* instanceIf = mfe->getNewInstance();
    const char* name = "testName";
    const char* path = "/testPath";

    ASSERT_NE(instanceIf, nullptr);
    ASSERT_EQ(instanceIf->init(name, path), 0);
    ASSERT_EQ(mfe->registerInstance(instanceIf), 0);

    ldr::Instance* pInstance = static_cast<ldr::Instance*>(instanceIf);
    pInstance->set_dbid(-1);

    ASSERT_EQ(mfe->reloadregisterInstance(instanceIf, name, path), -1);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: reloadregisterInstance fails with invalid ResourceGroupId**
///
/// @endverbatim
/// @}
// reloadregisterInstance fails with invalid ResourceGroupId
TEST_F(ManifestFrontEnd_UT, reloadregisterInstance_failsWithInvalidResourceGroupId)
{
    ldr::InstanceIf* instanceIf = mfe->getNewInstance();
    const char* name = "testName";
    const char* path = "/testPath";

    ASSERT_NE(instanceIf, nullptr);
    ASSERT_EQ(instanceIf->init(name, path), 0);
    ASSERT_EQ(mfe->registerInstance(instanceIf), 0);

    ldr::Instance* pInstance = static_cast<ldr::Instance*>(instanceIf);
    pInstance->instattr.registeredResourceGroup = ResourceGroupId::INVALID;

    ASSERT_EQ(mfe->reloadregisterInstance(instanceIf, name, path), -1);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: reloadregisterInstance fails when Databese::clear_instance failed*
///
/// @endverbatim
/// @}
// reloadregisterInstance fails when Databese::clear_instance failed
TEST_F(ManifestFrontEnd_UT, reloadregisterInstance_failsClearInstance)
{
    ldr::InstanceIf* instanceIf = mfe->getNewInstance();
    const char* name = "testName";
    const char* path = "/testPath";

    ASSERT_NE(instanceIf, nullptr);
    ASSERT_EQ(instanceIf->init(name, path), 0);
    ASSERT_EQ(mfe->registerInstance(instanceIf), 0);

    ASSERT_EQ(mfe->reloadregisterInstance(instanceIf, name, path), -1);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: reloadregisterInstance fails when Instance::init failed*
///
/// @endverbatim
/// @}
// reloadregisterInstance fails when Instance::init failed
TEST_F(ManifestFrontEnd_UT, reloadregisterInstance_failsInit)
{
    mfe->fgData.m_usedFunctionGroups = 1;
    mfe->fgData.data[0].usedStates = 1;
    mfe->fgData.data[0].states[0].usedAppInstances = 0;

    ASSERT_EQ(mfe->fgData.data[0].states[0].AddApplication(AppInstId::FIRST_VALID_ID), StdReturnType::OK);

    ldr::InstanceIf* instanceIf = mfe->getNewInstance();
    const char* name = "testName";
    const char* path = "/testPath";

    ASSERT_NE(instanceIf, nullptr);
    ASSERT_EQ(instanceIf->init(name, path), 0);
    ASSERT_EQ(mfe->registerInstance(instanceIf), 0);
    ASSERT_EQ(mfe->reloadregisterInstance(instanceIf, nullptr, path), -1);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetEmProcessConfig call**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetEmProcessConfig_call)
{
    cfgldr::EmProcessConfig emProcessConfig;

    ASSERT_NE(mfe->GetEmProcessConfig(emProcessConfig), StdReturnType::OK);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for preCleanup call**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, preCleanup_call)
{
    mfe->preCleanup();
    ASSERT_EQ(mfe->GetFlatcfgUtils().m_pFlatBufferParser, nullptr);
}

} // namespace testing
} // namespace exm
