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

// Mockins
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/utils/ErrorHandler.hpp"

// Unit Under Test
#define private public
#include "Runtime.cpp"
#include "pipc/transport/MsgDispatcher.hpp"
#undef private

// Other includes
#include "pipc/transport/Message.hpp"

#include <functional>
#include <gtest/gtest.h>
#include <iostream>

using namespace pipc;
using namespace transport;
using namespace network::mock;
using namespace utils;
using namespace ::testing;

namespace test
{
namespace transport_ut
{
template<typename T>
using Msg = transport::Message<T>;

/** @brief We need an anonymous namespace, FunctionCaller is defined twice. */
namespace
{
/** @brief Function caller prepared for dispatcher registration. */
struct FunctionCaller
{
    FunctionCaller(uint32_t val) : expectedValue(val)
    {
    }

    /** @brief Wrapper to receive a message. */
    static void Receive(FunctionCaller& obj, Mock_TISocket& socket, Msg<uint32_t>& msg)
    {
        obj.receive(socket, msg);
    }

    /** @brief Receive a message. */
    void receive(Mock_TISocket& socket, Msg<uint32_t>& msg)
    {
        static_cast<void>(socket);
        EXPECT_EQ(msg.payload(), expectedValue);
        callback.AsStdFunction().operator()();
    }

    /** @brief Wrapper to receive a datagram. */
    static void ReceiveDatagram(FunctionCaller& obj, Mock_TISocket& socket, Msg<uint32_t>& msg)
    {
        obj.receiveDatagram(socket, msg);
    }

    /** @brief Receive a datagram. */
    void receiveDatagram(Mock_TISocket& socket, Msg<uint32_t>& value)
    {
        static_cast<void>(socket);
        EXPECT_EQ(value.payload(), expectedValue);
        dataCallback.AsStdFunction().operator()();
    }

    /** @brief The mocked function callback. */
    MockFunction<void()> callback;
    /** @brief The mocked function callback for a datagram. */
    MockFunction<void()> dataCallback;
    /** @brief The expected message content. */
    uint32_t expectedValue;
};

/// @defgroup MsgDispatcher_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MsgDispatcher_UT
///     :id: TS_UT_MsgDispatcher
///     :status: accepted
///     :tests: SC_PIPC_TRANSPORT
///     :tags: test_equi_class, test_boundary, test_interface
///
///     **Test Design**
///
///         Basic function test.
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the class (e.g. in test case registerCbk_OK).
///         - **boundary testing**: applicable. Different superior or inferior limits are tested (e.g. in test case registerCbk_Errors).
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the class are asserted.
///
///
///     .. doxygengroup:: MsgDispatcher_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class MsgDispatcher_UT : public ::testing::Test
{
public:
    using TestDispatcher = pipc::transport::internal::MsgDispatcher<2U, 2U>;

    MsgDispatcher_UT()
    {
        // Initial table shall be empty
        for (size_t i = 0; i < 4U; i++)
        {
            EXPECT_FALSE(dispatcher.dispatchTable_[i].callbacks[0].isSet());
            EXPECT_FALSE(dispatcher.dispatchTable_[i].callbacks[1].isSet());
            EXPECT_FALSE(dispatcher.dispatchTable_[i]);
        }
    }

    /** @brief The mocked socket. */
    Mock_TISocket socket;
    /** @brief Unit under test. */
    TestDispatcher dispatcher;
    /** @brief The mocked function wrapper. */
    FunctionCaller caller{42};

    MsgDispatcher::CallbackType callbackReceive{
        MsgDispatcher::CallbackType::create<decltype(&FunctionCaller::Receive), &FunctionCaller::Receive>(caller)};
    MsgDispatcher::CallbackType callbackReceiveDatagram{
        MsgDispatcher::CallbackType::create<decltype(&FunctionCaller::ReceiveDatagram), &FunctionCaller::ReceiveDatagram>(
            caller)};
};

/**
 * @test Calling getNextDynamicPort.
 */
TEST_F(MsgDispatcher_UT, getNextDynamicPort)
{
    // Start with the first dynamic port
    Port port = TestDispatcher::GetStaticPorts();

    // Incrementing once shall return the other port
    port = dispatcher.getNextDynamicPort(port);
    ASSERT_EQ(port, TestDispatcher::GetStaticPorts() + 1);

    // Incrementing again shall return the first port
    port = dispatcher.getNextDynamicPort(port);
    ASSERT_EQ(port, TestDispatcher::GetStaticPorts());
}

/**
 * @test Calling registerCbk() without errors.
 */
TEST_F(MsgDispatcher_UT, registerCbk_OK)
{
    // Registering (one callback) shall assign the first port
    auto port = dispatcher.registerCbk(callbackReceive);
    ASSERT_EQ(port, TestDispatcher::GetStaticPorts());
    ASSERT_EQ(dispatcher.dispatchTable_[port].callbacks[0], callbackReceive);

    // Registering (two callbacks) shall assign the next port
    port = dispatcher.registerCbk(callbackReceive, callbackReceiveDatagram);
    ASSERT_EQ(port, TestDispatcher::GetStaticPorts() + 1);
    ASSERT_EQ(dispatcher.dispatchTable_[port].callbacks[0], callbackReceive);
    ASSERT_EQ(dispatcher.dispatchTable_[port].callbacks[1], callbackReceiveDatagram);

    // Unregistering a callback shall reset the dispatch entry
    dispatcher.unregisterCbk(port);
    ASSERT_FALSE(dispatcher.dispatchTable_[port].callbacks[0].isSet());
    ASSERT_FALSE(dispatcher.dispatchTable_[port].callbacks[1].isSet());
    ASSERT_FALSE(dispatcher.dispatchTable_[port]);

    // Registering it again shall reuse the port
    port = dispatcher.registerCbk(callbackReceive, callbackReceiveDatagram);
    ASSERT_EQ(port, TestDispatcher::GetStaticPorts() + 1);
    ASSERT_EQ(dispatcher.dispatchTable_[port].callbacks[0], callbackReceive);
    ASSERT_EQ(dispatcher.dispatchTable_[port].callbacks[1], callbackReceiveDatagram);
}

/**
 * @test Calling registerCbk with invalid scenarios
 */
TEST_F(MsgDispatcher_UT, registerCbk_Errors)
{
    // Registering a callback for an out of range static port
    Port port = static_cast<Port>(TestDispatcher::GetStaticPorts());
    ASSERT_EQ(dispatcher.registerCbk(port, callbackReceive), ReturnCode::kPortOutOfBounds);

    // Registering two callbacks for the same static port, second time should fail
    port = 1U;
    ASSERT_FALSE(dispatcher.dispatchTable_[port]);
    ASSERT_EQ(dispatcher.registerCbk(port, callbackReceive), ReturnCode::kOk);
    ASSERT_EQ(dispatcher.registerCbk(port, callbackReceive), ReturnCode::kPortInUse);

    // Registering a callback when all the ports are already used
    static_cast<void>(dispatcher.registerCbk(callbackReceive));
    static_cast<void>(dispatcher.registerCbk(callbackReceive));
    // TODO: Critical error to be called by the API user
    // ASSERT_EQ(dispatcher.registerCbk(callbackReceive), INVALID_PORT);
    EXPECT_DEATH(dispatcher.registerCbk(callbackReceive), "");
}

/**
 * @test Calling receive.
 */
TEST_F(MsgDispatcher_UT, receive)
{
    // Register a callback and receive a message on its port
    auto port = dispatcher.registerCbk(callbackReceive, callbackReceiveDatagram);
    Msg<uint32_t> msg;
    auto& tmp = *reinterpret_cast<utils::Placeholder*>(&msg);

    // Dispatch as control message
    msg.header().dstPort = transport::MakePort(port);
    msg.payload()        = 42;
    EXPECT_CALL(caller.callback, Call());
    ASSERT_EQ(dispatcher.receive(socket, tmp), ReturnCode::kOk);

    // Dispatch as datagram
    msg.header().dstPort |= 1;
    EXPECT_CALL(caller.dataCallback, Call());
    ASSERT_EQ(dispatcher.receive(socket, tmp), ReturnCode::kOk);

    // Unregister and dispatch on the unregistered port
    dispatcher.unregisterCbk(port);
    ASSERT_EQ(dispatcher.receive(socket, tmp), ReturnCode::kTransportError);

    // Dispatch on an unknown port
    msg.header().dstPort = MakePort(static_cast<Port>(port + 1U));
    ASSERT_EQ(dispatcher.receive(socket, tmp), ReturnCode::kTransportError);

    // Dispatch on an OOB port
    msg.header().dstPort = MakePort(static_cast<Port>(port + TestDispatcher::GetStaticPorts() + PIPC_MAX_DYNAMIC_PORTS));
    ASSERT_EQ(dispatcher.receive(socket, tmp), ReturnCode::kTransportError);
}

/**
 * @test Creating MsgDispatcher using Runtime
 */
TEST_F(MsgDispatcher_UT, GetDispatcher)
{
    // There will be no instances of Runtime in real case scenario
    Runtime runtime;
    static_cast<void>(runtime);

    MsgDispatcher& dispatcherInstance = Runtime::GetDispatcher();

    // Test the dispatcher obtained with Runtime PIPC
    // Register a callback and dispatch a message on its port
    auto port = dispatcherInstance.registerCbk(callbackReceive, callbackReceiveDatagram);

    // Dispatch as control message
    Msg<uint32_t> msg;
    msg.header().dstPort = transport::MakePort(port);
    msg.payload()        = 42;
    EXPECT_CALL(caller.callback, Call());
    ASSERT_EQ(dispatcherInstance.receive(socket, *reinterpret_cast<utils::Placeholder*>(&msg)), ReturnCode::kOk);
}

} // namespace

} // namespace transport_ut
} // namespace test
