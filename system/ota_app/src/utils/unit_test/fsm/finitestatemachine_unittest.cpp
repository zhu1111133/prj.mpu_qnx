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
