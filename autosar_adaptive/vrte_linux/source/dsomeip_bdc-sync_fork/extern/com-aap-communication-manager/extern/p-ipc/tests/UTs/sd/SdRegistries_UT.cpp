
#include "mockins/pipc/network/Listener.hpp"
#include "mockins/pipc/network/Socket.hpp"

#define private public
#define protected public
#include "pipc/sd/ProcConnectionRegistry.hpp"
#undef protected
#undef private

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace pipc::pimp;

namespace test
{
namespace sd_ut
{
class SdRegistries_UT : public ::testing::Test
{
public:
    SdRegistries_UT()
    {
    }

    void setExpectations(const ReturnCode& connectReturn, uint8_t numConnections)
    {
        for (uint8_t i = 0; i < numConnections; i++)
        {
            EXPECT_CALL(procConnectionRegistry.entries_[i].socket, connect(_, _, _))
                .WillRepeatedly(Return(connectReturn));
            if (connectReturn == ReturnCode::kOk)
            {
                EXPECT_CALL(procConnectionRegistry.entries_[i].listener, start());
            }
        }
    }

    /** @brief Test registry. */
    sd::ProcConnectionRegistry procConnectionRegistry;
    /** @brief Number of connections to be used during some tests. */
    const uint8_t nrOfConnections = 24;
};

/**
 * @test Test for expected behaviour when the registry is empty.
 */
TEST_F(SdRegistries_UT, TestEmptyRegistry)
{
    EXPECT_EQ(procConnectionRegistry.find(0), nullptr);
    EXPECT_EQ(procConnectionRegistry.find(0xFFFFU), nullptr);
}

/**
 * @test Test that ProcConnectionRegistry addConnection behaves as expected.
 */
TEST_F(SdRegistries_UT, TestAddConnectionOk)
{
    setExpectations(ReturnCode::kOk, nrOfConnections);

    for (uint8_t i = 0; i < nrOfConnections; i++)
    {
        EXPECT_TRUE(procConnectionRegistry.addConnection(i, 0, ConnectionMode::kCrossover));
    }

    // Check number of entries
    EXPECT_EQ(procConnectionRegistry.size_, nrOfConnections);

    // all of the connecitons have been created, bool created should always be false
    for (uint8_t i = 0; i < nrOfConnections; i++)
    {
        bool created = true;
        auto entry   = procConnectionRegistry.get(i, created);
        EXPECT_FALSE(created);
        EXPECT_EQ(entry->socketId, i);
    }
}

/**
 * @test Test that ProcConnectionRegistry addConnection behaves as expected when there are multiple connections for the
 * same socket id.
 */
TEST_F(SdRegistries_UT, TestAddConnectionMultipleTimes)
{
    EXPECT_CALL(procConnectionRegistry.entries_[0].socket, connect(_, _, _)).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(procConnectionRegistry.entries_[0].socket, getConnectionMode())
        .WillRepeatedly(Return(ConnectionMode::kCrossover));
    EXPECT_CALL(procConnectionRegistry.entries_[0].listener, start()).Times(1);
    EXPECT_CALL(procConnectionRegistry.entries_[0].listener, stop()).Times(0);

    EXPECT_TRUE(procConnectionRegistry.addConnection(0, 0, ConnectionMode::kCrossover));
    EXPECT_TRUE(procConnectionRegistry.addConnection(0, 0, ConnectionMode::kCrossover));
    EXPECT_TRUE(procConnectionRegistry.addConnection(0, 0, ConnectionMode::kCrossover));
}

/**
 * @test Test that ProcConnectionRegistry addConnection returns false in case of errors.
 */
TEST_F(SdRegistries_UT, TestAddConnectionNOk)
{
    setExpectations(ReturnCode::kGeneralError, nrOfConnections);

    for (uint8_t i = 0; i < nrOfConnections; i++)
    {
        EXPECT_FALSE(procConnectionRegistry.addConnection(i, 0, ConnectionMode::kCrossover));
    }

    // Check number of entries
    EXPECT_EQ(procConnectionRegistry.size_, 0);
}

/**
 * @test Test for the expected behaviour when the registry is full.
 */
TEST_F(SdRegistries_UT, TestRegisterFull)
{
    setExpectations(ReturnCode::kOk, PIPC_MAX_PROC_CONNECTIONS);

    // addConnection should return true until it reaches PIPC_MAX_PROC_CONNECTIONS, after that it should return false
    for (uint8_t i = 0; i < 100; i++)
    {
        bool expected = i < PIPC_MAX_PROC_CONNECTIONS;
        EXPECT_EQ(procConnectionRegistry.addConnection(i, 0, ConnectionMode::kCrossover), expected);
    }

    EXPECT_EQ(procConnectionRegistry.size_, PIPC_MAX_PROC_CONNECTIONS);
}

/**
 * @test Test ProcConnectionRegistry getSocket.
 *
 * It should return nullptr in case the socketId is not found, otherwise it should return a valid pointer.
 */
TEST_F(SdRegistries_UT, TestGetSocket)
{
    setExpectations(ReturnCode::kOk, 3);
    EXPECT_TRUE(procConnectionRegistry.addConnection(1, 0, ConnectionMode::kCrossover));
    EXPECT_TRUE(procConnectionRegistry.addConnection(2, 0, ConnectionMode::kCrossover));
    EXPECT_TRUE(procConnectionRegistry.addConnection(3, 0, ConnectionMode::kCrossover));

    EXPECT_EQ(procConnectionRegistry.find(0xFFFFU), nullptr);
    EXPECT_EQ(procConnectionRegistry.find(0), nullptr);

    EXPECT_NE(procConnectionRegistry.find(1), nullptr);
    EXPECT_NE(procConnectionRegistry.find(2), nullptr);
    EXPECT_NE(procConnectionRegistry.find(3), nullptr);

    EXPECT_EQ(procConnectionRegistry.find(4), nullptr);
}

/**
 * @test Test Add the same connection multiple times with different crossover
 */
TEST_F(SdRegistries_UT, TestAddSameConnectionWithDifferentCrossover)
{
    EXPECT_CALL(procConnectionRegistry.entries_[0].socket, connect(_, _, _)).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(procConnectionRegistry.entries_[0].socket, getConnectionMode())
        .WillOnce(Return(ConnectionMode::kCrossover));
    EXPECT_CALL(procConnectionRegistry.entries_[0].listener, start()).Times(1);
    EXPECT_CALL(procConnectionRegistry.entries_[0].listener, stop()).Times(1);
    EXPECT_TRUE(procConnectionRegistry.addConnection(0, 0, ConnectionMode::kCrossover));
    EXPECT_FALSE(procConnectionRegistry.addConnection(0, 0, ConnectionMode::kStraight));
}
} // namespace sd_ut
} // namespace test
