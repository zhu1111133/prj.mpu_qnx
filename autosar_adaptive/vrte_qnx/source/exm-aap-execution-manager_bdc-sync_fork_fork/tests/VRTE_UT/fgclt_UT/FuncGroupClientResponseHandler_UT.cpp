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
/// @file      FuncGroupClientResponseHandler.cpp
/// @brief     Declaration/Definition of FuncGroupClientResponseHandler_UT
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Andreea Matis
//====================================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "utils/StdReturnType.hpp"

#include "mocks/Mock_IStateClientNotificator.hpp"

#include "function_replacement/Mutex.hpp"
#include "utils/PipcChannelSTM.hpp"
#include "pipc_sa/pimp/Socket.hpp"

#define private public
#include "fgclt/FuncGroupClientResponseHandler.hpp"
#include "fgclt/FuncGroupClientRequestHandler.hpp"
#include "fgclt/FuncGroupClient.hpp"
#include "fgclt/FuncGroupJob.hpp"
#include "utils/EnVariables.hpp"
#include "mocks/Mock_ITimeout.hpp"
#undef private

#include <pthread.h>

namespace exm
{
namespace testing
{

/// @class    FuncGroupClientResponseHandler_UT
/// @brief Fixture for unit testing of the FuncGroupClientResponseHandler class.
///
/// @page FuncGroupClientResponseHandler_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FuncGroupClientResponseHandler_UT
///      :id: TS_UT_FuncGroupClientResponseHandler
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
///         Google test with mocked interfaces for FuncGroupClientResponseHandler_UT class.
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
///      .. doxygenpage:: FuncGroupClientResponseHandler_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FuncGroupClientResponseHandler_UT : public ::testing::Test
{
public:
    FuncGroupClientResponseHandler_UT() {}

    virtual void SetUp() override {}

    void ChannelInitialization() {}

    Mock_IStateClientNotificator notif;

    // funcGroupClient.responseHandler is component under test
    FuncGroupClient funcGroupClient;

    /// @brief Wrapper Thread function which sends appropriate number of signals
    static void* routine_thread(void* arg)
    {
        FuncGroupClientResponseHandler_UT* self = static_cast<FuncGroupClientResponseHandler_UT*>(arg);

        self->routine();

        return nullptr;
    }

    /// @brief Wrapper Thread function which sends appropriate number of signals
    static void* shutdown_thread(void* arg)
    {
        FuncGroupClientResponseHandler_UT* self = static_cast<FuncGroupClientResponseHandler_UT*>(arg);

        self->shutdown();

        return nullptr;
    }

    /// @brief function which sends number of signals to reduce number of expectations
    void routine()
    {
        // this is signaler functions which signals.
        funcGroupClient.responseHandler.routine();
    }

    /// @brief function which sends number of signals to reduce number of expectations
    void shutdown()
    {
        // this is signaler functions which signals.
        funcGroupClient.responseHandler.DoShutdown();
    }
};

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for routine when QueuedMessagesOverflow is true**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientResponseHandler_UT, routine_QueuedMessagesOverflow_true)
{
    utils::PipcChannelSTM socketInController;
    socketInController.Init("EXM_STM");
    funcGroupClient.responseHandler.channel.Connect("EXM_STM");

    for (size_t i = 0; i <= exm::utils::PIPCSTM_QUEUE_SIZE; i++)
    {
        PipcMessageSTM baseMessage;
        socketInController.SendMessage(baseMessage);
    }

    funcGroupClient.responseHandler.routine();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for routine when QueuedMessagesOverflow is true**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientResponseHandler_UT, routine_QueuedMessagesOverflow_false)
{
    pthread_t thread1;
    pthread_t thread2;
    utils::PipcChannelSTM socketInController;
    socketInController.Init("EXM_STM");
    funcGroupClient.responseHandler.channel.Connect("EXM_STM");
    PipcMessageSTM baseMessage;
    socketInController.SendMessage(baseMessage);
    pthread_create(&thread1, nullptr, routine_thread, this);
    pthread_create(&thread2, nullptr, shutdown_thread, this);

    pthread_join(thread1, nullptr);
    pthread_join(thread2, nullptr);
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for routine when the cancelLoop is true**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientResponseHandler_UT, routine_cancelLoop_true)
{
    funcGroupClient.responseHandler.cancelLoop = true;

    funcGroupClient.responseHandler.routine();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for HandleResponse when ReadNextMessage fails because no new message**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientResponseHandler_UT, HandleResponse_ReadNextMessage_fails)
{
    utils::PipcChannelSTM socketInController;
    socketInController.Init("EXM_STM");
    funcGroupClient.responseHandler.channel.Connect("EXM_STM");

    funcGroupClient.responseHandler.HandleResponse();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for HandleResponse when the message is GET_STATE_RESPONSE**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientResponseHandler_UT, HandleResponse_GET_STATE_RESPONSE)
{
    utils::PipcChannelSTM socketInController;
    socketInController.Init("EXM_STM");

    uint8_t transactionId = 1U;
    PipcMessageSTM responseMsg(
            transactionId, PipcMessageSTM::MessageType::GET_STATE_RESPONSE, ::bosch::vrte::exm::StateClientResult::OK, "MachineFG", "On");

    EXPECT_EQ(socketInController.SendMessage(responseMsg), StdReturnType::OK);
    EXPECT_EQ(funcGroupClient.responseHandler.channel.Connect("EXM_STM"), StdReturnType::OK);

    funcGroupClient.responseHandler.HandleResponse();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for HandleResponse when the message is SET_STATE_RESPONSE**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientResponseHandler_UT, HandleResponse_SET_STATE_RESPONSE)
{
    utils::PipcChannelSTM socketInController;
    socketInController.Init("EXM_STM");

    uint8_t transactionId = 1U;
    PipcMessageSTM responseMsg(
            transactionId, PipcMessageSTM::MessageType::SET_STATE_RESPONSE, ::bosch::vrte::exm::StateClientResult::OK, "MachineFG", "On");

    EXPECT_EQ(socketInController.SendMessage(responseMsg), StdReturnType::OK);
    EXPECT_EQ(funcGroupClient.responseHandler.channel.Connect("EXM_STM"), StdReturnType::OK);

    funcGroupClient.responseHandler.HandleResponse();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for HandleResponse when the message is GET_EXECUTION_ERROR_RESPONSE**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientResponseHandler_UT, HandleResponse_GET_EXECUTION_ERROR_RESPONSE)
{
    utils::PipcChannelSTM socketInController;
    socketInController.Init("EXM_STM");

    uint8_t transactionId = 1U;
    PipcMessageSTM responseMsg(
            transactionId,
            PipcMessageSTM::MessageType::GET_EXECUTION_ERROR_RESPONSE,
            ::bosch::vrte::exm::StateClientResult::OK,
            "MachineFG",
            "On");

    EXPECT_EQ(socketInController.SendMessage(responseMsg), StdReturnType::OK);
    EXPECT_EQ(funcGroupClient.responseHandler.channel.Connect("EXM_STM"), StdReturnType::OK);

    funcGroupClient.responseHandler.HandleResponse();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for HandleResponse when the message is GET_STATE**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientResponseHandler_UT, HandleResponse_GET_STATE)
{
    utils::PipcChannelSTM socketInController;
    socketInController.Init("EXM_STM");

    uint8_t transactionId = 1U;
    PipcMessageSTM responseMsg(
            transactionId, PipcMessageSTM::MessageType::GET_STATE, ::bosch::vrte::exm::StateClientResult::OK, "MachineFG", "On");

    EXPECT_EQ(socketInController.SendMessage(responseMsg), StdReturnType::OK);
    EXPECT_EQ(funcGroupClient.responseHandler.channel.Connect("EXM_STM"), StdReturnType::OK);

    funcGroupClient.responseHandler.HandleResponse();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for HandleResponse when the message is GET_STATE and the return type of CheckFinishGetState is
/// StdReturnType::OK**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientResponseHandler_UT, HandleResponse_GET_STATE_RESPONSECheckFinishGetStateSucceeds)
{
    utils::PipcChannelSTM socketInController;
    socketInController.Init("EXM_STM");

    uint8_t transactionId = 0U;

    PipcMessageSTM responseMsg(
            transactionId, PipcMessageSTM::MessageType::GET_STATE_RESPONSE, ::bosch::vrte::exm::StateClientResult::OK, "MachineFG", "On");

    EXPECT_EQ(socketInController.SendMessage(responseMsg), StdReturnType::OK);
    EXPECT_EQ(funcGroupClient.responseHandler.channel.Connect("EXM_STM"), StdReturnType::OK);

    funcGroupClient.responseHandler.jobContainer[0U].pendingResponses = 0U;
    funcGroupClient.responseHandler.jobContainer[0U].jobState = FuncGroupJob::JobState::WAIT_FOR_GET_STATE;
    char respBuffer[0];
    funcGroupClient.responseHandler.jobContainer[0U].getStateResponseBuffer = respBuffer;

    Mock_ITimeout timeout;
    funcGroupClient.responseHandler.jobContainer[0].ipcTimeout = &timeout;
    funcGroupClient.responseHandler.jobContainer[0].caller = &notif;

    EXPECT_CALL(timeout, Cancel());
    EXPECT_CALL(notif, GetStateFinished(::testing::_, ::testing::_, ::testing::_));

    funcGroupClient.responseHandler.HandleResponse();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for HandleResponse when the message is SET_STATE**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientResponseHandler_UT, HandleResponse_SET_STATE)
{
    utils::PipcChannelSTM socketInController;
    socketInController.Init("EXM_STM");

    uint8_t transactionId = 1U;
    PipcMessageSTM responseMsg(
            transactionId, PipcMessageSTM::MessageType::SET_STATE, ::bosch::vrte::exm::StateClientResult::OK, "MachineFG", "On");

    EXPECT_EQ(socketInController.SendMessage(responseMsg), StdReturnType::OK);
    EXPECT_EQ(funcGroupClient.responseHandler.channel.Connect("EXM_STM"), StdReturnType::OK);

    funcGroupClient.responseHandler.HandleResponse();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for HandleResponse when the message is SET_STATE and the return type of CheckFinishSetState is
/// StdReturnType::OK**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientResponseHandler_UT, HandleResponse_SET_STATE_RESPONSECheckFinishSetStateSucceeds)
{
    utils::PipcChannelSTM socketInController;
    socketInController.Init("EXM_STM");

    uint8_t transactionId = 0U;
    PipcMessageSTM responseMsg(
            transactionId, PipcMessageSTM::MessageType::SET_STATE_RESPONSE, ::bosch::vrte::exm::StateClientResult::OK, "MachineFG", "On");

    EXPECT_EQ(socketInController.SendMessage(responseMsg), StdReturnType::OK);
    EXPECT_EQ(funcGroupClient.responseHandler.channel.Connect("EXM_STM"), StdReturnType::OK);

    funcGroupClient.responseHandler.jobContainer[0U].pendingResponses = 0U;
    funcGroupClient.responseHandler.jobContainer[0U].jobState = FuncGroupJob::JobState::WAIT_FOR_SET_STATE;

    funcGroupClient.responseHandler.HandleResponse();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for HandleResponse when the message is GET_EXECUTION_ERROR**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientResponseHandler_UT, HandleResponse_GET_EXECUTION_ERROR)
{
    utils::PipcChannelSTM socketInController;
    socketInController.Init("EXM_STM");

    uint8_t transactionId = 1U;
    PipcMessageSTM responseMsg(
            transactionId, PipcMessageSTM::MessageType::GET_EXECUTION_ERROR, ::bosch::vrte::exm::StateClientResult::OK, "MachineFG", "On");

    EXPECT_EQ(socketInController.SendMessage(responseMsg), StdReturnType::OK);
    EXPECT_EQ(funcGroupClient.responseHandler.channel.Connect("EXM_STM"), StdReturnType::OK);

    funcGroupClient.responseHandler.HandleResponse();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for HandleResponse when the message is GET_EXECUTION_ERROR_RESPONSE and the return type of
/// CheckFinishGetExecutionError is StdReturnType::OK**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientResponseHandler_UT, HandleResponse_GET_EXECUTION_ERROR_RESPONSE_CheckFinishGetExecutionErrorSucceeds)
{
    utils::PipcChannelSTM socketInController;
    socketInController.Init("EXM_STM");

    uint8_t transactionId = 0U;
    PipcMessageSTM responseMsg(
            transactionId,
            PipcMessageSTM::MessageType::GET_EXECUTION_ERROR_RESPONSE,
            ::bosch::vrte::exm::StateClientResult::OK,
            "MachineFG",
            "On");

    EXPECT_EQ(socketInController.SendMessage(responseMsg), StdReturnType::OK);
    EXPECT_EQ(funcGroupClient.responseHandler.channel.Connect("EXM_STM"), StdReturnType::OK);

    funcGroupClient.responseHandler.jobContainer[0U].pendingResponses = 0U;
    funcGroupClient.responseHandler.jobContainer[0U].jobState = FuncGroupJob::JobState::WAIT_FOR_GET_EXECUTION_ERROR;

    Mock_ITimeout timeout;
    funcGroupClient.responseHandler.jobContainer[0].ipcTimeout = &timeout;
    funcGroupClient.responseHandler.jobContainer[0].caller = &notif;

    EXPECT_CALL(timeout, Cancel());
    EXPECT_CALL(notif, GetExecutionErrorFinished(::testing::_, ::testing::_, ::testing::_));

    funcGroupClient.responseHandler.HandleResponse();
}

/// @page FuncGroupController_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for HandleResponse when the message is INVALID**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupClientResponseHandler_UT, HandleResponse_INVALID)
{
    utils::PipcChannelSTM socketInController;
    socketInController.Init("EXM_STM");

    uint8_t transactionId = 1U;
    PipcMessageSTM responseMsg(
            transactionId, PipcMessageSTM::MessageType::INVALID, ::bosch::vrte::exm::StateClientResult::OK, "MachineFG", "On");

    EXPECT_EQ(socketInController.SendMessage(responseMsg), StdReturnType::OK);
    EXPECT_EQ(funcGroupClient.responseHandler.channel.Connect("EXM_STM"), StdReturnType::OK);

    funcGroupClient.responseHandler.HandleResponse();
}

} // namespace testing
} // namespace exm
