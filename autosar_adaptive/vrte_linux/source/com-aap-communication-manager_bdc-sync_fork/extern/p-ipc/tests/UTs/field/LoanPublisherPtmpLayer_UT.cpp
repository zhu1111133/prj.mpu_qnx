/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mocks
#include "mocks/pipc/protocol/Mock_Message.hpp"
#include "mocks/pipc/utils/Mock_TrivialVariant.hpp"

// Mockins
#include "mockins/pipc/loan/Creditor.hpp"
#include "mockins/pipc/loan/LoanId.hpp"
#include "mockins/pipc/loan/SamplePtr.hpp"
#include "mockins/pipc/protocol/Protocol.hpp"
#include "mockins/pipc/protocol/PtmpEndpoint.hpp"

// Unit Under Test
#define private public
#define protected public
#include "pipc/field/LoanPublisherPtmpLayer.hpp"
#undef private
#undef protected

#include "MockFunctionWrapper.hpp"

#include "gtest/gtest.h"

using namespace pipc;
using namespace protocol;
using namespace loan;
using namespace field;
using namespace ::testing;
namespace test
{
namespace field_ut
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
class FieldLoanPublisherPtmpLayer_UT : public ::testing::Test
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
    field::LoanPublisherPtmpLayer<3> testLayer;
    LoanId loanId;
};

/**
 * @test activate and deactivate Subscribers and sent initial datagram.
 *
 * Expectation is that for subscriber 0 an initial datagram is sent.
 */
TEST_F(FieldLoanPublisherPtmpLayer_UT, activateSubscriber_deactivateSubscriber_Ok)
{
    testLayer.currentLoanId_.emplace(loanId);
    testLayer.isOfferingSubscription_ = true;
    EXPECT_CALL(ptmpEndpoint, getEndpointEntries).Times(2).WillRepeatedly(ReturnRef(endpointEntries));
    EXPECT_CALL(subscriber0, sendDatagram_).Times(1).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(subscriber1, sendDatagram_).Times(1).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(testLayer.getCreditor(), addDebitors).WillRepeatedly(Return(ReturnCode::kOk));

    EXPECT_TRUE(testLayer.activateSubscriber(ptmpEndpoint, 0));
    EXPECT_FALSE(testLayer.activateSubscriber(ptmpEndpoint, 1));

    EXPECT_FALSE(testLayer.deactivateSubscriber(1));
    EXPECT_TRUE(testLayer.deactivateSubscriber(0));
}

/**
 * @test activate and deactivate Subscribers and sent initial datagram fails.
 *
 * Expectation is that for subscriber 0 an initial datagram is requested to be sent but failing. The function shall
 * return false in this case.
 */
TEST_F(FieldLoanPublisherPtmpLayer_UT, activateSubscriber_sendDatagram_Nok)
{
    testLayer.currentLoanId_.emplace(loanId);
    testLayer.isOfferingSubscription_ = true;
    EXPECT_CALL(ptmpEndpoint, getEndpointEntries).Times(1).WillOnce(ReturnRef(endpointEntries));
    EXPECT_CALL(subscriber0, sendDatagram_).Times(1).WillOnce(Return(ReturnCode::kGeneralError));
    EXPECT_CALL(testLayer.getCreditor(), restitute).Times(1).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(testLayer.getCreditor(), addDebitors).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_FALSE(testLayer.activateSubscriber(ptmpEndpoint, 0));
}

/**
 * @test sendData.
 *
 * Expectation is that the datagram for subscriber0 is sent.
 */
TEST_F(FieldLoanPublisherPtmpLayer_UT, sendData_Ok)
{
    // activate subscribers and set actions for activateSubscriber and sendData.
    testLayer.currentLoanId_.emplace(loanId);
    EXPECT_CALL(ptmpEndpoint, getEndpointEntries).Times(2).WillRepeatedly(ReturnRef(endpointEntries));
    EXPECT_CALL(subscriber0, sendDatagram_).Times(2).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(testLayer.getCreditor(), addDebitors).WillRepeatedly(Return(ReturnCode::kOk));
    testLayer.isOfferingSubscription_ = true;

    EXPECT_TRUE(testLayer.activateSubscriber(ptmpEndpoint, 0));

    EXPECT_CALL(testLayer.getCreditor(), restitute).Times(1).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(testLayer.getCreditor(), loan_).Times(1).WillOnce(ReturnRef(loanId));

    // call the function under test.
    SamplePtr<uint64_t> sample;
    testLayer.sendData(ptmpEndpoint, sample, true);
}

/**
 * @test sendData with failing SentDatagram call.
 *
 * Expectation is that the loan is restituted.
 */
TEST_F(FieldLoanPublisherPtmpLayer_UT, sendData_Nok)
{
    // activate subscribers and set actions for activateSubscriber and sendData.
    testLayer.currentLoanId_.emplace(loanId);
    EXPECT_CALL(ptmpEndpoint, getEndpointEntries).Times(1).WillRepeatedly(ReturnRef(endpointEntries));
    EXPECT_CALL(subscriber0, sendDatagram_).Times(1).WillRepeatedly(Return(ReturnCode::kGeneralError));
    testLayer.isOfferingSubscription_ = true;
    testLayer.activeSubscribers_      = 0b1;

    EXPECT_CALL(testLayer.getCreditor(), restitute).Times(2).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(testLayer.getCreditor(), loan_).Times(1).WillOnce(ReturnRef(loanId));

    SamplePtr<uint64_t> sample;
    testLayer.sendData(ptmpEndpoint, sample, true);
}

/**
 * @test sendData while is not offering.
 *
 * Expectation is that getEndpointEntries will not be called and no datagrams are sent.
 */
TEST_F(FieldLoanPublisherPtmpLayer_UT, sendDataNoOfferingPublisher_Ok)
{
    // activate subscribers and set actions for activateSubscriber and sendData.
    testLayer.currentLoanId_.emplace(loanId);
    EXPECT_CALL(ptmpEndpoint, getEndpointEntries).Times(1).WillOnce(ReturnRef(endpointEntries));
    EXPECT_CALL(subscriber0, sendDatagram_).Times(1).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(testLayer.getCreditor(), addDebitors).WillRepeatedly(Return(ReturnCode::kOk));

    EXPECT_TRUE(testLayer.activateSubscriber(ptmpEndpoint, 0));

    EXPECT_CALL(testLayer.getCreditor(), restitute).Times(1).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(testLayer.getCreditor(), loan_).Times(1).WillOnce(ReturnRef(loanId));

    // call the function under test.
    SamplePtr<uint64_t> sample;
    testLayer.sendData(ptmpEndpoint, sample, false);
}

/**
 * @test sendData while is not offering.
 *
 * Expectation is that getEndpointEntries will not be called and no datagrams are sent.
 */
TEST_F(FieldLoanPublisherPtmpLayer_UT, sendDataNoOfferingSubscriptionPublisher_Ok)
{
    // activate subscribers and set actions for activateSubscriber and sendData.
    testLayer.currentLoanId_.emplace(loanId);
    testLayer.isOfferingSubscription_ = false;
    EXPECT_CALL(ptmpEndpoint, getEndpointEntries).Times(0);
    EXPECT_CALL(subscriber0, sendDatagram_).Times(0);
    EXPECT_TRUE(testLayer.activateSubscriber(ptmpEndpoint, 0));

    EXPECT_CALL(testLayer.getCreditor(), restitute).Times(1).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(testLayer.getCreditor(), loan_).Times(1).WillRepeatedly(ReturnRef(loanId));

    // call the function under test.
    SamplePtr<uint64_t> sample;
    testLayer.sendData(ptmpEndpoint, sample, false);
}

/**
 * @test Call sendData twice and check wether currentLoanId is set correctly.
 *
 * Expectation is that the first sendData call sets the currentLoadId_ Optional and the second call restitues the loan.
 */
TEST_F(FieldLoanPublisherPtmpLayer_UT, sendDataSetCurrentLoanId_Ok)
{
    // activate subscribers and set actions for activateSubscriber and sendData.
    testLayer.currentLoanId_.reset();
    EXPECT_CALL(ptmpEndpoint, getEndpointEntries).Times(0);
    EXPECT_CALL(subscriber0, sendDatagram_).Times(0);
    testLayer.isOfferingSubscription_ = false;
    EXPECT_TRUE(testLayer.activateSubscriber(ptmpEndpoint, 0));

    EXPECT_CALL(testLayer.getCreditor(), loan_).Times(2).WillRepeatedly(ReturnRef(loanId));
    EXPECT_CALL(testLayer.getCreditor(), restitute).Times(1).WillOnce(Return(ReturnCode::kOk));

    // call the function under test.
    SamplePtr<uint64_t> sample;
    testLayer.sendData(ptmpEndpoint, sample, true);
    testLayer.sendData(ptmpEndpoint, sample, true);
}

/**
 * @test Call receive and go through all branches.
 *
 * Expectation is that the activeSubscriber_ flag bitfield is set correctly based on the pdu index.
 */
TEST_F(FieldLoanPublisherPtmpLayer_UT, receive_FullScenario)
{
    pipc::protocol::mock::Mock_Message<pipc::utils::mock::Mock_TrivialVariant<uint64_t>,
                                       LayerType::kApp,
                                       DefaultLayer,
                                       DefaultLayer,
                                       DefaultLayer,
                                       DefaultLayer>
        pdu;
    pipc::utils::mock::Mock_TrivialVariant<uint64_t> trivialPayload;
    EXPECT_CALL(pdu, payload).Times(4).WillRepeatedly(ReturnRef(trivialPayload));
    // calling receive() 4 times with payload.index()
    // returning: subscribe (id 0) -> subscribe (id 1) -> unsubscribe (id 1) -> out of boundary value
    EXPECT_CALL(trivialPayload, index)
        .Times(4)
        .WillOnce(Return(pub_sub::SubscriberMsgs::kSubscriptionIndication))
        .WillOnce(Return(pub_sub::SubscriberMsgs::kSubscriptionIndication))
        .WillOnce(Return(pub_sub::SubscriberMsgs::kUnsubscriptionIndication))
        .WillOnce(Return(5u));
    EXPECT_CALL(subscriber0, send_).Times(3);
    // return ids in each receive call in sequence ( 0 -> 1 -> 0 )
    EXPECT_CALL(ptmpEndpoint, idx).Times(3).WillOnce(Return(0)).WillOnce(Return(1)).WillOnce(Return(0));

    ASSERT_FALSE(testLayer.hasSubscribers());
    ASSERT_EQ(testLayer.activeSubscribers_, 0b00);
    ASSERT_EQ(testLayer.receive<LayerType::kApp>(ptmpEndpoint, pdu, subscriber0), ReturnCode::kOk);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b01);
    ASSERT_EQ(testLayer.receive<LayerType::kApp>(ptmpEndpoint, pdu, subscriber0), ReturnCode::kOk);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);
    ASSERT_EQ(testLayer.receive<LayerType::kApp>(ptmpEndpoint, pdu, subscriber0), ReturnCode::kOk);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b10);
    ASSERT_EQ(testLayer.receive<LayerType::kApp>(ptmpEndpoint, pdu, subscriber0), ReturnCode::kInvalidSubscriptionMsg);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b10);
}

/**
 * @test Call receive without offering Subscription.
 *
 * Expectation is that no subschriber.send is invoked.
 */
TEST_F(FieldLoanPublisherPtmpLayer_UT, receive_SubscriptionIndication_NotOffering)
{
    pipc::protocol::mock::Mock_Message<pipc::utils::mock::Mock_TrivialVariant<uint64_t>,
                                       LayerType::kApp,
                                       DefaultLayer,
                                       DefaultLayer,
                                       DefaultLayer,
                                       DefaultLayer>
        pdu;
    pipc::utils::mock::Mock_TrivialVariant<uint64_t> trivialPayload;

    EXPECT_CALL(pdu, payload).WillOnce(ReturnRef(trivialPayload));
    EXPECT_CALL(trivialPayload, index).WillOnce(Return(pub_sub::SubscriberMsgs::kSubscriptionIndication));
    EXPECT_CALL(ptmpEndpoint, idx).WillOnce(Return(0));
    EXPECT_CALL(subscriber0, send_).Times(0);

    testLayer.isOfferingSubscription_ = false;
    ASSERT_EQ(testLayer.receive<LayerType::kApp>(ptmpEndpoint, pdu, subscriber0), ReturnCode::kOk);

    ASSERT_TRUE(testLayer.hasSubscribers());
    ASSERT_EQ(testLayer.activeSubscribers_, 0b01);
}

} // namespace field_ut
} // namespace test
