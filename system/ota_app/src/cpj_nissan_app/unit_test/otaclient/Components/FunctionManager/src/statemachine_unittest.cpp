#include "gtest/gtest.h"
#include "statemachine.hpp"

using namespace bosch::bsw::otaclient;
using State = StateMachine::State;
using Input = StateMachine::Input;
using Output = StateMachine::Output;

TEST(StateMachineTest, Constructor_SetsCurrentState)
{
    StateMachine sm(State::kInvalid);
    EXPECT_EQ(sm.getCurrentState(), State::kInvalid);

    StateMachine sm2(State::kReady);
    EXPECT_EQ(sm2.getCurrentState(), State::kReady);
}

TEST(StateMachineTest, GetCurrentState)
{
    StateMachine sm(State::kSyncing);
    EXPECT_EQ(sm.getCurrentState(), State::kSyncing);
}

TEST(StateMachineTest, Input_SuccessfulTransition_InvalidToReady)
{
    StateMachine sm(State::kInvalid);
    auto [state, output] = sm.input(Input::kComponentReady);
    EXPECT_EQ(state, State::kReady);
    EXPECT_EQ(output, Output::kSuccess);
    EXPECT_EQ(sm.getCurrentState(), State::kReady);
}

TEST(StateMachineTest, Input_SuccessfulTransition_SyncingToReady)
{
    StateMachine sm(State::kSyncing);
    auto [state, output] = sm.input(Input::kComponentReady);
    EXPECT_EQ(state, State::kReady);
    EXPECT_EQ(output, Output::kSuccess);
    EXPECT_EQ(sm.getCurrentState(), State::kReady);
}

TEST(StateMachineTest, Input_FailedTransition_ReadyToInvalid)
{
    StateMachine sm(State::kReady);
    auto [state, output] = sm.input(Input::kComponentReady);
    EXPECT_EQ(state, State::kInvalid);
    EXPECT_EQ(output, Output::kFailure);
    EXPECT_EQ(sm.getCurrentState(), State::kReady);
}

TEST(StateMachineTest, InputExec_SuccessfulTransition_WithExecCallback)
{
    StateMachine sm(State::kInvalid);
    bool execCalled = false;

    // exec callback is looked up using the POST-transition state
    sm.callback(Input::kComponentReady, State::kReady,
                StateMachine::callback_tuple{
                    nullptr,
                    [&execCalled]() -> bool { execCalled = true; return true; }
                });

    bool result = sm.input_exec(Input::kComponentReady);
    EXPECT_TRUE(result);
    EXPECT_TRUE(execCalled);
    EXPECT_EQ(sm.getCurrentState(), State::kReady);
}

TEST(StateMachineTest, InputExec_TransitionToInvalid_ReturnsFalse)
{
    StateMachine sm(State::kReady);
    bool result = sm.input_exec(Input::kComponentReady);
    EXPECT_FALSE(result);
}

TEST(StateMachineTest, InputExec_NullExecCallback_ReturnsTrue)
{
    StateMachine sm(State::kInvalid);

    sm.callback(Input::kComponentReady, State::kInvalid,
                StateMachine::callback_tuple{nullptr, nullptr});

    bool result = sm.input_exec(Input::kComponentReady);
    EXPECT_TRUE(result);
    EXPECT_EQ(sm.getCurrentState(), State::kReady);
}

TEST(StateMachineTest, InputExec_ExecCallbackReturnsFalse)
{
    StateMachine sm(State::kInvalid);

    // exec callback is looked up using the POST-transition state
    sm.callback(Input::kComponentReady, State::kReady,
                StateMachine::callback_tuple{
                    nullptr,
                    []() -> bool { return false; }
                });

    bool result = sm.input_exec(Input::kComponentReady);
    EXPECT_FALSE(result);
}

TEST(StateMachineTest, Callback_RegistersCallbacks)
{
    StateMachine sm(State::kInvalid);
    bool checkCalled = false;
    bool execCalled = false;

    // check callback is at source state, exec callback at destination state
    sm.callback(Input::kComponentReady, State::kInvalid,
                StateMachine::callback_tuple{
                    [&checkCalled]() -> bool { checkCalled = true; return true; },
                    nullptr
                });
    sm.callback(Input::kComponentReady, State::kReady,
                StateMachine::callback_tuple{
                    nullptr,
                    [&execCalled]() -> bool { execCalled = true; return true; }
                });

    bool result = sm.input_exec(Input::kComponentReady);
    EXPECT_TRUE(result);
    EXPECT_TRUE(checkCalled);
    EXPECT_TRUE(execCalled);
}

TEST(StateMachineTest, SwitchState_CheckCallbackReturnsTrue)
{
    StateMachine sm(State::kInvalid);
    bool checkCalled = false;

    sm.callback(Input::kComponentReady, State::kInvalid,
                StateMachine::callback_tuple{
                    [&checkCalled]() -> bool { checkCalled = true; return true; },
                    nullptr
                });

    auto [state, output] = sm.input(Input::kComponentReady);
    EXPECT_TRUE(checkCalled);
    EXPECT_EQ(state, State::kReady);
    EXPECT_EQ(output, Output::kSuccess);
}

TEST(StateMachineTest, SwitchState_CheckCallbackReturnsFalse)
{
    StateMachine sm(State::kInvalid);

    sm.callback(Input::kComponentReady, State::kInvalid,
                StateMachine::callback_tuple{
                    []() -> bool { return false; },
                    nullptr
                });

    auto [state, output] = sm.input(Input::kComponentReady);
    EXPECT_EQ(state, State::kInvalid);
    EXPECT_EQ(output, Output::kFailure);
    EXPECT_EQ(sm.getCurrentState(), State::kInvalid);
}
