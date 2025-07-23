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
#include "mockins/pipc/loan/Creditor.hpp"
#include "mockins/pipc/loan/LoanId.hpp"
#include "mockins/pipc/loan/SamplePtr.hpp"
#include "mockins/pipc/network/Socket.hpp"

// Unit Under Test
#define private public
#define protected public
#include "pipc/field/LoanPublisherPtmpLayer.hpp"
#undef private
#undef protected

#include "MockFunctionWrapper.hpp"
#include "pipc/network/PtpLayer.hpp"
#include "pipc/pub_sub/LoanPublisherPtpLayer.hpp"
#include "pipc/transport/PtpLayer.hpp"

#include "gtest/gtest.h"

using namespace pipc;
using namespace protocol;
using namespace loan;
using namespace field;
using namespace network;
using namespace ::testing;
namespace test
{
namespace field_ut
{
/// @defgroup FieldLoanPublisherPtmpLayer_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FieldLoanPublisherPtmpLayer_UT
///     :id: TS_FieldLoanPublisherPtmpLayer_UT
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     **Test Design**
///
///         The main goal of this test is to check how the sending of the datagrams work within different scenarios (subscriber is active, not active, restitution not OK,
///         send the data while not offering, send the data while there are no active subscribers and receive the subscription status while not offering). In most of the
///         test cases, there are one or 2 endpoints representing different publisher that refer to either some active subscribers or no active subscribers. The publishers
///         are in charge of sending the data, thus resulting the different scenarios that are being tested (mentioned above). See extended rational.
///
///     *Test techniques rationale:*
///            - **equivalence class testing** is applicable, there are multiple equi classes for different methods that are identified. See extended rational.
///            - **boundary testing method** is not applicable, no specific values limits are used here
///            - **requirement based method** is not applicable, this is a Unit Test
///            - **interface testing** is applicable, different methods of the FieldLoanPublisher are tested.
///
///
///     *Extended test techniques rational*
///            - template<size_t NEndpoints, class T0, class T1, class T2, class T3, class T4, class T5, class T6, class T7> inline bool pipc::pub_sub::PublisherPtmpLayer<pipc::field::LoanPublisherPtmpLayer<3UL>>::activateSubscriber(<error-type>)
///                - **equi class testing**: applicable. Identified equi classes:
///                    - activateSubscriber(endpointValFree,...) activate a subscriber on a valid endpoint (the subscriber was not activated before)
///                    - activateSubscriber(endpointValBusy,...) activate a subscriber on a valid endpoint (the subscriber was already activated)
///                    - activateSubscriber(endpointIVal,...) activate a subscriber on an invalid endpoint
///
///                  In this UT, however, only the first 2 equi classes are applicable.
///                - **interface testing**: applicable. the result of the function is being asserted.
///
///            - inline ReturnCode receive(protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>& endpoint, TMsg& pdu, protocol::PtpEndpoint<T0, T1, T2, T3>& subscriber)
///                 - **equi class testing**: applicable. Identified equi classes:
///                     - receive(endpointVal,subscriberVal) receive message from a valid endpoint and a valid subscriber
///                     - receive(endpointVal,subscriberIVal) receive message from a valid endpoint but from invalid subscriber (ReturnCode::kInvalidSubscriptionMsg will be returned here)
///                     - receive(endpointIVal,...) receive message from an invalid endpoint
///                         - subscriber does not count in this case, however (covering all 2 subcases, with both valid or invalid subscription)
///
///                   In this UT, however only the first 2 cases are covered.
///                 - **interface testing**: applicable. The pipc::ReturnCode is asserted.
///
///            - inline bool pipc::pub_sub::PublisherPtmpLayer<pipc::field::LoanPublisherPtmpLayer<3UL>>::hasSubscribers() const
///                 - **equi class testing**: applicable. Identified equi classes are:
///                     - hasSubscribers() returning true when the underlying number of active subscribers is greater than 0
///                     - hasSubscribers() returning false, otherwise.
///                 
///                   In this UT, both equi classes are being tested.
///                 - **interface testing**: applicable. The return boolean value of the function is being asserted.
///
///              There are also some objects that are contributing to the testing of the scenarios, namely:
///                 -     PtmpEndpoint ptmpEndpoint
///                 -     Socket sockets[2U]
///                 -     PtpEndpoint& subscriber0                    
///                 -     PtpEndpoint& subscriber1                    
///                 -     field::LoanPublisherPtmpLayer<3>& testLayer 
///                 -     LoanId loanId
///
///     .. doxygengroup:: FieldLoanPublisherPtmpLayer_UT_Test_Cases
///        :project: PIPC
///
/// @endverbatim
using PtmpEndpoint = PtmpEndpoint<3u,
                                  network::PtpLayer,
                                  transport::PtpLayer,
                                  DefaultLayer,
                                  pub_sub::LoanPublisherPtpLayer,
                                  DefaultLayer,
                                  DefaultLayer,
                                  DefaultLayer,
                                  LoanPublisherPtmpLayer<3u>>;
using PtpEndpoint  = PtmpEndpoint::PtpEndpoint;
class FieldLoanPublisherPtmpLayer_UT : public ::testing::Test
{
public:
    void SetUp() override
    {
        for (size_t i = 0; i < 2; i++)
        {
            EndpointId idx;
            auto endpoint = ptmpEndpoint.allocate(idx);
            ASSERT_NE(endpoint, nullptr);
            endpoint->getLayer<static_cast<size_t>(protocol::LayerType::kNetwork)>().init(sockets[i]);
        }
    }

    void TearDown() override
    {
        testLayer.activeSubscribers_ = 0UL;
    }

    PtmpEndpoint ptmpEndpoint;
    Socket sockets[2U];
    PtpEndpoint& subscriber0                    = *ptmpEndpoint.getEndpointEntries()[0].endpoint_;
    PtpEndpoint& subscriber1                    = *ptmpEndpoint.getEndpointEntries()[1].endpoint_;
    field::LoanPublisherPtmpLayer<3>& testLayer = ptmpEndpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>();
    LoanId loanId;
};

/// @addtogroup FieldLoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Activate a subscriber, deactivate it and test that everything works accordingly.**
///
/// **Test Steps**
///     #. Add curent loan (identified by its ID) to the current test layer.
///     #. Make the layer available for offering subscriptions.
///     #. For the first endpoint, on its App layer, set the maximum samples to 1.
///     #. For the second endpoint, on its App layer, set the maximum samples to 1.
///     #. Make sure subscription is sent to both endpoints (on both sockets).
///     #. Activate the subscriber on the endpoint for the first entry. Make sure the subscriber is active.
///     #. Activate the subscriber on the endpoint for the second entry. Make sure the operation does not succeed, since the previous activation was just done.
///     #. Deactivate the subscriber on the endpoint for the second entry. Make sure the operation does not succeed, since no activation was done here.
///     #. Deactivate the subscriber on the endpoint for the first entry. Make sure the operation succeeds, since the activation was successfully done here in the first place.
///
/// **Expected Result:**
///     #. Both sockets send the subscription to both endpoints.
///     #. For the first endpoint, in the first entry, the subscriber is active, and for the second entry, it is not active.
///     #. Deactivation is successful for the first entry (containing a valid active subscriber), while for the second is not successful.
///
/// @endverbatim
TEST_F(FieldLoanPublisherPtmpLayer_UT, activateSubscriber_deactivateSubscriber_Ok)
{
    testLayer.currentLoanId_.emplace(loanId);
    testLayer.isOfferingSubscription_ = true;
    ptmpEndpoint.getEndpointEntries()[0]
        .getEndpoint()
        .template getLayer<static_cast<size_t>(protocol::LayerType::kApp)>()
        .maxSampleCount()
        .set(1UL);
    ptmpEndpoint.getEndpointEntries()[1]
        .getEndpoint()
        .template getLayer<static_cast<size_t>(protocol::LayerType::kApp)>()
        .maxSampleCount()
        .set(1UL);
    EXPECT_CALL(sockets[0], trySend_).Times(1);
    EXPECT_CALL(sockets[1], trySend_).Times(1);
    EXPECT_CALL(testLayer.getCreditor(), addDebitors).WillRepeatedly(Return(ReturnCode::kOk));

    EXPECT_TRUE(testLayer.activateSubscriber(ptmpEndpoint, 0));
    EXPECT_FALSE(testLayer.activateSubscriber(ptmpEndpoint, 1));

    EXPECT_FALSE(testLayer.deactivateSubscriber(1));
    EXPECT_TRUE(testLayer.deactivateSubscriber(0));
}


/// @addtogroup FieldLoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Activate a subscriber and send the datagram fails.**
///
/// **Test Steps**
///     #. Add curent loan (identified by its ID) to the current test layer.
///     #. Make the layer available for offering subscriptions.
///     #. For the first endpoint, on its App layer, set the maximum samples to 1.
///     #. Force the send of the initial datagram to fail.
///     #. Force the restitution for one subscriber to succeed.
///     #. Allow the continuous adding of the new loans to the layer.
///     #. Make sure that in the cases above, the activation of the subscriber, for the first entry and designated endpoint is possible.
///
/// **Expected Result:**
///     #. For a subscriber, if the operation of sending the initial datagram fails, the activation of the subscriber for first entry is still possible.
///
/// @endverbatim
TEST_F(FieldLoanPublisherPtmpLayer_UT, activateSubscriber_sendDatagram_Nok)
{
    testLayer.currentLoanId_.emplace(loanId);
    testLayer.isOfferingSubscription_ = true;
    ptmpEndpoint.getEndpointEntries()[0]
        .getEndpoint()
        .template getLayer<static_cast<size_t>(protocol::LayerType::kApp)>()
        .maxSampleCount()
        .set(1UL);
    EXPECT_CALL(sockets[0], trySend_).WillOnce(Return(ReturnCode::kGeneralError));
    EXPECT_CALL(testLayer.getCreditor(), restitute).Times(1).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(testLayer.getCreditor(), addDebitors).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_TRUE(testLayer.activateSubscriber(ptmpEndpoint, 0));
}

/// @addtogroup FieldLoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Activate a subscriber and send the datagram succeeds, restitution is not ok.**
///
/// **Test Steps**
///     #. Add curent loan (identified by its ID) to the current test layer.
///     #. Make the layer available for offering subscriptions.
///     #. For the first endpoint, on its App layer, set the maximum samples to 1.
///     #. Force the send of the initial datagram to fail.
///     #. Force the restitution for one subscriber to fail.
///     #. Allow the continuous adding of the new loans to the layer.
///     #. Make sure that in the cases above, the activation of the subscriber, for the first entry and designated endpoint is possible.
///
/// **Expected Result:**
///     #. For a subscriber, if the operation of sending the initial datagram fails, the activation of the subscriber for first entry is still possible.
///
/// @endverbatim
TEST_F(FieldLoanPublisherPtmpLayer_UT, activateSubscriber_sendDatagram_restitute_Nok)
{
    testLayer.currentLoanId_.emplace(loanId);
    testLayer.isOfferingSubscription_ = true;
    ptmpEndpoint.getEndpointEntries()[0]
        .getEndpoint()
        .template getLayer<static_cast<size_t>(protocol::LayerType::kApp)>()
        .maxSampleCount()
        .set(1UL);
    EXPECT_CALL(sockets[0], trySend_).WillOnce(Return(ReturnCode::kGeneralError));
    EXPECT_CALL(testLayer.getCreditor(), restitute).Times(1).WillOnce(Return(ReturnCode::kGeneralError));
    EXPECT_CALL(testLayer.getCreditor(), addDebitors).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_TRUE(testLayer.activateSubscriber(ptmpEndpoint, 0));
    // TODO: Check if the stdout contained "Process restitution failed!"
}

/// @addtogroup FieldLoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send data works fine.**
///
/// **Test Steps**
///     #. Add curent loan (identified by its ID) to the current test layer.
///     #. Make the layer available for offering subscriptions.
///     #. For the first endpoint, on its App layer, set the maximum samples to 1.
///     #. Make sure that initial datagram is sent.
///     #. Allow the continuous adding of the new loans to the layer.
///     #. Mark that the layer is offering subscription service.
///     #. Make sure that in the cases above, activation of first subscriber is possible.
///     #. Allow the restitution of the subscriber.
///     #. Fetch the current loan's ID.
///     #. Send the data.
///
/// **Expected Result:**
///     #. For a subscriber, in normal conditions, while offering, the sending of the initial datagram (containing the loan's ID) works.
///
/// @endverbatim
TEST_F(FieldLoanPublisherPtmpLayer_UT, sendData_Ok)
{
    // activate subscribers and set actions for activateSubscriber and sendData.
    testLayer.currentLoanId_.emplace(loanId);
    ptmpEndpoint.getEndpointEntries()[0]
        .getEndpoint()
        .template getLayer<static_cast<size_t>(protocol::LayerType::kApp)>()
        .maxSampleCount()
        .set(1UL);
    EXPECT_CALL(sockets[0], trySend_).Times(1);
    EXPECT_CALL(testLayer.getCreditor(), addDebitors).WillRepeatedly(Return(ReturnCode::kOk));
    testLayer.isOfferingSubscription_ = true;

    EXPECT_TRUE(testLayer.activateSubscriber(ptmpEndpoint, 0));

    EXPECT_CALL(testLayer.getCreditor(), restitute).Times(1).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(testLayer.getCreditor(), loan_).Times(1).WillOnce(ReturnRef(loanId));

    // call the function under test.
    SamplePtr<uint64_t> sample;
    testLayer.sendData(ptmpEndpoint, sample, true);
}

/// @addtogroup FieldLoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send data does not work fine.**
///
/// **Test Steps**
///     #. Add curent loan (identified by its ID) to the current test layer.
///     #. Make the layer available for offering subscriptions.
///     #. For the first endpoint, on its App layer, set the maximum samples to 1.
///     #. Force the failure of sending the initial datagram.
///     #. Mark that the layer is offering subscription service.
///     #. Mark that there is only 1 active subscriber on the test layer.
///     #. Allow continuous restitution for 2 different loans.
///     #. Allow only one additional loan.
///     #. Send the datagram containing the informations above to the designated endpoint.
///
/// **Expected Result:**
///     #. For a subscriber, while offering, allowing 1 active subscriber, if the initial send of the datagram fails, no datagram is sent.
///
/// @endverbatim
TEST_F(FieldLoanPublisherPtmpLayer_UT, sendData_Nok)
{
    // activate subscribers and set actions for activateSubscriber and sendData.
    testLayer.currentLoanId_.emplace(loanId);

    ptmpEndpoint.getEndpointEntries()[0]
        .getEndpoint()
        .template getLayer<static_cast<size_t>(protocol::LayerType::kApp)>()
        .maxSampleCount()
        .set(1UL);
    EXPECT_CALL(sockets[0], trySend_).WillOnce(Return(ReturnCode::kGeneralError));
    testLayer.isOfferingSubscription_ = true;
    testLayer.activeSubscribers_      = 0b1;

    EXPECT_CALL(testLayer.getCreditor(), restitute).Times(2).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(testLayer.getCreditor(), loan_).Times(1).WillOnce(ReturnRef(loanId));

    SamplePtr<uint64_t> sample;
    testLayer.sendData(ptmpEndpoint, sample, true);
}

/// @addtogroup FieldLoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Sending data works even if publisher is not offering.**
///
/// **Test Steps**
///     #. Add curent loan (identified by its ID) to the current test layer.
///     #. Make the layer available for offering subscriptions.
///     #. For the first endpoint, on its App layer, set the maximum samples to 1.
///     #. Make sure that initial datagram is sent.
///     #. Allow the continuous adding of the new loans to the layer.
///     #. By default, the layer is not offering (field was not set to true so it remains false).
///     #. Make sure that in the cases above, activation of first subscriber is possible.
///     #. Allow the restitution of the subscriber.
///     #. Fetch the current loan's ID.
///     #. Send the data.
///
/// **Expected Result:**
///     #. For a subscriber, in normal conditions, but while not offering, getEndpointEntries will not be called and no datagrams are sent.
///
/// @endverbatim
TEST_F(FieldLoanPublisherPtmpLayer_UT, sendDataNoOfferingPublisher_Ok)
{
    // activate subscribers and set actions for activateSubscriber and sendData.
    testLayer.currentLoanId_.emplace(loanId);
    ptmpEndpoint.getEndpointEntries()[0]
        .getEndpoint()
        .template getLayer<static_cast<size_t>(protocol::LayerType::kApp)>()
        .maxSampleCount()
        .set(1UL);
    EXPECT_CALL(sockets[0], trySend_).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(testLayer.getCreditor(), addDebitors).WillRepeatedly(Return(ReturnCode::kOk));

    EXPECT_TRUE(testLayer.activateSubscriber(ptmpEndpoint, 0));

    EXPECT_CALL(testLayer.getCreditor(), restitute).Times(1).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(testLayer.getCreditor(), loan_).Times(1).WillOnce(ReturnRef(loanId));

    // call the function under test.
    SamplePtr<uint64_t> sample;
    testLayer.sendData(ptmpEndpoint, sample, false);
}

/// @addtogroup FieldLoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Sending data works even if publisher is not offering subscription.**
///
/// **Test Steps**
///     #. Add curent loan (identified by its ID) to the current test layer.
///     #. Make the layer available for offering subscriptions.
///     #. For the first endpoint, on its App layer, set the maximum samples to 1.
///     #. Make sure that initial datagram is not sent.
///     #. Mark that the layer is not offering (set the corresponding field to false).
///     #. Make sure that in the cases above, activation of first subscriber is possible.
///     #. Allow the restitution of the subscriber.
///     #. Fetch the current loan's ID.
///     #. Send the data.
///
/// **Expected Result:**
///     #. For a subscriber, in normal conditions, but while not offering, getEndpointEntries will not be called and no datagrams are sent.
///
/// @endverbatim
TEST_F(FieldLoanPublisherPtmpLayer_UT, sendDataNoOfferingSubscriptionPublisher_Ok)
{
    // activate subscribers and set actions for activateSubscriber and sendData.
    testLayer.currentLoanId_.emplace(loanId);
    ptmpEndpoint.getEndpointEntries()[0]
        .getEndpoint()
        .template getLayer<static_cast<size_t>(protocol::LayerType::kApp)>()
        .maxSampleCount()
        .set(1UL);
    testLayer.isOfferingSubscription_ = false;
    EXPECT_CALL(sockets[0], trySend_).Times(0);

    EXPECT_TRUE(testLayer.activateSubscriber(ptmpEndpoint, 0));

    EXPECT_CALL(testLayer.getCreditor(), restitute).Times(1).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(testLayer.getCreditor(), loan_).Times(1).WillRepeatedly(ReturnRef(loanId));

    // call the function under test.
    SamplePtr<uint64_t> sample;
    testLayer.sendData(ptmpEndpoint, sample, false);
}

/// @addtogroup FieldLoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call sendData, afterwards currentLoanId is set to optional, and then the second call will eventually restitute the loan.**
///
/// **Test Steps**
///     #. Allow on the first endpoint (from the pool) a maximum of 1 subscriber.
///     #. Mark that no subscribe shall be sent and that the publisher does not offer.
///     #. Mark that creditor can be fetched 2 times, reflecting the loan ID.
///     #. Mark that the restitution will take place once.
///
/// **Expected Result:**
///     #. Call send data twice. First call will set current loan ID to optional, and second one will restitute the loan.
///
/// @endverbatim
TEST_F(FieldLoanPublisherPtmpLayer_UT, sendDataSetCurrentLoanId_Ok)
{
    // activate subscribers and set actions for activateSubscriber and sendData.
    testLayer.currentLoanId_.reset();
    ptmpEndpoint.getEndpointEntries()[0]
        .getEndpoint()
        .template getLayer<static_cast<size_t>(protocol::LayerType::kApp)>()
        .maxSampleCount()
        .set(1UL);
    EXPECT_CALL(sockets[0], trySend_).Times(0);
    testLayer.isOfferingSubscription_ = false;
    EXPECT_TRUE(testLayer.activateSubscriber(ptmpEndpoint, 0));

    EXPECT_CALL(testLayer.getCreditor(), loan_).Times(2).WillRepeatedly(ReturnRef(loanId));
    EXPECT_CALL(testLayer.getCreditor(), restitute).Times(1).WillOnce(Return(ReturnCode::kOk));

    // call the function under test.
    SamplePtr<uint64_t> sample;
    testLayer.sendData(ptmpEndpoint, sample, true);
    testLayer.sendData(ptmpEndpoint, sample, true);
}

/// @addtogroup FieldLoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call sendData, afterwards currentLoanId is set to optional, and then the second call will eventually restitute the loan.**
///
/// **Test Steps**
///     #. Activate the current subscriber.
///     #. Mark that publisher is offering and allows the adding of the new subscribers.
///     #. Mark that creditor can be restituted once, and the result that is being returned refers to the current loan ID.
///     #. Send the data.
///
/// **Expected Result:**
///     #. Expectation, in this case when a subscriber is allowed, is that the datagram for subscriber 0 is sent.
///
/// @endverbatim
TEST_F(FieldLoanPublisherPtmpLayer_UT, sendData_NoSubscribers_Ok)
{
    // activate subscribers and set actions for activateSubscriber and sendData.
    testLayer.currentLoanId_.emplace(loanId);
    // ptmpEndpoint.getEndpointEntries()[0].getEndpoint().template getLayer<protocol::kApp>().set(1UL);
    EXPECT_CALL(testLayer.getCreditor(), addDebitors).WillRepeatedly(Return(ReturnCode::kOk));
    testLayer.isOfferingSubscription_ = true;

    EXPECT_CALL(testLayer.getCreditor(), restitute).Times(1).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(testLayer.getCreditor(), loan_).Times(1).WillOnce(ReturnRef(loanId));

    // call the function under test.
    SamplePtr<uint64_t> sample;
    testLayer.sendData(ptmpEndpoint, sample, true);
}


/**
 * @test sendData with different combinations of free slots.
 *
 * Expectation is that sendData returns ok if at least on subscriber has a free slot
 * and busy otherwise.
 */
/// @addtogroup FieldLoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call sendData with different combinations of free slots.**
///
/// **Test Steps**
///     #. Set max sample count for the first endpoint to 1.
///     #. Set max sample count for the second endpoint to 2.
///     #. Activate first subscriber. Make sure that until now, there are no more active subscribers.
///     #. Activate second subscriber. Make sure that now, there is one active subscriber (the one from the previous step).
///     #. Next, call sendData to test its behaviour:
///         - First call of sendData will return ok as both subscribers have free slots
///         - Second call of sendData will return ok as at least one subscriber has free slots
///         - Third call of sendData will return busy as no subscriber has free slots (both 
///           subscriber's slots from previous steps were filled). Thus, this call is not allowed to
///           imply a trySend\_ method call.
///
/// **Expected Result:**
///     #. Expectation is that sendData returns ok if at least on subscriber has a free slot and busy otherwise.
///
/// @endverbatim
TEST_F(FieldLoanPublisherPtmpLayer_UT, sendData_notAllSubscribersHaveFreeSlots)
{
    ptmpEndpoint.getEndpointEntries()[0]
        .getEndpoint()
        .template getLayer<static_cast<size_t>(protocol::LayerType::kApp)>()
        .maxSampleCount()
        .set(1UL);
    ptmpEndpoint.getEndpointEntries()[1]
        .getEndpoint()
        .template getLayer<static_cast<size_t>(protocol::LayerType::kApp)>()
        .maxSampleCount()
        .set(2UL);

    EXPECT_CALL(sockets[0], trySend_).Times(1).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(sockets[1], trySend_).Times(2).WillOnce(Return(ReturnCode::kOk)).WillOnce(Return(ReturnCode::kOk));
    // activate subscriber 0 & 1
    EXPECT_TRUE(testLayer.activateSubscriber(ptmpEndpoint, 0));
    EXPECT_FALSE(testLayer.activateSubscriber(ptmpEndpoint, 1));

    EXPECT_CALL(testLayer.getCreditor(), restitute).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(testLayer.getCreditor(), loan_).WillRepeatedly(ReturnRef(loanId));

    SamplePtr<uint64_t> sample;
    // first send will return ok as both subscribers have free slots
    EXPECT_EQ(testLayer.sendData(ptmpEndpoint, sample, true), ReturnCode::kOk);
    // second send will return ok as at least one subscriber has free slots
    EXPECT_EQ(testLayer.sendData(ptmpEndpoint, sample, true), ReturnCode::kOk);
    // third send will return busy as no subscriber has free slots. This call is not allowed to trigger a trySend_.
    EXPECT_EQ(testLayer.sendData(ptmpEndpoint, sample, true), ReturnCode::kBusy);
}

/// @addtogroup FieldLoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test the receive method under different parameters and scenarios.**
///
/// **Test Steps**
///     #. Add the current subscriber.
///     #. State in the pdu payload that 2 subscribers are allowed.
///     #. Make sure that the current case is that publisher has no subscribers (or 0 active subscribers).
///     #. Call the send method 2 times in order to have active subscribers.
///     #. Call receive method call (for the first subscriber). Make sure the operation is successful and the number of active subscribers is 1. 
///     #. Call the send method 2 times in order to have active subscribers.
///     #. Call receive method call (for the second subscriber). Make sure the operation is successful and the number of active subscribers is 3 (0b11)
///     #. Unsubscribe the last subscriber.
///     #. Call receive method call (for the first subscriber). Make sure the operation is successful and the number of active subscribers is 2 (0b10)
///     #. Set the current pdu index to 42. This will lead if receive is called, to an Invalid subscription message, since on that index there is no active subscriber.
///     #. Test that even after this, the number of active subscribers is not impacted, remaining the same.
///
/// **Expected Result:**
///     #. Expectation is that the activeSubscriber\_ flag bitfield is set correctly based on the pdu index.
///
/// @endverbatim
TEST_F(FieldLoanPublisherPtmpLayer_UT, receive_FullScenario)
{
    PtpEndpoint::Message<pipc::pub_sub::SubscriberMsg, static_cast<size_t>(protocol::LayerType::kApp)> pdu;

    // 2 activateSubscriber notifications, 1 for each subscriber
    testLayer.currentLoanId_.emplace(loanId);
    EXPECT_CALL(testLayer.getCreditor(), addDebitors).Times(2).WillRepeatedly(Return(ReturnCode::kOk));

    ASSERT_FALSE(testLayer.hasSubscribers());
    ASSERT_EQ(testLayer.activeSubscribers_, 0b00);
    pdu.payload().emplace<pipc::pub_sub::SubscriberMsgs::SubscriptionIndication>({2UL});
    EXPECT_CALL(sockets[0], trySend_).Times(2);
    ASSERT_EQ(testLayer.receive<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint, pdu, subscriber0), ReturnCode::kOk);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b01);
    EXPECT_CALL(sockets[1], trySend_).Times(2);
    ASSERT_EQ(testLayer.receive<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint, pdu, subscriber1), ReturnCode::kOk);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);
    pdu.payload().emplace<pipc::pub_sub::SubscriberMsgs::UnsubscriptionIndication>();
    EXPECT_CALL(sockets[0], trySend_).Times(1);
    ASSERT_EQ(testLayer.receive<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint, pdu, subscriber0), ReturnCode::kOk);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b10);
    pdu.payload().idx_ = 42U;
    ASSERT_EQ(testLayer.receive<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint, pdu, subscriber0),
              ReturnCode::kInvalidSubscriptionMsg);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b10);
}


/// @addtogroup FieldLoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call receive without offering Subscription.**
///
/// **Test Steps**
///     #. Add a subscriber to the pdu payload.
///     #. State that publisher does not offer.
///     #. Call receive and make sure that the subscribe is received (operation is successful).
///     #. Test that there are subscribers that are active.
///     #. Make sure that the number of active subscribers is 1.
///
/// **Expected Result:**
///     #. Expectation is that no subscriber send operation is invoked while the publisher is not offering.
///
/// @endverbatim
TEST_F(FieldLoanPublisherPtmpLayer_UT, receive_SubscriptionIndication_NotOffering)
{
    PtpEndpoint::Message<pipc::pub_sub::SubscriberMsg, static_cast<size_t>(protocol::LayerType::kApp)> pdu;

    pdu.payload().emplace<pipc::pub_sub::SubscriberMsgs::SubscriptionIndication>({1UL});
    EXPECT_CALL(sockets[0], trySend_).Times(0);

    testLayer.isOfferingSubscription_ = false;
    ASSERT_EQ(testLayer.receive<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint, pdu, subscriber0), ReturnCode::kOk);

    ASSERT_TRUE(testLayer.hasSubscribers());
    ASSERT_EQ(testLayer.activeSubscribers_, 0b01);
}

/// @addtogroup FieldLoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call stop offer subscription while having an active subscriber.**
///
/// **Test Steps**
///     #. Add a subscriber to the test layer on the desired endpoint.
///     #. Stop the offer subscription on the desired endpoint.
///     #. Add a subscriber to the test layer on the current loan and restitute it.
///     #. Stop the offer subscription again.
///
/// **Expected Result:**
///     #. Expectation is that loan is being restituted if the offering is disabled on publisher side.
///
/// @endverbatim
TEST_F(FieldLoanPublisherPtmpLayer_UT, StopOfferSubscription)
{
    testLayer.activateSubscriber(ptmpEndpoint, 1);
    testLayer.stopOfferSubscription(ptmpEndpoint);

    testLayer.currentLoanId_.emplace(loanId);
    EXPECT_CALL(testLayer.getCreditor(), restitute).WillOnce(Return(ReturnCode::kOk));
    testLayer.stopOfferSubscription(ptmpEndpoint);
}

} // namespace field_ut
} // namespace test
