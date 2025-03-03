/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
// PIPC mockins
#include "mockins/pipc/shmem/Mapping.hpp"
//
#include "DataContainer.hpp"

#define private public
#define protected public
#include "pipc/pimp/Socket.hpp"
#undef private
#undef protected
// #include "pipc/transport/Message.hpp"

#include "gtest/gtest.h"
#include <iostream>

#define DATA_CONTAINER DataContainer<16>

#define PIPC_EXPECT_OK(expr) EXPECT_EQ((expr), ReturnCode::kOk)
#define PIPC_EXPECT_GENERAL_ERROR(expr) EXPECT_EQ((expr), ReturnCode::kGeneralError)

using namespace pipc;
using namespace pimp;
using namespace ::testing;

namespace test
{
namespace pimp_ut
{
/**
 * @brief Unit tests for a PIMP socket.
 *
 * @todo
 * Mock-in the FastSemaphore and test it, requires more work for properly splitting
 * the pimp UT folder to UTs and CTs.
 */
class SocketWithNotifier_UT : public testing::Test
{
public:
    using Socket = pimp::Socket<PIPC_NETWORK_MAX_PAYLOAD_SIZE, PIPC_NETWORK_QUEUE_SIZE, true>;

    SocketWithNotifier_UT() : channelPair()
    {
        // Set up both sockets
        EXPECT_CALL(socket.mapping_, get).WillOnce(Return(&channelPair));
        EXPECT_CALL(socket.mapping_, create(_, _, _, _)).WillOnce(Return(ReturnCode::kOk));
        socket.create(name.c_str(), 0600);
    }

    /** @brief Memory for the socket's channels. */
    pipc::pimp::internal::ChannelPair<PIPC_NETWORK_MAX_PAYLOAD_SIZE, PIPC_NETWORK_QUEUE_SIZE, true> channelPair;
    /** @brief Name of the socket. */
    utils::String name{"MySocket"};
    /** @brief Unit under test. */
    Socket socket;
};

/** @test Call to getFd. */
TEST_F(SocketWithNotifier_UT, getFd)
{
    EXPECT_CALL(socket.mapping_, getFd).WillOnce(Return(42));
    EXPECT_EQ(socket.getFd(), 42);
}

/** @test Call to getName. */
TEST_F(SocketWithNotifier_UT, getName)
{
    EXPECT_CALL(socket.mapping_, getName).WillOnce(ReturnRef(name));
    EXPECT_EQ(socket.getName(), "MySocket");
}

/** @test Calls to create. */
TEST_F(SocketWithNotifier_UT, create)
{
    // Mapping::create will fail
    EXPECT_CALL(socket.mapping_, create(_, _, _, _)).WillOnce(Return(ReturnCode::kGeneralError));
    PIPC_EXPECT_GENERAL_ERROR(socket.create(name.c_str()));
}

/** @test Calls to close. */
TEST_F(SocketWithNotifier_UT, close)
{
    EXPECT_CALL(socket.mapping_, close());
    socket.close();
}

/** @test Calls to connect. */
TEST_F(SocketWithNotifier_UT, connect)
{
    Socket otherSocket;
    EXPECT_CALL(otherSocket.mapping_, get).WillRepeatedly(Return(&channelPair));
    EXPECT_CALL(otherSocket.mapping_, open(_, _, _)).WillRepeatedly(Return(ReturnCode::kOk));

    // Connect in straight mode
    {
        PIPC_EXPECT_OK(otherSocket.connect(name.c_str(), ConnectionMode::kStraight));
        EXPECT_EQ(otherSocket.getConnectionMode(), ConnectionMode::kStraight);
        EXPECT_EQ(otherSocket.tx_, &channelPair.ch1);
        EXPECT_EQ(otherSocket.rx_, &channelPair.ch0);
    }

    // Connect in crossover mode
    {
        PIPC_EXPECT_OK(otherSocket.connect(name.c_str(), ConnectionMode::kCrossover));
        EXPECT_EQ(otherSocket.getConnectionMode(), ConnectionMode::kCrossover);
        EXPECT_EQ(otherSocket.tx_, &channelPair.ch0);
        EXPECT_EQ(otherSocket.rx_, &channelPair.ch1);
    }

    // Connect in loopBack mode
    {
        PIPC_EXPECT_OK(otherSocket.connect(name.c_str(), ConnectionMode::kLoopBack));
        EXPECT_EQ(otherSocket.getConnectionMode(), ConnectionMode::kLoopBack);
        EXPECT_EQ(otherSocket.tx_, &channelPair.ch0);
        EXPECT_EQ(otherSocket.rx_, &channelPair.ch0);
    }

    // Connect with an invalid mode
    {
        PIPC_EXPECT_GENERAL_ERROR(otherSocket.connect(name.c_str(), static_cast<ConnectionMode>(42U)));
    }

    // Connect fails due to failure in Mapping::open
    {
        EXPECT_CALL(otherSocket.mapping_, open(_, _, _)).WillOnce(Return(ReturnCode::kGeneralError));
        PIPC_EXPECT_GENERAL_ERROR(otherSocket.connect(name.c_str(), ConnectionMode::kLoopBack));
    }
}

/**
 * @test Calls related to sending and receiving messages.
 *
 * Tests the following calls:
 * - trySend*
 * - tryReceive
 * - tryPeek
 * - tryPop
 */
TEST_F(SocketWithNotifier_UT, SendAndReceive)
{
    size_t msg = 0;
    size_t* msgPtr;

    ASSERT_EQ(socket.tryPeek(msgPtr), ReturnCode::kQueueEmpty);
    ASSERT_EQ(channelPair.ch1.queue.try_emplace<size_t>(msg), ReturnCode::kOk);
    // Send one message without notifying
    PIPC_EXPECT_OK(socket.trySend(msg));

    // Fill the socket until it overflows
    for (size_t i = 1; i < socket.capacity(); i++)
    {
        msg = i;
        PIPC_EXPECT_OK(socket.trySend(msg));
        ASSERT_EQ(channelPair.ch1.queue.try_emplace<size_t>(msg), ReturnCode::kOk);
    }

    ASSERT_FALSE(socket.getOverflowFlag());
    ASSERT_EQ(socket.trySend(msg), ReturnCode::kQueueFull);
    ASSERT_EQ(channelPair.ch1.queue.try_emplace<size_t>(msg), ReturnCode::kQueueFull);
    ASSERT_TRUE(socket.getOverflowFlag());

    // Peeking should reveal the first message
    PIPC_EXPECT_OK(socket.tryPeek(msgPtr));
    ASSERT_EQ(*msgPtr, 0);

    // Receive one message, overflow flag should remain
    PIPC_EXPECT_OK(socket.tryReceive(msg));
    ASSERT_EQ(msg, 0U);
    ASSERT_TRUE(socket.getOverflowFlag());

    // Pop without looking and check next received message, overflow flag should remain
    PIPC_EXPECT_OK(socket.tryPop());
    PIPC_EXPECT_OK(socket.tryReceive(msg));
    ASSERT_EQ(msg, 2U);
    ASSERT_TRUE(socket.getOverflowFlag());

    // Double-check that the overflow flag gets read and reset properly
    ASSERT_TRUE(socket.getOverflowFlag(true));
    ASSERT_FALSE(socket.getOverflowFlag());
}

/**
 * @test Call notifySelf and then immediately wait.
 *
 * The test succeeds if it finishes, otherwise it would be blocked forever.
 */
TEST_F(SocketWithNotifier_UT, NotifySelfAndWait)
{
    socket.notifySelf();
    socket.wait();
}

class SocketWithoutNotifier_UT : public testing::Test
{
public:
    using Socket = pimp::Socket<PIPC_NETWORK_MAX_PAYLOAD_SIZE, PIPC_NETWORK_QUEUE_SIZE, false>;

    SocketWithoutNotifier_UT() : channelPair()
    {
        // Set up both sockets
        EXPECT_CALL(socket.mapping_, get).WillOnce(Return(&channelPair));
        EXPECT_CALL(socket.mapping_, create(_, _, _, _)).WillOnce(Return(ReturnCode::kOk));
        socket.create(name.c_str(), 0600);
    }
    /** @brief Memory for the socket's channels. */
    pipc::pimp::internal::ChannelPair<PIPC_NETWORK_MAX_PAYLOAD_SIZE, PIPC_NETWORK_QUEUE_SIZE, false> channelPair;
    /** @brief Name of the socket. */
    utils::String name{"MySocket"};
    /** @brief Unit under test. */
    Socket socket;
};

/** @test Call to getFd. */
TEST_F(SocketWithoutNotifier_UT, voidGetFd)
{
    EXPECT_CALL(socket.mapping_, getFd).WillOnce(Return(42));
    EXPECT_EQ(socket.getFd(), 42);
}

/** @test Call to getName. */
TEST_F(SocketWithoutNotifier_UT, voidGetName)
{
    EXPECT_CALL(socket.mapping_, getName).WillOnce(ReturnRef(name));
    EXPECT_EQ(socket.getName(), "MySocket");
}

/** @test Calls to create. */
TEST_F(SocketWithoutNotifier_UT, voidCreate)
{
    // Mapping::create will fail
    EXPECT_CALL(socket.mapping_, create(_, _, _, _)).WillOnce(Return(ReturnCode::kGeneralError));
    PIPC_EXPECT_GENERAL_ERROR(socket.create(name.c_str()));
}

/** @test Calls to close. */
TEST_F(SocketWithoutNotifier_UT, voidClose)
{
    EXPECT_CALL(socket.mapping_, close());
    socket.close();
}

/** @test Calls to connect. */
TEST_F(SocketWithoutNotifier_UT, voidConnect)
{
    Socket otherSocket;
    EXPECT_CALL(otherSocket.mapping_, get).WillRepeatedly(Return(&channelPair));
    EXPECT_CALL(otherSocket.mapping_, open(_, _, _)).WillRepeatedly(Return(ReturnCode::kOk));

    // Connect in straight mode
    {
        PIPC_EXPECT_OK(otherSocket.connect(name.c_str(), ConnectionMode::kStraight));
        EXPECT_EQ(otherSocket.getConnectionMode(), ConnectionMode::kStraight);
        EXPECT_EQ(otherSocket.tx_, &channelPair.ch1);
        EXPECT_EQ(otherSocket.rx_, &channelPair.ch0);
    }

    // Connect in crossover mode
    {
        PIPC_EXPECT_OK(otherSocket.connect(name.c_str(), ConnectionMode::kCrossover));
        EXPECT_EQ(otherSocket.getConnectionMode(), ConnectionMode::kCrossover);
        EXPECT_EQ(otherSocket.tx_, &channelPair.ch0);
        EXPECT_EQ(otherSocket.rx_, &channelPair.ch1);
    }

    // Connect in loopBack mode
    {
        PIPC_EXPECT_OK(otherSocket.connect(name.c_str(), ConnectionMode::kLoopBack));
        EXPECT_EQ(otherSocket.getConnectionMode(), ConnectionMode::kLoopBack);
        EXPECT_EQ(otherSocket.tx_, &channelPair.ch0);
        EXPECT_EQ(otherSocket.rx_, &channelPair.ch0);
    }

    // Connect with an invalid mode
    {
        PIPC_EXPECT_GENERAL_ERROR(otherSocket.connect(name.c_str(), static_cast<ConnectionMode>(42U)));
    }

    // Connect fails due to failure in Mapping::open
    {
        EXPECT_CALL(otherSocket.mapping_, open(_, _, _)).WillOnce(Return(ReturnCode::kGeneralError));
        PIPC_EXPECT_GENERAL_ERROR(otherSocket.connect(name.c_str(), ConnectionMode::kLoopBack));
    }
}

/**
 * @test Calls related to sending and receiving messages.
 *
 * Tests the following calls:
 * - trySend*
 * - tryReceive
 * - tryPeek
 * - tryPop
 */
TEST_F(SocketWithoutNotifier_UT, VoidSendAndReceive)
{
    size_t msg = 0;
    size_t* msgPtr;

    ASSERT_EQ(socket.tryPeek(msgPtr), ReturnCode::kQueueEmpty);
    ASSERT_EQ(channelPair.ch1.queue.try_emplace<size_t>(msg), ReturnCode::kOk);
    // Send one message without notifying
    PIPC_EXPECT_OK(socket.trySend(msg));

    // Fill the socket until it overflows
    for (size_t i = 1; i < socket.capacity(); i++)
    {
        msg = i;
        PIPC_EXPECT_OK(socket.trySend(msg));
        ASSERT_EQ(channelPair.ch1.queue.try_emplace<size_t>(msg), ReturnCode::kOk);
    }

    ASSERT_FALSE(socket.getOverflowFlag());
    ASSERT_EQ(socket.trySend(msg), ReturnCode::kQueueFull);
    ASSERT_EQ(channelPair.ch1.queue.try_emplace<size_t>(msg), ReturnCode::kQueueFull);
    ASSERT_TRUE(socket.getOverflowFlag());

    // Peeking should reveal the first message
    PIPC_EXPECT_OK(socket.tryPeek(msgPtr));
    ASSERT_EQ(*msgPtr, 0);

    // Receive one message, overflow flag should remain
    PIPC_EXPECT_OK(socket.tryReceive(msg));
    ASSERT_EQ(msg, 0U);
    ASSERT_TRUE(socket.getOverflowFlag());

    // Pop without looking and check next received message, overflow flag should remain
    PIPC_EXPECT_OK(socket.tryPop());
    PIPC_EXPECT_OK(socket.tryReceive(msg));
    ASSERT_EQ(msg, 2U);
    ASSERT_TRUE(socket.getOverflowFlag());

    // Double-check that the overflow flag gets read and reset properly
    ASSERT_TRUE(socket.getOverflowFlag(true));
    ASSERT_FALSE(socket.getOverflowFlag());
}

} // namespace pimp_ut
} // namespace test
