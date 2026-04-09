#include "gtest/gtest.h"
#include "finitestatemachine.hpp"

using namespace bosch::bsw::swupdate::fsm;
using FSM = FiniteStateMachine;

TEST(FiniteStateMachineTest, InputReturnsDefaultStateTuple)
{
    FSM fsm{};
    auto result = fsm.input(FSM::Input::kProcessSwPackage);

    EXPECT_EQ(std::get<0>(result), FSM::State::kInvalid);
    EXPECT_EQ(std::get<1>(result), FSM::Output::kSuccess);
}

TEST(FiniteStateMachineTest, InputExecReturnsFalse)
{
    FSM fsm{};
    EXPECT_FALSE(fsm.input_exec(FSM::Input::kCancel));
}

TEST(FiniteStateMachineTest, InputWithDifferentInputTypes)
{
    FSM fsm{};

    auto result1 = fsm.input(FSM::Input::kProcessSwPackage);
    EXPECT_EQ(std::get<0>(result1), FSM::State::kInvalid);

    auto result2 = fsm.input(FSM::Input::kCancel);
    EXPECT_EQ(std::get<0>(result2), FSM::State::kInvalid);

    auto result3 = fsm.input(FSM::Input::kActivate);
    EXPECT_EQ(std::get<0>(result3), FSM::State::kInvalid);
}

TEST(FiniteStateMachineTest, InputExecWithDifferentInputTypes)
{
    FSM fsm{};

    EXPECT_FALSE(fsm.input_exec(FSM::Input::kProcessSwPackage));
    EXPECT_FALSE(fsm.input_exec(FSM::Input::kActivate));
}

TEST(FiniteStateMachineTest, CallbackDoesNotCrash)
{
    FSM fsm{};
    FSM::callback_tuple cb = std::make_tuple(nullptr, nullptr);
    EXPECT_NO_THROW(fsm.callback(FSM::Input::kProcessSwPackage, FSM::State::kIdle, std::move(cb)));
}
