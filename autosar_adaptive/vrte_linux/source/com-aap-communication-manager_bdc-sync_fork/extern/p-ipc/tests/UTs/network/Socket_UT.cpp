/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
// PIPC mockins
#include "mockins/pipc/shmem/Mapping.hpp"
//
#include "DataContainer.hpp"

#include <iostream>
#define private public
#define protected public
#include "pipc/network/Socket.hpp"
#undef private
#undef protected
#include "pipc/transport/Message.hpp"

#include "gtest/gtest.h"

#define DATA_CONTAINER DataContainer<16>

#define PIPC_EXPECT_OK(expr) EXPECT_EQ((expr), ReturnCode::kOk)
#define PIPC_EXPECT_GENERAL_ERROR(expr) EXPECT_EQ((expr), ReturnCode::kGeneralError)

using namespace pipc;
using namespace network;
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
class Socket_UT : public testing::Test
{
public:
    Socket_UT() : channelPair()
    {
        // Set up both sockets
        EXPECT_CALL(socket.mapping_, get).WillOnce(Return(&channelPair));
        EXPECT_CALL(socket.mapping_, create(_, _, _, _)).WillOnce(Return(ReturnCode::kOk));
        socket.create(name.c_str(), 0600, nodeId);
    }

    /** @brief Memory for the socket's channels. */
    pipc::pimp::internal::ChannelPair<PIPC_NETWORK_MAX_PAYLOAD_SIZE, PIPC_NETWORK_QUEUE_SIZE, true> channelPair;
    /** @brief Node id of the socket. */
    NodeId nodeId = 43;
    /** @brief Name of the socket. */
    utils::String name{"MySocket"};
    /** @brief Unit under test. */
    Socket socket;
};

/** @test Calls to create. */
TEST_F(Socket_UT, create)
{
    // Mapping::create will fail
    EXPECT_CALL(socket.mapping_, create(_, _, _, _)).WillOnce(Return(ReturnCode::kGeneralError));
    PIPC_EXPECT_GENERAL_ERROR(socket.create(name.c_str()));
}

/** @test Calls to connect. */
TEST_F(Socket_UT, connect)
{
    Socket otherSocket;
    EXPECT_CALL(otherSocket.mapping_, get).WillRepeatedly(Return(&channelPair));
    EXPECT_CALL(otherSocket.mapping_, open(_, _, _)).WillRepeatedly(Return(ReturnCode::kOk));

    // Connect in straight mode
    {
        PIPC_EXPECT_OK(otherSocket.connect(name.c_str(), ConnectionMode::kStraight, nodeId));
        EXPECT_EQ(otherSocket.getConnectionMode(), ConnectionMode::kStraight);
        EXPECT_EQ(otherSocket.getNodeId(), nodeId);
        EXPECT_EQ(otherSocket.tx_, &channelPair.ch1);
        EXPECT_EQ(otherSocket.rx_, &channelPair.ch0);
    }

    // Connect in crossover mode
    {
        PIPC_EXPECT_OK(otherSocket.connect(name.c_str(), ConnectionMode::kCrossover, nodeId));
        EXPECT_EQ(otherSocket.getConnectionMode(), ConnectionMode::kCrossover);
        EXPECT_EQ(otherSocket.getNodeId(), nodeId);
        EXPECT_EQ(otherSocket.tx_, &channelPair.ch0);
        EXPECT_EQ(otherSocket.rx_, &channelPair.ch1);
    }

    // Connect in loopBack mode
    {
        PIPC_EXPECT_OK(otherSocket.connect(name.c_str(), ConnectionMode::kLoopBack, nodeId));
        EXPECT_EQ(otherSocket.getConnectionMode(), ConnectionMode::kLoopBack);
        EXPECT_EQ(otherSocket.getNodeId(), nodeId);
        EXPECT_EQ(otherSocket.tx_, &channelPair.ch0);
        EXPECT_EQ(otherSocket.rx_, &channelPair.ch0);
    }

    // Connect with an invalid mode
    {
        PIPC_EXPECT_GENERAL_ERROR(otherSocket.connect(name.c_str(), static_cast<ConnectionMode>(42U), nodeId));
    }

    // Connect fails due to failure in Mapping::open
    {
        EXPECT_CALL(otherSocket.mapping_, open(_, _, _)).WillOnce(Return(ReturnCode::kGeneralError));
        PIPC_EXPECT_GENERAL_ERROR(otherSocket.connect(name.c_str(), ConnectionMode::kLoopBack, nodeId));
    }
}

} // namespace pimp_ut
} // namespace test
