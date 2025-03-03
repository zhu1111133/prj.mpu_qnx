//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief
 *  \copyright Robert Bosch GmbH  2019
 *  \author
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#include "TestMacros.hpp"
#include "gtest/gtest.h"

#define private public

#include "mfe/ManifestFrontEnd.hpp"
#include "mocks/Mock_InstanceIf.hpp"
#include "utils/Mutex.hpp"

namespace exm
{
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
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of ManifestFrontEnd_UT class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for ManifestFrontEnd_UT class.
///          This implementation (the "original" one) creates a new instance
///          of the MFE for each test.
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
    ManifestFrontEnd_UT()
    {
    }
    virtual ~ManifestFrontEnd_UT()
    {
    }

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
/// **Test case: test for GetExecInstancePath fails due to invalid AppInstId**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetExecInstancePath_InvalidAppId)
{
    AppInstId appId = AppInstId::INVALID;
    utils::exeString path;
    path.TrySetNonEmptyStr("TestPath");

    ASSERT_EQ(mfe->GetExecInstancePath(appId, path), StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetExecInstancePath fails due to invalid AppInstId**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetExecInstancePath_nullptr)
{
    AppInstId appId = AppInstId::FIRST_VALID_ID;
    utils::exeString ptrPath;
    ptrPath.TrySetStr(nullptr);

    ASSERT_EQ(mfe->GetExecInstancePath(appId, ptrPath), StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetExecInstancePath fails due to invalid AppInstId**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetExecInstancePath_emptyString)
{
    AppInstId appId = AppInstId::FIRST_VALID_ID;
    utils::exeString ptrPath;
    ptrPath.TrySetStr("");

    ASSERT_EQ(mfe->GetExecInstancePath(appId, ptrPath), StdReturnType::GENERAL_ERROR);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetExecInstanceArgv fails due to invalid AppInstId**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetExecInstanceArgv_InvalidAppId)
{
    AppInstId appId = AppInstId::INVALID;
    char** argvBuffer = nullptr;
    uint32_t arrsize = 1;
    uint32_t cntElements = 5;

    ASSERT_EQ(mfe->GetExecInstanceArgv(appId, argvBuffer, arrsize, cntElements), StdReturnType::GENERAL_ERROR);
    ASSERT_EQ(cntElements, 0);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetExecInstanceArgv fails due to arraysize being 0**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetExecInstanceArgv_Invalidarrsize)
{
    AppInstId appId = AppInstId::FIRST_VALID_ID;
    char** argvBuffer = nullptr;
    uint32_t arrsize = 0;
    uint32_t cntElements = 5;

    ASSERT_EQ(mfe->GetExecInstanceArgv(appId, argvBuffer, arrsize, cntElements), StdReturnType::GENERAL_ERROR);
    ASSERT_EQ(cntElements, 0);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetExecInstanceEnvp fails due to invalid AppInstId**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetExecInstanceEnvp_InvalidAppId)
{
    AppInstId appId = AppInstId::INVALID;
    char** envBuffer = nullptr;
    uint32_t arrsize = 1;
    uint32_t cntElements = 5;

    ASSERT_EQ(mfe->GetExecInstanceEnvp(appId, envBuffer, arrsize, cntElements), StdReturnType::GENERAL_ERROR);
    ASSERT_EQ(cntElements, 0);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetExecInstanceEnvp fails due to arraysize being 0**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetExecInstanceEnvp_Invalidarrsize)
{
    AppInstId appId = AppInstId::FIRST_VALID_ID;
    char** envBuffer = nullptr;
    uint32_t arrsize = 0;
    uint32_t cntElements = 5;

    ASSERT_EQ(mfe->GetExecInstanceEnvp(appId, envBuffer, arrsize, cntElements), StdReturnType::GENERAL_ERROR);
    ASSERT_EQ(cntElements, 0);
}


/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetExecInstanceAttr fails due to invalid AppInstId**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetExecInstanceAttr_InvalidAppId)
{
    AppInstId appId = AppInstId::INVALID;
    utils::ExecInstanceAttr info;

    ASSERT_EQ(mfe->GetExecInstanceAttr(appId, info), StdReturnType::GENERAL_ERROR);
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
/// **Test case: GetExecInstancePath invalid param**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetExecInstancePath_InvalidParam)
{
    utils::exeString path;
    path.TrySetStr(nullptr);
    ASSERT_NE(mfe->GetExecInstancePath(AppInstId::FIRST_VALID_ID, path), StdReturnType::OK);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call GetExecInstanceArgv with a buffer too small**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetExecInstanceArgv_WrongSize)
{
    constexpr uint32_t ARRAY_SIZE = 3;
    char** array = nullptr;
    StdReturnType ret;
    uint32_t elements_written = 10000;

    ret = mfe->GetExecInstanceArgv(AppInstId::FIRST_VALID_ID, array, ARRAY_SIZE, elements_written);
    ASSERT_EQ(ret, StdReturnType::OK);

    ldr::InstanceIf* instance = mfe->getNewInstance();
    ASSERT_NE(instance, nullptr);

    ASSERT_EQ(instance->init("name", "/path"), 0);
    ASSERT_EQ(instance->arguments.add_arg("xyz"), 0);
    ASSERT_EQ(mfe->registerInstance(instance), 0);

    ret = mfe->GetExecInstanceArgv(AppInstId::FIRST_VALID_ID, array, ARRAY_SIZE,  elements_written);
    ASSERT_EQ(ret, StdReturnType::OK);
    ASSERT_EQ(elements_written, 2);

    ret = mfe->GetExecInstanceArgv(AppInstId::FIRST_VALID_ID, array, 0,  elements_written);
    ASSERT_NE(ret, StdReturnType::OK);
    ASSERT_EQ(elements_written, 0);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call GetExecInstanceEnvp with a buffer too small**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetExecInstanceEnvp_WrongSize)
{
    constexpr uint32_t ARRAY_SIZE = 3;
    char** array = nullptr;
    StdReturnType ret;
    uint32_t elements_written = 10000;

    ldr::InstanceIf* instance = mfe->getNewInstance();
    ASSERT_NE(instance, nullptr);

    ASSERT_EQ(instance->init("name", "/path"), 0);
    ASSERT_EQ(instance->envars.add_env("ABC=1"), 0);
    ASSERT_EQ(instance->envars.add_env("XYZ=1"), 0);
    ASSERT_EQ(mfe->registerInstance(instance), 0);

    ret = mfe->GetExecInstanceEnvp(AppInstId::FIRST_VALID_ID, array, ARRAY_SIZE, elements_written);
    ASSERT_EQ(ret, StdReturnType::OK);
    ASSERT_EQ(elements_written, 3);

    ret = mfe->GetExecInstanceEnvp(AppInstId::FIRST_VALID_ID, array, 1, elements_written);
    ASSERT_NE(ret, StdReturnType::OK);
    ASSERT_EQ(elements_written, 0);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call GetExecInstanceArgv with a wrong id**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetExecInstanceArgv_WrongId)
{
    constexpr uint32_t ARRAY_SIZE = 3;
    char** array = nullptr;
    StdReturnType ret;
    uint32_t elements_written = 10000;

    ret = mfe->GetExecInstanceArgv(static_cast<AppInstId>(50000), array, ARRAY_SIZE, elements_written);
    ASSERT_NE(ret, StdReturnType::OK);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call GetExecInstanceEnvp with a wrong id**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetExecInstanceEnvp_WrongId)
{
    constexpr uint32_t ARRAY_SIZE = 3;
    char** array = nullptr;
    StdReturnType ret;
    uint32_t elements_written = 10000;

    ret = mfe->GetExecInstanceEnvp(static_cast<AppInstId>(50000), array, ARRAY_SIZE, elements_written);
    ASSERT_NE(ret, StdReturnType::OK);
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

    ret = mfe->GetAppDependencies(static_cast<AppInstId>(50000), dependencies);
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
    ASSERT_EQ(instance->add_dependency(instance, static_cast<ldr::Dependency::Type>(10U)), 0);
    ASSERT_EQ(mfe->registerInstance(instance), 0);

    DependenciesWithAppId dependencies;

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

    ret = mfe->GetAppResolvers(static_cast<AppInstId>(50000), resolvers);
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
/// **Test case: call GetAppInfo with a wrong id**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetAppInfo_WrongId)
{
    utils::ApplicationInfo appInfo;
    StdReturnType ret;

    ret = mfe->GetAppInfo(static_cast<AppInstId>(50000), appInfo);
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
/// **Test case: call GetExecInstanceAttr with a wrong id**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetExecInstanceAttr_WrongId)
{
    utils::ExecInstanceAttr attr;
    StdReturnType ret;

    ret = mfe->GetExecInstanceAttr(static_cast<AppInstId>(50000), attr);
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

    ret = mfe->GetExecutableName(static_cast<AppInstId>(50000), name);
    ASSERT_NE(ret, StdReturnType::OK);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call GetExecInstancePath with a wrong id**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, GetExecInstancePath_WrongId)
{
    utils::exeString path;
    StdReturnType ret;

    ret = mfe->GetExecInstancePath(static_cast<AppInstId>(50000), path);
    ASSERT_NE(ret, StdReturnType::OK);
}

/// @page ManifestFrontEnd_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Simple test for SetAppCurrentStartupConfigurationNameFromStateName**
///
/// @endverbatim
/// @}
TEST_F(ManifestFrontEnd_UT, SetAppCurrentStartupConfigurationNameFromStateName_Basic)
{
    ldr::InstanceIf* instanceIf = mfe->getNewInstance();
    ASSERT_NE(instanceIf, nullptr);
    instanceIf->init("someName", "SomePath");
    ldr::id_t id = mfe->getDb().instance_getter.id_by_name("someName");
    ldr::Instance* instance = &mfe->getDb().instance_getter.obj_by_id(id)->staticData;
    ASSERT_NE(instance, nullptr);

    // Create a startup configuration item...
    cfgldr::IConfigLoaderDriver::ShortName configurationName;
    cfgldr::IConfigLoaderDriver::ShortName state;
    cfgldr::IConfigLoaderDriver::PStartupConfiguration startupConfiguration;
    startupConfiguration.configurationName.TrySetNonEmptyStr("cfgName1");
    state.TrySetNonEmptyStr("State1a");
    startupConfiguration.states.try_push_back(state);
    EXPECT_EQ(instance->AddStartupConfiguration(startupConfiguration), StdReturnType::OK);

    ASSERT_EQ(mfe->SetAppCurrentStartupConfigurationNameFromStateName(
        exm::AppInstId::FIRST_VALID_ID, state), exm::StdReturnType::OK);

    // Also call CheckDependencyError while all the data has been instantiated
    // (not as a unit test of functionality, just for code coverage).
    ASSERT_EQ(mfe->CheckDependencyError(
        exm::FuncGroupId::FIRST_VALID_ID, exm::FuncGroupStateId::FIRST_VALID_ID, exm::AppInstId::FIRST_VALID_ID),
        exm::StdReturnType::INVALID_ARGUMENTS);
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

    // Valid parameters
    EXPECT_EQ(mfe->SetAppCurrentState(
        exm::AppInstId::FIRST_VALID_ID, FuncGroupStateId::FIRST_VALID_ID), exm::StdReturnType::OK);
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

    //getNewInstance returns nullptr as it crossed MAX_INSTANCES value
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
    //getNewInstance returns nullptr as provided process name is nullptr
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
    ASSERT_NE(mfe->UnlinkApplicationsFromState(fgId,  fgStateId), StdReturnType::OK);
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

} // testing
} // exm
