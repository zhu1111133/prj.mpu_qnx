/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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
using LoanPublisherBase = LoanPublisherBase<1, 20, LoanPublisherPtmpLayer<20>>;
using PtpEndpoint       = LoanPublisherBase::Endpoint::PtpEndpoint;

static session::ProviderId providerId{1, 2, 3};

/**
 * @brief Basic function tests for a LoanPublisher.
 */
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

/** @test Call to doRegistration. */
TEST_F(LoanPublisherBase_UT, doRegistration)
{
    // The standalone runtime will lead to a state notification in the app layer
    EXPECT_CALL(loanPublisherBase.getAppLayer(), onNotification_).Times(1);
    loanPublisherBase.doRegistration();
}

/**
 * @test ReceiveRestitution with invalid session id.
 */
TEST_F(LoanPublisherBase_UT, ReceiveRestitution_InvalidSessionId)
{
    msg.payload() = LoanId{0};
    EXPECT_CALL(loanPublisherBase.getAppLayer(), restitute).Times(0);
    LoanPublisherBase::ReceiveRestitution(loanPublisherBase, socket, &msg);
}

/**
 * @test ReceiveRestitution with invalid socket.
 */
TEST_F(LoanPublisherBase_UT, ReceiveRestitution_InvalidSocket)
{
    msg.payload()      = LoanId{12};
    EndpointId id      = 0;
    subscriberEndpoint = loanPublisherBase.endpoint_.allocate(id);

    EXPECT_CALL(loanPublisherBase.getAppLayer(), restitute).Times(0);
    LoanPublisherBase::ReceiveRestitution(loanPublisherBase, socket, &msg);
}

/**
 * @test ReceiveRestitution with invalid loanId.
 */
TEST_F(LoanPublisherBase_UT, ReceiveRestitution_InvalidLoan)
{
    msg.payload()      = LoanId{12};
    EndpointId id      = 0;
    subscriberEndpoint = loanPublisherBase.endpoint_.allocate(id);
    auto& networkLayer = subscriberEndpoint->getLayer<protocol::kNetwork>();
    networkLayer.init(socket);

    EXPECT_CALL(loanPublisherBase.getAppLayer(), restitute).WillOnce(Return(ReturnCode::kGeneralError));
    LoanPublisherBase::ReceiveRestitution(loanPublisherBase, socket, &msg);
}

/**
 * @test ReceiveRestitution with valid message and socket.
 */
TEST_F(LoanPublisherBase_UT, ReceiveRestitution_Valid)
{
    msg.payload()      = LoanId{12};
    EndpointId id      = 0;
    subscriberEndpoint = loanPublisherBase.endpoint_.allocate(id);
    auto& networkLayer = subscriberEndpoint->getLayer<protocol::kNetwork>();
    networkLayer.init(socket);

    EXPECT_CALL(loanPublisherBase.getAppLayer(), restitute).WillOnce(Return(ReturnCode::kOk));
    LoanPublisherBase::ReceiveRestitution(loanPublisherBase, socket, &msg);
}

} // namespace pub_sub_ut
} // namespace test
