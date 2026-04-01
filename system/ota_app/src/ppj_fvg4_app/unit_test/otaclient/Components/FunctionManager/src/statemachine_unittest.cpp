#include "gtest/gtest.h"
#include "statemachine.hpp"

using namespace bosch::bsw::otaclient;
using State = StateMachine::State;
using Input = StateMachine::Input;
using Output = StateMachine::Output;

TEST(StateMachineTest, TransitionFromInvalidToReadyOnComponentReady)
{
    StateMachine sm(State::kInvalid);
    auto [state, output] = sm.input(Input::kComponentReady);
    EXPECT_EQ(state, State::kReady);
    EXPECT_EQ(output, Output::kSuccess);
    EXPECT_EQ(sm.getCurrentState(), State::kReady);
}

TEST(StateMachineTest, TransitionFromReadyReturnsInvalidAndFailure)
{
    StateMachine sm(State::kReady);
    auto [state, output] = sm.input(Input::kComponentReady);
    EXPECT_EQ(state, State::kInvalid);
    EXPECT_EQ(output, Output::kFailure);
}

TEST(StateMachineTest, CallbackIsInvokedOnInputExec)
{
    StateMachine sm(State::kInvalid);
    bool checkCalled = false;
    bool actionCalled = false;

    sm.callback(Input::kComponentReady, State::kInvalid,
                StateMachine::callback_tuple{
                    [&checkCalled]() -> bool { checkCalled = true; return true; },
                    nullptr
                });

    sm.callback(Input::kComponentReady, State::kReady,
                StateMachine::callback_tuple{
                    nullptr,
                    [&actionCalled]() -> bool { actionCalled = true; return true; }
                });

    bool result = sm.input_exec(Input::kComponentReady);
    EXPECT_TRUE(result);
    EXPECT_TRUE(checkCalled);
    EXPECT_TRUE(actionCalled);
}

TEST(StateMachineTest, InputExecReturnsFalseWhenCheckFails)
{
    StateMachine sm(State::kInvalid);

    sm.callback(Input::kComponentReady, State::kInvalid,
                StateMachine::callback_tuple{
                    []() -> bool { return false; },
                    []() -> bool { return true; }
                });

    bool result = sm.input_exec(Input::kComponentReady);
    EXPECT_FALSE(result);
}
