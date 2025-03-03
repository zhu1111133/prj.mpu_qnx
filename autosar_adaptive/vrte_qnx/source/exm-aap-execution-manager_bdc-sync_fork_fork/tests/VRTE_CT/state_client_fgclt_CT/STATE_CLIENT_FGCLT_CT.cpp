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
/// @file      STATE_CLIENT_FGCLT_CT.cpp
/// @brief     Component test for the IStateClient.hpp and CallbackStateClient.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Riho Miyake
//=====================================================================================

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "R2111/ara/exec/state_client.h"
#include "R2111/ara/exec/execution_client.h"
#include "R2111/ara/exec/function_group.h"
#include "R2111/ara/exec/function_group_state.h"
#include "utils/EnVariables.hpp"
#include "utils/PipcChannelSTM.hpp"
#include "bosch/vrte/exm/Thread.hpp"
#include <stdio.h>
#include "pipc_sa/shmem/MappedPtr.hpp"
#include "utils/MachineFGData.hpp"
#include "ara_exec_state_client/CallbackStateClient.hpp"
#include "utils/PmrTypes.hpp"
#include "ara_exec_state_client/MemoryPool.hpp"
#include "utils/PrimaryConfig.hpp"

using testing::_;
using ::testing::Return;

namespace exm
{
namespace testing
{

void callback(const ara::exec::ExecutionErrorEvent& event)
{
    ASSERT_EQ(event.executionError, 1);
    ASSERT_EQ(event.functionGroup.GetFunctionGroupNamePath(), "MachineFG");
}

void GetExecutionErrorSuccessResponseThread()
{
    std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback = callback;
    ara::exec::StateClient stateClient(undefinedStateCallback); //!< Component under test

    // GetExecutionError() Execution
    auto defaultfg_result = ara::exec::FunctionGroup::Create("DefaultFG");
    ara::exec::FunctionGroup defaultfg = std::move(defaultfg_result).Value();

    auto result = stateClient.GetExecutionError(defaultfg);
    ASSERT_TRUE(result.HasValue());

    auto state_client_fg_result = ara::exec::FunctionGroup::Create(result.Value().functionGroup.GetFunctionGroupNamePath());
    ara::exec::ExecutionErrorEvent result_check{result.Value().executionError, std::move(state_client_fg_result).Value()};

    ASSERT_EQ(result_check.executionError, 1);
    ASSERT_EQ(result_check.functionGroup.GetFunctionGroupNamePath(), "DefaultFG");
}

utils::PipcChannelSTM socket_EXM;
pipc_sa::pimp::Socket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true> socket_FGM;

class STATE_CLIENT_FGCLT_CT : public ::testing::Test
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

    void SetUp() override {}

    void TearDown() override {}

    void requestAndResponse(PipcMessageSTM::MessageType messageType, ::bosch::vrte::exm::StateClientResult scResult)
    {
        // Request Data Get
        PipcMessageSTM request;
        StdReturnType result_Message = socket_EXM.ReadNextMessage(request);
        EXPECT_EQ(result_Message, StdReturnType::OK);

        // Response Data Create
        PipcMessageSTM response(request.transactionId, messageType, scResult, request.funcGroupName, request.funcGroupStateName);

        // Response Data Send
        StdReturnType result_Send = socket_EXM.SendMessage(response);
        EXPECT_EQ(result_Send, StdReturnType::OK);
    }
    static constexpr const uint32_t DEFAULT_READ_WAIT_MS = 200;
};

TEST_F(STATE_CLIENT_FGCLT_CT, SetStateFail)
{
    socket_FGM.create("FGM_STM");
    std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback = callback;
    ara::exec::StateClient stateClient(undefinedStateCallback); //!< Component under test
    // DefaultFG create
    auto defaultfg_result = ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG");
    ara::exec::FunctionGroup defaultfg = std::move(defaultfg_result).Value();

    auto defaultFGOn_result = ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/On");
    ara::exec::FunctionGroupState defaultFGOn = std::move(defaultFGOn_result).Value();
    auto future = stateClient.SetState(defaultFGOn);
    ASSERT_TRUE(future.valid());

    // Response Data wait
    future.wait();
    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::core::Result<void>::FromError(ara::exec::ExecErrc::kCommunicationError));
}

TEST_F(STATE_CLIENT_FGCLT_CT, GetInitialMachineStateTransitionResultFail)
{
    std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback = callback;
    ara::exec::StateClient stateClient(undefinedStateCallback); //!< Component under test

    pipc_sa::shmem::MappedPtr<exm::MachineFgData> machineFgDataMap;
    machineFgDataMap.init(pipc_sa::utils::StringView(utils::MACHINE_FG_DATA_NAME));
    machineFgDataMap.create(0600U);

    // GetInitialMachineStateTransitionResult() Execution
    auto future = stateClient.GetInitialMachineStateTransitionResult();
    ASSERT_TRUE(future.valid());

    // Response Data wait
    future.wait();
    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::core::Result<void>::FromError(ara::exec::ExecErrc::kCommunicationError));
}

TEST_F(STATE_CLIENT_FGCLT_CT, GetExecutionErrorFail)
{
    // Set Environment Variables
    setenv(utils::EXE_CLIENT_ENV_VAR, "-1", 1);
    std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback = callback;
    ara::exec::StateClient stateClient(undefinedStateCallback); //!< Component under test

    // DefaultFG create
    auto defaultfg_result = ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG");
    ara::exec::FunctionGroup defaultfg = std::move(defaultfg_result).Value();

    auto result = stateClient.GetExecutionError(defaultfg);
    ASSERT_FALSE(result.HasValue());
    EXPECT_EQ(result.Error(), ara::core::Result<void>::FromError(ara::exec::ExecErrc::kCommunicationError));
}

TEST_F(STATE_CLIENT_FGCLT_CT, SetStateSuccess)
{
    socket_EXM.Init("EXM_STM");

    std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback = callback;
    ara::exec::StateClient stateClient(undefinedStateCallback); //!< Component under test
    // DefaultFG create
    auto defaultfg_result = ara::exec::FunctionGroup::Create("/FunctionGroups/DefaultFG");
    ara::exec::FunctionGroup defaultfg = std::move(defaultfg_result).Value();

    auto defaultFGOn_result = ara::exec::FunctionGroupState::Create(defaultfg, "/FunctionGroups/DefaultFG/On");
    ara::exec::FunctionGroupState defaultFGOn = std::move(defaultFGOn_result).Value();
    auto future = stateClient.SetState(defaultFGOn);
    ASSERT_TRUE(future.valid());

    requestAndResponse(PipcMessageSTM::MessageType::SET_STATE_RESPONSE, ::bosch::vrte::exm::StateClientResult::OK);

    // Response Data wait
    future.wait();
    auto result = future.GetResult();
    ASSERT_TRUE(result.HasValue());
}

TEST_F(STATE_CLIENT_FGCLT_CT, GetInitialMachineStateTransitionResultSuccess)
{
    std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback = callback;
    ara::exec::StateClient stateClient(undefinedStateCallback); //!< Component under test
    pipc_sa::shmem::MappedPtr<exm::MachineFgData> machineFgDataMap;
    machineFgDataMap.init(pipc_sa::utils::StringView(utils::MACHINE_FG_DATA_NAME));
    machineFgDataMap.create(0600U);

    // GetInitialMachineStateTransitionResult() Execution
    auto future = stateClient.GetInitialMachineStateTransitionResult();
    ASSERT_TRUE(future.valid());

    requestAndResponse(PipcMessageSTM::MessageType::GET_STATE_RESPONSE, ::bosch::vrte::exm::StateClientResult::OK);

    // Response Data wait
    future.wait();
    auto result = future.GetResult();
    ASSERT_TRUE(result.HasValue());
}

TEST_F(STATE_CLIENT_FGCLT_CT, GetExecutionErrorSuccess)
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

TEST_F(STATE_CLIENT_FGCLT_CT, ExecErrorEventChangedSuccess)
{
    std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback = callback;
    ara::exec::StateClient stateClient(undefinedStateCallback); //!< Component under test
    // Create Send Data
    ara::exec::fgStopped fgS;
    fgS.error = 1;
    char name[exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH] = "MachineFG";
    static_cast<void>(memcpy(fgS.short_name, name, sizeof(name)));

    // Send Data
    auto result_Send = socket_FGM.trySend(fgS);
    ASSERT_EQ(result_Send, pipc_sa::ReturnCode::kOk);

    // Wait for Send Data
    usleep(200000);
}

} // namespace testing
} // namespace exm