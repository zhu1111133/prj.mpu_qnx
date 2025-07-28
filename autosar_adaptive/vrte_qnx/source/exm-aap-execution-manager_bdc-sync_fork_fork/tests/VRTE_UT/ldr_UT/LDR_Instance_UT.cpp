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
/// @file      LDR_Instance_UT.cpp
/// @brief     Unit tests for the Instance class
/// @author    Denis Gurita
//====================================================================================

#include "gtest/gtest.h"
#include "gmock/gmock.h"

// Hack to ensure calls to private methods are possible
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
///      :tags:
///         test_equi_class,
///         test_boundary,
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
///         This unit test case is to verify the functionalities of ldr::Instance class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for ldr::Instance and ldr::Dependency classes.
///         This test has been merged with another test and the two tests have different
///         design philosophies; Some tests use the common 'm_testInstance' object and some
///         use a new local instance on the stack (if they change the state during the test).
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                            | TestCase                                                        |
///         +=====================+==============+==================================+=================================================================+
///         | fgId, stateId       | Valid        | [INT16_MIN <= 0 <= INT16_MAX]    | | INT16_MIN: `AddToFunctionGroupState_boundaryChecks`_          |
///         |                     |              |                                  | | 0: `AddToFunctionGroupState_boundaryChecks`_                  |
///         |                     |              |                                  | | INT16_MAX: `AddToFunctionGroupState_boundaryChecks`_          |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | fgId, stateId       | Valid        | [INT16_MIN <= 0 <= INT16_MAX]    | | INT16_MIN: `RemoveFromFunctionGroupState_boundaryChecks`_     |
///         |                     |              |                                  | | 0: `RemoveFromFunctionGroupState_boundaryChecks`_             |
///         |                     |              |                                  | | INT16_MAX: `RemoveFromFunctionGroupState_boundaryChecks`_     |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | configuration       | Valid        | ["" <= size_t]                   | | "": `SetCurrentStartupConfiguration_emptyStr`_                |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | state               | Valid        | [INT16_MIN <= 0 <= INT16_MAX]    | | INT16_MIN: `SetCurrentState_boundaryChecks`_                  |
///         |                     |              |                                  | | 0: `SetCurrentState_boundaryChecks`_                          |
///         |                     |              |                                  | | INT16_MAX: `SetCurrentState_boundaryChecks`_                  |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | executionError      | Valid        | [-1 <= 1 <= UINT32_MAX]          | | -1: `SetProcessExecutionError_boundaryChecks`_                |
///         |                     |              |                                  | | 1: `SetProcessExecutionError`_                                |
///         |                     |              |                                  | | UINT32_MAX: `SetProcessExecutionError_boundaryChecks`_        |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | value               | Valid        | [-1 <= 1 <= UINT32_MAX]          | | -1: `SetNumberOfRestartAttempts_boundaryChecks`_              |
///         |                     |              |                                  | | 1: `GetSetNumberOfRestartAttempts`_                           |
///         |                     |              |                                  | | UINT32_MAX: `SetNumberOfRestartAttempts_boundaryChecks`_      |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | deps_idx            | Valid        | [-1 <= 1 <= UINT32_MAX]          | | -1: `get_dependency_boundaryChecks`_                          |
///         |                     |              |                                  | | 0: `add_dependency`_                                          |
///         |                     |              |                                  | | UINT32_MAX: `get_dependency_boundaryChecks`_                  |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | id                  | Valid        | [INT32_MIN <= 0 <= INT32_MAX]    | | INT32_MIN: `set_dbid_boundaryChecks`_                         |
///         |                     |              |                                  | | 0: `set_dbid_boundaryChecks`_                                 |
///         |                     |              |                                  | | INT32_MAX: `set_dbid_boundaryChecks`_                         |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | idx                 | Valid        | [-1 <= 0 <= UINT32_MAX]          | | -1: `get_resolver_id_boundaryChecks`_                         |
///         |                     |              |                                  | | 0: `get_resolver_id_boundaryChecks`_                          |
///         |                     |              |                                  | | UINT32_MAX: `get_resolver_id_boundaryChecks`_                 |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | ins_id              | Valid        | [INT32_MIN <= 0 <= INT32_MAX]    | | INT32_MIN: `add_resolver_boundaryChecks`_                     |
///         |                     |              |                                  | | 0: `add_resolver_boundaryChecks`_                             |
///         |                     |              |                                  | | INT32_MAX: `add_resolver_boundaryChecks`_                     |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | idx                 | Valid        | [-1 <= 0 <= UINT32_MAX]          | | -1: `get_resolver_type_boundaryChecks`_                       |
///         |                     |              |                                  | | 0: `get_resolver_type_boundaryChecks`_                        |
///         |                     |              |                                  | | INT32_MAX: `get_resolver_type_boundaryChecks`_                |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | startTimeout,       | Valid        | [-1 <= 0 <= UINT32_MAX]          | | -1: `setTimeout_boundaryChecks`_                              |
///         | stopTimeout         |              |                                  | | 0: `setTimeout_boundaryChecks`_                               |
///         |                     |              |                                  | | INT32_MAX: `setTimeout_boundaryChecks`_                       |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: LDR_Instance_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class LDR_Instance_UT : public ::testing::Test
{
public:
    ldr::Instance m_testInstance;
    ldr::Dependency m_testDependency;
    Mock_IAppInstanceFuncGroupRegistration m_appInstanceFuncGroupReg;
};

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call private method get_dependency_cnt.**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, get_dependency_cnt)
{
    ldr::Instance instance;

    instance.dependencies_cnt = 1U;
    uint32_t depCnt = instance.get_dependency_cnt();

    EXPECT_EQ(depCnt, instance.dependencies_cnt);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call private method get_resolver_cnt.**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, get_resolver_cnt)
{
    ldr::Instance instance;

    instance.resolver_cnt = 2U;
    uint32_t resCnt = instance.get_resolver_cnt();

    EXPECT_EQ(resCnt, instance.resolver_cnt);
}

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

    for (uint32_t i = 0; i <= ldr::RESOLVER_MAX; i++)
    {
        int8_t ret = instance.add_resolver(i, ldr::Dependency::Type::RUNNING);
        EXPECT_EQ((i == ldr::RESOLVER_MAX) ? -1 : 0, ret);
    }
}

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
    cfgldr::IConfigLoaderDriver::AutosarArPath state;
    FuncGroupStateId stateId;
    StdReturnType ret;

    // Create a startup configuration item...
    cfgldr::IConfigLoaderDriver::PStartupConfiguration startupConfiguration1;
    startupConfiguration1.configurationName.TrySetNonEmptyStr("cfgName1");
    startupConfiguration1.statesId.try_push_back(static_cast<exm::FuncGroupStateId>(1));
    startupConfiguration1.statesId.try_push_back(static_cast<exm::FuncGroupStateId>(2));
    ret = instance.AddStartupConfiguration(startupConfiguration1);
    EXPECT_EQ(ret, StdReturnType::OK);
    // ...and another one.
    cfgldr::IConfigLoaderDriver::PStartupConfiguration startupConfiguration2;
    startupConfiguration2.configurationName.TrySetNonEmptyStr("cfgName2");
    startupConfiguration2.statesId.try_push_back(static_cast<exm::FuncGroupStateId>(3));
    startupConfiguration2.statesId.try_push_back(static_cast<exm::FuncGroupStateId>(4));
    ret = instance.AddStartupConfiguration(startupConfiguration2);
    EXPECT_EQ(ret, StdReturnType::OK);

    // Test the function (using the value remaining in the state variable)
    stateId = static_cast<exm::FuncGroupStateId>(4);
    ret = instance.GetStartupConfigurationNameFromState(stateId, configurationName);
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
    EXPECT_EQ(ret, -1);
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
    EXPECT_EQ(ret, -1);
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
    EXPECT_EQ(ret, -1);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call AddToFunctionGroupState with max registeredStateCount**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, AddToFunctionGroupState_MaxRegStateCount)
{
    ldr::Instance instance;
    FuncGroupId funcId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId funcGrpStateId = FuncGroupStateId::FIRST_VALID_ID;

    int32_t ret = 0;
    for (uint32_t i = 0; i < ldr::MAX_FG_STATES_PER_APPLICATION; i++)
    {
        funcGrpStateId = static_cast<FuncGroupStateId>(i + static_cast<uint32_t>(FuncGroupStateId::FIRST_VALID_ID));
        ret = instance.AddToFunctionGroupState(funcId, funcGrpStateId);
        EXPECT_EQ(ret, 0);
        EXPECT_EQ(instance.registeredStatesCount, i + 1);
    }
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
    EXPECT_EQ(ret, 0);
    EXPECT_EQ(instance.registeredStatesCount, 1);

    ret = instance.AddToFunctionGroupState(funcId, FuncGroupStateId::OFF);
    EXPECT_EQ(ret, 0);
    EXPECT_EQ(instance.registeredStatesCount, 2);

    ret = instance.RemoveFromFunctionGroupState(funcId, funcGrpStateId);
    EXPECT_EQ(ret, 0);
    EXPECT_EQ(instance.registeredStatesCount, 1);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks of the fgId and stateId parameters of the RemoveFromFunctionGroupState method**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, RemoveFromFunctionGroupState_boundaryChecks)
{
    ldr::Instance instance;

    FuncGroupStateId funcGrpStateId = FuncGroupStateId::FIRST_VALID_ID;

    EXPECT_EQ(instance.RemoveFromFunctionGroupState(static_cast<exm::FuncGroupId>(INT16_MAX), funcGrpStateId), -1);
    EXPECT_EQ(instance.registeredStatesCount, 0);

    EXPECT_EQ(instance.AddToFunctionGroupState(static_cast<exm::FuncGroupId>(INT16_MAX), funcGrpStateId), 0);
    EXPECT_EQ(instance.registeredStatesCount, 1);

    EXPECT_EQ(instance.RemoveFromFunctionGroupState(static_cast<exm::FuncGroupId>(INT16_MAX), funcGrpStateId), 0);
    EXPECT_EQ(instance.registeredStatesCount, 0);

    EXPECT_EQ(instance.AddToFunctionGroupState(static_cast<exm::FuncGroupId>(0), funcGrpStateId), -1);
    EXPECT_EQ(instance.registeredStatesCount, 0);

    EXPECT_EQ(instance.RemoveFromFunctionGroupState(static_cast<exm::FuncGroupId>(0), funcGrpStateId), -1);
    EXPECT_EQ(instance.registeredStatesCount, 0);

    EXPECT_EQ(instance.AddToFunctionGroupState(static_cast<exm::FuncGroupId>(INT16_MAX), funcGrpStateId), 0);
    EXPECT_EQ(instance.registeredStatesCount, 1);

    EXPECT_EQ(instance.RemoveFromFunctionGroupState(static_cast<exm::FuncGroupId>(0), funcGrpStateId), -1);
    EXPECT_EQ(instance.registeredStatesCount, 1);

    EXPECT_EQ(instance.RemoveFromFunctionGroupState(static_cast<exm::FuncGroupId>(INT16_MIN), funcGrpStateId), -1);
    EXPECT_EQ(instance.registeredStatesCount, 1);

    FuncGroupId funcId = FuncGroupId::FIRST_VALID_ID;

    EXPECT_EQ(instance.RemoveFromFunctionGroupState(funcId, static_cast<exm::FuncGroupStateId>(INT16_MAX)), -1);
    EXPECT_EQ(instance.registeredStatesCount, 1);

    EXPECT_EQ(instance.RemoveFromFunctionGroupState(funcId, static_cast<exm::FuncGroupStateId>(0)), -1);
    EXPECT_EQ(instance.registeredStatesCount, 1);

    EXPECT_EQ(instance.RemoveFromFunctionGroupState(funcId, static_cast<exm::FuncGroupStateId>(INT16_MIN)), -1);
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
    EXPECT_EQ(ret, -1);

    funcId = FuncGroupId::FIRST_VALID_ID;
    funcGrpStateId = FuncGroupStateId::FIRST_VALID_ID;
    ret = instance.RemoveFromFunctionGroupState(funcId, funcGrpStateId);
    EXPECT_EQ(ret, -1);

    funcId = static_cast<FuncGroupId>(10);
    funcGrpStateId = FuncGroupStateId::FIRST_VALID_ID;
    ret = instance.RemoveFromFunctionGroupState(funcId, funcGrpStateId);
    EXPECT_EQ(ret, -1);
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
    EXPECT_EQ(ret, -1);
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
    utils::ProcessLimit tlimit(utils::ProcessLimit::LimitType::CPU, 5U);
    ASSERT_EQ(m_testInstance.SetProcessLimit(tlimit), StdReturnType::OK);

    utils::ProcessLimit tlimit2(utils::ProcessLimit::LimitType::CPU, 10U);
    ASSERT_EQ(m_testInstance.SetProcessLimit(tlimit), StdReturnType::GENERAL_ERROR);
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

    EXPECT_EQ(instance.dbid, -1);
    EXPECT_EQ(instance.dependencies_cnt, 0U);
    EXPECT_EQ(instance.resolver_cnt, 0U);
    EXPECT_EQ(instance.registeredFuncGroup, FuncGroupId::INVALID);
    EXPECT_EQ(instance.registeredStatesCount, 0U);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for ClearStartupConfiguration basic**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, ClearStartupConfiguration)
{
    ldr::Instance instance;
    instance.ClearStartupConfiguration();

    EXPECT_EQ(instance.dependencies_cnt, 0U);
    EXPECT_EQ(instance.resolver_cnt, 0U);
    EXPECT_EQ(instance.registeredFuncGroup, FuncGroupId::INVALID);
    EXPECT_EQ(instance.registeredStatesCount, 0U);
    EXPECT_EQ(instance.IsAssignedMoreThanOneFg(), false);
    EXPECT_EQ(instance.arguments.get_argc(), 0U);
    //EXPECT_EQ(instance.envars.get_envcount(), 0U);
    EXPECT_EQ(instance.instattr.get_glist().size(), 0);
    EXPECT_EQ(instance.instattr.get_qnx_secpol_type_name().Len(), 0);
    EXPECT_EQ(instance.instattr.get_cpumask(), 0U);
    EXPECT_EQ(instance.instattr.get_uid(), 0U);
    EXPECT_EQ(instance.instattr.get_gid(), 0U);
    EXPECT_EQ(instance.appInfo.isReporting, true);
    EXPECT_EQ(instance.appInfo.isOneShot, false);
    EXPECT_EQ(instance.appInfo.start_timeout, ldr::DEFAULT_PROCESS_ENTER_TIMEOUT_MS);
    EXPECT_EQ(instance.appInfo.stop_timeout, ldr::DEFAULT_PROCESS_ENTER_TIMEOUT_MS);
    EXPECT_EQ(instance.appInfo.numberOfRestartAttempts, 0U);
    EXPECT_EQ(instance.appInfo.executionError, 1U);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for SetCurrentStartupConfiguration basic**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, SetCurrentStartupConfiguration)
{
    ldr::Instance instance;

    cfgldr::IConfigLoaderDriver::ShortName configuration;
    configuration.TrySetNonEmptyStr("STARTUP_CONFIGURATION_NAME");

    EXPECT_EQ(instance.SetCurrentStartupConfiguration(configuration), StdReturnType::OK);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks of the configuration parameter of the SetCurrentStartupConfiguration method**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, SetCurrentStartupConfiguration_emptyStr)
{
    ldr::Instance instance;

    cfgldr::IConfigLoaderDriver::ShortName configuration;

    EXPECT_EQ(instance.SetCurrentStartupConfiguration(configuration), StdReturnType::OK);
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
    EXPECT_EQ(instance.AddStartupConfiguration(configuration), StdReturnType::OK);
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

    EXPECT_EQ(instance.SetCurrentState(funcGroupStateId), StdReturnType::OK);

    EXPECT_EQ(instance.GetStateId(), funcGroupStateId);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks of the state parameter of the SetCurrentState method**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, SetCurrentState_boundaryChecks)
{
    ldr::Instance instance;

    EXPECT_EQ(instance.SetCurrentState(static_cast<exm::FuncGroupStateId>(INT16_MAX)), StdReturnType::OK);
    EXPECT_EQ(instance.SetCurrentState(static_cast<exm::FuncGroupStateId>(0)), StdReturnType::OK);
    EXPECT_EQ(instance.SetCurrentState(static_cast<exm::FuncGroupStateId>(INT16_MIN)), StdReturnType::OK);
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

    EXPECT_EQ(instance.SetProcessExecutionError(1), StdReturnType::OK);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks of the executionError parameter of the SetProcessExecutionError method**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, SetProcessExecutionError_boundaryChecks)
{
    ldr::Instance instance;

    EXPECT_EQ(instance.SetProcessExecutionError(-1), StdReturnType::OK);
    EXPECT_EQ(instance.SetProcessExecutionError(UINT32_MAX), StdReturnType::OK);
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
    /// @page APL_StartStop_TestCases

    FuncGroupId funcId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId funcGrpStateId = FuncGroupStateId::FIRST_VALID_ID;
    EXPECT_EQ(instance.AddToFunctionGroupState(funcId, funcGrpStateId), 0);

    EXPECT_CALL(m_appInstanceFuncGroupReg, AddApplicationToState(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_EQ(instance.RegisterFgStates(&m_appInstanceFuncGroupReg), -1);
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

    FuncGroupId funcId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId funcGrpStateId = FuncGroupStateId::FIRST_VALID_ID;
    EXPECT_EQ(instance.AddToFunctionGroupState(funcId, funcGrpStateId), 0);

    EXPECT_CALL(m_appInstanceFuncGroupReg, RemoveApplicationFromState(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_EQ(instance.UnregisterFgStates(&m_appInstanceFuncGroupReg), -1);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test to check AllClearregisterFgStates invalid params**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, AllClearregisterFgStates_Invalid)
{
    ldr::Instance instance;

    FuncGroupId funcId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId funcGrpStateId = FuncGroupStateId::FIRST_VALID_ID;
    EXPECT_EQ(instance.AddToFunctionGroupState(funcId, funcGrpStateId), 0);

    EXPECT_CALL(m_appInstanceFuncGroupReg, AllRemoveApplicationFromState(::testing::_))
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_EQ(instance.AllClearregisterFgStates(m_appInstanceFuncGroupReg), -1);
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
/// **Test case: test to check AllClearregisterFgStates valid params**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, AllClearregisterFgStates_Valid)
{
    ldr::Instance instance;

    EXPECT_CALL(m_appInstanceFuncGroupReg, AllRemoveApplicationFromState(::testing::_));
    FuncGroupId funcId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId funcGrpStateId = FuncGroupStateId::FIRST_VALID_ID;
    EXPECT_EQ(instance.AddToFunctionGroupState(funcId, funcGrpStateId), 0);

    EXPECT_EQ(instance.AllClearregisterFgStates(m_appInstanceFuncGroupReg), 0);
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
    // EXPECT_EQ(instance.appInfo.numberOfRestartAttempts, 1);

    EXPECT_EQ(instance.GetNumberOfRestartAttempts(), 1);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks of the value parameter of the SetNumberOfRestartAttempts method**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, SetNumberOfRestartAttempts_boundaryChecks)
{
    ldr::Instance instance;

    instance.SetNumberOfRestartAttempts(-1);
    EXPECT_EQ(instance.GetNumberOfRestartAttempts(), -1);
    instance.SetNumberOfRestartAttempts(UINT32_MAX);
    EXPECT_EQ(instance.GetNumberOfRestartAttempts(), UINT32_MAX);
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
    //ASSERT_NE(std::string(m_testInstance.envars.get_env(0)).find(name), std::string::npos);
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
    depInstance.set_dbid(ldr::INVALID_ID + 20);
    ASSERT_EQ(-1, m_testInstance.add_dependency(&depInstance, ldr::Dependency::Type::TERMINATED));
    ASSERT_FALSE(m_testInstance.does_dependency_exist(&depInstance));

    /* Valid dependency */
    m_testInstance.set_dbid(ldr::INVALID_ID + 10);
    depInstance.set_dbid(ldr::INVALID_ID + 20);
    ASSERT_EQ(0, m_testInstance.add_dependency(&depInstance, ldr::Dependency::Type::RUNNING));
    ASSERT_TRUE(m_testInstance.does_dependency_exist(&depInstance));

    // Get the dependency
    ldr::Dependency& dependencyRetrieved = m_testInstance.get_dependency(0);
    EXPECT_EQ(ldr::INVALID_ID + 20, dependencyRetrieved.get_id());
    EXPECT_EQ(ldr::Dependency::Type::RUNNING, dependencyRetrieved.get_type());
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks of the id parameter of the set_dbid method**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, set_dbid_boundaryChecks)
{
    ldr::Instance depInstance;
    depInstance.set_dbid(static_cast<id_t>(INT32_MAX));
    ASSERT_EQ(-1, m_testInstance.add_dependency(&depInstance, ldr::Dependency::Type::RUNNING));

    depInstance.set_dbid(static_cast<id_t>(0));
    ASSERT_EQ(-1, m_testInstance.add_dependency(&depInstance, ldr::Dependency::Type::RUNNING));

    depInstance.set_dbid(static_cast<id_t>(INT32_MIN));
    ASSERT_EQ(-1, m_testInstance.add_dependency(&depInstance, ldr::Dependency::Type::RUNNING));
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks of the deps_idx parameter of the get_dependency method**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, get_dependency_boundaryChecks)
{
    ldr::Dependency& dependencyRetrieved_id1 = m_testInstance.get_dependency(-1);
    ldr::Dependency& dependencyRetrieved_id2 = m_testInstance.get_dependency(UINT32_MAX);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Instance::add_dependency function**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, add_dependencyAddResolverFail)
{
    ldr::Instance depInstance;
    m_testInstance.set_dbid(ldr::INVALID_ID + 10);
    depInstance.set_dbid(ldr::INVALID_ID + 20);
    depInstance.resolver_cnt = exm::ldr::RESOLVER_MAX;
    ASSERT_EQ(-1, m_testInstance.add_dependency(&depInstance, ldr::Dependency::Type::RUNNING));
    ASSERT_FALSE(m_testInstance.does_dependency_exist(&depInstance));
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

    /* Both IDs are valid the second time */
    funcId = FuncGroupId::FIRST_VALID_ID;
    funcGrpStateId = FuncGroupStateId::FIRST_VALID_ID;
    EXPECT_EQ(m_testInstance.AddToFunctionGroupState(funcId, funcGrpStateId), 0);

    /* Second FG ID is different */
    funcId = static_cast<FuncGroupId>(10);
    funcGrpStateId = FuncGroupStateId::FIRST_VALID_ID;
    EXPECT_EQ(m_testInstance.AddToFunctionGroupState(funcId, funcGrpStateId), -1);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks of the fgId and stateId parameters of the AddToFunctionGroupState method**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, AddToFunctionGroupState_boundaryChecks)
{
    FuncGroupStateId funcGrpStateId = FuncGroupStateId::FIRST_VALID_ID;
    EXPECT_EQ(m_testInstance.AddToFunctionGroupState(static_cast<exm::FuncGroupId>(INT16_MAX), funcGrpStateId), 0);
    EXPECT_EQ(m_testInstance.AddToFunctionGroupState(static_cast<exm::FuncGroupId>(0), funcGrpStateId), -1);
    EXPECT_EQ(m_testInstance.AddToFunctionGroupState(static_cast<exm::FuncGroupId>(INT16_MIN), funcGrpStateId), -1);

    FuncGroupId funcId = FuncGroupId::FIRST_VALID_ID;
    EXPECT_EQ(m_testInstance.AddToFunctionGroupState(funcId, static_cast<exm::FuncGroupStateId>(INT16_MAX)), -1);
    EXPECT_EQ(m_testInstance.AddToFunctionGroupState(funcId, static_cast<exm::FuncGroupStateId>(0)), -1);
    EXPECT_EQ(m_testInstance.AddToFunctionGroupState(funcId, static_cast<exm::FuncGroupStateId>(INT16_MIN)), -1);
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
    m_testInstance.set_dbid(ldr::INVALID_ID + 10);
    depInstance.set_dbid(ldr::INVALID_ID + 20);
    noDepInstance.set_dbid(ldr::INVALID_ID + 30);

    ASSERT_EQ(0, m_testInstance.add_dependency(&depInstance, ldr::Dependency::Type::RUNNING));
    ASSERT_TRUE(m_testInstance.does_dependency_exist(&depInstance));
    ASSERT_FALSE(m_testInstance.does_dependency_exist(&noDepInstance));

    /* Valid dependency */
    m_testInstance.set_dbid(ldr::INVALID_ID + 10);
    depInstance.set_dbid(ldr::INVALID_ID + 20);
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
/// **Test case: Boundary checks of the idx parameter of the get_resolver_id method**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, get_resolver_id_boundaryChecks)
{
    EXPECT_EQ(ldr::INVALID_ID, m_testInstance.get_resolver_id(-1));
    EXPECT_EQ(ldr::INVALID_ID, m_testInstance.get_resolver_id(0));
    EXPECT_EQ(ldr::INVALID_ID, m_testInstance.get_resolver_id(UINT32_MAX));
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary checks of the ins_id parameter of the add_resolver method**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, add_resolver_boundaryChecks)
{
    EXPECT_EQ(0, m_testInstance.add_resolver(INT32_MIN, ldr::Dependency::Type::TERMINATED));
    EXPECT_EQ(0, m_testInstance.add_resolver(0, ldr::Dependency::Type::TERMINATED));
    EXPECT_EQ(0, m_testInstance.add_resolver(INT32_MAX, ldr::Dependency::Type::TERMINATED));

    id_t id = 1;

    EXPECT_EQ(0, m_testInstance.add_resolver(id, static_cast<ldr::Dependency::Type>(-1)));
    EXPECT_EQ(0, m_testInstance.add_resolver(id, static_cast<ldr::Dependency::Type>(UINT8_MAX)));
    EXPECT_EQ(0, m_testInstance.add_resolver(id, static_cast<ldr::Dependency::Type>(0)));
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
/// **Test case: Boundary checks of the idx parameter of the get_resolver_type method**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, get_resolver_type_boundaryChecks)
{
    ldr::Dependency::Type dummy;
    ASSERT_EQ(-1, m_testInstance.get_resolver_type(-1, dummy));
    ASSERT_EQ(-1, m_testInstance.get_resolver_type(0, dummy));
    ASSERT_EQ(-1, m_testInstance.get_resolver_type(UINT32_MAX, dummy));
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

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Instance::SetProcessLimit function**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, SetProcessLimit)
{
    utils::ProcessLimit tlimit(utils::ProcessLimit::LimitType::INVALID, 5U);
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
/// **Test case: Boundary checks of the startTimeout and stopTimeout parameters of the setTimeout method**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, setTimeout_boundaryChecks)
{
    m_testInstance.setTimeout(-1U, 42U);
    m_testInstance.setTimeout(0U, 42U);
    m_testInstance.setTimeout(UINT32_MAX, 42U);

    m_testInstance.setTimeout(42U, UINT32_MAX);
    m_testInstance.setTimeout(42U, 0U);
    m_testInstance.setTimeout(42U, -1U);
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
    //ASSERT_EQ(-1, m_testInstance.envars.add_env(_longstring));
    /* Empty string*/
    //ASSERT_EQ(-1, m_testInstance.envars.add_env(""));

    /* string exceeds maximum allowed size */
    ASSERT_EQ(-1, m_testInstance.arguments.add_arg(_longstring));
    /* Empty string*/
    ASSERT_EQ(-1, m_testInstance.arguments.add_arg(""));
}


/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test StringTable::get_ptrtable function**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, stringtable_get_ptrtable)
{
    char _longstring[ldr::ARG_ENV_SIZE + 2];
    memset(_longstring, 'a', sizeof(char) * (ldr::ARG_ENV_SIZE + 1));

    /* string exceeds maximum allowed size */
    ASSERT_EQ(-1, m_testInstance.arguments.add_arg(_longstring));
    /* Empty string*/
    ASSERT_EQ(-1, m_testInstance.arguments.add_arg(""));

    EXPECT_NO_FATAL_FAILURE(m_testInstance.arguments.get_argv());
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
/// **Test case: Fails due to the fact the there is no configuration for the given state name**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, GetStartupConfigurationNameFromState_FailNoSuchState)
{
    FuncGroupStateId stateId;
    stateId = static_cast<exm::FuncGroupStateId>(1);

    cfgldr::IConfigLoaderDriver::ShortName configurationName;

    StdReturnType status = m_testInstance.GetStartupConfigurationNameFromState(stateId, configurationName);
    EXPECT_EQ(status, StdReturnType::GENERAL_ERROR);
}

/// @page LDR_Instance_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test to check status of setOneShot**
///
/// @endverbatim
/// @}
TEST_F(LDR_Instance_UT, setOneShot)
{
    ldr::Instance instance;

    instance.setOneShot();

    EXPECT_EQ(instance.appInfo.isOneShot, true);
}

} // namespace testing
} // namespace exm
