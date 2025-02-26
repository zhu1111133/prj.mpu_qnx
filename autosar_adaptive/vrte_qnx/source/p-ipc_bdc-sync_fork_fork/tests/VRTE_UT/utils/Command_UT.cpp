//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "mockins/pipc/utils/ErrorHandler.hpp"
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

/// @defgroup Command_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Command_UT
///     :id: TS_UT_Command
///     :status: accepted
///     :tests: SC_PIPC_UTILS
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of StringView.
///
///     **Test Design**
///
///         Construct a new Command instance with different function signatures and test
///         the call operator.
///
///     .. doxygengroup:: Command_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim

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
    static void MemberFncWrapperRefWithoutArgs(TestClass& obj)
    {
        EXPECT_EQ(obj.testVal, 10);
        FncWithoutArgs->Call();
    }

    static void MemberFncWrapperRefWithArg(TestClass& obj, int arg)
    {
        EXPECT_EQ(obj.testVal, 10);
        FncWithArg->Call(arg);
    }

    static void MemberFncWrapperRefWithTwoRefs(TestClass& obj, int& arg1, int& arg2)
    {
        EXPECT_EQ(obj.testVal, 10);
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
class Command_UT : public testing::Test
{
public:
    Command_UT()
    {
        FncWithoutArgs = std::make_unique<MockFunction<void()>>();
        FncWithArg     = std::make_unique<MockFunction<void(int)>>();

        // Redirect the mocks for static functions
        utils::mock::ErrorHandler = &errorHandler;
        Mock::AllowLeak(&errorHandler);
        utils::mock::CallExitInCriticalError = false;
    }

    ~Command_UT()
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

    using CallbackType                  = utils::Command<void(utils::Placeholder&, float&, int*)>;
    using GenericCallbackType           = utils::Command<void(utils::Placeholder&, utils::Placeholder&, void*)>;
    using CallbackTypeWithReturn        = utils::Command<int(utils::Placeholder&, float&, int*)>;
    using GenericCallbackTypeWithReturn = utils::Command<int(utils::Placeholder&, utils::Placeholder&, void*)>;

    class TestClass1
    {
    public:
        MOCK_METHOD(void, fooStatic, (float&, int*));
        MOCK_METHOD(void, foo2Static, (float&, int*));

        MOCK_METHOD(void, foo, (float&, int*));
        MOCK_METHOD(void, foo2, (float&, int*));
        MOCK_METHOD(void, fooConst, (float&, int*), (const));
        MOCK_METHOD(void, testLambda, (float&, int*));

        static void Foo(TestClass1& obj, float& f, int* i)
        {
            obj.fooStatic(f, i);
        }
        static void Foo2(TestClass1& obj, float& f, int* i)
        {
            obj.foo2Static(f, i);
        }

        MOCK_METHOD(int, fooStaticWithReturn, (float&, int*));
        MOCK_METHOD(int, foo2StaticWithReturn, (float&, int*));

        MOCK_METHOD(int, fooWithReturn, (float&, int*));
        MOCK_METHOD(int, foo2WithReturn, (float&, int*));
        MOCK_METHOD(int, fooConstWithReturn, (float&, int*), (const));
        MOCK_METHOD(int, testLambdaWithReturn, (float&, int*));

        static int FooWithReturn(TestClass1& obj, float& f, int* i)
        {
            return obj.fooStaticWithReturn(f, i);
        }
        static int Foo2WithReturn(TestClass1& obj, float& f, int* i)
        {
            return obj.foo2StaticWithReturn(f, i);
        }
    };

    class TestClass2
    {
    public:
        MOCK_METHOD(void, barStatic, (float&, int*));
        MOCK_METHOD(void, bar, (float&, int*));
        MOCK_METHOD(void, testLambda2, (float&, int*));

        static void Bar(TestClass2& obj, float& f, int* i)
        {
            obj.barStatic(f, i);
        }

        MOCK_METHOD(int, barStaticWithReturn, (float&, int*));
        MOCK_METHOD(int, barWithReturn, (float&, int*));
        MOCK_METHOD(int, testLambda2WithReturn, (float&, int*));

        static int BarWithReturn(TestClass2& obj, float& f, int* i)
        {
            return obj.barStaticWithReturn(f, i);
        }
    };

    int arg0 = 42;
    int arg1 = 43;
    /** @brief Mocked error callback. */
    utils::mock::Mock_ErrorHandler errorHandler;
};

/// @addtogroup Command_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Set up a command with a function with one param.**
///
/// **Test Steps**
///  1. Instantiate Command
///  2. Create command for function with parameter as reference
///  3. Call the command
///  4. Reset command
///
/// **Expected Result:**
///  1. Command operator bool is false
///  2. Command operator bool is true
///  3. Command call is correct
///  4. Command operator bool is false
///
/// @endverbatim
TEST_F(Command_UT, FncWithParam)
{
    // Using a lvalue reference
    {
        using CommandType = Command<void(int&)>;

        EXPECT_CALL(*FncWithArg, Call(arg0));
        CommandType command{};
        ASSERT_FALSE(command);
        command.set(CommandType::create<decltype(&Command_UT::FncWithParamRef), &Command_UT::FncWithParamRef>(arg0));
        ASSERT_TRUE(command);
        command();
        command.reset();
        ASSERT_FALSE(command);
    }
}

/// @addtogroup Command_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Set up a command with a member function wrapper, without any args.**
///
/// **Test Steps**
///  1. Create command for function without parameters
///  2. Call the command
///
/// **Expected Result:**
///  1. Command call is correct
///
/// @endverbatim
TEST_F(Command_UT, MemberFncWrapperWithoutArgs)
{
    // Using a reference
    {
        using CommandType = Command<void(utils::Placeholder&)>;

        CommandType cmd{};
        cmd.set(CommandType::create<decltype(&TestClass::MemberFncWrapperRefWithoutArgs),
                                    &TestClass::MemberFncWrapperRefWithoutArgs>(TestObject));
        EXPECT_CALL(*FncWithoutArgs, Call);
        cmd();
    }
}

/// @addtogroup Command_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Set up a command with a member function wrapper, one arg.**
///
/// **Test Steps**
///  1. Create command with a member function wrapper, one arg
///  2. Call the command
///
/// **Expected Result:**
///  1. Command call is correct
///
/// @endverbatim
TEST_F(Command_UT, MemberFncWrapperRefWithArg)
{
    using CommandType = Command<void(utils::Placeholder&, int)>;

    EXPECT_CALL(*FncWithArg, Call(arg0));
    CommandType command{};
    ASSERT_FALSE(command);
    command.set(
        CommandType::create<decltype(&TestClass::MemberFncWrapperRefWithArg), &TestClass::MemberFncWrapperRefWithArg>(
            TestObject));
    ASSERT_TRUE(command);
    command(arg0);
}

/// @addtogroup Command_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Set up a command with a member function wrapper, two reference args.**
///
/// **Test Steps**
///  1. Create command with a member function wrapper, two reference args
///  2. Call the command
///
/// **Expected Result:**
///  1. Command call is correct
///
/// @endverbatim
TEST_F(Command_UT, MemberFncWrapperRefWithTwoRefs)
{
    using CommandType = Command<void(utils::Placeholder&, int&, int&)>;

    EXPECT_CALL(*FncWithArg, Call(arg0));
    EXPECT_CALL(*FncWithArg, Call(arg1));
    CommandType command{};
    ASSERT_FALSE(command);
    command.set(CommandType::create<decltype(&TestClass::MemberFncWrapperRefWithTwoRefs),
                                    &TestClass::MemberFncWrapperRefWithTwoRefs>(TestObject));
    ASSERT_TRUE(command);
    command(arg0, arg1);
}

/// @addtogroup Command_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Set up a command with a member function, two args.**
///
/// **Test Steps**
///  1. Create command with a member function, two args
///  2. Call the command
///
/// **Expected Result:**
///  1. Command call is correct
///
/// @endverbatim
TEST_F(Command_UT, MemberFncWithTwoArgs)
{
    using CommandType = Command<void(utils::Placeholder&, int, int)>;

    EXPECT_CALL(*FncWithArg, Call(arg0));
    EXPECT_CALL(*FncWithArg, Call(arg1));
    CommandType command{};
    ASSERT_FALSE(command);
    command.set(CommandType::create<decltype(&TestClass::fncWithTwoArgs), &TestClass::fncWithTwoArgs>(TestObject));
    ASSERT_TRUE(command);
    command(arg0, arg1);
}

/// @addtogroup Command_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Set up a command using the constructor with a lambda without capture, two args.**
///
/// **Test Steps**
///  1. Create command using the constructor with a lambda without capture, two args
///  2. Call the command
///
/// **Expected Result:**
///  1. Command call is correct
///
/// @endverbatim
TEST_F(Command_UT, ConstructorLambdaWithTwoArgs)
{
    using CommandType      = Command<void(utils::Placeholder&, int, int)>;
    using MockFunctionType = MockFunction<void(int, int)>;

    MockFunctionType mockFunction;
    EXPECT_CALL(mockFunction, Call(arg0, arg1));

    CommandType command{CreateWithLambda{},
                        [](MockFunctionType& func, int arg0, int arg1) { func.Call(arg0, arg1); },
                        mockFunction};
    ASSERT_TRUE(command);
    command(arg0, arg1);
}

/// @addtogroup Command_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Set up a command with a lambda without capture, two args.**
///
/// **Test Steps**
///  1. Create command with a lambda without capture, two args
///  2. Call the command
///
/// **Expected Result:**
///  1. Command call is correct
///
/// @endverbatim
TEST_F(Command_UT, LambdaWithTwoArgs)
{
    using CommandType      = Command<void(utils::Placeholder&, int, int)>;
    using MockFunctionType = MockFunction<void(int, int)>;

    MockFunctionType mockFunction;
    EXPECT_CALL(mockFunction, Call(arg0, arg1));

    auto command = CommandType::create([](MockFunctionType& func, int arg0, int arg1) { func.Call(arg0, arg1); },
                                       mockFunction);
    ASSERT_TRUE(command);
    command(arg0, arg1);
}

/// @addtogroup Command_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Set up a command with a member function, two args. Variant with the Create helper function.**
///
/// **Test Steps**
///  1. Create command with a member function, two args.
///  2. Call the command
///
/// **Expected Result:**
///  1. Command call is correct
///
/// @endverbatim
TEST_F(Command_UT, MemberFncWithTwoArgs_Create)
{
    using CommandType = Command<void(utils::Placeholder&, int, int)>;

    EXPECT_CALL(*FncWithArg, Call(arg0));
    EXPECT_CALL(*FncWithArg, Call(arg1));
    auto command = CommandType::create<decltype(&TestClass::fncWithTwoArgs), &TestClass::fncWithTwoArgs>(TestObject);
    ASSERT_TRUE(command);
    command(arg0, arg1);
}

/// @addtogroup Command_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Set a command from a const command.**
///
/// **Test Steps**
///  1. Create command from a const command.
///  2. Call the command
///
/// **Expected Result:**
///  1. Command call is correct
///
/// @endverbatim
TEST_F(Command_UT, setFromConstCommand)
{
    using CommandType = Command<void(utils::Placeholder&, int, int)>;

    CommandType cmd0{};
    const CommandType cmd1{};

    cmd0.set(cmd1);
}

/// @addtogroup Command_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Command with bound first argument as reference, with specific signature.**
///
/// **Test Steps**
///  1. Create an array with 2 callbacks for 2 different methods
///  2. Call the callback with different arguments
///  3. Reset the callback
///
/// **Expected Result:**
///  1. Expect that the callback is set (method 'isSet')
///  2. Expect that the method set as callback is called with the correct arguments
///  3. Expect that the callback is not set after reset().
///
/// @endverbatim
TEST_F(Command_UT, TestWithReference)
{
    struct TestData
    {
        CallbackType callback;
        float f;
        int i;
    };

    TestClass1 c1{};
    TestClass2 c2{};

    std::vector<TestData> testData{
        // static member functions
        {CallbackType::create<decltype(&TestClass1::Foo), &TestClass1::Foo>(c1), 2.5f, 5},
        {CallbackType::create<decltype(&TestClass2::Bar), &TestClass2::Bar>(c2), 3.5f, 7},
        // member function
        {CallbackType::create<decltype(&TestClass1::foo), &TestClass1::foo>(c1), 4.7f, 9},
        {CallbackType::create<decltype(&TestClass2::bar), &TestClass2::bar>(c2), 5.2f, 8},
        // const member function
        {CallbackType::create<decltype(&TestClass1::fooConst), &TestClass1::fooConst>(c1), 6.1f, 2},
        // lambda with same signature as the generic signature
        {CallbackType::create(
             [](utils::Placeholder& obj, float& f, int* i) {
                 TestClass1& c{reinterpret_cast<TestClass1&>(obj)};
                 c.testLambda(f, i);
             },
             c1),
         7.9f,
         55},
        // constructor with lambda with same signature as the generic signature
        {CallbackType{utils::CreateWithLambda{},
                      [](utils::Placeholder& obj, float& f, int* i) {
                          TestClass1& c{reinterpret_cast<TestClass1&>(obj)};
                          c.testLambda(f, i);
                      },
                      c1},
         7.98f,
         56},
        // lambda with different signature
        {CallbackType::create([](TestClass2& obj, float& f, int* i) { obj.testLambda2(f, i); }, c2), 10.33f, 77},
        // constructor with lambda with different signature
        {CallbackType{utils::CreateWithLambda{}, [](TestClass2& obj, float& f, int* i) { obj.testLambda2(f, i); }, c2},
         10.34f,
         78},
    };

    InSequence s;
    EXPECT_CALL(c1, fooStatic(testData[0].f, &testData[0].i)).Times(1);
    EXPECT_CALL(c2, barStatic(testData[1].f, &testData[1].i)).Times(1);
    EXPECT_CALL(c1, foo(testData[2].f, &testData[2].i)).Times(1);
    EXPECT_CALL(c2, bar(testData[3].f, &testData[3].i)).Times(1);
    EXPECT_CALL(c1, fooConst(testData[4].f, &testData[4].i)).Times(1);
    EXPECT_CALL(c1, testLambda(testData[5].f, &testData[5].i)).Times(1);
    EXPECT_CALL(c1, testLambda(testData[6].f, &testData[6].i)).Times(1);
    EXPECT_CALL(c2, testLambda2(testData[7].f, &testData[7].i)).Times(1);
    EXPECT_CALL(c2, testLambda2(testData[8].f, &testData[8].i)).Times(1);

    size_t index = 0;
    for (auto& data : testData)
    {
        EXPECT_TRUE(data.callback.isSet()) << "Index: " << index;
        EXPECT_TRUE(data.callback) << "Index: " << index;
        data.callback(data.f, &data.i);

        data.callback.reset();
        EXPECT_FALSE(data.callback.isSet()) << "Index: " << index;
        EXPECT_FALSE(data.callback) << "Index: " << index;

        ++index;
    }
}

/// @addtogroup Command_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Command with bound first argument as reference, with specific signature, with a return value.**
///
/// **Test Steps**
///  1. Create an array with 2 callbacks for 2 different methods
///  2. Call the callback with different arguments
///  3. Reset the callback
///
/// **Expected Result:**
///  1. Expect that the callback is set (method 'isSet')
///  2. Expect that the method set as callback is called with the correct arguments
///  3. Expect that the callback is not set after reset().
///
/// @endverbatim
TEST_F(Command_UT, TestWithReferenceWithReturn)
{
    using CallbackType = CallbackTypeWithReturn;

    struct TestData
    {
        CallbackType callback;
        float f;
        int i;
        int ret;
    };

    TestClass1 c1{};
    TestClass2 c2{};

    std::vector<TestData> testData{
        // static member functions
        {CallbackType::create<decltype(&TestClass1::FooWithReturn), &TestClass1::FooWithReturn>(c1), 2.5f, 5, 6},
        {CallbackType::create<decltype(&TestClass2::BarWithReturn), &TestClass2::BarWithReturn>(c2), 3.5f, 7, 9},
        // member function
        {CallbackType::create<decltype(&TestClass1::fooWithReturn), &TestClass1::fooWithReturn>(c1), 4.7f, 9, 15},
        {CallbackType::create<decltype(&TestClass2::barWithReturn), &TestClass2::barWithReturn>(c2), 5.2f, 8, 17},
        // const member function
        {CallbackType::create<decltype(&TestClass1::fooConstWithReturn), &TestClass1::fooConstWithReturn>(c1),
         6.1f,
         2,
         29},
        // lambda with same signature as the generic signature
        {CallbackType::create(
             [](utils::Placeholder& obj, float& f, int* i) {
                 TestClass1& c{reinterpret_cast<TestClass1&>(obj)};
                 return c.testLambdaWithReturn(f, i);
             },
             c1),
         7.9f,
         55,
         56},
        // constructor with lambda with same signature as the generic signature
        {CallbackType{utils::CreateWithLambda{},
                      [](utils::Placeholder& obj, float& f, int* i) {
                          TestClass1& c{reinterpret_cast<TestClass1&>(obj)};
                          return c.testLambdaWithReturn(f, i);
                      },
                      c1},
         7.98f,
         57,
         58},
        // lambda with different signature
        {CallbackType::create([](TestClass2& obj, float& f, int* i) { return obj.testLambda2WithReturn(f, i); }, c2),
         10.33f,
         77,
         99},
        // constructor with lambda with different signature
        {CallbackType{utils::CreateWithLambda{},
                      [](TestClass2& obj, float& f, int* i) { return obj.testLambda2WithReturn(f, i); },
                      c2},
         10.34f,
         78,
         98},
    };

    InSequence s;
    EXPECT_CALL(c1, fooStaticWithReturn(testData[0].f, &testData[0].i)).WillOnce(Return(testData[0].ret));
    EXPECT_CALL(c2, barStaticWithReturn(testData[1].f, &testData[1].i)).WillOnce(Return(testData[1].ret));
    EXPECT_CALL(c1, fooWithReturn(testData[2].f, &testData[2].i)).WillOnce(Return(testData[2].ret));
    EXPECT_CALL(c2, barWithReturn(testData[3].f, &testData[3].i)).WillOnce(Return(testData[3].ret));
    EXPECT_CALL(c1, fooConstWithReturn(testData[4].f, &testData[4].i)).WillOnce(Return(testData[4].ret));
    EXPECT_CALL(c1, testLambdaWithReturn(testData[5].f, &testData[5].i)).WillOnce(Return(testData[5].ret));
    EXPECT_CALL(c1, testLambdaWithReturn(testData[6].f, &testData[6].i)).WillOnce(Return(testData[6].ret));
    EXPECT_CALL(c2, testLambda2WithReturn(testData[7].f, &testData[7].i)).WillOnce(Return(testData[7].ret));
    EXPECT_CALL(c2, testLambda2WithReturn(testData[8].f, &testData[8].i)).WillOnce(Return(testData[8].ret));

    size_t index = 0;
    for (auto& data : testData)
    {
        EXPECT_TRUE(data.callback.isSet()) << "Index: " << index;
        EXPECT_TRUE(data.callback) << "Index: " << index;
        data.callback(data.f, &data.i);

        data.callback.reset();
        EXPECT_FALSE(data.callback.isSet()) << "Index: " << index;
        EXPECT_FALSE(data.callback) << "Index: " << index;

        ++index;
    }
}

/// @addtogroup Command_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Command with bound first argument as reference, with a generic signature.**
///
/// **Test Steps**
///  1. Create an array with 2 callbacks for 2 different methods
///  2. Call the callback with different arguments
///  3. Reset the callback
///
/// **Expected Result:**
///  1. Expect that the callback is set (method 'isSet')
///  2. Expect that the method set as callback is called with the correct arguments
///  3. Expect that the callback is not set after reset().
///
/// @endverbatim
TEST_F(Command_UT, TestWithReferenceGeneric)
{
    using CallbackType = GenericCallbackType;

    struct TestData
    {
        CallbackType callback;
        float f;
        int i;
    };

    TestClass1 c1{};
    TestClass2 c2{};

    std::vector<TestData> testData{
        // static member functions
        {CallbackType::create<decltype(&TestClass1::Foo), &TestClass1::Foo>(c1), 2.5f, 5},
        {CallbackType::create<decltype(&TestClass2::Bar), &TestClass2::Bar>(c2), 3.5f, 7},
        // member function
        {CallbackType::create<decltype(&TestClass1::foo), &TestClass1::foo>(c1), 4.7f, 9},
        {CallbackType::create<decltype(&TestClass2::bar), &TestClass2::bar>(c2), 5.2f, 8},
        // const member function
        {CallbackType::create<decltype(&TestClass1::fooConst), &TestClass1::fooConst>(c1), 6.1f, 2},
        // lambda with same signature as the generic signature
        {CallbackType::create(
             [](utils::Placeholder& obj, float& f, int* i) {
                 TestClass1& c{reinterpret_cast<TestClass1&>(obj)};
                 c.testLambda(f, i);
             },
             c1),
         7.9f,
         55},
        // constructor with lambda with same signature as the generic signature
        {CallbackType{utils::CreateWithLambda{},
                      [](utils::Placeholder& obj, float& f, int* i) {
                          TestClass1& c{reinterpret_cast<TestClass1&>(obj)};
                          c.testLambda(f, i);
                      },
                      c1},
         7.98f,
         56},
        // lambda with different signature
        {CallbackType::create([](TestClass2& obj, float& f, int* i) { obj.testLambda2(f, i); }, c2), 10.33f, 77},
        // constructor with lambda with different signature
        {CallbackType{utils::CreateWithLambda{}, [](TestClass2& obj, float& f, int* i) { obj.testLambda2(f, i); }, c2},
         10.34f,
         78},
    };

    InSequence s;
    EXPECT_CALL(c1, fooStatic(testData[0].f, &testData[0].i)).Times(1);
    EXPECT_CALL(c2, barStatic(testData[1].f, &testData[1].i)).Times(1);
    EXPECT_CALL(c1, foo(testData[2].f, &testData[2].i)).Times(1);
    EXPECT_CALL(c2, bar(testData[3].f, &testData[3].i)).Times(1);
    EXPECT_CALL(c1, fooConst(testData[4].f, &testData[4].i)).Times(1);
    EXPECT_CALL(c1, testLambda(testData[5].f, &testData[5].i)).Times(1);
    EXPECT_CALL(c1, testLambda(testData[6].f, &testData[6].i)).Times(1);
    EXPECT_CALL(c2, testLambda2(testData[7].f, &testData[7].i)).Times(1);
    EXPECT_CALL(c2, testLambda2(testData[8].f, &testData[8].i)).Times(1);

    size_t index = 0;
    for (auto& data : testData)
    {
        EXPECT_TRUE(data.callback.isSet()) << "Index: " << index;
        EXPECT_TRUE(data.callback) << "Index: " << index;
        data.callback(data.f, &data.i);

        data.callback.reset();
        EXPECT_FALSE(data.callback.isSet()) << "Index: " << index;
        EXPECT_FALSE(data.callback) << "Index: " << index;

        ++index;
    }
}

/// @addtogroup Command_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Command with bound first argument as reference, with generic signature, with a return value.**
///
/// **Test Steps**
///  1. Create an array with 2 callbacks for 2 different methods
///  2. Call the callback with different arguments
///  3. Reset the callback
///
/// **Expected Result:**
///  1. Expect that the callback is set (method 'isSet')
///  2. Expect that the method set as callback is called with the correct arguments
///  3. Expect that the callback is not set after reset().
///
/// @endverbatim
TEST_F(Command_UT, TestWithReferenceGenericWithReturn)
{
    using CallbackType = GenericCallbackTypeWithReturn;

    struct TestData
    {
        CallbackType callback;
        float f;
        int i;
        int ret;
    };

    TestClass1 c1{};
    TestClass2 c2{};

    std::vector<TestData> testData{
        // static member functions
        {CallbackType::create<decltype(&TestClass1::FooWithReturn), &TestClass1::FooWithReturn>(c1), 2.5f, 5, 6},
        {CallbackType::create<decltype(&TestClass2::BarWithReturn), &TestClass2::BarWithReturn>(c2), 3.5f, 7, 9},
        // member function
        {CallbackType::create<decltype(&TestClass1::fooWithReturn), &TestClass1::fooWithReturn>(c1), 4.7f, 9, 15},
        {CallbackType::create<decltype(&TestClass2::barWithReturn), &TestClass2::barWithReturn>(c2), 5.2f, 8, 17},
        // const member function
        {CallbackType::create<decltype(&TestClass1::fooConstWithReturn), &TestClass1::fooConstWithReturn>(c1),
         6.1f,
         2,
         29},
        // lambda with same signature as the generic signature
        {CallbackType::create(
             [](utils::Placeholder& obj, float& f, int* i) {
                 TestClass1& c{reinterpret_cast<TestClass1&>(obj)};
                 return c.testLambdaWithReturn(f, i);
             },
             c1),
         7.9f,
         55,
         56},
        // constructor with lambda with same signature as the generic signature
        {CallbackType{utils::CreateWithLambda{},
                      [](utils::Placeholder& obj, float& f, int* i) {
                          TestClass1& c{reinterpret_cast<TestClass1&>(obj)};
                          return c.testLambdaWithReturn(f, i);
                      },
                      c1},
         7.98f,
         57,
         58},
        // lambda with different signature
        {CallbackType::create([](TestClass2& obj, float& f, int* i) { return obj.testLambda2WithReturn(f, i); }, c2),
         10.33f,
         77,
         99},
        // constructor with lambda with different signature
        {CallbackType{utils::CreateWithLambda{},
                      [](TestClass2& obj, float& f, int* i) { return obj.testLambda2WithReturn(f, i); },
                      c2},
         10.34f,
         78,
         98},
    };

    InSequence s;
    EXPECT_CALL(c1, fooStaticWithReturn(testData[0].f, &testData[0].i)).WillOnce(Return(testData[0].ret));
    EXPECT_CALL(c2, barStaticWithReturn(testData[1].f, &testData[1].i)).WillOnce(Return(testData[1].ret));
    EXPECT_CALL(c1, fooWithReturn(testData[2].f, &testData[2].i)).WillOnce(Return(testData[2].ret));
    EXPECT_CALL(c2, barWithReturn(testData[3].f, &testData[3].i)).WillOnce(Return(testData[3].ret));
    EXPECT_CALL(c1, fooConstWithReturn(testData[4].f, &testData[4].i)).WillOnce(Return(testData[4].ret));
    EXPECT_CALL(c1, testLambdaWithReturn(testData[5].f, &testData[5].i)).WillOnce(Return(testData[5].ret));
    EXPECT_CALL(c1, testLambdaWithReturn(testData[6].f, &testData[6].i)).WillOnce(Return(testData[6].ret));
    EXPECT_CALL(c2, testLambda2WithReturn(testData[7].f, &testData[7].i)).WillOnce(Return(testData[7].ret));
    EXPECT_CALL(c2, testLambda2WithReturn(testData[8].f, &testData[8].i)).WillOnce(Return(testData[8].ret));

    size_t index = 0;
    for (auto& data : testData)
    {
        EXPECT_TRUE(data.callback.isSet()) << "Index: " << index;
        EXPECT_TRUE(data.callback) << "Index: " << index;
        data.callback(data.f, &data.i);

        data.callback.reset();
        EXPECT_FALSE(data.callback.isSet()) << "Index: " << index;
        EXPECT_FALSE(data.callback) << "Index: " << index;

        ++index;
    }
}

/// @addtogroup Command_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: FunctionCast equality operator.**
///
/// **Test Steps**
///  For Command with references and with pointers each:
///
///     1. Create 2 instances with same callback and same argument 0.
///     2. Create 2 instances with same callback but different argument 0.
///     3. Create 2 instances with different callback but same argument 0.
///
/// **Expected Result:**
///  1. Expect instances to be equal if and only if callback and argument 0 are the same
///  2. Expect instances to be equal if and only if callbacks are the same
///
/// @endverbatim
TEST_F(Command_UT, TestFunctionCastEquality)
{
    {
        // test Command with references
        using CallbackType = GenericCallbackType;

        TestClass1 c1{};
        TestClass1 c2{};

        {
            // test equality with same callback and same argument
            CallbackType callback1{CallbackType::create<decltype(&TestClass1::Foo), &TestClass1::Foo>(c1)};
            CallbackType callback2{CallbackType::create<decltype(&TestClass1::Foo), &TestClass1::Foo>(c1)};
            EXPECT_TRUE(callback1 == callback2);
        }
        {
            // test non-equality with different callback but same argument
            CallbackType callback1{CallbackType::create<decltype(&TestClass1::Foo), &TestClass1::Foo>(c1)};
            CallbackType callback2{CallbackType::create<decltype(&TestClass1::Foo2), &TestClass1::Foo2>(c1)};
            EXPECT_FALSE(callback1 == callback2);
        }
        {
            // test non-equality with same callback but different argument
            CallbackType callback1{CallbackType::create<decltype(&TestClass1::Foo), &TestClass1::Foo>(c1)};
            CallbackType callback2{CallbackType::create<decltype(&TestClass1::Foo), &TestClass1::Foo>(c2)};
            EXPECT_FALSE(callback1 == callback2);
        }
    }
}

/// @addtogroup Command_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: FunctionCast equality operator.**
///
/// **Test Steps**
///  1. Create a Command
///  2. Set a new function to it and call it
///  3. Set another new function to it and call it
///
/// **Expected Result:**
///  1. Expect instances to be equal if and only if callback and argument 0 are the same
///  2. Expect instances to be equal if and only if callbacks are the same
///
/// @endverbatim
TEST_F(Command_UT, TestSet)
{
    TestClass1 c1{};
    TestClass2 c2{};
    float f{7.5f};
    int i{3};

    CallbackType cb{};
    EXPECT_FALSE(cb);

    cb.set(CallbackType::create<decltype(&TestClass1::foo), &TestClass1::foo>(c1));
    EXPECT_TRUE(cb);

    {
        EXPECT_CALL(c1, foo(_, _)).Times(1);
        cb(f, &i);
    }

    cb.set(CallbackType::create<decltype(&TestClass2::bar), &TestClass2::bar>(c2));
    EXPECT_TRUE(cb);

    {
        EXPECT_CALL(c2, bar(_, _)).Times(1);
        cb(f, &i);
    }
}

} // namespace utils_ut
} // namespace test
