/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "pipc/protocol/DefaultLayer.hpp"
#include "pipc/protocol/Layer.hpp"
#define private public
#include "pipc/transport/PtpLayer.hpp"
#undef private
#include <gtest/gtest.h>
#include "pipc/protocol/PtpEndpoint.hpp"
#include "pipc/transport/Message.hpp"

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
class PtpLayer_UT : public ::testing::Test
{
public:
    using Endpoint = protocol::PtpEndpoint<protocol::DefaultLayer, transport::PtpLayer, protocol::DefaultLayer, protocol::DefaultLayer>;

    PtpLayer_UT()
    {
        layer.setSrcPort(srcPort);
        layer.setDstPort(dstPort);
    }

    /** @brief Unit under test. */
    transport::PtpLayer layer;
    /** @brief The layer's source port. */
    const Port srcPort = 10;
    /** @brief The layer's source port. */
    const Port dstPort = 20;
};

/**
 * @test Prepare method.
 *
 * No real test, just calling for coverage.
 */
TEST_F(PtpLayer_UT, prepare)
{
    transport::PtpLayer::Header header;
    static_cast<void>(layer.prepare(header));
}

/**
 * @test Receive a message with the expected source port.
 */
TEST_F(PtpLayer_UT, receive_OK)
{
    Endpoint endpoint;
    Endpoint::Message<utils::Placeholder, protocol::kTransport> msg;
    msg.header().srcPort = transport::MakePort(dstPort);
    ASSERT_EQ(layer.receive(endpoint, msg), ReturnCode::kOk);
}

/**
 * @test Receive a message with an unexpected source port.
 *
 */
TEST_F(PtpLayer_UT, receive_WrongPort)
{
    Endpoint endpoint;
    Endpoint::Message<utils::Placeholder, protocol::kTransport> msg;
    msg.header().srcPort = transport::MakePort(static_cast<Port>(dstPort + 1));
    ASSERT_EQ(layer.receive(endpoint, msg), ReturnCode::kTransportError);
}


} // namespace transport_ut
} // namespace test
