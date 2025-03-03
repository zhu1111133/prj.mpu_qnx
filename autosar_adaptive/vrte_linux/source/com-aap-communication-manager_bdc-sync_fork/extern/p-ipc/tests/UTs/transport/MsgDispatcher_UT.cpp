/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/utils/ErrorHandler.hpp"

// Unit Under Test
#define private public
#include "pipc/transport/MsgDispatcher.hpp"
#include "pipc/transport/Runtime.hpp"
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

/** @brief We need an anonymuous namespace, FunctionCaller is defined twice. */
namespace
{
/** @brief Function caller prepared for dispatcher registration. */
struct FunctionCaller
{
    FunctionCaller(uint32_t val) : expectedValue(val)
    {
    }

    /** @brief Wrapper to receive a message. */
    static void Receive(FunctionCaller& obj, Mock_TISocket& socket, Msg<uint32_t>* msg)
    {
        obj.receive(socket, *msg);
    }

    /** @brief Receive a message. */
    void receive(Mock_TISocket& socket, Msg<uint32_t>& msg)
    {
        static_cast<void>(socket);
        EXPECT_EQ(msg.payload(), expectedValue);
        callback.AsStdFunction().operator()();
    }

    /** @brief Wrapper to receive a datagram. */
    static void ReceiveDatagram(FunctionCaller& obj, Mock_TISocket& socket, Msg<uint32_t>* msg)
    {
        obj.receiveDatagram(socket, *msg);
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

/**
 * @brief Basic function test.
 */
class MsgDispatcher_UT : public ::testing::Test
{
public:
    using TestDispatcher = pipc::transport::internal::MsgDispatcher<2U, 2U>;

    MsgDispatcher_UT()
    {
        // Initial table shall be set to nullptrs
        for (size_t i = 0; i < 4U; i++)
        {
            EXPECT_EQ(dispatcher.dispatchTable_[i].callbacks[0].load(), nullptr);
            EXPECT_EQ(dispatcher.dispatchTable_[i].callbacks[1].load(), nullptr);
            EXPECT_EQ(dispatcher.dispatchTable_[i].context.load(), nullptr);
        }
    }

    /** @brief The mocked socket. */
    Mock_TISocket socket;
    /** @brief Unit under test. */
    TestDispatcher dispatcher;
    /** @brief The mocked function wrapper. */
    FunctionCaller caller{42};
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
    auto port = dispatcher.registerCbk(&FunctionCaller::Receive, caller);
    ASSERT_EQ(port, TestDispatcher::GetStaticPorts());
    ASSERT_EQ(dispatcher.dispatchTable_[port].callbacks[0].load(), reinterpret_cast<void*>(&FunctionCaller::Receive));
    ASSERT_EQ(dispatcher.dispatchTable_[port].context.load(), reinterpret_cast<void*>(&caller));

    // Registering (two callbacks) shall assign the next port
    port = dispatcher.registerCbk(&FunctionCaller::Receive, &FunctionCaller::ReceiveDatagram, caller);
    ASSERT_EQ(port, TestDispatcher::GetStaticPorts() + 1);
    ASSERT_EQ(dispatcher.dispatchTable_[port].callbacks[0].load(), reinterpret_cast<void*>(&FunctionCaller::Receive));
    ASSERT_EQ(dispatcher.dispatchTable_[port].callbacks[1].load(),
              reinterpret_cast<void*>(&FunctionCaller::ReceiveDatagram));
    ASSERT_EQ(dispatcher.dispatchTable_[port].context.load(), reinterpret_cast<void*>(&caller));

    // Unregistering a callback shall reset the dispatch entry
    dispatcher.unregisterCbk(port);
    ASSERT_EQ(dispatcher.dispatchTable_[port].callbacks[0].load(), nullptr);
    ASSERT_EQ(dispatcher.dispatchTable_[port].callbacks[1].load(), nullptr);
    ASSERT_EQ(dispatcher.dispatchTable_[port].context.load(), nullptr);

    // Registering it again shall reuse the port
    port = dispatcher.registerCbk(&FunctionCaller::Receive, &FunctionCaller::ReceiveDatagram, caller);
    ASSERT_EQ(port, TestDispatcher::GetStaticPorts() + 1);
    ASSERT_EQ(dispatcher.dispatchTable_[port].callbacks[0].load(), reinterpret_cast<void*>(&FunctionCaller::Receive));
    ASSERT_EQ(dispatcher.dispatchTable_[port].callbacks[1].load(),
              reinterpret_cast<void*>(&FunctionCaller::ReceiveDatagram));
    ASSERT_EQ(dispatcher.dispatchTable_[port].context.load(), reinterpret_cast<void*>(&caller));
}

/**
 * @test Calling registerCbk with invalid scenarios
 */
TEST_F(MsgDispatcher_UT, registerCbk_Errors)
{
    // Registering a callback for an out of range static port
    Port port = static_cast<Port>(TestDispatcher::GetStaticPorts());
    ASSERT_EQ(dispatcher.registerCbk(port, &FunctionCaller::Receive, caller), ReturnCode::kPortOutOfBounds);

    // Registering two callbacks for the same static port, second time should fail
    port = 1U;
    ASSERT_EQ(dispatcher.registerCbk(port, &FunctionCaller::Receive, caller), ReturnCode::kOk);
    ASSERT_EQ(dispatcher.registerCbk(port, &FunctionCaller::Receive, caller), ReturnCode::kPortInUse);

    // Registering a callback when all the ports are already used
    static_cast<void>(dispatcher.registerCbk(&FunctionCaller::Receive, caller));
    static_cast<void>(dispatcher.registerCbk(&FunctionCaller::Receive, caller));
    // TODO: Critical error to be called by the API user
    // ASSERT_EQ(dispatcher.registerCbk(&FunctionCaller::Receive, caller), INVALID_PORT);
    EXPECT_DEATH(dispatcher.registerCbk(&FunctionCaller::Receive, caller), "");
}

/**
 * @test Calling receive.
 */
TEST_F(MsgDispatcher_UT, receive)
{
    // Register a callback and receive a message on its port
    auto port = dispatcher.registerCbk(&FunctionCaller::Receive, &FunctionCaller::ReceiveDatagram, caller);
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

    MsgDispatcher& dispatcherInstance = Runtime::GetDispatcher();

    // Test the dispatcher obtained with Runtime PIPC
    // Register a callback and dispatch a message on its port
    auto port = dispatcherInstance.registerCbk(&FunctionCaller::Receive, &FunctionCaller::ReceiveDatagram, caller);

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
