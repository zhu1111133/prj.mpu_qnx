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
/// @file      StateClientR2111_UT.cpp
/// @brief     Unit tests for the StateClient class
/// @author    Jin Imamura
//====================================================================================

#include "FileSync.hpp"
#include "TestLogger.hpp"
#include "test_support.hpp"
#include "gtest/gtest.h"
#include <unistd.h>
#include "utils/PipcChannelSTM.hpp"
#include "utils/EnVariables.hpp"
#include "ara_exec_state_client/CallbackStateClient.hpp"
#include "ara_exec_state_client/StateClientImpl.hpp"
#include "ara_exec_state_client/StateClientNotificator.hpp"
#include "pipc_sa/pimp/Socket.hpp"
#include "exm/psc/common.hpp"
#include "bosch/vrte/exm/Thread.hpp"
#include "function_replacement/Thread.hpp"
#include "pipc_sa/shmem/MappedPtr.hpp"
#include "utils/MachineFGData.hpp"
#include "utils/PmrTypes.hpp"
#include "ara_exec_state_client/MemoryPool.hpp"

namespace exm
{

namespace testing
{
/// @brief   Fixture for State Client R2111 unit test

/// @page StateClientR2111_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: StateClientR2111_UT
///      :id: TS_UT_StateClientR2111
///      :status: accepted
///      :tests: SC_EXM_STATE_CLIENT
///      :tags:
///         test_equi_class,
///         test_boundary,
///         test_fault_inj
///
///      **Test Environment**
///         The script `ut_setup.py` is used to build the unit tests for Linux and QNX. The same script then copies the built artifacts on a
///         QEMU machine, and calls the script `ut_run.py` to handle the test execution. The build artifacts are the test executables and
///         various dynamic and static libraries. The target image for the Unit tests downloads the required libraries from conan packages.
///
///      **Test Preparation**
///         The Unit Tests are run via the `ut_run.py` script. Once the tests are built, they are copied over to the QEMU machine.
///         Each test is run sequentially due to various system calls which may affect the results if run parallelly. The test script opens
///         a SSH connection to the QEMU machine and runs the test executable. The script collects both the manner in which the test
///         finishes and its output for creating the test reports which will be available as artifacts and also for generating the
///         documentation.
///
///      **Test Scope**
///
///         This unit test case is intended to verify functionality related to the StateClientR2111_UT class and StateClientR2111.cpp.
///
///      **Test Design**
///
///         Google test for StateClientR2111_UT class.
///         Since Socket is created from the StateClientSetState test case, do not add test cases that do not use Socket to subsequent
///         tests.
///
///         The following parameter have been boundary-tested:
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                            | TestCase                                                        |
///         +=====================+==============+==================================+=================================================================+
///         | timeout             | Valid        | [0 <= UINT32_MAX]                | | -1: `WaitForNewData_BoundaryCheckMIN`_                        |
///         |                     |              |                                  | | 0: `WaitForNewData_CheckforZero`_                             |
///         |                     |              |                                  | | UINT32_MAX: `WaitForNewData_BoundaryCheckMAX`_                |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: StateClientR2111_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    StateClientR2111_UT
class StateClientR2111_UT : public ::testing::Test
{
public:
    /*! \brief  Sets up the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::SetUpTestCase() before running the first
     * test in test case Foo.  Hence a sub-class can define its own
     * SetUpTestCase() method to shadow the one defined in the super class
     */
    static void SetUpTestCase()
    {
        ara::exec::InitAraExecStateClientMemoryPool();
    }

    /*! \brief Tears down the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::TearDownTestCase() after running the last
     * test in test case Foo.  Hence a sub-class can define its own
     * TearDownTestCase() method to shadow the one defined in the super class
     */
    static void TearDownTestCase()
    {
        ara::exec::DeInitAraExecStateClientMemoryPool();
    }

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp() {}

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown() {}
};

class StdoutCapture{
public:
    void startCapture() {
        old_buf = std::cerr.rdbuf();
        std::cerr.rdbuf(capture_buf.rdbuf());
    }

    std::string stopCapture() {
        std::cerr.rdbuf(old_buf);
        return  capture_buf.str();
    }

private:
    std::stringstream capture_buf;
    std::streambuf* old_buf = nullptr;
};
StdoutCapture capture;

utils::PipcChannelSTM socket_EXM{};
pipc_sa::pimp::Socket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true> socket_FGM{};
static constexpr const uint32_t DEFAULT_READ_WAIT_MS = 200;

void callback(const ara::exec::ExecutionErrorEvent& event)
{
    ASSERT_EQ(event.executionError, 1);
    ASSERT_EQ(event.functionGroup.GetFunctionGroupNamePath(), "MachineFG");
}

void GetExecutionErrorFailureResponseThread()
{
    // GetExecutionError() Execution
    ara::exec::FunctionGroup defaultFG = std::move(ara::exec::FunctionGroup::Create("DefaultFG")).Value();
    std::function<void(const ara::exec::ExecutionErrorEvent&)> StateCallback = callback;
    ara::exec::StateClient state_client(StateCallback);
    auto result = state_client.GetExecutionError(defaultFG);
    ASSERT_EQ(result, ara::core::Result<ara::exec::ExecutionErrorEvent>::FromError(ara::exec::ExecErrc::kFailed).Error());
}

void GetExecutionErrorSuccessResponseThread()
{
    // GetExecutionError() Execution
    ara::exec::FunctionGroup defaultFG = std::move(ara::exec::FunctionGroup::Create("DefaultFG")).Value();
    std::function<void(const ara::exec::ExecutionErrorEvent&)> StateCallback = callback;
    ara::exec::StateClient state_client(StateCallback);
    auto result = state_client.GetExecutionError(defaultFG);
    ASSERT_TRUE(result.HasValue());

    ara::exec::ExecutionErrorEvent result_check{result.Value().executionError, std::move(defaultFG)};

    ASSERT_EQ(result_check.executionError, 1);
    ASSERT_EQ(result_check.functionGroup.GetFunctionGroupNamePath(), "DefaultFG");
}

/// @page StateClientR2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for createThread() Failure**
///
/// @endverbatim
/// @}
TEST_F(StateClientR2111_UT, CreateThreadFaiule)
{
    FailThreadCreateIn(1);

    ara::exec::StateClientImpl::NotificatorAllocator Allocator;
    bosch::vrte::exm::StateClient vrteStateClientThread;
    ara::exec::StateClientImpl stateClientThread(Allocator, vrteStateClientThread);

    auto result = stateClientThread.createThread();
    ASSERT_EQ(result, StdReturnType::GENERAL_ERROR);
}

/// @page StateClientR2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for SetState() Request Send Failure**
///
/// @endverbatim
/// @}
TEST_F(StateClientR2111_UT, SetStateFailure)
{
    // DefaultFG State Create
    ara::exec::FunctionGroup defaultFG = std::move(ara::exec::FunctionGroup::Create("DefaultFG")).Value();
    ara::exec::FunctionGroupState onState = std::move(ara::exec::FunctionGroupState::Create(defaultFG, "On")).Value();
    std::function<void(const ara::exec::ExecutionErrorEvent&)> StateCallback = callback;
    ara::exec::StateClient state_client(StateCallback);
    auto future = state_client.SetState(onState);

    ASSERT_TRUE(future.valid());
    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());
}

/// @page StateClientR2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetInitialMachineStateTransitionResult() Request Send Failure**
///
/// @endverbatim
/// @}
TEST_F(StateClientR2111_UT, GetInitialMachineStateTransitionResultFailure)
{
    pipc_sa::shmem::MappedPtr<exm::MachineFgData> machineFgDataMap;
    machineFgDataMap.init(pipc_sa::utils::StringView(utils::MACHINE_FG_DATA_NAME));
    machineFgDataMap.create(0600U);

    // GetInitialMachineStateTransitionResult() Execution
    std::function<void(const ara::exec::ExecutionErrorEvent&)> StateCallback = callback;
    ara::exec::StateClient state_client(StateCallback);
    auto future = state_client.GetInitialMachineStateTransitionResult();

    ASSERT_TRUE(future.valid());
    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());
}

/// @page StateClientR2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetExecutionError() Request Send Failure**
///
/// @endverbatim
/// @}
TEST_F(StateClientR2111_UT, GetExecutionErrorConnectFailure)
{
    // GetExecutionError() Execution
    ara::exec::FunctionGroup defaultFG = std::move(ara::exec::FunctionGroup::Create("DefaultFG")).Value();
    std::function<void(const ara::exec::ExecutionErrorEvent&)> StateCallback = callback;
    ara::exec::StateClient state_client(StateCallback);
    auto result = state_client.GetExecutionError(defaultFG);

    ASSERT_EQ(result, ara::core::Result<ara::exec::ExecutionErrorEvent>::FromError(ara::exec::ExecErrc::kCommunicationError).Error());
}

/// @page StateClientR2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetExecutionError() Request Send Failure**
///
/// @endverbatim
/// @}
TEST_F(StateClientR2111_UT, GetExecutionErrorCreateThreadFailure)
{
    FailThreadCreateIn(2);

    // GetExecutionError() Execution
    ara::exec::FunctionGroup defaultFG = std::move(ara::exec::FunctionGroup::Create("DefaultFG")).Value();
    std::function<void(const ara::exec::ExecutionErrorEvent&)> StateCallback = callback;
    ara::exec::StateClient state_client(StateCallback);
    auto result = state_client.GetExecutionError(defaultFG);

    ASSERT_EQ(result, ara::core::Result<ara::exec::ExecutionErrorEvent>::FromError(ara::exec::ExecErrc::kFailed).Error());
}

/// @page StateClientR2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests where SetState() succeeds**
/// @endverbatim
/// @}
TEST_F(StateClientR2111_UT, StateClientSetState)
{
    // Set Environment Variables
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);

    socket_EXM.Init("EXM_STM");

    // DefaultFG State Create
    ara::exec::FunctionGroup defaultFG = std::move(ara::exec::FunctionGroup::Create("DefaultFG")).Value();
    ara::exec::FunctionGroupState onState = std::move(ara::exec::FunctionGroupState::Create(defaultFG, "On")).Value();
    std::function<void(const ara::exec::ExecutionErrorEvent&)> StateCallback = callback;
    ara::exec::StateClient state_client(StateCallback);
    auto future = state_client.SetState(onState);
    ASSERT_TRUE(future.valid());

    // Request Data Get
    PipcMessageSTM request;
    StdReturnType result_Message = socket_EXM.ReadNextMessage(request);
    ASSERT_EQ(result_Message, StdReturnType::OK);

    // Response Data Create
    PipcMessageSTM response(
            request.transactionId,
            PipcMessageSTM::MessageType::SET_STATE_RESPONSE,
            ::bosch::vrte::exm::StateClientResult::OK,
            request.funcGroupName,
            request.funcGroupStateName);

    // Response Data Send
    StdReturnType result_Send = socket_EXM.SendMessage(response);
    ASSERT_EQ(result_Send, StdReturnType::OK);

    // Response Data wait
    future.wait();
    auto result = future.GetResult();
    ASSERT_TRUE(result.HasValue());
}

/// @page StateClientR2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests where GetInitialMachineStateTransitionResult() succeeds**
///
/// @endverbatim
/// @}
TEST_F(StateClientR2111_UT, StateClientGetInitialMachineStateTransitionResult)
{
    pipc_sa::shmem::MappedPtr<exm::MachineFgData> machineFgDataMap{pipc_sa::utils::StringView(utils::MACHINE_FG_DATA_NAME)};
    machineFgDataMap.create(0600U);

    // GetInitialMachineStateTransitionResult() Execution
    std::function<void(const ara::exec::ExecutionErrorEvent&)> StateCallback = callback;
    ara::exec::StateClient state_client(StateCallback);
    auto future = state_client.GetInitialMachineStateTransitionResult();
    ASSERT_TRUE(future.valid());

    // Request Data Get
    PipcMessageSTM request;
    StdReturnType result_Message = socket_EXM.ReadNextMessage(request);
    ASSERT_EQ(result_Message, StdReturnType::OK);

    // Response Data Create
    PipcMessageSTM response(
            request.transactionId,
            PipcMessageSTM::MessageType::GET_STATE_RESPONSE,
            ::bosch::vrte::exm::StateClientResult::OK,
            request.funcGroupName,
            "");

    // Response Data Send
    StdReturnType result_Send = socket_EXM.SendMessage(response);
    ASSERT_EQ(result_Send, StdReturnType::OK);

    // Response Data wait
    future.wait();
    auto result = future.GetResult();
    ASSERT_TRUE(result.HasValue());
}

/// @page StateClientR2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests where GetExecutionError() succeeds**
///
/// @endverbatim
/// @}
TEST_F(StateClientR2111_UT, StateClientGetExecutionError)
{
    // Create Thread
    ::bosch::vrte::exm::Thread thread("NoThreadAttrRef", "MyThread", &GetExecutionErrorSuccessResponseThread);

    // Request Data Wait
    uint32_t timeout = DEFAULT_READ_WAIT_MS;
    StdReturnType rv = socket_EXM.WaitForNewData(timeout);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Request Data Get
    PipcMessageSTM request;
    StdReturnType result_Message = socket_EXM.ReadNextMessage(request);
    ASSERT_EQ(result_Message, StdReturnType::OK);

    // Response Data Create
    PipcMessageSTM response(
            request.transactionId,
            PipcMessageSTM::MessageType::GET_EXECUTION_ERROR_RESPONSE,
            ::bosch::vrte::exm::StateClientResult::OK,
            request.funcGroupName,
            "1");

    // Response Data Send
    StdReturnType result_Send = socket_EXM.SendMessage(response);
    ASSERT_EQ(result_Send, StdReturnType::OK);

    thread.join();
}

/// @page StateClientR2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Maximum boundary check of the timeInMs parameter of the WaitForNewData method**
///
/// @endverbatim
/// @}
TEST_F(StateClientR2111_UT, WaitForNewData_BoundaryCheckMAX)
{
    utils::PipcChannelSTM socket_EXMM;
    socket_FGM.create("FGM_STM");

    ASSERT_EQ(socket_EXMM.Connect("FGM_STM"), StdReturnType::OK);

    // Create Send Data
    ara::exec::fgStopped fgS;
    fgS.error = 1;
    char name[32] = "MachineFG\0";
    static_cast<void>(memcpy(fgS.short_name, name, sizeof(name)));
    socket_FGM.trySend(fgS);

    StdReturnType rv = socket_EXMM.WaitForNewData(UINT32_MAX);
    ASSERT_EQ(rv, StdReturnType::OK);
    socket_FGM.close();
}

/// @page StateClientR2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check for value zero case of the timeInMs parameter of the WaitForNewData method**
///
/// @endverbatim
/// @}
TEST_F(StateClientR2111_UT, WaitForNewData_CheckforZero)
{
    utils::PipcChannelSTM socket_EXMM;
    socket_FGM.create("FGM_STM");

    ASSERT_EQ(socket_EXMM.Connect("FGM_STM"), StdReturnType::OK);

    //don't send data
    StdReturnType rv = socket_EXMM.WaitForNewData(0);
    ASSERT_EQ(rv, StdReturnType::TIMEOUT);
    socket_FGM.close();
}

/// @page StateClientR2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Minimum boundary check of the timeInMs parameter of the WaitForNewData method**
///
/// @endverbatim
/// @}
TEST_F(StateClientR2111_UT, WaitForNewData_BoundaryCheckMIN)
{
    utils::PipcChannelSTM socket_EXMM;
    socket_FGM.create("FGM_STM");

    ASSERT_EQ(socket_EXMM.Connect("FGM_STM"), StdReturnType::OK);

    // Don't send data

    StdReturnType rv = socket_EXMM.WaitForNewData(-1);
    ASSERT_NE(rv, StdReturnType::OK);
    socket_FGM.close();
}

/// @page StateClientR2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests where GetExecutionError() Failure**
///
/// @endverbatim
/// @}
TEST_F(StateClientR2111_UT, StateClientGetExecutionErrorFailure)
{
    // Create Thread
    ::bosch::vrte::exm::Thread thread("NoThreadAttrRef", "MyThread", &GetExecutionErrorFailureResponseThread);

    // Request Data Wait
    uint32_t timeout = DEFAULT_READ_WAIT_MS;
    StdReturnType rv = socket_EXM.WaitForNewData(timeout);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Request Data Get
    PipcMessageSTM request;
    StdReturnType result_Message = socket_EXM.ReadNextMessage(request);
    ASSERT_EQ(result_Message, StdReturnType::OK);

    // Response Data Create
    PipcMessageSTM response(
            request.transactionId,
            PipcMessageSTM::MessageType::GET_EXECUTION_ERROR_RESPONSE,
            ::bosch::vrte::exm::StateClientResult::OK,
            request.funcGroupName,
            "0");

    // Response Data Send
    StdReturnType result_Send = socket_EXM.SendMessage(response);
    ASSERT_EQ(result_Send, StdReturnType::OK);

    thread.join();
}

/// @page StateClientR2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test that successfully receives a callback**
///
/// @endverbatim
/// @}
TEST_F(StateClientR2111_UT, CallbackSuccessfullyReceives)
{
    socket_FGM.create("FGM_STM");
    // Create Send Data
    ara::exec::fgStopped fgS;
    fgS.error = 1;
    char name[exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = "MachineFG\0";
    static_cast<void>(memcpy(fgS.short_name, name, sizeof(fgS.short_name)));

    // FGM_STM Connect
    std::function<void(const ara::exec::ExecutionErrorEvent&)> StateCallback = callback;
    ara::exec::StateClient state_client(StateCallback);

    // Send Data
    auto result_Send = socket_FGM.trySend(fgS);
    ASSERT_EQ(result_Send, pipc_sa::ReturnCode::kOk);

    // Wait for Send Data
    usleep(200000);
    socket_FGM.close();
}

/// @page StateClientR2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for routine when QueuedExecErrorEvent is true**
///
/// @endverbatim
/// @}
TEST_F(StateClientR2111_UT, ClientCallbackQueuedExecErrorEvent)
{
    socket_FGM.create("FGM_STM");
    // Create Send Data
    ara::exec::fgStopped fgS;
    fgS.error = 1;
    char name[exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = "MachineFG\0";
    static_cast<void>(memcpy(fgS.short_name, name, sizeof(fgS.short_name)));

    // Send Data
    for (size_t i = 0; i <= exm::psc::PIPC_QUEUE_SIZE; i++)
    {
        socket_FGM.trySend(fgS);
    }

    // FGM_STM Connect
    std::function<void(const ara::exec::ExecutionErrorEvent&)> StateCallback = callback;
    ara::exec::StateClient state_client(StateCallback);

    // Wait for Send Data
    usleep(200000);
    socket_FGM.close();
}

void GetExecutionErrorSuccessResponseThreadTimeOut()
{
    // GetExecutionError() Execution
    ara::exec::FunctionGroup defaultFG = std::move(ara::exec::FunctionGroup::Create("DefaultFG")).Value();
    std::function<void(const ara::exec::ExecutionErrorEvent&)> StateCallback = callback;
    ara::exec::StateClient state_client(StateCallback);
    capture.startCapture();
    auto result = state_client.GetExecutionError(defaultFG);
    std::string output = capture.stopCapture();
    EXPECT_EQ(output,"StateClientImpl::GetExecutionError Task timeout\n");
}

// /// @page StateClientR2111_TestCases
// /// @{
// /// @verbatim embed:rst:leading-slashes
// /// **Test case: Testing if future::wait_for() times out in GetExecutionError()**
// ///
// /// @endverbatim
// /// @}
// TEST_F(StateClientR2111_UT, StateClientGetExecutionErrorTimeOut)
// {
//     // Create Thread
//     ::bosch::vrte::exm::Thread thread("NoThreadAttrRef", "MyThread", &GetExecutionErrorSuccessResponseThreadTimeOut);

//     // Request Data Wait
//     uint32_t timeout = DEFAULT_READ_WAIT_MS;
//     StdReturnType rv = socket_EXM.WaitForNewData(timeout);

//     // Request Data Get
//     PipcMessageSTM request;
//     StdReturnType result_Message = socket_EXM.ReadNextMessage(request);

//     // Response Data Create
//     PipcMessageSTM response(
//             request.transactionId,
//             PipcMessageSTM::MessageType::GET_EXECUTION_ERROR_RESPONSE,
//             ::bosch::vrte::exm::StateClientResult::OK,
//             request.funcGroupName,
//             "1");

//     sleep(2U);

//     // Response Data Send
//     StdReturnType result_Send = socket_EXM.SendMessage(response);

//     thread.join();
// }

} // namespace testing
} // namespace exm