/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#define private public
#include "pipc/transport/DispatchEntry.hpp"
#undef private
#include <functional>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <iostream>

using namespace pipc;
using namespace transport;
using namespace ::testing;

namespace test
{
namespace transport_ut
{
/** @brief We need an anonymuous namespace, FunctionCaller is defined twice. */
namespace
{
class MySocket
{
};

class MyOtherSocket
{
};

/** @brief Function caller prepared for dispatcher registration. */
struct FunctionCaller
{
    /** @brief Wrapper to receive a message. */
    template<typename T>
    static void ReceiveMsg(FunctionCaller& obj, T& socket, uint32_t* msg)
    {
        obj.receiveMsg(socket, *msg);
    }

    /** @brief Receive a message. */
    template<typename T>
    void receiveMsg(T& socket, uint32_t msg)
    {
        callback.AsStdFunction().operator()(&socket, msg);
    }

    /** @brief The mocked function callback. */
    MockFunction<void(void*, uint32_t)> callback;
};

/**
 * @brief Basic function test.
 */
class DispatchEntry_UT : public ::testing::Test
{
public:
    DispatchEntry_UT()
    {
    }

    // Unit under test.
    DispatchEntry dispatchEntry;
    // The mocked function wrapper.
    FunctionCaller caller;
};

/**
 * @test Check that the members of DispatchEntry are lock-free.
 */
TEST_F(DispatchEntry_UT, LockFree)
{
    ASSERT_TRUE(dispatchEntry.callbacks[0].is_lock_free());
    ASSERT_TRUE(dispatchEntry.callbacks[1].is_lock_free());
    ASSERT_TRUE(dispatchEntry.context.is_lock_free());
}

/**
 * @test Check set.
 *
 * We check if the DispatchEntry is NOT empty after the invocation of the set function.
 */
TEST_F(DispatchEntry_UT, set)
{
    // Ensure that the DispatchEntry is empty before the invocation of the function set.
    EXPECT_EQ(dispatchEntry.callbacks[0], nullptr);
    EXPECT_EQ(dispatchEntry.callbacks[1], nullptr);

    // Invoke the function set with two arguments and check if the first DispatchEntry is not empty and the second is empty.
    dispatchEntry.set(&FunctionCaller::ReceiveMsg<MySocket>, caller);

    EXPECT_NE(dispatchEntry.callbacks[0], nullptr);

    // Invoke the function set with three arguments and check if the first DispatchEntry is not empty and the second is
    // not empty.
    dispatchEntry.set(&FunctionCaller::ReceiveMsg<MySocket>, &FunctionCaller::ReceiveMsg<MySocket>, caller);
    EXPECT_NE(dispatchEntry.callbacks[0], nullptr);
    EXPECT_NE(dispatchEntry.callbacks[1], nullptr);
}

/**
 * @test Check operator bool().
 *
 * Check if operator bool() is invoked and returns FALSE when the entry does not contains a dispatch.
 * Check if operator bool() is invoked and returns TRUE when the entry already contains a dispatch.
 */
TEST_F(DispatchEntry_UT, operator_conversion_bool)
{
    EXPECT_FALSE(dispatchEntry);
    dispatchEntry.set(&FunctionCaller::ReceiveMsg<MySocket>, caller);
    EXPECT_TRUE(dispatchEntry);
}

/**
 * @test Check operator().
 *
 * Check if operator() is invoked and returns TRUE if the dispatch is invoked and FALSE if not.
 */
TEST_F(DispatchEntry_UT, operator_function_call)
{
    MySocket mySocket;
    uint32_t myMsg = 33;
    size_t myIdx   = 0;

    EXPECT_FALSE(dispatchEntry(myIdx, mySocket, &myMsg));
    EXPECT_CALL(caller.callback, Call(&mySocket, myMsg));
    dispatchEntry.set(&FunctionCaller::ReceiveMsg<MySocket>, caller);
    EXPECT_TRUE(dispatchEntry(myIdx, mySocket, &myMsg));
}

/**
 * @test check reset.
 *
 * Check if the DispatchEntry is empty after the invocation of the reset function.
 */
TEST_F(DispatchEntry_UT, reset)
{
    // First set the DispatchEntry in order to be sure for the effect of the reset function.
    dispatchEntry.set(&FunctionCaller::ReceiveMsg<MySocket>, &FunctionCaller::ReceiveMsg<MySocket>, caller);

    dispatchEntry.reset();

    EXPECT_TRUE(dispatchEntry.callbacks[0] == nullptr);
    EXPECT_TRUE(dispatchEntry.callbacks[1] == nullptr);
    EXPECT_TRUE(dispatchEntry.context == nullptr);
}

} // namespace

} // namespace transport_ut
} // namespace test
