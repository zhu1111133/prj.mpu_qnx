//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
/// @defgroup Message_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Message_UT
///     :id: TS_UT_Message
///     :status: accepted
///     :tests: SC_PIPC_TRANSPORT
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of Message.
///
///     **Test Design**
///
///         Construct a new Message instance, call its methods, and check the results.
///
///     .. doxygengroup:: Message_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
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

/// @addtogroup Message_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call equal operator.**
///
/// **Test Steps**
///  1. Call operator == with instance which have same data.
///  2. Call operator == with instance which have different data.
///
/// **Expected Result**
///  1. operator == returns true.
///  2. operator == returns false.
///
/// @endverbatim
TEST_F(Message_UT, equal_operator)
{
    transport::Datagram<uint8_t> datagram_comapare;

    // Compare instances which have same data, and expect that true is returned.
    ASSERT_TRUE(datagram == datagram_comapare);

    // Compare instances which have different data, and expect that false is returned.
    datagram_comapare.header().dstPort = static_cast<transport::Port>(1U);
    ASSERT_FALSE(datagram == datagram_comapare);
}

} // namespace transport_ut
} // namespace test
