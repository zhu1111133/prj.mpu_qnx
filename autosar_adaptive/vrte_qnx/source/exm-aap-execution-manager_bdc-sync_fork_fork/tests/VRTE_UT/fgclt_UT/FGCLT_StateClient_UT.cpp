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
/// @file      FGCLT_StateClient_UT.cpp
/// @brief     Unit tests for the StateClient class
/// @author    Denis Gurita
//====================================================================================

#include "gtest/gtest.h"

#include <pthread.h>
#include <string.h>

#define private public
#define protected public

#include "bosch/vrte/exm/StateClient.hpp"
#include "utils/EnVariables.hpp"
#include "utils/PipcChannelSTM.hpp"
#include "mocks/Mock_IStateClientNotificator.hpp"

namespace exm
{
namespace testing
{

/// @class    FGCLT_StateClient_UT
/// @brief Test fixture for tests of the StateClient class.
/// Tests the complete StateClient library. As there is a single
/// global object in the background, the component under test is not
/// destroyed and rebuilt after each test.
/// In effect, failing tests may adversely affect the following tests.
///
/// @page FGCLT_StateClient_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FGCLT_StateClient_UT
///      :id: TS_UT_FGCLT_StateClient
///      :status: accepted
///      :tests: SC_EXM_FGCLT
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
///         This test is focusing on the functionality of the StateClient class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for the FGCLT_StateClient_UT class.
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
///      .. doxygenpage:: FGCLT_StateClient_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FGCLT_StateClient_UT : public ::testing::Test
{
public:
    FGCLT_StateClient_UT() : stateClient(), notifier() {}

    virtual void SetUp() override {}

    virtual ~FGCLT_StateClient_UT() {}

    ::bosch::vrte::exm::StateClient stateClient; //!< Component Under Test
    ::testing::NiceMock<Mock_IStateClientNotificator> notifier;
};

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test of the SetState functionality**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, SetStateBasic)
{
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    utils::PipcChannelSTM channel;
    StdReturnType resultConnect = channel.Init("EXM_STM");
    EXPECT_EQ(resultConnect, StdReturnType::OK);

    ::bosch::vrte::exm::StateClientResult result = stateClient.SetState("FunctionGroups/FG1", "FunctionGroups/FG1/State1", notifier);
    EXPECT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    channel.Close();
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test of GetState functionality**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, GetStateBasic)
{
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    utils::PipcChannelSTM channel;
    StdReturnType resultConnect = channel.Init("EXM_STM");
    EXPECT_EQ(resultConnect, StdReturnType::OK);

    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = {0};
    ::bosch::vrte::exm::StateClientResult result = stateClient.GetState("FG1", fgStateBuffer, sizeof(fgStateBuffer), notifier);
    EXPECT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
    channel.Close();
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test of GetState call with timeout functionality**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, GetStateTimeout)
{
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    const uint32_t overallTimeoutMs = 1500;
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = {0};
    ::bosch::vrte::exm::StateClientResult result =
            stateClient.GetState("FG1", fgStateBuffer, sizeof(fgStateBuffer), notifier, overallTimeoutMs);
    EXPECT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Set stateclient's state to "State1", then retrieve the execution error**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, GetExecutionError)
{
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = {0};
    ::bosch::vrte::exm::StateClientResult result = stateClient.GetExecutionError("FG1", fgStateBuffer, sizeof(fgStateBuffer), notifier);
    EXPECT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Copy Construction for state client**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, CopyCtorStateClient)
{
    bosch::vrte::exm::StateClient stateClient1;
    EXPECT_NO_FATAL_FAILURE(bosch::vrte::exm::StateClient stateClient2(stateClient1));
}

/// @page FGCLT_StateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Basic test of SetState function**
///
/// @endverbatim
/// @}
TEST_F(FGCLT_StateClient_UT, SetState)
{
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    utils::PipcChannelSTM channel;
    StdReturnType resultConnect = channel.Init("EXM_STM");
    EXPECT_EQ(resultConnect, StdReturnType::OK);

    uint8_t channels = 1U;
    ::bosch::vrte::exm::StateClient::TransitionRequests containers[channels];
    containers->Push_back({"FunctionGroups/FG1", "FunctionGroups/FG1/State1"});

    ::bosch::vrte::exm::StateClientResult result = stateClient.SetState(*containers, notifier);
    EXPECT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
}

} // namespace testing
} // namespace exm
