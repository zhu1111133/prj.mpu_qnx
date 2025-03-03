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
/// @file      FuncGroupClientRequestHandler_UT.cpp
/// @brief     Unit tests for the FuncGroupClientRequestHandler class
/// @author    Denis Gurita
//====================================================================================


#include "gtest/gtest.h"
#include "TestMacros.hpp"

#include "mocks/Mock_IStateClientNotificator.hpp"
#include "mocks/Mock_ITimeoutServer.hpp"

#include "function_replacement/Mutex.hpp"
#include "utils/PipcChannelSTM.hpp"

#define private public
#include "fgclt/FuncGroupClientRequestHandler.hpp"
#undef private

namespace exm
{
namespace testing
{

/// @class    FuncGroupClientRequestHandler_UT
/// @brief Fixture for unit testing of the FuncGroupClientRequestHandler class.
///
/// @page FuncGroupClientRequestHandler_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FuncGroupClientRequestHandler_UT
///      :id: TS_UT_FuncGroupClientRequestHandler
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
///         This unit test case is to verify the function group client request handling.
///
///      **Test Design**
///
///         Google test with mocked interfaces for FuncGroupClientRequestHandler_UT class.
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
///      .. doxygenpage:: FuncGroupClientRequestHandler_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FuncGroupClientRequestHandler_UT : public ::testing::Test
{
public:
    FuncGroupClientRequestHandler_UT() : jobContainer(), channel(), funcGroupReqHandler(channel, jobContainer) {}

    virtual void SetUp() override
    {
        StdReturnType result = StdReturnType::OK;
        for (uint32_t count = 0; count < fgclt::config::maxNrOfParallelJobs; count++)
        {
            result = jobContainer[count].InitJob(timeoutServer, channel);
            ASSERT_EQ(result, StdReturnType::OK);
        }
    }

    virtual void TearDown() override {}

    FuncGroupJob jobContainer[fgclt::config::maxNrOfParallelJobs];
    utils::PipcChannelSTM channel;
    FuncGroupClientRequestHandler funcGroupReqHandler; // Unit under test
    Mock_IStateClientNotificator notif;
    Fake_ITimeoutServer timeoutServer; //!< Timeout server mock.
};

/// @page FuncGroupClientRequestHandler_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupClientRequestHandler: SetState with invalid parameters**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientRequestHandler_UT, SetStateInvalidParams)
{
    ::bosch::vrte::exm::FuncGroupTransition nullTransition;
    ::bosch::vrte::exm::StateClient::TransitionRequests nullRequest;
    ASSERT_TRUE(nullRequest.Push_back(nullTransition));
    ::bosch::vrte::exm::StateClientResult result = funcGroupReqHandler.SetState(nullRequest, notif);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS);
}

/// @page FuncGroupClientRequestHandler_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupClientRequestHandler: SetState with failing mutex lock**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientRequestHandler_UT, SetStateMutexFails)
{
    FailLockingIn(1);
    ::bosch::vrte::exm::FuncGroupTransition singleTransition("DummyGroup", "DummyState");
    ::bosch::vrte::exm::StateClient::TransitionRequests singleRequest;
    ASSERT_TRUE(singleRequest.Push_back(singleTransition));
    ::bosch::vrte::exm::StateClientResult result = funcGroupReqHandler.SetState(singleRequest, notif);
    ASSERT_NE(result, ::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FuncGroupClientRequestHandler_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupClientRequestHandler: SetState with failure to send PIPC message**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientRequestHandler_UT, SetStateSendMessageFailure)
{
    ASSERT_EQ(funcGroupReqHandler.channel.Init("EXM_STM"), StdReturnType::OK);
    ::bosch::vrte::exm::FuncGroupTransition singleTransition("DummyGroup", "DummyState");
    ::bosch::vrte::exm::StateClient::TransitionRequests singleRequest;
    ASSERT_TRUE(singleRequest.Push_back(singleTransition));
    for (size_t i = 0; i < exm::utils::PIPCSTM_QUEUE_SIZE; i++)
    {
        PipcMessageSTM emptyMessage;
        funcGroupReqHandler.channel.SendMessage(emptyMessage);
    }
    ::bosch::vrte::exm::StateClientResult result = funcGroupReqHandler.SetState(singleRequest, notif);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::CHANNEL_ERROR);
}

/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupClientRequestHandler: SetState with failing to find free job**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientRequestHandler_UT, SetStateNoFreeJobFound)
{
    ASSERT_EQ(funcGroupReqHandler.channel.Init("EXM_STM"), StdReturnType::OK);
    ::bosch::vrte::exm::FuncGroupTransition singleTransition("DummyGroup", "DummyState");
    ::bosch::vrte::exm::StateClient::TransitionRequests singleRequest;
    ASSERT_TRUE(singleRequest.Push_back(singleTransition));
    for (uint8_t i = 0; i < fgclt::config::maxNrOfParallelJobs; i++)
    {
        funcGroupReqHandler.jobContainer[i].jobState = FuncGroupJob::JobState::NOT_INITIALIZED;
    }
    ::bosch::vrte::exm::StateClientResult result = funcGroupReqHandler.SetState(singleRequest, notif);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::INSUFFICIENT_RESOURCES);
}

/// @page FuncGroupClientRequestHandler_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupClientRequestHandler: Successful call to SetState**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientRequestHandler_UT, SetStateSuccess)
{
    ASSERT_EQ(funcGroupReqHandler.channel.Init("EXM_STM"), StdReturnType::OK);
    ::bosch::vrte::exm::FuncGroupTransition singleTransition("DummyGroup", "DummyState");
    ::bosch::vrte::exm::StateClient::TransitionRequests singleRequest;
    ASSERT_TRUE(singleRequest.Push_back(singleTransition));
    ::bosch::vrte::exm::StateClientResult result = funcGroupReqHandler.SetState(singleRequest, notif);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FuncGroupClientRequestHandler_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupClientRequestHandler: GetState with failing mutex lock**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientRequestHandler_UT, GetStateMutexFails)
{
    FailLockingIn(1);
    ::bosch::vrte::exm::StateClientResult result =
            funcGroupReqHandler.GetState("DummyGroup", const_cast<char*>("DummyState"), 20U, notif, false);
    ASSERT_NE(result, ::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FuncGroupClientRequestHandler_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupClientRequestHandler: GetState with invalid arguments**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientRequestHandler_UT, GetStateInvalidArguments)
{
    ::bosch::vrte::exm::StateClientResult result = funcGroupReqHandler.GetState(nullptr, nullptr, 0, notif, false);
    ASSERT_NE(result, ::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FuncGroupClientRequestHandler_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupClientRequestHandler: GetState with with failure to send PIPC message**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientRequestHandler_UT, GetStateMessageSendFailure)
{
    ASSERT_EQ(funcGroupReqHandler.channel.Init("EXM_STM"), StdReturnType::OK);
    for (size_t i = 0; i < exm::utils::PIPCSTM_QUEUE_SIZE; i++)
    {
        PipcMessageSTM emptyMessage;
        funcGroupReqHandler.channel.SendMessage(emptyMessage);
    }
    ::bosch::vrte::exm::StateClientResult result =
            funcGroupReqHandler.GetState("DummyGroup", const_cast<char*>("DummyState"), 20U, notif, false);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::CHANNEL_ERROR);
}

/// @page FuncGroupClientRequestHandler_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupClientRequestHandler: GetState with failing to find free job**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientRequestHandler_UT, GetStateNoFreeJobFound)
{
    for (uint8_t i = 0; i < fgclt::config::maxNrOfParallelJobs; i++)
    {
        funcGroupReqHandler.jobContainer[i].jobState = FuncGroupJob::JobState::NOT_INITIALIZED;
    }
    ::bosch::vrte::exm::StateClientResult result =
            funcGroupReqHandler.GetState("DummyGroup", const_cast<char*>("DummyState"), 20U, notif, false);
    ASSERT_NE(result, ::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FuncGroupClientRequestHandler_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupClientRequestHandler: GetState with with failure to send PIPC message**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientRequestHandler_UT, GetStateSuccess)
{
    ASSERT_EQ(funcGroupReqHandler.channel.Init("EXM_STM"), StdReturnType::OK);
    ::bosch::vrte::exm::StateClientResult result =
            funcGroupReqHandler.GetState("DummyGroup", const_cast<char*>("DummyState"), 20U, notif, false);
    ASSERT_EQ(result, ::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FuncGroupClientRequestHandler_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupClientRequestHandler: SetState with invalid arguments**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientRequestHandler_UT, SetStateInvalidArguments)
{
    ::bosch::vrte::exm::StateClientResult result = funcGroupReqHandler.SetState(nullptr, nullptr, notif);
    ASSERT_NE(result, ::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FuncGroupClientRequestHandler_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupClientRequestHandler: GetExecutionError with invalid parameter**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientRequestHandler_UT, GetExecutionErrorInvalidParam)
{
    ASSERT_EQ(
            ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
            funcGroupReqHandler.GetExecutionError(nullptr, const_cast<char*>(""), 0, notif));
    ASSERT_EQ(
            ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
            funcGroupReqHandler.GetExecutionError(const_cast<char*>(""), nullptr, 0, notif));
    ASSERT_EQ(
            ::bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS,
            funcGroupReqHandler.GetExecutionError(const_cast<char*>(""), const_cast<char*>(""), 0, notif));
}

/// @page FuncGroupClientRequestHandler_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupClientRequestHandler: GetExecutionError with failure to send PIPC message**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientRequestHandler_UT, GetExecutionErrorMessageSendFailure)
{
    ASSERT_EQ(funcGroupReqHandler.channel.Init("EXM_STM"), StdReturnType::OK);
    for (size_t i = 0; i < exm::utils::PIPCSTM_QUEUE_SIZE; i++)
    {
        PipcMessageSTM emptyMessage;
        funcGroupReqHandler.channel.SendMessage(emptyMessage);
    }
    ASSERT_EQ(
            ::bosch::vrte::exm::StateClientResult::CHANNEL_ERROR,
            funcGroupReqHandler.GetExecutionError(const_cast<char*>("DummyFGroup"), const_cast<char*>("DummyProc"), 10, notif));
}

/// @page FuncGroupClientRequestHandler_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupClientRequestHandler: GetExecutionError with failing to find free job**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientRequestHandler_UT, GetExecutionErrorNoFreeJobFound)
{
    ASSERT_EQ(funcGroupReqHandler.channel.Init("EXM_STM"), StdReturnType::OK);
    for (uint8_t i = 0; i < fgclt::config::maxNrOfParallelJobs; i++)
    {
        funcGroupReqHandler.jobContainer[i].jobState = FuncGroupJob::JobState::NOT_INITIALIZED;
    }
    ASSERT_EQ(
            ::bosch::vrte::exm::StateClientResult::FAILED,
            funcGroupReqHandler.GetExecutionError(const_cast<char*>("DummyFGroup"), const_cast<char*>("DummyProc"), 10, notif));
}

/// @page FuncGroupClientRequestHandler_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: T_FuncGroupClientRequestHandler: GetExecutionError with failing FuncGroupJob::PrepareGetState mutex lock**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientRequestHandler_UT, GetExecutionErrorSuccess)
{
    ASSERT_EQ(funcGroupReqHandler.channel.Init("EXM_STM"), StdReturnType::OK);
    ASSERT_EQ(
            ::bosch::vrte::exm::StateClientResult::OK,
            funcGroupReqHandler.GetExecutionError(const_cast<char*>("DummyFGroup"), const_cast<char*>("DummyProc"), 10, notif));
}

} // namespace testing
} // namespace exm
