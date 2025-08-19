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

// Unit Under test
#define private public
#include "pipc/network/PtpLayer.hpp"
#undef private

#include <gtest/gtest.h>

using namespace pipc;
using namespace network;
using namespace ::testing;

namespace test
{
namespace network_ut
{
// clang-format off
/// @defgroup PtpLayer_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PtpLayer_UT
///     :id: TS_UT_PtpLayer
///     :status: accepted
///     :tests: SC_PIPC_NETWORK
///     :tags: test_equi_class, test_interface
///
///     **Test Design**
///
///         The main goal of the test is to check the correct behavior of the PtpLayer class object.
///         It tests some operations under basic scenarios, namely:
///
///         - the equal equal overloaded operator of the class
///         - the receive operation under the scenario where the socket is wrong
///
///     *Extended test techniques rationale*:
///
///         - bool pipc::network::PtpLayer::operator\==(pipc::network::PtpLayer other)
///             - equi class testing: applicable. Of the following identified equi classes the second is tested:
///                 - other is different than the current object
///                 - other is the same as the current object (in the sense that is defined in the comparing convention)
///
///             - interface testing: applicable. the line ptpLayer \== ptpLayer can be rewritten in its original form ptpLayer.operator==(ptpLayer) and its result is being asserted.
///
///         - pipc::ReturnCode pipc::network::PtpLayer::receive<...>(MyEndpoint \&endpoint, pipc::protocol::Message<...> \&msg, pipc::network::mockin::Socket \&socket)
///             - equi class testing: applicable. Of the following identified equi classes the second is tested:
///                 - receive happens successfully, so the returned code is kSuccess
///                 - receive ends abnormally, because of some errors, thus the return code is kNetworkError
///
///             - interface testing: applicable. the return code of the operation is being checked.
///
///
///     .. doxygengroup:: PtpLayer_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class PtpLayer_UT : public testing::Test
{
public:
    /** @brief Unit under test. */
    PtpLayer ptpLayer;
};

/// @addtogroup PtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: call constructors.**
///
/// **Test Steps**
///     #. Call operator == with same instances.
///
/// **Expected Result**
///     #. operator == returns true.
///
/// @endverbatim
TEST_F(PtpLayer_UT, operatorEqualEqual)
{
    ASSERT_TRUE(ptpLayer == ptpLayer);
}

/// @addtogroup PtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: call receive.**
///
/// **Test Steps**
///     #. Call init with a socket.
///     #. Call receive on another socket that is not set in init.
///
/// **Expected Result**
///     #. It completes without error.
///     #. receive returns ReturnCode::kNetworkError.
///
/// @endverbatim
TEST_F(PtpLayer_UT, receiveWithWrongSocket)
{
    using MyEndpoint
        = protocol::PtpEndpoint<PtpLayer, protocol::DefaultLayer, protocol::DefaultLayer, protocol::DefaultLayer>;
    MyEndpoint::Message<uint32_t> msg;
    MyEndpoint endpoint;
    network::Socket socket;
    network::Socket anotherSocket;

    ptpLayer.init(socket);
    ASSERT_EQ(ptpLayer.receive<static_cast<size_t>(1)>(endpoint, msg, anotherSocket), ReturnCode::kNetworkError);
}

} // namespace network_ut
} // namespace test
