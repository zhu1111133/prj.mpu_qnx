/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#define private public
#include "pipc/transport/Message.hpp"
#undef private
#include <gtest/gtest.h>

using namespace pipc;
using namespace transport;
using namespace ::testing;

namespace test
{
namespace transport_ut
{
/**
 * @brief Basic function test.
 */
class Message_UT : public ::testing::Test
{
public:
    Message_UT()
    {
    }

    // Unit under test.
    transport::Datagram<uint8_t> datagram;
};


/**
 * @test Proper alignment.
 *
 * Datagrams need to be 64-bit aligned due to a requirement from PIMP sockets.
 */
TEST_F(Message_UT, Alignment)
{
    ASSERT_EQ(alignof(transport::Datagram<uint8_t>), 8);
}


/**
 * @test Header method.
 *
 * No real test, just calling for coverage.
 */
TEST_F(Message_UT, header)
{
    static_cast<void>(datagram.header());
}

/**
 * @test Payload method.
 *
 * No real test, just calling for coverage.
 */
TEST_F(Message_UT, payload)
{
    static_cast<void>(datagram.payload());
}


} // namespace transport_ut
} // namespace test
