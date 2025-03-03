/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
// PIPC mockins

#include "pipc/Config.hpp"
//
#include "DataContainer.hpp"

#define private public
#include "pipc/pimp/Socket.hpp"
#undef private

#define DATA_CONTAINER DataContainer<16>

#include "gtest/gtest.h"
#include <iostream>

using namespace pipc;
using namespace pimp;
using namespace ::testing;

namespace test
{
namespace pimp_ct
{
class Socket_CT : public testing::Test
{
public:
    using Socket = pimp::Socket<PIPC_NETWORK_MAX_PAYLOAD_SIZE, PIPC_NETWORK_QUEUE_SIZE, true>;

    Socket_CT()
    {
        socket.create(name.c_str(), 0600);
        socket1.connect(name.c_str(), ConnectionMode::kStraight);
        socket2.connect(name.c_str(), ConnectionMode::kCrossover);
    }

    utils::String name{"MySocket"};

    Socket socket;
    Socket socket1;
    Socket socket2;
};

TEST_F(Socket_CT, Connect_To_Crossover_Mode)
{
    size_t msg = 0;

    for (size_t i = 0; i < socket1.capacity(); i++)
    {
        msg = i;
        socket1.trySend(msg);
    }
    ASSERT_FALSE(socket1.getOverflowFlag());
    ASSERT_EQ(socket1.trySend(msg), ReturnCode::kQueueFull);
    ASSERT_TRUE(socket2.getOverflowFlag());
}
} // namespace pimp_ct
} // namespace test
