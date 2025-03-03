//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      T_StateClient.cpp
/// @brief     sample state_client app
/// @copyright Robert Bosch GmbH 2018
/// @author    Anjana Devi Narayanan
//=============================================================================

#include "test_support.hpp"
#include "gtest/gtest.h"

#include "ara/exec/state_client.h"
#include "ara_exec_state_client/StateClientImpl.hpp"
#include "bosch/vrte/exm/StateClientResult.hpp"
#include "mocks/Mock_IStateClient.hpp"

namespace exm
{

namespace testing
{

namespace T_GetMachineState
{

using ::testing::_;
using ::testing::Invoke;
using ::testing::WithArgs;
using ::testing::DoAll;
using ::testing::Return;


class T_GetMachineState : public ::testing::Test
{
    public:
        T_GetMachineState() : stateClientMock(), allocator(), stateClientImpl(allocator, stateClientMock) { }

        void setNotifier(bosch::vrte::exm::IStateClientNotificator& notifier)
        {
            notificator = &notifier;
        }

        exm::testing::Mock_IStateClient stateClientMock;
        ara::exec::StateClientImpl::NotificatorAllocator allocator;
        ara::exec::StateClientImpl stateClientImpl;
        bosch::vrte::exm::IStateClientNotificator* notificator;
};


/// @test Successful request
TEST_F(T_GetMachineState, SuccessfulRequest)
{
    EXPECT_CALL(stateClientMock, GetState(_,_,_,_))
        .Times(1)
        .WillOnce(DoAll(
            WithArgs<3>(Invoke(this, &T_GetMachineState::setNotifier)),
            Return(bosch::vrte::exm::StateClientResult::OK)));

    auto future = stateClientImpl.GetInitialMachineStateTransitionResult();
    notificator->GetStateFinished(bosch::vrte::exm::StateClientResult::OK, nullptr, 0);
    ASSERT_TRUE(future.valid());
    future.wait();
    auto result = future.GetResult();
    ASSERT_TRUE(result.HasValue());
}


/// @test Failing request
TEST_F(T_GetMachineState, FailingRequest)
{
    // Fail in the initial GetState call
    {
        EXPECT_CALL(stateClientMock, GetState(_,_,_,_))
            .Times(1)
            .WillOnce(DoAll(
                WithArgs<3>(Invoke(this, &T_GetMachineState::setNotifier)),
                Return(bosch::vrte::exm::StateClientResult::FAILED)));
        
        auto future = stateClientImpl.GetInitialMachineStateTransitionResult();
        ASSERT_TRUE(future.valid());
        future.wait();
        auto result = future.GetResult();
        ASSERT_FALSE(result.HasValue());
    }

    // Fail in the notificator callback
    {
        EXPECT_CALL(stateClientMock, GetState(_,_,_,_))
            .Times(1)
            .WillOnce(DoAll(
                WithArgs<3>(Invoke(this, &T_GetMachineState::setNotifier)),
                Return(bosch::vrte::exm::StateClientResult::OK)));

        auto future = stateClientImpl.GetInitialMachineStateTransitionResult();
        notificator->GetStateFinished(bosch::vrte::exm::StateClientResult::FAILED, nullptr, 0);
        ASSERT_TRUE(future.valid());
        future.wait();
        auto result = future.GetResult();
        ASSERT_FALSE(result.HasValue());
    }

    // Fail through the real API to get the full coverage
    {
        auto lm = [](ara::exec::FunctionGroup &FGObg)
        {
            TEST_PRINTF("Inside Lambda of T_SetState Test\n");
        };
        ara::exec::StateClient araStateClient(lm);
        auto future = araStateClient.GetInitialMachineStateTransitionResult();
        ASSERT_TRUE(future.valid());
        future.wait();
        auto result = future.GetResult();
        ASSERT_FALSE(result.HasValue());
    }
}

TEST_F(T_GetMachineState, TooManyRequests)
{
    // Fill up the allocator
    exm::utils::AllocObjPtr<ara::exec::StateClientNotificator> objPtrs[::exm::utils::MAX_FUNC_GROUP_PARALLEL_REQUEST];
    for (auto& objPtr: objPtrs)
    {
        objPtr = std::move(allocator.allocate<ara::exec::StateClientNotificator>());
    }

    auto future = stateClientImpl.GetInitialMachineStateTransitionResult();
    ASSERT_TRUE(future.valid());
    future.wait();
    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());
}



} // namespace exm

} // namespace testing

} // namespace T_GetMachineState
