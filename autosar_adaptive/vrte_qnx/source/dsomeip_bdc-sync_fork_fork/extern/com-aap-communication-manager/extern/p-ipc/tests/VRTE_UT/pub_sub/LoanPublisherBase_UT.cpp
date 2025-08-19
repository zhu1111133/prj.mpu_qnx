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
#include "mockins/pipc/pub_sub/LoanPublisherPtmpLayer.hpp"

// Mocks

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/LoanPublisherBase.hpp"
#undef private
#undef protected

#include "pipc/pub_sub/LoanPublisherPtpLayer.hpp"

#include "gtest/gtest.h"
#include <gmock/gmock.h>

using namespace pipc;
using namespace loan;
using namespace network;
using namespace protocol;
using namespace pub_sub;
using namespace pub_sub::internal;
using namespace transport;
using namespace ::testing;

namespace test
{
namespace pub_sub_ut
{
using LoanPublisherBase = LoanPublisherBase<1, LoanPublisherPtmpLayer<20>, LoanPublisherPtpLayer>;
using PtpEndpoint       = LoanPublisherBase::Endpoint::PtpEndpoint;

static session::ProviderId providerId{1, 2, 3};

/// @defgroup LoanPublisherBase_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanPublisherBase_UT
///     :id: TS_UT_LoanPublisherBase
///     :status: accepted
///     :tests: SC_PIPC_PUB_SUB
///     :tags: test_equi_class, test_interface
///
///     **Test Design**
///
///         The test is checking the public methods of the LoanPublisherBase class, mainly referring to the registration and the loan restitution mechanisms.
///         So, following test cases are revised in this test:
///
///         - performing the registration for a standalone-initialised loan publisher
///         - restitution in the case when
///             - session ID is invalid
///             - socket is invalid
///             - received loan is invalid
///             - the success case (when the data is valid)
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. In some of the functions that are being tested, different classes are identified. See extended rationale.
///         - **boundary testing**: not applicable. No superior or inferior limits are being tested.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The return value of the public class functions is asserted. See extended rationale.
///
///     *Extended test techniques rationale*
///
///         - void pipc::pub_sub::internal::LoanPublisherBase<NSubscribers, PtmpLayer, PtpLayer>::doRegistration()
///             - equi class testing: not applicable. The function is performing the registration of the current publisher.
///             - interface testing: applicable. The state change is asserted (because the call of the registration will lead to a state notification in the app layer)
///
///         - void test::pub_sub_ut::LoanPublisherBase::ReceiveRestitution(test::pub_sub_ut::LoanPublisherBase \&obj, pipc::network::mockin::Socket \&socket, pipc::transport::Datagram\<pipc::loan::RestituteMsg\> \&msg)
///             - equi class testing: applicable. Following equi classes are identified:
///                 - restitution in the case when
///                 - session ID is invalid
///                 - socket is invalid
///                     - received loan is invalid
///                     - the success case (when the data is valid)
///
///                 - invalid argument(s) provided
///
///
///
///               In this UT, only first equi class (with all subclasses) is being tested.
///             - interface testing: not applicable. The return value of the method is not being checked, the method is just called under different scenarios.
///
///
///     .. doxygengroup:: LoanPublisherBase_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class LoanPublisherBase_UT : public ::testing::Test
{
public:
    PtpEndpoint* subscriberEndpoint;

    /** @brief A stub socket. */
    Socket socket;

    /** @brief Restitution datagram sent to the publisher. */
    Datagram<RestituteMsg> msg;

    /**
     * @brief Unit under test.
     */
    LoanPublisherBase loanPublisherBase{providerId};
};

/// @addtogroup LoanPublisherBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Perform registration for a standalone-initialised loan publisher.**
///
/// **Test Steps**
///     #. State that the callback will be triggered upon receiving notification.
///     #. Perform the registration.
///
/// **Expected Result:**
///     #. Expectation is that, for a standalone-initialised loan publisher, the registration
///        works accordingly.
///
/// @endverbatim
TEST_F(LoanPublisherBase_UT, doRegistration)
{
    // The standalone runtime will lead to a state notification in the app layer
    EXPECT_CALL(loanPublisherBase.getAppLayer(), onNotification_).Times(1);
    loanPublisherBase.doRegistration();
}

/// @addtogroup LoanPublisherBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Receive restitution with invalid session ID.**
///
/// **Test Steps**
///     #. Add the loan ID set to 0 to the message payload.
///     #. Expect that no restitution takes place.
///     #. Receive the restitution for the loan publisher, on the socket with the message from previous steps.
///
/// **Expected Result:**
///     #. Expectation is that, for the case when the session ID is invalid, the restitution is not being received.
///
/// @endverbatim
TEST_F(LoanPublisherBase_UT, ReceiveRestitution_InvalidSessionId)
{
    msg.payload() = LoanId{0};
    EXPECT_CALL(loanPublisherBase.getAppLayer(), restitute).Times(0);
    LoanPublisherBase::ReceiveRestitution(loanPublisherBase, socket, msg);
}

/// @addtogroup LoanPublisherBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Receive restitution with invalid socket.**
///
/// **Test Steps**
///     #. Add the loan ID set to 12 to the message payload.
///     #. Set the endpoint ID to 0. Allocate it for the subscriber endpoint.
///     #. Expect that no restitution takes place.
///     #. Receive the restitution for the loan publisher, on the socket with the message from previous steps.
///
/// **Expected Result:**
///     #. Expectation is that, for the case when the socket is invalid, the restitution is not being received.
///
/// @endverbatim
TEST_F(LoanPublisherBase_UT, ReceiveRestitution_InvalidSocket)
{
    msg.payload()      = LoanId{12};
    EndpointId id      = 0;
    subscriberEndpoint = loanPublisherBase.endpoint_.allocate(id);

    EXPECT_CALL(loanPublisherBase.getAppLayer(), restitute).Times(0);
    LoanPublisherBase::ReceiveRestitution(loanPublisherBase, socket, msg);
}

/// @addtogroup LoanPublisherBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Receive restitution with invalid loan ID.**
///
/// **Test Steps**
///     #. Add the loan ID set to 12 to the message payload.
///     #. Set the endpoint ID to 0. Allocate it for the subscriber endpoint.
///     #. Fetch the network layer of the current subscriber endpoint.
///     #. Initialise the socket on the fetched layer.
///     #. Expect that restitution will fail in this case (returning the kGeneralError code).
///     #. Receive the restitution for the loan publisher, on the socket with the message from previous steps.
///
/// **Expected Result:**
///     #. Expectation is that, for the case when the loan ID is invalid, the restitution is failing.
///
/// @endverbatim
TEST_F(LoanPublisherBase_UT, ReceiveRestitution_InvalidLoan)
{
    msg.payload()      = LoanId{12};
    EndpointId id      = 0;
    subscriberEndpoint = loanPublisherBase.endpoint_.allocate(id);
    auto& networkLayer = subscriberEndpoint->getLayer<static_cast<size_t>(protocol::LayerType::kNetwork)>();
    networkLayer.init(socket);

    EXPECT_CALL(loanPublisherBase.getAppLayer(), restitute).WillOnce(Return(ReturnCode::kGeneralError));
    LoanPublisherBase::ReceiveRestitution(loanPublisherBase, socket, msg);
}

/// @addtogroup LoanPublisherBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Receive restitution with valid message and socket.**
///
/// **Test Steps**
///     #. Add the loan ID set to 12 to the message payload.
///     #. Set the endpoint ID to 0. Allocate it for the subscriber endpoint.
///     #. Fetch the network layer of the current subscriber endpoint.
///     #. Initialise the socket on the fetched layer.
///     #. Expect that restitution will succeed in this case (returning the kOk code).
///     #. Receive the restitution for the loan publisher, on the socket with the message from previous steps.
///
/// **Expected Result:**
///     #. Expectation is that, for the case when both message and socket are valid, restitution is happening successfully.
///
/// @endverbatim
TEST_F(LoanPublisherBase_UT, ReceiveRestitution_Valid)
{
    msg.payload()      = LoanId{12};
    EndpointId id      = 0;
    subscriberEndpoint = loanPublisherBase.endpoint_.allocate(id);
    auto& networkLayer = subscriberEndpoint->getLayer<static_cast<size_t>(protocol::LayerType::kNetwork)>();
    networkLayer.init(socket);

    EXPECT_CALL(loanPublisherBase.getAppLayer(), restitute).WillOnce(Return(ReturnCode::kOk));
    LoanPublisherBase::ReceiveRestitution(loanPublisherBase, socket, msg);
}

} // namespace pub_sub_ut
} // namespace test
