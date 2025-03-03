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
/// @file      FuncGroupClient_UT.cpp
/// @brief     Unit tests for the FuncGroupClient class
/// @author    Denis Gurita
//====================================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#include "function_replacement/Mutex.hpp"
#include "function_replacement/Thread.hpp"
#include "mocks/Mock_IStateClientNotificator.hpp"
#include "utils/EnVariables.hpp"

#define private public
#include "fgclt/FuncGroupClient.hpp"
#undef private

namespace exm
{
namespace testing
{

/// @class    FuncGroupClient_UT
/// @brief Fixture for unit testing of the FuncGroupClient_UT class.
///
/// @page FuncGroupClient_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FuncGroupClient_UT
///      :id: TS_UT_FuncGroupClient
///      :status: accepted
///      :tests: SC_EXM_FGCLT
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
///         This unit test case is to verify the function group client initialization.
///
///      **Test Design**
///
///         Google test with mocked interfaces for FuncGroupClient_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: FuncGroupClient_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FuncGroupClient_UT : public ::testing::Test
{
public:
    FuncGroupClient_UT() : funcGroupClient() {}

    virtual void SetUp() override 
    {
        pipcChannel.Init("EXM_STM");
    }

    virtual void TearDown() override
    {
        pipcChannel.Close();
    }

    FuncGroupClient funcGroupClient; // Unit under test
    Mock_IStateClientNotificator notif;
    exm::utils::PipcChannelSTM pipcChannel;
};

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: DoInit with failing timeout server start**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, DoInitTimeoutServerFails)
{
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    FailThreadCreateIn(1);
    EXPECT_ERR(funcGroupClient.DoInit());
}

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: DoInit with failing readthread creation**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, DoInitReadThreadFails)
{
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    FailThreadCreateIn(2);
    EXPECT_ERR(funcGroupClient.DoInit());
}

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: DoInit with failing timeout server cancel**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, DoInitCancelTimeOutServerFails)
{
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    FailLockingIn(1);
    EXPECT_ERR(funcGroupClient.DoInit());
}

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: DoInit with failing InitializeJobs**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, DoInitInitializeJobsFails)
{
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    FailLockingIn(1);
    EXPECT_ERR(funcGroupClient.DoInit());
}

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: DoInit with failing CheckReportingProcess**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, DoInitCheckReportingFails)
{
    unsetenv(utils::EXE_CLIENT_ENV_VAR);
    FailThreadJoinIn(1);
    EXPECT_ERR(funcGroupClient.DoInit());
}

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: CheckAndDoInit with failing mutex**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, CheckAndDoInitMutexFails)
{
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    FailLockingIn(1);
    EXPECT_ERR(funcGroupClient.CheckAndDoInit());
}

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: GetExecutionError with invalid parameters**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, GetExecutionErrorInvalidParam)
{
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    EXPECT_EQ(
            ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
            funcGroupClient.GetExecutionError("", const_cast<char*>(""), 0, notif));
}

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: GetExecutionError with valid parameter**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, GetExecutionErrorValidParam)
{
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    char buffer[10];
    ::bosch::vrte::exm::StateClientResult result = funcGroupClient.GetExecutionError(const_cast<char*>(""), buffer, sizeof(buffer), notif);

    EXPECT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: GetExecutionError with failed read thread create**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, GetExecutionErrorFailed)
{
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    char buffer[10];
    FailThreadCreateIn(1);

    ::bosch::vrte::exm::StateClientResult result = funcGroupClient.GetExecutionError(const_cast<char*>(""), buffer, sizeof(buffer), notif);

    EXPECT_EQ(result, ::bosch::vrte::exm::StateClientResult::FAILED);
}

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: GetExecutionError with channel error**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, GetExecutionErrorChannelError)
{
    char buffer[10];
    pipcChannel.Close();

    ::bosch::vrte::exm::StateClientResult result = funcGroupClient.GetExecutionError(const_cast<char*>(""), buffer, sizeof(buffer), notif);

    EXPECT_EQ(result, ::bosch::vrte::exm::StateClientResult::CHANNEL_ERROR);
}

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: SetState with invalid channel**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, SetStateInvalidChannel)
{
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    bosch::vrte::exm::StateClient::TransitionRequests container;
    EXPECT_OK(container.try_emplace_back("MachineFG", "Running"));
    EXPECT_OK(container.try_emplace_back("CruiseControl", "Highway"));
    EXPECT_OK(container.try_emplace_back("Diagnostics", "Idle"));
    pipcChannel.Close();

    ::bosch::vrte::exm::StateClientResult result = funcGroupClient.SetState(container, notif);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::CHANNEL_ERROR);
}

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: SetState with invalid channel**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, SetStateBasicInvalidChannel)
{
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);
    pipcChannel.Close();

    ::bosch::vrte::exm::StateClientResult result = funcGroupClient.SetState("FG1", "State1", notif);
    EXPECT_EQ(result, ::bosch::vrte::exm::StateClientResult::CHANNEL_ERROR);
}

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: SetState positive scenario**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, SetStateBasicOk)
{
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);
    funcGroupClient.requestHandler.channel.Connect("EXM_STM");

    ::bosch::vrte::exm::StateClientResult result = funcGroupClient.SetState("FG1", "State1", notif);
    EXPECT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: SetState with failing read thread create**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, SetStateFailed)
{
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);
    FailThreadCreateIn(1);

    bosch::vrte::exm::StateClient::TransitionRequests container;
    EXPECT_OK(container.try_emplace_back("MachineFG", "Running"));
    EXPECT_OK(container.try_emplace_back("CruiseControl", "Highway"));
    EXPECT_OK(container.try_emplace_back("Diagnostics", "Idle"));

    ::bosch::vrte::exm::StateClientResult result = funcGroupClient.SetState(container, notif);
    EXPECT_EQ(result, ::bosch::vrte::exm::StateClientResult::FAILED);
}

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: SetState with failing read thread create**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, SetStateBasicFailed)
{
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);
    FailThreadCreateIn(1);

    ::bosch::vrte::exm::StateClientResult result = funcGroupClient.SetState("FG1", "State1", notif);
    EXPECT_EQ(result, ::bosch::vrte::exm::StateClientResult::FAILED);
}

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: SetState with valid parameters**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, SetStatebulkValidParams)
{
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    bosch::vrte::exm::StateClient::TransitionRequests container;
    EXPECT_OK(container.try_emplace_back("MachineFG", "Running"));
    EXPECT_OK(container.try_emplace_back("CruiseControl", "Highway"));
    EXPECT_OK(container.try_emplace_back("Diagnostics", "Idle"));

    EXPECT_EQ(::bosch::vrte::exm::StateClientResult::OK, funcGroupClient.SetState(container, notif));
}

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: GetStateTimeout with valid parameters**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, GetStateTimeoutValidParams)
{
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = {0};

    EXPECT_EQ(::bosch::vrte::exm::StateClientResult::OK, funcGroupClient.GetState("FG1", fgStateBuffer, sizeof(fgStateBuffer), notif, 1));
    EXPECT_EQ(::bosch::vrte::exm::StateClientResult::OK, funcGroupClient.GetState("FG1", fgStateBuffer, sizeof(fgStateBuffer), notif, 1));
}

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: GetStateTimeout with failed read thread create**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, GetStateTimeoutFailed)
{
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = {0};

    FailThreadCreateIn(1);

    EXPECT_EQ(
            ::bosch::vrte::exm::StateClientResult::FAILED, funcGroupClient.GetState("FG1", fgStateBuffer, sizeof(fgStateBuffer), notif, 1));
}

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: GetStateTimeout with channel error**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, GetStateTimeoutChannelError)
{
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = {0};
    pipcChannel.Close();

    EXPECT_EQ(
            ::bosch::vrte::exm::StateClientResult::CHANNEL_ERROR,
            funcGroupClient.GetState("FG1", fgStateBuffer, sizeof(fgStateBuffer), notif, 1));
}

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: GetState with failed read thread create**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, GetStateFailed)
{
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = {0};

    FailThreadCreateIn(1);

    EXPECT_EQ(::bosch::vrte::exm::StateClientResult::FAILED, funcGroupClient.GetState("FG1", fgStateBuffer, sizeof(fgStateBuffer), notif));
}

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: GetState with channel error**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, GetStateChannelError)
{
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = {0};
    pipcChannel.Close();

    EXPECT_EQ(
            ::bosch::vrte::exm::StateClientResult::CHANNEL_ERROR,
            funcGroupClient.GetState("FG1", fgStateBuffer, sizeof(fgStateBuffer), notif));
}

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: GetState positive scenario**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, GetStateOk)
{
    char fgStateBuffer[utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = {0};

    EXPECT_EQ(
            ::bosch::vrte::exm::StateClientResult::OK,
            funcGroupClient.GetState("FG1", fgStateBuffer, sizeof(fgStateBuffer), notif));
}

/// @page FuncGroupClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupClient: FuncGroupClient destructor with failed thread join**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClient_UT, FuncGroupClientDestructor)
{
    // Join will fail because thread has not been created
    {
        FuncGroupClient innerFuncGroupClient;
        innerFuncGroupClient.responseHandler.channel.Connect("EXM_STM");
        innerFuncGroupClient.isInitialized = true;
    }
}

} // namespace testing
} // namespace exm
