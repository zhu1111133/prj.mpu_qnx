//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// \file      LDR_Instance_UT.cpp
/// \brief     LDR Unit Test Cases
/// \copyright Robert Bosch GmbH  2018
///

#include "gtest/gtest.h"
#include "gmock/gmock.h"

//Hack to ensure calls to private methods are possible
#define private public
#include "ldr/Instance.hpp"
#include "ldr/LoaderConfig.hpp"
#undef private
#include "function_replacement/Unistd.hpp"
#include "function_replacement/SysConf.hpp"
#include "mocks/Mock_IAppInstanceFuncGroupRegistration.hpp"
#include "TestMacros.hpp"
#include <limits.h>

namespace exm
{
namespace testing
{

/// @class    LDR_Instance_UT
/// @brief   Test fixture for LDR unit testing.
///
/// @page LDR_Instance_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LDR_Instance_UT
///      :id: TS_UT_LDR_Instance
///      :status: accepted
///      :tests: SC_EXM_LDR
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of ldr::Instance class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for ldr::Instance and ldr::Dependency classes.
///          This test has been merged with another test and the two tests have different
///          design philosophies; Some tests use the common 'm_testInstance' object and some
///          use a new local instance on the stack (if they change the state during the test).
///
///      **Test cases**
///
///      .. doxygenpage:: LDR_Instance_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class LDR_Instance_UT: public ::testing::Test
{
public:
    ldr::Instance m_testInstance;
    ldr::Dependency m_testDependency;
    Mock_IAppInstanceFuncGroupRegistration m_appInstanceFuncGroupReg;
};

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call private method add_resolver too many times.**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, FailAddResolverWhenCallingTooManyTimes)
{
    ldr::Instance instance;

    for (uint32_t i=0; i <= ldr::RESOLVER_MAX; i++)
    {
        int8_t ret = instance.add_resolver(i, ldr::Dependency::Type::RUNNING);
        EXPECT_EQ((i == ldr::RESOLVER_MAX) ? -1 : 0, ret);
    }
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Succeeds because the parameters are valid**
///
/// @endverbatim
/// @}
// The test works fine when executed locally under Linux, but fails in the pipeline.
// This appears to be due to the users and groups actually enabled in the QEMU images.
// TEST_F(LDR_Instance_UT, setCredentials_ValidCalls)
// {
//     ldr::Instance instance;
//     FailGetGroupListIn(0);
//     EXPECT_EQ(instance.setCredentialsByName("root", "root"), 0);
// }

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Finds the configuration name from the given state name
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, GetStartupConfigurationNameFromState_Valid)
{
    ldr::Instance instance;
    cfgldr::IConfigLoaderDriver::ShortName configurationName;
    cfgldr::IConfigLoaderDriver::ShortName state;
    StdReturnType ret;

    // Create a startup configuration item...
    cfgldr::IConfigLoaderDriver::PStartupConfiguration startupConfiguration1;
    startupConfiguration1.configurationName.TrySetNonEmptyStr("cfgName1");
    state.TrySetNonEmptyStr("State1a");
    startupConfiguration1.states.try_push_back(state);
    state.TrySetNonEmptyStr("State1b");
    startupConfiguration1.states.try_push_back(state);
    ret = instance.AddStartupConfiguration(startupConfiguration1);
    EXPECT_EQ(ret, StdReturnType::OK);
    // ...and another one.
    cfgldr::IConfigLoaderDriver::PStartupConfiguration startupConfiguration2;
    startupConfiguration2.configurationName.TrySetNonEmptyStr("cfgName2");
    state.TrySetNonEmptyStr("State2a");
    startupConfiguration2.states.try_push_back(state);
    state.TrySetNonEmptyStr("State2b");
    startupConfiguration2.states.try_push_back(state);
    ret = instance.AddStartupConfiguration(startupConfiguration2);
    EXPECT_EQ(ret, StdReturnType::OK);

    // Test the function (using the value remaining in the state variable)
    ret = instance.GetStartupConfigurationNameFromState(state, configurationName);
    EXPECT_EQ(ret, StdReturnType::OK);
    EXPECT_TRUE(configurationName.Eq(startupConfiguration2.configurationName));
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call setCredentials (for code coverage reasons)
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, SetCredentials)
{
    ldr::Instance instance;
    instance.setCredentials(123, 456);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call AddToFunctionGroupState with INVALID FuncGroupId**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, AddToFunctionGroupState_InvalidFgId)
{
    ldr::Instance instance;
    FuncGroupId funcId = FuncGroupId::INVALID;
    FuncGroupStateId funcGrpStateId = FuncGroupStateId::INVALID;
    int32_t ret = instance.AddToFunctionGroupState(funcId, funcGrpStateId);
    EXPECT_EQ(ret,-1);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call AddToFunctionGroupState with INVALID StateId**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, AddToFunctionGroupState_InvalidStateId)
{
    ldr::Instance instance;
    FuncGroupId funcId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId funcGrpStateId = FuncGroupStateId::INVALID;
    int32_t ret = instance.AddToFunctionGroupState(funcId, funcGrpStateId);
    EXPECT_EQ(ret,-1);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call AddToFunctionGroupState with large registeredStateCount**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, AddToFunctionGroupState_RegStateCount)
{
    ldr::Instance instance;
    instance.registeredStatesCount = ldr::MAX_FG_STATES_PER_APPLICATION;
    FuncGroupId funcId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId funcGrpStateId = FuncGroupStateId::FIRST_VALID_ID;
    int32_t ret = instance.AddToFunctionGroupState(funcId, funcGrpStateId);
    EXPECT_EQ(ret,-1);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call RemoveFromFunctionGroupState with INVALID FuncGroupId**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, RemoveFromFunctionGroupState_ValidFgId)
{
    ldr::Instance instance;
    int32_t ret;

    FuncGroupId funcId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId funcGrpStateId = FuncGroupStateId::FIRST_VALID_ID;

    ret = instance.AddToFunctionGroupState(funcId, funcGrpStateId);
    EXPECT_EQ(ret,0);
    EXPECT_EQ(instance.registeredStatesCount, 1);

    ret = instance.AddToFunctionGroupState(funcId, FuncGroupStateId::OFF);
    EXPECT_EQ(ret,0);
    EXPECT_EQ(instance.registeredStatesCount, 2);

    ret = instance.RemoveFromFunctionGroupState(funcId, funcGrpStateId);
    EXPECT_EQ(ret,0);
    EXPECT_EQ(instance.registeredStatesCount, 1);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call RemoveFromFunctionGroupState with INVALID FuncGroupId**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, RemoveFromFunctionGroupState_InvalidFgId)
{
    ldr::Instance instance;
    int32_t ret;

    FuncGroupId funcId = FuncGroupId::INVALID;
    FuncGroupStateId funcGrpStateId = FuncGroupStateId::INVALID;
    ret = instance.RemoveFromFunctionGroupState(funcId, funcGrpStateId);
    EXPECT_EQ(ret,-1);

    funcId = FuncGroupId::FIRST_VALID_ID;
    funcGrpStateId = FuncGroupStateId::FIRST_VALID_ID;
    ret = instance.RemoveFromFunctionGroupState(funcId, funcGrpStateId);
    EXPECT_EQ(ret,-1);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call RemoveFromFunctionGroupState with INVALID StateId**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, RemoveFromFunctionGroupState_InvalidStateId)
{
    ldr::Instance instance;
    FuncGroupId funcId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId funcGrpStateId = FuncGroupStateId::INVALID;
    int32_t ret = instance.RemoveFromFunctionGroupState(funcId, funcGrpStateId);
    EXPECT_EQ(ret,-1);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call SetProcessLimitValid for limit which is already set.**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, SetProcessLimitAlreadySet)
{
    utils::ProcessLimit tlimit(utils::ProcessLimit::LimitType::CPU,5U);
    ASSERT_EQ(m_testInstance.SetProcessLimit(tlimit),StdReturnType::OK);

    utils::ProcessLimit tlimit2(utils::ProcessLimit::LimitType::CPU,10U);
    ASSERT_EQ(m_testInstance.SetProcessLimit(tlimit),StdReturnType::GENERAL_ERROR);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for resetAllFields basic**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, resetAllFields)
{
    ldr::Instance instance;
    instance.resetAllFields();

    EXPECT_EQ(instance.dbid,-1);
    EXPECT_EQ(instance.dependencies_cnt,0U);
    EXPECT_EQ(instance.resolver_cnt,0U);
    EXPECT_EQ(instance.registeredFuncGroup,FuncGroupId::INVALID);
    EXPECT_EQ(instance.registeredStatesCount,0U);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for checking basic user and group config**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, UserAndGroupConfigBasic)
{
    ldr::Instance instance;
    utils::String<512> group_name, user_name;
    uid_t uid = 88888;
    gid_t gid = 99999;

    // Empty string
    EXPECT_EQ(instance.translateGroupName(group_name, gid), StdReturnType::GENERAL_ERROR);
    EXPECT_EQ(instance.translateUserName(user_name, uid), StdReturnType::GENERAL_ERROR);

    // Non-empty string (that is not an existing entry)
    group_name.TrySetNonEmptyStr("TestGroup");
    EXPECT_EQ(instance.translateGroupName(group_name, gid), StdReturnType::GENERAL_ERROR);
    user_name.TrySetNonEmptyStr("NonExistantUser");
    EXPECT_EQ(instance.translateUserName(user_name, uid), StdReturnType::GENERAL_ERROR);

    // A name that should exist
    group_name.TrySetNonEmptyStr("root");
    EXPECT_EQ(instance.translateGroupName(group_name, gid), StdReturnType::OK);
    EXPECT_EQ(gid, 0);
    user_name.TrySetNonEmptyStr("root");
    EXPECT_EQ(instance.translateUserName(user_name, uid), StdReturnType::OK);
    EXPECT_EQ(uid, 0);

    // Get the group list
    FailGetGroupListIn(1);
    Integer ngroups = 10;
    gid_t glist[10];
    EXPECT_EQ(instance.stdGetGroupList(user_name, gid, glist, ngroups), StdReturnType::GENERAL_ERROR);

    ngroups = 0;
    //ngroups gets overwritten in stdGetGroupList ngroups = static_cast<Integer>(SUPPLEMENTARY_GROUPS_MAX); , this test can't be correct.
    //EXPECT_EQ(instance.stdGetGroupList(user_name, gid, glist, ngroups), StdReturnType::GENERAL_ERROR);

    cfgldr::IConfigLoaderDriver::ShortName configuration;
    configuration.TrySetNonEmptyStr("STARTUP_CONFIGURATION_NAME");

    EXPECT_EQ(instance.SetCurrentStartupConfiguration(configuration), StdReturnType::OK);

    // The value of _SC_NGROUPS_MAX is configured for the system and the value of SUPPLEMENTARY_GROUPS_MAX
    // is hard-coded at a larger value (than the default system value) in the application.
    // Therefore, unless a change to the system configuration is performed, it is not possible to
    // exercise the rest of the stdGetGroupList() function with the implementation as it is.
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for AddStartupConfiguration basic**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, AddStartupConfiguration)
{
    ldr::Instance instance;

    cfgldr::IConfigLoaderDriver::PStartupConfiguration configuration;
    EXPECT_EQ(instance.AddStartupConfiguration(configuration),StdReturnType::OK);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for Get and set current state basic condition**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, GetSetCurrentStateBasic)
{
    ldr::Instance instance;
    FuncGroupStateId funcGroupStateId = FuncGroupStateId::OFF;

    EXPECT_EQ(instance.SetCurrentState(funcGroupStateId),StdReturnType::OK);

    EXPECT_EQ(instance.GetStateId(),funcGroupStateId);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test to check status of set_state**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, set_stateStatusCheck)
{
    ldr::Instance instance;

    // By default it is not installed
    EXPECT_EQ(instance.isInstalled(), false);

    // Force the state and expect it to return true
    EXPECT_EQ(instance.state_machine.set_state(ldr::InstanceState::INSTALLING), 0);
    EXPECT_EQ(instance.state_machine.set_state(ldr::InstanceState::INSTALLED), 0);
    EXPECT_EQ(instance.isInstalled(), true);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test to check the default resource group id**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, GetResourceGroupId)
{
    ldr::Instance instance;
    EXPECT_EQ(instance.GetResourceGroupId(), exm::ResourceGroupId::MACHINE_RESOURCEGROUP_ID);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test to check SetProcessExecutionError**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, SetProcessExecutionError)
{
    ldr::Instance instance;

    EXPECT_EQ(instance.SetProcessExecutionError(1),StdReturnType::OK);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test to check RegisterFgStates invalid params**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, RegisterFgStates_Invalid)
{
    ldr::Instance instance;
    ldr::IAppInstanceFuncGroupRegistration* fgRegister = nullptr;

    EXPECT_EQ(instance.RegisterFgStates(fgRegister), 0);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test to check UnRegisterFgStates invalid params**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, UnRegisterFgStates_Invalid)
{
    ldr::Instance instance;
    ldr::IAppInstanceFuncGroupRegistration* fgRegister = nullptr;

    EXPECT_EQ(instance.UnregisterFgStates(fgRegister), 0);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test to check RegisterFgStates valid params**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, RegisterFgStates_Valid)
{
    ldr::Instance instance;

    EXPECT_CALL(m_appInstanceFuncGroupReg, AddApplicationToState(::testing::_, ::testing::_, ::testing::_));
    FuncGroupId funcId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId funcGrpStateId = FuncGroupStateId::FIRST_VALID_ID;
    EXPECT_EQ(instance.AddToFunctionGroupState(funcId, funcGrpStateId), 0);

    EXPECT_EQ(instance.RegisterFgStates(&m_appInstanceFuncGroupReg), 0);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test to check UnRegisterFgStates valid params**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, UnRegisterFgStates_Valid)
{
    ldr::Instance instance;

    EXPECT_CALL(m_appInstanceFuncGroupReg, RemoveApplicationFromState(::testing::_, ::testing::_, ::testing::_));
    FuncGroupId funcId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId funcGrpStateId = FuncGroupStateId::FIRST_VALID_ID;
    EXPECT_EQ(instance.AddToFunctionGroupState(funcId, funcGrpStateId), 0);

    EXPECT_EQ(instance.UnregisterFgStates(&m_appInstanceFuncGroupReg), 0);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test to check Get and Set NumberOfRestartAttempts**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, GetSetNumberOfRestartAttempts)
{
    ldr::Instance instance;

    instance.SetNumberOfRestartAttempts(1);
    //EXPECT_EQ(instance.appInfo.numberOfRestartAttempts, 1);

    EXPECT_EQ(instance.GetNumberOfRestartAttempts(), 1);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test to check IsFgStateRegistered invalid params**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, IsFgStateRegistered_Invalid)
{
    ldr::Instance instance;

    EXPECT_EQ(instance.IsFgStateRegistered(FuncGroupStateId::INVALID, nullptr), false);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test to check IsFgStateRegistered valid params**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, IsFgStateRegistered_Valid)
{
    ldr::Instance instance;
    int32_t indexValue = 1234U;

    // Before any have been registered
    EXPECT_EQ(instance.IsFgStateRegistered(FuncGroupStateId::FIRST_VALID_ID, nullptr), false);
    EXPECT_EQ(instance.IsFgStateRegistered(FuncGroupStateId::FIRST_VALID_ID, &indexValue), false);
    EXPECT_EQ(indexValue, 1234U);

    // Register one
    FuncGroupId funcId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId funcGrpStateId = FuncGroupStateId::FIRST_VALID_ID;
    EXPECT_EQ(instance.AddToFunctionGroupState(funcId, funcGrpStateId), 0);

    // After registration
    EXPECT_EQ(instance.IsFgStateRegistered(FuncGroupStateId::FIRST_VALID_ID, nullptr), true);
    EXPECT_EQ(instance.IsFgStateRegistered(FuncGroupStateId::FIRST_VALID_ID, &indexValue), true);
    EXPECT_EQ(indexValue, 0U);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Instance::init function**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, init)
{
    const char* name;
    const char* path;

    /* Both are nullptr */;
    name = nullptr;
    path = nullptr;
    ASSERT_EQ(m_testInstance.init(name, path), -1);

    /* _name is nullptr */
    name = nullptr;
    path = "bob";
    ASSERT_EQ(m_testInstance.init(name, path), -1);

    /* _path is nullptr */
    name = "bob";
    path = nullptr;
    ASSERT_EQ(m_testInstance.init(name, path), -1);

    /* _name length is zero */
    name = "";
    path = "bob";
    ASSERT_EQ(m_testInstance.init(name, path), -1);

    /* _name exceeds maximum allowed size */
    char longname[ldr::INSTANCE_NAME_SIZE + 2];
    memset(longname, 'x', ldr::INSTANCE_NAME_SIZE + 2);
    path = "bob";
    ASSERT_EQ(m_testInstance.init(longname, path), -1);

    /* _path exceeds maximum allowed size */
    char longpath[ldr::ARG_ENV_SIZE + 2];
    memset(longpath, 'x', ldr::ARG_ENV_SIZE + 2);
    name = "bob";
    ASSERT_EQ(m_testInstance.init(name, longpath), -1);

    /* Both name and path are valid */
    name = "builder";
    path = "bob";
    ASSERT_EQ(m_testInstance.init(name, path), 0);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Instance::add_dependency function**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, add_dependency)
{
    /* Invalid instance pointer */
    ASSERT_EQ(-1, m_testInstance.add_dependency(nullptr, ldr::Dependency::Type::TERMINATED));

    /* Dependency to an instance with an invalid ID */
    ldr::Instance depInstance;
    depInstance.set_dbid(ldr::INVALID_ID);
    ASSERT_EQ(-1, m_testInstance.add_dependency(&depInstance, ldr::Dependency::Type::RUNNING));
    ASSERT_FALSE(m_testInstance.does_dependency_exist(&depInstance));

    /* TERMINATED dependency to an instance that isn't OneShot */
    depInstance.set_dbid(ldr::INVALID_ID+20);
    ASSERT_EQ(-1, m_testInstance.add_dependency(&depInstance, ldr::Dependency::Type::TERMINATED));
    ASSERT_FALSE(m_testInstance.does_dependency_exist(&depInstance));

    /* Valid dependency */
    m_testInstance.set_dbid(ldr::INVALID_ID+10);
    depInstance.set_dbid(ldr::INVALID_ID+20);
    ASSERT_EQ(0, m_testInstance.add_dependency(&depInstance, ldr::Dependency::Type::RUNNING));
    ASSERT_TRUE(m_testInstance.does_dependency_exist(&depInstance));

    // Get the dependency
    ldr::Dependency& dependencyRetrieved = m_testInstance.get_dependency(0);
    EXPECT_EQ(ldr::INVALID_ID+20, dependencyRetrieved.get_id());
    EXPECT_EQ(ldr::Dependency::Type::RUNNING, dependencyRetrieved.get_type());
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Instance::AddToFunctionGroupState function**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, AddToFunctionGroupState)
{
    /* Invalid FG ID*/
    FuncGroupId funcId = FuncGroupId::INVALID;
    FuncGroupStateId funcGrpStateId = FuncGroupStateId::FIRST_VALID_ID;
    EXPECT_EQ(m_testInstance.AddToFunctionGroupState(funcId, funcGrpStateId), -1);

    /* Invalid FgState ID */
    funcId = FuncGroupId::FIRST_VALID_ID;
    funcGrpStateId = FuncGroupStateId::INVALID;
    EXPECT_EQ(m_testInstance.AddToFunctionGroupState(funcId, funcGrpStateId), -1);

    /* Both IDs are valid */
    funcId = FuncGroupId::FIRST_VALID_ID;
    funcGrpStateId = FuncGroupStateId::FIRST_VALID_ID;
    EXPECT_EQ(m_testInstance.AddToFunctionGroupState(funcId, funcGrpStateId), 0);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Instance::does_dependency_exist function**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, does_dependency_exist)
{
    ldr::Instance depInstance;
    ldr::Instance noDepInstance;
    m_testInstance.set_dbid(ldr::INVALID_ID+10);
    depInstance.set_dbid(ldr::INVALID_ID+20);
    noDepInstance.set_dbid(ldr::INVALID_ID+30);

    ASSERT_EQ(0, m_testInstance.add_dependency(&depInstance, ldr::Dependency::Type::RUNNING));
    ASSERT_TRUE(m_testInstance.does_dependency_exist(&depInstance));
    ASSERT_FALSE(m_testInstance.does_dependency_exist(&noDepInstance));

    /* Valid dependency */
    m_testInstance.set_dbid(ldr::INVALID_ID+10);
    depInstance.set_dbid(ldr::INVALID_ID+20);
    ASSERT_EQ(0, m_testInstance.add_dependency(&depInstance, ldr::Dependency::Type::RUNNING));
    ASSERT_TRUE(m_testInstance.does_dependency_exist(&depInstance));
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Instance::get_resolver_id function**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, get_resolver_id)
{
    ASSERT_EQ(ldr::INVALID_ID, m_testInstance.get_resolver_id(INT_MAX));

    EXPECT_EQ(0, m_testInstance.add_resolver(123, ldr::Dependency::Type::TERMINATED));
    EXPECT_EQ(123, m_testInstance.get_resolver_id(0));
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Instance::get_resolver_id function**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, get_resolver_type)
{
    ldr::Dependency::Type dummy;
    ASSERT_EQ(-1, m_testInstance.get_resolver_type(INT_MAX, dummy));

    EXPECT_EQ(0, m_testInstance.add_resolver(123, ldr::Dependency::Type::TERMINATED));
    EXPECT_EQ(0, m_testInstance.get_resolver_type(0, dummy));
    EXPECT_EQ(dummy, ldr::Dependency::Type::TERMINATED);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Instance::pushSupplementaryGroup function**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, pushSupplementaryGroup)
{
    /* Valid supplementary group (group id is always valid) */
    ASSERT_EQ(StdReturnType::OK, m_testInstance.pushSupplementaryGroup(3000));
}

#if 0 //tests failing due to missing data on qnx 7.1 image
/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Instance::setCredentialsByName function**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, setCredentialsByName)
{
    /* Valid user name and group name */
    ASSERT_EQ(0, m_testInstance.setCredentialsByName("bob", "eves_group"));

    /* Invalid user name*/
    ASSERT_EQ(-1, m_testInstance.setCredentialsByName("unknown_user", "eves_group"));

    /* Invalid group name*/
    ASSERT_EQ(-1, m_testInstance.setCredentialsByName("bob", "unknown_group"));

    /* Invalid user name and group name*/
    ASSERT_EQ(-1, m_testInstance.setCredentialsByName("unknown_user", "unknown_group"));

    /* Invalid user name and group name*/
    ASSERT_EQ(-1, m_testInstance.setCredentialsByName(nullptr, nullptr));

    /* Invalid user name and group name*/
    ASSERT_EQ(-1, m_testInstance.setCredentialsByName("unknown_user", nullptr));
}
#endif

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Instance::SetProcessLimit function**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, SetProcessLimit)
{
    utils::ProcessLimit tlimit(utils::ProcessLimit::LimitType::INVALID,5U);
    ASSERT_ERR(m_testInstance.SetProcessLimit(tlimit));

    utils::ProcessLimit tlimit2(utils::ProcessLimit::LimitType::CPU, 5U);
    ASSERT_OK(m_testInstance.SetProcessLimit(tlimit2));
}


/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Instance::set_qnx_secpol_type function**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, set_qnx_secpol_type)
{
    /* Invalid secpol type (emptry string) */
    ASSERT_NE(m_testInstance.set_qnx_secpol_type(""), StdReturnType::OK);
    const char* type = m_testInstance.instattr.get_qnx_secpol_type_name().AsStr();
    ASSERT_STREQ(type, "");

    /* Valid secpol type (non-empty string)*/
    ASSERT_EQ(m_testInstance.set_qnx_secpol_type("bob"), StdReturnType::OK);
    type = m_testInstance.instattr.get_qnx_secpol_type_name().AsStr();
    ASSERT_STREQ(type, "bob");
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Instance::SetResourceGroup function**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, SetResourceGroup)
{
    /* Invalid Resource Group ID */
    ResourceGroupId resGrpId = ResourceGroupId::INVALID;
    ASSERT_EQ(StdReturnType::INVALID_ARGUMENTS, m_testInstance.SetResourceGroup(resGrpId));

    /* Valid Resource Group ID */
    resGrpId = ResourceGroupId::MACHINE_RESOURCEGROUP_ID;
    ASSERT_EQ(StdReturnType::OK, m_testInstance.SetResourceGroup(resGrpId));
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Instance::setTimeout function**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, setTimeout)
{
    m_testInstance.setTimeout(42U, 42U);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test dependency::init function**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, dependency_init)
{
    /* Invalid id*/
    ASSERT_EQ(-1, m_testDependency.init(ldr::INVALID_ID, ldr::Dependency::Type::TERMINATED));
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test StringTable::add_string function**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, stringtable_add_string)
{
    char _longstring[ldr::ARG_ENV_SIZE + 2];
    memset(_longstring, 'a', sizeof(char) * (ldr::ARG_ENV_SIZE + 1));

    /* string exceeds maximum allowed size */
    ASSERT_EQ(-1, m_testInstance.envars.add_env(_longstring));
    /* Empty string*/
    ASSERT_EQ(-1, m_testInstance.envars.add_env(""));

    /* string exceeds maximum allowed size */
    ASSERT_EQ(-1, m_testInstance.arguments.add_arg(_longstring));
    /* Empty string*/
    ASSERT_EQ(-1, m_testInstance.arguments.add_arg(""));
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Good case: addEnvVar**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, addEnvarWithValidVal)
{
    ldr::Instance Instance;
    StdReturnType ret = Instance.addEnVar("key", "10");
    ASSERT_EQ(StdReturnType::OK, ret);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Bad case: addEnvVar with nullptr**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, addEnvarWithNullptr)
{
    ldr::Instance Instance;

    StdReturnType ret = Instance.addEnVar("key", nullptr);
    ASSERT_EQ(StdReturnType::GENERAL_ERROR, ret);

    ret = Instance.addEnVar(nullptr, "value");
    ASSERT_EQ(StdReturnType::GENERAL_ERROR, ret);

    ret = Instance.addEnVar(nullptr, nullptr);
    ASSERT_EQ(StdReturnType::GENERAL_ERROR, ret);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Bad case: addEnvVar with invalid Value**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, addEnvarWithInvalidVal)
{
    ldr::Instance Instance;

    StdReturnType ret = Instance.addEnVar("key", nullptr);
    ASSERT_EQ(StdReturnType::GENERAL_ERROR, ret);

    ret = Instance.addEnVar("", "value");
    ASSERT_EQ(StdReturnType::GENERAL_ERROR, ret);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call GetRegisteredFuncGroup**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, GetRegisteredFuncGroup)
{
    ldr::Instance Instance;
    FuncGroupId id = Instance.GetRegisteredFuncGroup();
    ASSERT_EQ(FuncGroupId::INVALID, id);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: call functions in instance header file**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, CallHeaderFunctions)
{
    ldr::Instance instance;
    // For code coverage purposes, just call the functions in the header file
    // but they are all void returns.
    // This does not satisfy the code coverage tool however, because it calls
    // the CONAN package instance (not the local one) so the call is not registered.
    instance.reportsProcessState(false);
    instance.setRoleAsEarlyProcess();
    instance.setRoleAsSM();
    instance.setRoleAsPHM();
    instance.setRoleAsECUCFG(); // deprecated
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call private method add_resolver with invalid arguments.**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, FailAddResolverWhenPassingInvalidID)
{
    EXPECT_EQ(m_testInstance.add_resolver(ldr::INVALID_ID, ldr::Dependency::Type::RUNNING), -1);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call setCredentialsByName with invalid arguments.**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, setCredentials_getgrouplistFails)
{
    FailGetGroupListIn(1);
    EXPECT_EQ(m_testInstance.setCredentialsByName("eve", "eves_group"), -1);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails due to more groups being defined than available in the system**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, setCredentials_TooManyGroups)
{
    FailSysConfIn(1, -1);
    EXPECT_EQ(m_testInstance.setCredentialsByName("eve", "eves_group"), -1);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails due to the fact the there is no configuration for the given state name**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, GetStartupConfigurationNameFromState_FailNoSuchState)
{
    cfgldr::IConfigLoaderDriver::ShortName state;
    state.TrySetNonEmptyStr("SomeStateName");

    cfgldr::IConfigLoaderDriver::ShortName configurationName;

    StdReturnType status = m_testInstance.GetStartupConfigurationNameFromState(state, configurationName);
    EXPECT_EQ(status, StdReturnType::GENERAL_ERROR);
}

}
}
