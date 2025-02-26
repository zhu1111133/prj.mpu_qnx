/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "pipc/utils/Command.hpp"
#include "pipc/utils/Placeholder.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <iostream>
#include <memory>

#define TEST_DATA uint64_t

using namespace pipc;
using namespace utils;
using namespace ::testing;

namespace test
{
namespace utils_ut
{
/**
 * @brief List of mocked functions.
 *
 * The list of mocked functions is global, so a lambda without capture can be
 * used to interface it to the command.
 */
std::unique_ptr<MockFunction<void()>> FncWithoutArgs;
std::unique_ptr<MockFunction<void(int)>> FncWithArg;
std::unique_ptr<MockFunction<void(int&)>> MemberFncWithoutArgs;

struct TestClass
{
    static void MemberFncWrapperWithoutArgs(TestClass* obj)
    {
        EXPECT_EQ(obj->testVal, 10);
        FncWithoutArgs->Call();
    }

    static void MemberFncWrapperRefWithoutArgs(TestClass& obj)
    {
        EXPECT_EQ(obj.testVal, 10);
        FncWithoutArgs->Call();
    }

    static void MemberFncWrapperWithArg(TestClass* obj, int arg)
    {
        EXPECT_EQ(obj->testVal, 10);
        FncWithArg->Call(arg);
    }

    static void MemberFncWrapperWithTwoRefs(TestClass* obj, int& arg1, int& arg2)
    {
        EXPECT_EQ(obj->testVal, 10);
        FncWithArg->Call(arg1);
        FncWithArg->Call(arg2);
    }

    void fncWithTwoArgs(int arg0, int arg1)
    {
        FncWithArg->Call(arg0);
        FncWithArg->Call(arg1);
    }

    int testVal = 10;
};

TestClass TestObject;

/**
 * @brief Basic function test.
 */
class T_Command_UT : public testing::Test
{
public:
    T_Command_UT()
    {
        FncWithoutArgs = std::make_unique<MockFunction<void()>>();
        FncWithArg     = std::make_unique<MockFunction<void(int)>>();
    }

    ~T_Command_UT()
    {
        FncWithoutArgs.reset();
        FncWithArg.reset();
    }

    static void FncWithParam(int arg)
    {
        FncWithArg->Call(arg);
    }

    static void FncWithParamRef(int& arg)
    {
        FncWithArg->Call(arg);
    }

    int arg0 = 42;
    int arg1 = 43;
};

/**
 * @test Set up a command with a function without any args.
 */
TEST_F(T_Command_UT, FncWithoutArgs)
{
    EXPECT_CALL(*FncWithoutArgs, Call);
    auto cmd = []() { FncWithoutArgs->Call(); };
    Command<void()> command;
    ASSERT_FALSE(command);
    command.set(cmd);
    ASSERT_TRUE(command);
    command();
}

/**
 * @test Set up a command with a function with one arg.
 */
TEST_F(T_Command_UT, FncWithArg)
{
    EXPECT_CALL(*FncWithArg, Call(arg0));
    auto cmd = [](int arg) { FncWithArg->Call(arg); };
    Command<void(int)> command;
    ASSERT_FALSE(command);
    command.set(cmd);
    ASSERT_TRUE(command);
    command(arg0);
}

/**
 * @test Set up a command with a function with one param.
 */
TEST_F(T_Command_UT, FncWithParam)
{
    // Using a lvalue
    {
        EXPECT_CALL(*FncWithArg, Call(arg0));
        Command<int, void(int)> command;
        ASSERT_FALSE(command);
        command.set(&T_Command_UT::FncWithParam, arg0);
        ASSERT_TRUE(command);
        command();
        command.reset();
        ASSERT_FALSE(command);
    }

    // Using a lvalue reference
    {
        EXPECT_CALL(*FncWithArg, Call(arg0));
        Command<int, void(int&)> command;
        ASSERT_FALSE(command);
        command.set(&T_Command_UT::FncWithParamRef, arg0);
        ASSERT_TRUE(command);
        command();
        command.reset();
        ASSERT_FALSE(command);
    }
}

/**
 * @test Set up a command with a member function wrapper, without any args.
 */
TEST_F(T_Command_UT, MemberFncWrapperWithoutArgs)
{
    // Using a pointer
    {
        Command<void*, void(void*)> cmd{&TestClass::MemberFncWrapperWithoutArgs, &TestObject};
        EXPECT_CALL(*FncWithoutArgs, Call);
        cmd();
    }

    // Using a reference
    {
        Command<void*, void(void*)> cmd;
        cmd.set(&TestClass::MemberFncWrapperRefWithoutArgs, &TestObject);
        EXPECT_CALL(*FncWithoutArgs, Call);
        cmd();
    }
}

/**
 * @test Set up a command with a member function wrapper, one arg.
 */
TEST_F(T_Command_UT, MemberFncWrapperWithArg)
{
    EXPECT_CALL(*FncWithArg, Call(arg0));
    Command<void*, void(void*, int)> command;
    ASSERT_FALSE(command);
    command.set(&TestClass::MemberFncWrapperWithArg, &TestObject);
    ASSERT_TRUE(command);
    command(arg0);
}

/**
 * @test Set up a command with a member function wrapper, two reference args.
 */
TEST_F(T_Command_UT, MemberFncWrapperWithTwoRefs)
{
    EXPECT_CALL(*FncWithArg, Call(arg0));
    EXPECT_CALL(*FncWithArg, Call(arg1));
    Command<void*, void(void*, int&, int&)> command;
    ASSERT_FALSE(command);
    command.set(&TestClass::MemberFncWrapperWithTwoRefs, &TestObject);
    ASSERT_TRUE(command);
    command(arg0, arg1);
}

/**
 * @test Set up a command with a member function, two args.
 */
TEST_F(T_Command_UT, MemberFncWithTwoArgs)
{
    EXPECT_CALL(*FncWithArg, Call(arg0));
    EXPECT_CALL(*FncWithArg, Call(arg1));
    Command<void*, void(void*, int, int)> command;
    ASSERT_FALSE(command);
    command.set<TestClass, &TestClass::fncWithTwoArgs>(&TestObject);
    ASSERT_TRUE(command);
    command(arg0, arg1);
}

/**
 * @test Set up a command with a lambda, two args.
 */
TEST_F(T_Command_UT, LambdaWithTwoArgs)
{
    MockFunction<void(int, int)> mockFunction;
    EXPECT_CALL(mockFunction, Call(arg0, arg1));

    Command<void*, void(void*, int, int)> command{
        [&mockFunction](int arg0, int arg1) { mockFunction.Call(arg0, arg1); }};
    ASSERT_TRUE(command);
    command(arg0, arg1);
}

/**
 * @test Set up a command with a member function, two args.
 *
 * Variant with the Create helper function.
 */
TEST_F(T_Command_UT, MemberFncWithTwoArgs_Create)
{
    EXPECT_CALL(*FncWithArg, Call(arg0));
    EXPECT_CALL(*FncWithArg, Call(arg1));
    auto command{Command<void*, void(void*, int, int)>::Create<TestClass, &TestClass::fncWithTwoArgs>(&TestObject)};
    ASSERT_TRUE(command);
    command(arg0, arg1);
}

/**
 * @test Set up a command with a std function, two args.
 */
TEST_F(T_Command_UT, StdFunctionWithTwoArgs)
{
    MockFunction<void(int, int)> mockFunction;
    EXPECT_CALL(mockFunction, Call(arg0, arg1));

    Command<void*, void(void*, int, int)> command;
    ASSERT_FALSE(command);
    auto tmp = mockFunction.AsStdFunction();
    command.set(tmp);
    ASSERT_TRUE(command);
    command(arg0, arg1);
}

/**
 * @test Set a command from a const command.
 */
TEST_F(T_Command_UT, setFromConstCommand)
{
    Command<void*, void(void*, int, int)> cmd0;
    const Command<void*, void(void*, int, int)> cmd1{};

    cmd0.set(cmd1);
}
} // namespace utils_ut
} // namespace test
