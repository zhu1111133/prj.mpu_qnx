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
// HINT: We need to stub MsgDispatcher, as the Mock_IRuntime returns a MsgDispatcher reference.
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/transport/MsgDispatcher.hpp"

// Mocks

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/Publisher.hpp"
#undef private
#undef protected

#include "gtest/gtest.h"

using namespace pipc;
using namespace protocol;
using namespace transport;
using namespace transport::mock;
using namespace pub_sub;
using namespace ::testing;

static session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace pub_sub_ut
{
/// @defgroup Publisher_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Publisher_UT
///     :id: TS_UT_Publisher
///     :status: accepted
///     :tests: SC_PIPC_PUB_SUB
///     :tags: test_equi_class, test_interface
///
///     **Test Design**
///         The purpose of this test is to verify the behavior of the Publisher class to send data in different cases when the service is provided and when it is not.
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable, different type of values are used/checked, different layers are checked.
///         - **boundary testing**  is not applicable. No superior nor inferior limits are being tested.
///         - **requirement based testing** is not applicable, the requirements are tested in COM.
///         - **interface testing** is not applicable, the return value of the public class functions is not asserted.
///
///     *Extended test techniques rationale*
///
///     - pipc::ReturnCode pipc::pub_sub::Publisher<size_t>::send(const size_t \&value)
///         - equivalence classes testing:  applicable. Identified equi classes:
///             - Send some data while service is not offered.
///             - Send data while service is offered.
///
///     .. doxygengroup:: Publisher_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class Publisher_UT : public ::testing::Test
{
public:
    /** @brief A stub socket. */
    network::Socket socket;

    /**
     * @brief Unit under test.
     */
    pub_sub::Publisher<size_t> publisher{MyProviderId};
};

/// @addtogroup Publisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send some data while not offering.**
///
/// **Test Steps**
///     #. Send data while service is not offering.
///
/// **Expected Result**
///     #. The Data is not sent.
///
/// @endverbatim
TEST_F(Publisher_UT, send_Err_NotOffering)
{
    // sending is not possible while not offering
    EXPECT_EQ(publisher.send(42U), ReturnCode::kServiceNotOffered);
}

/// @addtogroup Publisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send some data while offering.**
///
/// **Test Steps**
///     #. Send data while service is offering.
///
/// **Expected Result**
///     #. The Data is sent.
///
/// @endverbatim
TEST_F(Publisher_UT, send_Ok)
{
    publisher.getSessionLayer().state_ = protocol::LayerState::kValid;
    EXPECT_EQ(publisher.send(42U), ReturnCode::kOk);
}

} // namespace pub_sub_ut
} // namespace test
