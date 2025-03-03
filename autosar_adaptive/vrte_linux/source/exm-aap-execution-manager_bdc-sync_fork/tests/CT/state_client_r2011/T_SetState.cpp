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
/// @file      T_SetState.cpp
/// @brief     component test for ara::exec::StateClient - SetState
/// @copyright Robert Bosch GmbH 2018
/// @author    Anjana Devi Narayanan
//=============================================================================

#include "test_support.hpp"
#include "FileSync.hpp"
#include "gtest/gtest.h"
#include "AraExecMacros.hpp"
#include <utility>
// #include "ValidateVersionInfo.hpp"
#include "ara_exec_state_client/VersionInfo_LibrbStateClient.h"


#include "ara/exec/state_client.h"
#include "ara/exec/execution_client.h"

#include "ara_exec_state_client/StateClientImpl.hpp"
#include "bosch/vrte/exm/StateClientResult.hpp"

#include "mocks/Mock_IStateClient.hpp"
#include "mocks/Mock_IStateClient_R1911.hpp"

namespace exm
{

namespace testing
{

namespace T_SetState
{

using ::testing::_;
using ::testing::Invoke;
using ::testing::WithArgs;
using ::testing::DoAll;
using ::testing::Return;


class T_SetState : public ::testing::Test
{
    public:
        T_SetState() : stateClientMock(), allocator(), stateClientImpl(allocator, stateClientMock){ }

        void setNotifier(bosch::vrte::exm::IStateClientNotificator& notifier)
        {
            notificator = &notifier;
        }

        exm::testing::Mock_IStateClient stateClientMock;
        ara::exec::StateClientImpl::NotificatorAllocator allocator;
        ara::exec::StateClientImpl stateClientImpl;
        bosch::vrte::exm::IStateClientNotificator* notificator;
};

// Test commented test to exclude rapidjson files from coverage
// TEST_F(T_SetState, CheckVersion)
// {
//     printf("ara::exec Versioning Info: %s\n", VersionInfo_LibrbStateClient());
//     ValidateVersionInfo(VersionInfo_LibrbStateClient());
// }


TEST_F(T_SetState, SuccessCase)
{
    EXPECT_CALL(stateClientMock, SetState(_,_,_))
        .Times(1)
        .WillOnce(DoAll(
            WithArgs<2>(Invoke(this, &T_SetState::setNotifier)),
            Return(bosch::vrte::exm::StateClientResult::OK)));

    // function group CruiseControl
    auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("CruiseControl");
    ASSERT_TRUE(fgroup_result.HasValue());
    ara::exec::FunctionGroup::CtorToken fgroup_token = fgroup_result.Value();
    ara::exec::FunctionGroup fgroup(std::move(fgroup_token));

    // function group State HighWay
    auto fgState = ara::exec::FunctionGroupState::Preconstruct(fgroup, "HighWay");
    ASSERT_TRUE(fgState.HasValue());
    ara::exec::FunctionGroupState::CtorToken fgS_token = fgState.Value();
    ara::exec::FunctionGroupState fgS(std::move(fgS_token));
    ASSERT_EQ(fgS.token.short_name_state, "HighWay");

    auto future = stateClientImpl.SetState(fgS);
    notificator->SetStatePartFinished(bosch::vrte::exm::StateClientResult::OK,fgroup.token.short_name.c_str(), fgS.token.short_name_state.c_str());
    notificator->SetStateFinished(bosch::vrte::exm::StateClientResult::OK, 0);
    ASSERT_TRUE(future.valid());
    future.wait();
    auto result = future.GetResult();
    ASSERT_TRUE(result.HasValue());
}

TEST_F(T_SetState, FailureCase_Failed)
{
    // Fail in the initial GetState call
    {
        EXPECT_CALL(stateClientMock, SetState(_,_,_))
            .Times(1)
            .WillOnce(DoAll(
                WithArgs<2>(Invoke(this, &T_SetState::setNotifier)),
                Return(bosch::vrte::exm::StateClientResult::FAILED)));

        // function group CruiseControl
        auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("CruiseControl");
        ASSERT_TRUE(fgroup_result.HasValue());
        ara::exec::FunctionGroup::CtorToken fgroup_token = fgroup_result.Value();
        ara::exec::FunctionGroup fgroup(std::move(fgroup_token));

        // function group State HighWay
        auto fgState = ara::exec::FunctionGroupState::Preconstruct(fgroup, "HighWay");
        ASSERT_TRUE(fgState.HasValue());
        ara::exec::FunctionGroupState::CtorToken fgS_token = fgState.Value();
        ara::exec::FunctionGroupState fgS(std::move(fgS_token));
        ASSERT_EQ(fgS.token.short_name_state, "HighWay");

        auto future = stateClientImpl.SetState(fgS);
        ASSERT_TRUE(future.valid());
        future.wait();
        auto result = future.GetResult();
        ASSERT_FALSE(result.HasValue());

    }

    // Fail in the notificator callback
    {
        EXPECT_CALL(stateClientMock, SetState(_,_,_))
            .Times(1)
            .WillOnce(DoAll(
                WithArgs<2>(Invoke(this, &T_SetState::setNotifier)),
                Return(bosch::vrte::exm::StateClientResult::OK)));

        // function group CruiseControl
        auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("CruiseControl");
        ASSERT_TRUE(fgroup_result.HasValue());
        ara::exec::FunctionGroup::CtorToken fgroup_token = fgroup_result.Value();
        ara::exec::FunctionGroup fgroup(std::move(fgroup_token));

        // function group State HighWay
        auto fgState = ara::exec::FunctionGroupState::Preconstruct(fgroup, "City");
        ASSERT_TRUE(fgState.HasValue());
        ara::exec::FunctionGroupState::CtorToken fgS_token = fgState.Value();
        ara::exec::FunctionGroupState fgS(std::move(fgS_token));
        ASSERT_EQ(fgS.token.short_name_state, "City");


        auto future = stateClientImpl.SetState(fgS);
        notificator->SetStatePartFinished(bosch::vrte::exm::StateClientResult::OK, fgroup.token.short_name.c_str(), fgS.token.short_name_state.c_str());
        notificator->SetStateFinished(bosch::vrte::exm::StateClientResult::FAILED, 0);
        ASSERT_TRUE(future.valid());
        future.wait();
        auto result = future.GetResult();
        ASSERT_FALSE(result.HasValue());

        auto lm = [](ara::exec::FunctionGroup &FGObg)
        {
            TEST_PRINTF("Inside Lambda of T_SetState Test\n");
        };

        ara::exec::StateClient araSC(lm);
        auto futureError = araSC.SetState(fgS);
        ASSERT_TRUE(futureError.valid());
        futureError.wait();
        auto resultErr = futureError.GetResult();
        ASSERT_FALSE(resultErr.HasValue());
    }
}

TEST_F(T_SetState, FailureCase_Cancelled)
{
    // Fail in the initial GetState call
    {
        EXPECT_CALL(stateClientMock, SetState(_,_,_))
            .Times(1)
            .WillOnce(DoAll(
                WithArgs<2>(Invoke(this, &T_SetState::setNotifier)),
                Return(bosch::vrte::exm::StateClientResult::CANCELLED)));

        // function group CruiseControl
        auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("CruiseControl");
        ASSERT_TRUE(fgroup_result.HasValue());
        ara::exec::FunctionGroup::CtorToken fgroup_token = fgroup_result.Value();
        ara::exec::FunctionGroup fgroup(std::move(fgroup_token));

        // function group State HighWay
        auto fgState = ara::exec::FunctionGroupState::Preconstruct(fgroup, "HighWay");
        ASSERT_TRUE(fgState.HasValue());
        ara::exec::FunctionGroupState::CtorToken fgS_token = fgState.Value();
        ara::exec::FunctionGroupState fgS(std::move(fgS_token));
        ASSERT_EQ(fgS.token.short_name_state, "HighWay");

        auto future = stateClientImpl.SetState(fgS);
        ASSERT_TRUE(future.valid());
        future.wait();
        auto result = future.GetResult();
        ASSERT_FALSE(result.HasValue());
    }

    // Fail in the notificator callback
    {
        EXPECT_CALL(stateClientMock, SetState(_,_,_))
            .Times(1)
            .WillOnce(DoAll(
                WithArgs<2>(Invoke(this, &T_SetState::setNotifier)),
                Return(bosch::vrte::exm::StateClientResult::OK)));

        // function group CruiseControl
        auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("CruiseControl");
        ASSERT_TRUE(fgroup_result.HasValue());
        ara::exec::FunctionGroup::CtorToken fgroup_token = fgroup_result.Value();
        ara::exec::FunctionGroup fgroup(std::move(fgroup_token));

        // function group State HighWay
        auto fgState = ara::exec::FunctionGroupState::Preconstruct(fgroup, "City");
        ASSERT_TRUE(fgState.HasValue());
        ara::exec::FunctionGroupState::CtorToken fgS_token = fgState.Value();
        ara::exec::FunctionGroupState fgS(std::move(fgS_token));
        ASSERT_EQ(fgS.token.short_name_state, "City");


        auto future = stateClientImpl.SetState(fgS);
        notificator->SetStatePartFinished(bosch::vrte::exm::StateClientResult::OK, fgroup.token.short_name.c_str(), fgS.token.short_name_state.c_str());
        notificator->SetStateFinished(bosch::vrte::exm::StateClientResult::CANCELLED, 0);
        ASSERT_TRUE(future.valid());
        future.wait();
        auto result = future.GetResult();
        ASSERT_FALSE(result.HasValue());
    }
}

TEST_F(T_SetState, FailureCase_InvalidArgs)
{
    // Fail in the initial GetState call
    {
        EXPECT_CALL(stateClientMock, SetState(_,_,_))
            .Times(1)
            .WillOnce(DoAll(
                WithArgs<2>(Invoke(this, &T_SetState::setNotifier)),
                Return(bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS)));

        // function group CruiseControl
        auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("CruiseControl");
        ASSERT_TRUE(fgroup_result.HasValue());
        ara::exec::FunctionGroup::CtorToken fgroup_token = fgroup_result.Value();
        ara::exec::FunctionGroup fgroup(std::move(fgroup_token));

        // function group State HighWay
        auto fgState = ara::exec::FunctionGroupState::Preconstruct(fgroup, "HighWay");
        ASSERT_TRUE(fgState.HasValue());
        ara::exec::FunctionGroupState::CtorToken fgS_token = fgState.Value();
        ara::exec::FunctionGroupState fgS(std::move(fgS_token));
        ASSERT_EQ(fgS.token.short_name_state, "HighWay");

        auto future = stateClientImpl.SetState(fgS);
        ASSERT_TRUE(future.valid());
        future.wait();
        auto result = future.GetResult();
        ASSERT_FALSE(result.HasValue());
    }

    // Fail in the notificator callback
    {
        EXPECT_CALL(stateClientMock, SetState(_,_,_))
            .Times(1)
            .WillOnce(DoAll(
                WithArgs<2>(Invoke(this, &T_SetState::setNotifier)),
                Return(bosch::vrte::exm::StateClientResult::OK)));

        // function group CruiseControl
        auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("CruiseControl");
        ASSERT_TRUE(fgroup_result.HasValue());
        ara::exec::FunctionGroup::CtorToken fgroup_token = fgroup_result.Value();
        ara::exec::FunctionGroup fgroup(std::move(fgroup_token));

        // function group State HighWay
        auto fgState = ara::exec::FunctionGroupState::Preconstruct(fgroup, "City");
        ASSERT_TRUE(fgState.HasValue());
        ara::exec::FunctionGroupState::CtorToken fgS_token = fgState.Value();
        ara::exec::FunctionGroupState fgS(std::move(fgS_token));
        ASSERT_EQ(fgS.token.short_name_state, "City");


        auto future = stateClientImpl.SetState(fgS);
        notificator->SetStatePartFinished(bosch::vrte::exm::StateClientResult::OK, fgroup.token.short_name.c_str(), fgS.token.short_name_state.c_str());
        notificator->SetStateFinished(bosch::vrte::exm::StateClientResult::INVALID_ARGUMENTS, 0);
        ASSERT_TRUE(future.valid());
        future.wait();
        auto result = future.GetResult();
        ASSERT_FALSE(result.HasValue());
    }
}

TEST_F(T_SetState, FailureCase_ChannelError)
{
    // Fail in the initial GetState call
    {
        EXPECT_CALL(stateClientMock, SetState(_,_,_))
            .Times(1)
            .WillOnce(DoAll(
                WithArgs<2>(Invoke(this, &T_SetState::setNotifier)),
                Return(bosch::vrte::exm::StateClientResult::CHANNEL_ERROR)));

        // function group CruiseControl
        auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("CruiseControl");
        ASSERT_TRUE(fgroup_result.HasValue());
        ara::exec::FunctionGroup::CtorToken fgroup_token = fgroup_result.Value();
        ara::exec::FunctionGroup fgroup(std::move(fgroup_token));

        // function group State HighWay
        auto fgState = ara::exec::FunctionGroupState::Preconstruct(fgroup, "HighWay");
        ASSERT_TRUE(fgState.HasValue());
        ara::exec::FunctionGroupState::CtorToken fgS_token = fgState.Value();
        ara::exec::FunctionGroupState fgS(std::move(fgS_token));
        ASSERT_EQ(fgS.token.short_name_state, "HighWay");

        auto future = stateClientImpl.SetState(fgS);
        ASSERT_TRUE(future.valid());
        future.wait();
        auto result = future.GetResult();
        ASSERT_FALSE(result.HasValue());
    }

    // Fail in the notificator callback
    {
        EXPECT_CALL(stateClientMock, SetState(_,_,_))
            .Times(1)
            .WillOnce(DoAll(
                WithArgs<2>(Invoke(this, &T_SetState::setNotifier)),
                Return(bosch::vrte::exm::StateClientResult::OK)));

        // function group CruiseControl
        auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("CruiseControl");
        ASSERT_TRUE(fgroup_result.HasValue());
        ara::exec::FunctionGroup::CtorToken fgroup_token = fgroup_result.Value();
        ara::exec::FunctionGroup fgroup(std::move(fgroup_token));

        // function group State HighWay
        auto fgState = ara::exec::FunctionGroupState::Preconstruct(fgroup, "City");
        ASSERT_TRUE(fgState.HasValue());
        ara::exec::FunctionGroupState::CtorToken fgS_token = fgState.Value();
        ara::exec::FunctionGroupState fgS(std::move(fgS_token));
        ASSERT_EQ(fgS.token.short_name_state, "City");


        auto future = stateClientImpl.SetState(fgS);
        notificator->SetStatePartFinished(bosch::vrte::exm::StateClientResult::OK, fgroup.token.short_name.c_str(), fgS.token.short_name_state.c_str());
        notificator->SetStateFinished(bosch::vrte::exm::StateClientResult::CHANNEL_ERROR, 0);
        ASSERT_TRUE(future.valid());
        future.wait();
        auto result = future.GetResult();
        ASSERT_FALSE(result.HasValue());
    }
}

TEST_F(T_SetState, FailureCase_GeneralError)
{
    // Fail in the initial GetState call
    {
        EXPECT_CALL(stateClientMock, SetState(_,_,_))
            .Times(1)
            .WillOnce(DoAll(
                WithArgs<2>(Invoke(this, &T_SetState::setNotifier)),
                Return(bosch::vrte::exm::StateClientResult::INSUFFICIENT_RESOURCES)));

        // function group CruiseControl
        auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("CruiseControl");
        ASSERT_TRUE(fgroup_result.HasValue());
        ara::exec::FunctionGroup::CtorToken fgroup_token = fgroup_result.Value();
        ara::exec::FunctionGroup fgroup(std::move(fgroup_token));

        // function group State HighWay
        auto fgState = ara::exec::FunctionGroupState::Preconstruct(fgroup, "HighWay");
        ASSERT_TRUE(fgState.HasValue());
        ara::exec::FunctionGroupState::CtorToken fgS_token = fgState.Value();
        ara::exec::FunctionGroupState fgS(std::move(fgS_token));
        ASSERT_EQ(fgS.token.short_name_state, "HighWay");

        auto future = stateClientImpl.SetState(fgS);
        ASSERT_TRUE(future.valid());
        future.wait();
        auto result = future.GetResult();
        ASSERT_FALSE(result.HasValue());
    }

    // Fail in the notificator callback
    {
        EXPECT_CALL(stateClientMock, SetState(_,_,_))
            .Times(1)
            .WillOnce(DoAll(
                WithArgs<2>(Invoke(this, &T_SetState::setNotifier)),
                Return(bosch::vrte::exm::StateClientResult::OK)));

        // function group CruiseControl
        auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("CruiseControl");
        ASSERT_TRUE(fgroup_result.HasValue());
        ara::exec::FunctionGroup::CtorToken fgroup_token = fgroup_result.Value();
        ara::exec::FunctionGroup fgroup(std::move(fgroup_token));

        // function group State HighWay
        auto fgState = ara::exec::FunctionGroupState::Preconstruct(fgroup, "City");
        ASSERT_TRUE(fgState.HasValue());
        ara::exec::FunctionGroupState::CtorToken fgS_token = fgState.Value();
        ara::exec::FunctionGroupState fgS(std::move(fgS_token));
        ASSERT_EQ(fgS.token.short_name_state, "City");


        auto future = stateClientImpl.SetState(fgS);
        notificator->SetStatePartFinished(bosch::vrte::exm::StateClientResult::INSUFFICIENT_RESOURCES, fgroup.token.short_name.c_str(), fgS.token.short_name_state.c_str());
        notificator->SetStateFinished(bosch::vrte::exm::StateClientResult::INSUFFICIENT_RESOURCES, 1U);
        ASSERT_TRUE(future.valid());
        future.wait();
        auto result = future.GetResult();
        ASSERT_FALSE(result.HasValue());
    }
}

TEST_F(T_SetState, TooManyRequests)
{
    // Fill up the allocator
    exm::utils::AllocObjPtr<ara::exec::StateClientNotificator> objPtrs[::exm::utils::MAX_FUNC_GROUP_PARALLEL_REQUEST];
    for (auto& objPtr: objPtrs)
    {
        objPtr = std::move(allocator.allocate<ara::exec::StateClientNotificator>());
    }
    // function group CruiseControl
    auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("CruiseControl");
    ASSERT_TRUE(fgroup_result.HasValue());
    ara::exec::FunctionGroup::CtorToken fgroup_token = fgroup_result.Value();
    ara::exec::FunctionGroup fgroup(std::move(fgroup_token));

    // function group State HighWay
    auto fgState = ara::exec::FunctionGroupState::Preconstruct(fgroup, "HighWay");
    ASSERT_TRUE(fgState.HasValue());
    ara::exec::FunctionGroupState::CtorToken fgS_token = fgState.Value();
    ara::exec::FunctionGroupState fgS(std::move(fgS_token));
    ASSERT_EQ(fgS.token.short_name_state, "HighWay");

    auto future = stateClientImpl.SetState(fgS);
    ASSERT_TRUE(future.valid());
    future.wait();
    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());
}

TEST_F(T_SetState, setStatecallbackcheck)
{
    // Fail in the notificator callback
    EXPECT_CALL(stateClientMock, SetState(_,_,_))
        .Times(1)
        .WillOnce(DoAll(
            WithArgs<2>(Invoke(this, &T_SetState::setNotifier)),
            Return(bosch::vrte::exm::StateClientResult::OK)));

    // function group CruiseControl
    auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("CruiseControl");
    ASSERT_TRUE(fgroup_result.HasValue());
    ara::exec::FunctionGroup::CtorToken fgroup_token = fgroup_result.Value();
    ara::exec::FunctionGroup fgroup(std::move(fgroup_token));

    // function group State HighWay
    auto fgState = ara::exec::FunctionGroupState::Preconstruct(fgroup, "City");
    ASSERT_TRUE(fgState.HasValue());
    ara::exec::FunctionGroupState::CtorToken fgS_token = fgState.Value();
    ara::exec::FunctionGroupState fgS(std::move(fgS_token));
    ASSERT_EQ(fgS.token.short_name_state, "City");

    auto future = stateClientImpl.SetState(fgS);
    notificator->SetStatePartFinished(bosch::vrte::exm::StateClientResult::OK, fgroup.token.short_name.c_str(), fgS.token.short_name_state.c_str());
    notificator->SetStateFinished(bosch::vrte::exm::StateClientResult::FAILED, 0);
    ASSERT_TRUE(future.valid());
    future.wait();
    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());

    auto lm = [](ara::exec::FunctionGroup &FGObg)
    {
        TEST_PRINTF("Inside Lambda of T_SetState Test\n");
    };

    ara::exec::StateClient araSC(lm);
    auto futureError = araSC.SetState(fgS);
    ASSERT_TRUE(futureError.valid());
    futureError.wait();
    auto resultErr = futureError.GetResult();
    ASSERT_FALSE(resultErr.HasValue());
}

} // namespace T_SetState
} // namespace testing
} // namespace exm