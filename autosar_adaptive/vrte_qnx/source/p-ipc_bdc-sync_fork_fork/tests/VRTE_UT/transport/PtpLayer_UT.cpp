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
/// @defgroup PtpTransportLayer_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PtpTransportLayer_UT
///     :id: TS_UT_PtpTransportLayer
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
///         of the class (e.g. in test cases receive_OK and receive_WrongPort).
///         - **boundary testing**: not applicable. No superior nor inferior limits are involved.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the class are asserted.
///
///
///     .. doxygengroup:: PtpTransportLayer_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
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
    Endpoint::Message<utils::Placeholder, static_cast<size_t>(protocol::LayerType::kTransport)> msg;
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
    Endpoint::Message<utils::Placeholder, static_cast<size_t>(protocol::LayerType::kTransport)> msg;
    msg.header().srcPort = transport::MakePort(static_cast<Port>(dstPort + 1));
    ASSERT_EQ(layer.receive(endpoint, msg), ReturnCode::kTransportError);
}


} // namespace transport_ut
} // namespace test
