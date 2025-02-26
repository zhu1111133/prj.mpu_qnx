//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#define private public
#include "pipc/transport/DispatchEntry.hpp"
#undef private

#include "pipc/transport/MsgDispatcher.hpp"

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
/** @brief We need an anonymous namespace, FunctionCaller is defined twice. */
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
    static void ReceiveMsg(FunctionCaller& obj, T& socket, uint32_t& msg)
    {
        obj.receiveMsg(socket, msg);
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

/// @defgroup DispatchEntry_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: DispatchEntry_UT
///     :id: TS_UT_DispatchEntry
///     :status: accepted
///     :tests: SC_PIPC_TRANSPORT
///     :tags: test_equi_class, test_interface
///
///     **Test Design**
///
///         Basic function test.
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different partitions are identified and tested for the public methods
///         of the class (e.g. in test case operator_function_call).
///         - **boundary testing**: not applicable. No superior nor inferior limits are involved.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the class are asserted.
///
///
///     .. doxygengroup:: DispatchEntry_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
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
    // Callback
    MsgDispatcher::CallbackType callback1{
        MsgDispatcher::CallbackType::create<decltype(&FunctionCaller::ReceiveMsg<MySocket>),
                                            &FunctionCaller::ReceiveMsg<MySocket>>(caller)};
};

/**
 * @test Check that the members of DispatchEntry are lock-free.
 */
TEST_F(DispatchEntry_UT, LockFree)
{
    ASSERT_TRUE(dispatchEntry.status_.is_lock_free());
}

/**
 * @test Check trySet.
 *
 * We check if the DispatchEntry is NOT empty after the invocation of the set function.
 */
TEST_F(DispatchEntry_UT, trySet)
{
    // Ensure that the DispatchEntry is empty before the invocation of the function set.
    EXPECT_FALSE(dispatchEntry.callbacks[0].isSet());
    EXPECT_FALSE(dispatchEntry.callbacks[1].isSet());

    // Invoke the function set with one callback and check if the first DispatchEntry is not empty and the second is empty.
    EXPECT_TRUE(dispatchEntry.trySet(callback1));
    EXPECT_TRUE(dispatchEntry.callbacks[0].isSet());
    EXPECT_FALSE(dispatchEntry.callbacks[1].isSet());

    // trySet should only succeed once
    EXPECT_FALSE(dispatchEntry.trySet(callback1));
    EXPECT_FALSE(dispatchEntry.trySet(callback1, callback1));

    // reset the entry
    dispatchEntry.reset();

    // Invoke the function set with two callbacks and check if the first DispatchEntry is not empty and the second is
    // not empty.
    EXPECT_TRUE(dispatchEntry.trySet(callback1, callback1));
    EXPECT_TRUE(dispatchEntry.callbacks[0].isSet());
    EXPECT_TRUE(dispatchEntry.callbacks[1].isSet());

    // trySet should only succeed once
    EXPECT_FALSE(dispatchEntry.trySet(callback1, callback1));
    EXPECT_FALSE(dispatchEntry.trySet(callback1));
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
    ASSERT_TRUE(dispatchEntry.trySet(callback1));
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

    // dispatchEntry is not set and called (dispatch fails)
    EXPECT_FALSE(dispatchEntry(myIdx, mySocket, *reinterpret_cast<utils::Placeholder*>(&myMsg)));

    // dispatchEntry is set and called (dispatch succeeds)
    EXPECT_CALL(caller.callback, Call(&mySocket, myMsg));
    ASSERT_TRUE(dispatchEntry.trySet(callback1));
    EXPECT_TRUE(dispatchEntry(myIdx, mySocket, *reinterpret_cast<utils::Placeholder*>(&myMsg)));

    // dispatchEntry is reset and called (dispatch fails)
    dispatchEntry.reset();
    EXPECT_FALSE(dispatchEntry(myIdx, mySocket, *reinterpret_cast<utils::Placeholder*>(&myMsg)));
}

/**
 * @test check reset.
 *
 * Check if the DispatchEntry is empty after the invocation of the reset function.
 */
TEST_F(DispatchEntry_UT, reset)
{
    // First set the DispatchEntry in order to be sure for the effect of the reset function.
    ASSERT_TRUE(dispatchEntry.trySet(callback1, callback1));
    EXPECT_TRUE(dispatchEntry);

    dispatchEntry.reset();
    EXPECT_FALSE(dispatchEntry.callbacks[0].isSet());
    EXPECT_FALSE(dispatchEntry.callbacks[1].isSet());
    EXPECT_FALSE(dispatchEntry);

    dispatchEntry.reset();
    EXPECT_FALSE(dispatchEntry.callbacks[0].isSet());
    EXPECT_FALSE(dispatchEntry.callbacks[1].isSet());
    EXPECT_FALSE(dispatchEntry);
}

} // namespace

} // namespace transport_ut
} // namespace test
