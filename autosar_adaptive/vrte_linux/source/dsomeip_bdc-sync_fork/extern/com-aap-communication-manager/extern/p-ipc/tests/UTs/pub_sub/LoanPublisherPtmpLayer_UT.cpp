/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mocks

// Mockins
#include "mockins/pipc/loan/Creditor.hpp"
#include "mockins/pipc/loan/LoanId.hpp"
#include "mockins/pipc/loan/SamplePtr.hpp"
#include "mockins/pipc/protocol/Protocol.hpp"
#include "mockins/pipc/protocol/PtmpEndpoint.hpp"

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/LoanPublisherPtmpLayer.hpp"
#undef private
#undef protected

#include "MockFunctionWrapper.hpp"

#include "gtest/gtest.h"
#include <array>

using namespace pipc;
using namespace protocol;
using namespace loan;
using namespace pub_sub;
using namespace ::testing;

namespace test
{
namespace pub_sub_ut
{
using PtmpEndpoint = PtmpEndpoint<3u,
                                  DefaultLayer,
                                  DefaultLayer,
                                  DefaultLayer,
                                  DefaultLayer,
                                  DefaultLayer,
                                  DefaultLayer,
                                  DefaultLayer,
                                  DefaultLayer>;
using PtpEndpoint  = PtpEndpoint<DefaultLayer, DefaultLayer, DefaultLayer, DefaultLayer>;

class LoanPublisherPtmpLayer_UT : public ::testing::Test
{
public:
    void SetUp() override
    {
        ASSERT_TRUE(endpointEntries[0].tryAllocate());
        ASSERT_TRUE(endpointEntries[1].tryAllocate());
        ASSERT_TRUE(endpointEntries[2].tryAllocate());
    }

    PtmpEndpoint ptmpEndpoint;
    std::array<PtmpEndpoint::PtpEndpointEntry, 3u> endpointEntries;
    PtpEndpoint& subscriber0 = endpointEntries[0].getEndpoint();
    PtpEndpoint& subscriber1 = endpointEntries[1].getEndpoint();
    pub_sub::LoanPublisherPtmpLayer<3u> testLayer;
    LoanId loanId;
};

/**
 * @test onNotification with StateIdle.
 *
 * Expectation is that no subscriber is deactivated.
 */
TEST_F(LoanPublisherPtmpLayer_UT, onNotification_StateIdle)
{
    testLayer.activateSubscriber(ptmpEndpoint, 0);
    testLayer.activateSubscriber(ptmpEndpoint, 1);

    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);

    EXPECT_CALL(ptmpEndpoint, idx).Times(0);
    EXPECT_CALL(testLayer.getCreditor(), reclaim).Times(0);
    testLayer.onNotification<LayerType::kApp>(ptmpEndpoint, LayerStateChange::kIdle, subscriber0);
    // No subscriber should be deactivated
    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);
}

/**
 * @test onNotification with StateValid.
 *
 * Expectation is that no subscriber is deactivated.
 */
TEST_F(LoanPublisherPtmpLayer_UT, onNotification_StateValid)
{
    testLayer.activateSubscriber(ptmpEndpoint, 0);
    testLayer.activateSubscriber(ptmpEndpoint, 1);

    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);

    EXPECT_CALL(ptmpEndpoint, idx).Times(0);
    EXPECT_CALL(testLayer.getCreditor(), reclaim).Times(0);
    testLayer.onNotification<LayerType::kApp>(ptmpEndpoint, LayerStateChange::kValid, subscriber0);
    // No subscriber should be deactivated
    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);
}

/**
 * @test onNotification with StateInvalid.
 *
 * Expectation is that subscribers are deactivated.
 */
TEST_F(LoanPublisherPtmpLayer_UT, onNotification_StateInvalid)
{
    // activate subscriber 0 & 1
    testLayer.activateSubscriber(ptmpEndpoint, 0);
    testLayer.activateSubscriber(ptmpEndpoint, 1);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);

    EXPECT_CALL(ptmpEndpoint, idx).Times(1).WillOnce(Return(0));
    EXPECT_CALL(testLayer.getCreditor(), reclaim(0)).Times(1);
    testLayer.onNotification<LayerType::kApp>(ptmpEndpoint, LayerStateChange::kInvalid, subscriber0);
    // Subscriber from index 0 should be deactivated
    ASSERT_EQ(testLayer.activeSubscribers_, 0b10);
    ASSERT_TRUE(testLayer.hasSubscribers());

    testing::Mock::VerifyAndClearExpectations(&ptmpEndpoint);

    EXPECT_CALL(ptmpEndpoint, idx).Times(1).WillOnce(Return(1));
    EXPECT_CALL(testLayer.getCreditor(), reclaim(1)).Times(1);
    testLayer.onNotification<LayerType::kApp>(ptmpEndpoint, LayerStateChange::kInvalid, subscriber0);
    // Subscriber from index 1 should be deactivated
    ASSERT_EQ(testLayer.activeSubscribers_, 0b00);
    ASSERT_FALSE(testLayer.hasSubscribers());
}

/**
 * @test onNotification with StateInvalid and with hasSubscribersCbk.
 *
 * Expectation is that hasSubscribersCbk is called with false.
 */
TEST_F(LoanPublisherPtmpLayer_UT, onNotification_StateInvalid_CallHasSubscribersCbk)
{
    MockFunctionWrapper<void(bool)> hasSubscribersCbk;
    testLayer.registerHasSubscribersCbk(hasSubscribersCbk.AsStdFunction());

    // StateInvalid notification for the last active subscriber shall call hasSubscribersCbk(false)
    {
        testLayer.activateSubscriber(ptmpEndpoint, 0);

        EXPECT_CALL(ptmpEndpoint, idx).Times(1).WillOnce(Return(0));
        EXPECT_CALL(testLayer.getCreditor(), reclaim(0)).Times(1);
        EXPECT_CALL(hasSubscribersCbk, Call(false));
        testLayer.onNotification<LayerType::kApp>(ptmpEndpoint, LayerStateChange::kInvalid, subscriber0);
    }

    // StateInvalid notification for an already deactivated subscriber shall not call hasSubscribersCbk again
    {
        EXPECT_CALL(ptmpEndpoint, idx).Times(1).WillOnce(Return(0));
        EXPECT_CALL(testLayer.getCreditor(), reclaim(0)).Times(1);
        EXPECT_CALL(hasSubscribersCbk, Call(false)).Times(0);
        testLayer.onNotification<LayerType::kApp>(ptmpEndpoint, LayerStateChange::kInvalid, subscriber0);
    }
}

/**
 * @test Other version of onNotification.
 *
 * Nothing to be checked on this version of onNotification, it is just for coverage.
 */
TEST_F(LoanPublisherPtmpLayer_UT, onNotification_OtherVersion)
{
    testLayer.onNotification<LayerType::kApp>(ptmpEndpoint, LayerStateChange::kInvalid);
}

/**
 * @test restitute
 *
 * Expectation is that it will call the creditor's restitute.
 */
TEST_F(LoanPublisherPtmpLayer_UT, restitute)
{
    EXPECT_CALL(testLayer.getCreditor(), restitute).WillOnce(Return(ReturnCode::kOk));
    EXPECT_EQ(testLayer.restitute(loanId), ReturnCode::kOk);
}

/**
 * @test sendData while the publisher is not offering.
 *
 * Expectation is that getEndpointEntries will not be called to be able to send datagrams.
 */
TEST_F(LoanPublisherPtmpLayer_UT, sendData_not_offering)
{
    testLayer.activateSubscriber(ptmpEndpoint, 0);
    testLayer.activateSubscriber(ptmpEndpoint, 1);

    EXPECT_CALL(ptmpEndpoint, getEndpointEntries).Times(0);
    EXPECT_CALL(testLayer.getCreditor(), loan_).Times(0);
    SamplePtr<uint64_t> sample;
    testLayer.sendData(ptmpEndpoint, sample, false);
}

/**
 * @test sendData without active subscribers.
 *
 * Expectation is that getEndpointEntries will not be called to be able to send datagrams.
 */
TEST_F(LoanPublisherPtmpLayer_UT, sendData_no_subscribers)
{
    EXPECT_CALL(ptmpEndpoint, getEndpointEntries).Times(0);
    SamplePtr<uint64_t> sample;
    testLayer.sendData(ptmpEndpoint, sample, true);
}

/**
 * @test sendData with one fail sendDatagram.
 *
 * Expectation is that creditor's restitute will be called for the failed sendDatagram.
 */
TEST_F(LoanPublisherPtmpLayer_UT, sendData_DatagramSendFail)
{
    // activate subscriber 0 & 1
    testLayer.activateSubscriber(ptmpEndpoint, 0);
    testLayer.activateSubscriber(ptmpEndpoint, 1);

    EXPECT_CALL(ptmpEndpoint, getEndpointEntries).Times(1).WillOnce(ReturnRef(endpointEntries));
    EXPECT_CALL(testLayer.getCreditor(), loan_).WillOnce(ReturnRef(loanId));

    // Subscriber 1 sendDatagram will fail
    EXPECT_CALL(subscriber0, sendDatagram_).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(subscriber1, sendDatagram_).WillOnce(Return(ReturnCode::kGeneralError));

    // Only one restitute will be called for subscriber 1
    EXPECT_CALL(testLayer.getCreditor(), restitute).WillOnce(Return(ReturnCode::kOk));

    SamplePtr<uint64_t> sample;
    testLayer.sendData(ptmpEndpoint, sample, true);
}

/**
 * @test sendData with all sendDatagram succeeding
 *
 * Expectation is that creditor's restitute will not be called.
 */
TEST_F(LoanPublisherPtmpLayer_UT, sendData_Ok)
{
    // activate subscriber 0 & 1
    testLayer.activateSubscriber(ptmpEndpoint, 0);
    testLayer.activateSubscriber(ptmpEndpoint, 1);

    EXPECT_CALL(ptmpEndpoint, getEndpointEntries).Times(1).WillOnce(ReturnRef(endpointEntries));
    EXPECT_CALL(testLayer.getCreditor(), loan_).WillOnce(ReturnRef(loanId));

    // Send datagram will succeed for bouth subscribers
    EXPECT_CALL(subscriber0, sendDatagram_).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(subscriber1, sendDatagram_).WillOnce(Return(ReturnCode::kOk));

    EXPECT_CALL(testLayer.getCreditor(), restitute).Times(0);

    SamplePtr<uint64_t> sample;
    testLayer.sendData(ptmpEndpoint, sample, true);
}

} // namespace pub_sub_ut
} // namespace test
