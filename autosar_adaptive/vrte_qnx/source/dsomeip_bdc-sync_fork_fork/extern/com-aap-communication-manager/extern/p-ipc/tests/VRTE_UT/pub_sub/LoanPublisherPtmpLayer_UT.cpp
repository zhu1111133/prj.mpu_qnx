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
#include "pipc/ReturnCode.hpp"

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/LoanPublisherPtmpLayer.hpp"
#undef private
#undef protected

#include "MockFunctionWrapper.hpp"
#include "pipc/network/PtpLayer.hpp"
#include "pipc/pub_sub/LoanPublisherPtpLayer.hpp"
#include "pipc/transport/PtpLayer.hpp"

#include "gtest/gtest.h"
#include <array>

using namespace pipc;
using namespace protocol;
using namespace loan;
using namespace pub_sub;
using namespace network;
using namespace ::testing;

namespace test
{
namespace pub_sub_ut
{
/// @defgroup LoanPublisherPtmpLayer_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanPublisherPtmpLayer_UT
///     :id: TS_UT_LoanPublisherPtmpLayer
///     :status: accepted
///     :tests: SC_PIPC_PUB_SUB
///     :tags: test_equi_class, test_interface
///
///     **Test Design**
///
///         The test is checking the public methods of the LoanPublisherPtmpLayer class, therefore resulting in the following test cases:
///
///         - activating some subscribers and checking the behaviour (their status - activated or not, in the end) under different scenarios:
///             - subscriber is in state idle
///             - subscriber is in state valid
///             - subscriber is in state invalid
///                 - with and without custom callback
///
///
///         - restitution of the loan if
///             - one subscriber is active
///             - multiple subscribers are active on the same endpoint
///
///         - sending the data through the current layer if
///             - publisher is not offering
///             - one loan is restituted when
///                 - 2 subscribers are active (therefore, for subscriber 1, send will fail, while for the subscriber 0, will succeed)
///                 - 3 subscribers are active (therefore, for subscriber 1, send will fail, while for both subscribers 0 and 2, will succeed)
///
///             - maxSampleCount is full
///             - normal case (sending succeeds)
///
///
///     **Test techniques rationale**
///
///         - **equi class testing**: applicable. In some of the functions that are being tested, different classes are identified. See extended rationale.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The return value of the public class functions is asserted. See extended rationale.
///
///     *Extended test techniques rationale*
///
///         - bool pipc::pub_sub::PublisherPtmpLayer<...>::activateSubscriber(pipc::protocol::PtmpEndpoint<...> \&endpoint, uint32_t idx)
///             - equi class testing: applicable. Following equi classes are identified:
///                 - endpoint{invalid}, ... will fail
///                 - endpoint{...}, idx{\<0} will fail
///                 - endpoint{...}, idx{\>=0} will succeed
///
///
///
///               In this UT, only the last equi class being tested.
///             - interface testing: applicable. The underlying internal value that is being modified by the function is further asserted.
///
///         - bool pipc::pub_sub::PublisherPtmpLayer<pipc::pub_sub::LoanPublisherPtmpLayer<3UL>>::hasSubscribers()
///             - equi class testing applicable. Following equi classes are identified:
///                 - hasSubscribers() returning true if the publisher contains any active subscribers
///                 - hasSubscribers() returning false if the publisher does not have any active subscribers
///
///               In this UT, both equi classes are being tested.
///             - interface testing applicable. The return value (true or false) of the method is being asserted.
///
///         - void pipc::pub_sub::LoanPublisherPtmpLayer<...>::onNotification(pipc::protocol::PtmpEndpoint<...> \&endpoint, pipc::protocol::LayerStateChange change, pipc::protocol::PtpEndpoint<...> \&subscriber)
///             - equi class testing: applicable. Following equi classes are identified:
///                 - call while publisher is offering (consider that the rest of the arguments are valid)
///                     - change{LayerStateChange\::kInvalid}
///                     - change{LayerStateChange\::kValid}
///                     - change{LayerStateChange\::kIdle}
///
///                 - call with invalid arguments
///
///
///
///               In this UT, only the first equi class (with both subclasses) is being tested.
///             - interface testing: not applicable. The method serves for changing the current state of the loan publisher.
///
///         - uint64_t pipc::pub_sub::LoanPublisherPtmpLayer<...>::getActiveSubscribersWithFreeSlots(pipc::protocol::PtmpEndpoint<...> \&endpoint)
///             - equi class testing: not applicable. The method just returns the number of active subscribers with free slots.
///             - interface testing: applicable. The return value of the method is asserted.
///
///         -  pipc::ReturnCode pipc::pub_sub::LoanPublisherPtmpLayer<...>::sendData(pipc::protocol::PtmpEndpoint<...> \&endpoint, pipc::loan::mockin::SamplePtr<...> \&samplePtr, bool isOffering)
///             - equi class testing: applicable. Following equi classes are identified:
///                 - sending if
///                     - publisher is not offering
///                     - consequently, one loan is restituted when
///                         - 2 subscribers are active (therefore, for subscriber 1, sending will fail, while for the subscriber 0, will succeed)
///                         - 3 subscribers are active (therefore, for subscriber 1, sending will fail, while for both subscribers 0 and 2, will succeed)
///
///                     - maxSampleCount is full
///                     - normal case (sending succeeds)
///
///                 - send is called with invalid argument(s), thus sending will fail
///
///
///               In this UT, all the equi classes above are applicable and being tested.
///             - interface testing: not applicable. No checks regarding method's return value.
///
///
///     .. doxygengroup:: LoanPublisherPtmpLayer_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
using PtmpEndpoint = PtmpEndpoint<63U,
                                  network::PtpLayer,
                                  transport::PtpLayer,
                                  DefaultLayer,
                                  LoanPublisherPtpLayer,
                                  DefaultLayer,
                                  DefaultLayer,
                                  DefaultLayer,
                                  LoanPublisherPtmpLayer<3u>>;
using PtpEndpoint  = PtmpEndpoint::PtpEndpoint;

class LoanPublisherPtmpLayer_UT : public ::testing::Test
{
public:
    using TestLayer = LoanPublisherPtmpLayer<3u>;

    void SetUp() override
    {
        for (size_t i = 0; i < 63; i++)
        {
            EndpointId idx;
            auto endpoint = ptmpEndpoint.allocate(idx);
            ASSERT_NE(endpoint, nullptr);
            endpoint->getLayer<static_cast<size_t>(protocol::LayerType::kNetwork)>().init(sockets[i]);
        }
    }

    PtmpEndpoint ptmpEndpoint;
    Socket sockets[63U];
    PtpEndpoint& subscriber0 = *ptmpEndpoint.getEndpointEntries()[0].endpoint_;
    PtpEndpoint& subscriber1 = *ptmpEndpoint.getEndpointEntries()[1].endpoint_;
    PtpEndpoint& subscriber2 = *ptmpEndpoint.getEndpointEntries()[2].endpoint_;
    TestLayer& testLayer     = ptmpEndpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>();
    LoanId loanId;
};

/// @addtogroup LoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call onNotification with StateIdle.**
///
/// **Test Steps**
///     #. Activate the first subscriber.
///     #. Activate the second subscriber.
///     #. Check that the number of active subscribers on the current layer is set to 3.
///     #. Expect that the creditor does not perform any reclaim.
///     #. Call onNotification with StateIdle for the subscriber.
///     #. Check that the number of active subscribers on the current layer is still set to 3.
///
/// **Expected Result:**
///     #. Expectation is that no subscriber is deactivated in this case.
///
/// @endverbatim
TEST_F(LoanPublisherPtmpLayer_UT, onNotification_StateIdle)
{
    testLayer.activateSubscriber(ptmpEndpoint, 0);
    testLayer.activateSubscriber(ptmpEndpoint, 1);

    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);

    EXPECT_CALL(testLayer.getCreditor(), reclaim).Times(0);
    testLayer.onNotification<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint, LayerStateChange::kIdle, subscriber0);
    // No subscriber should be deactivated
    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);
}

/// @addtogroup LoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call onNotification with StateValid.**
///
/// **Test Steps**
///     #. Activate the first subscriber.
///     #. Activate the second subscriber.
///     #. Check that the number of active subscribers on the current layer is set to 3.
///     #. Expect that the creditor does not perform any reclaim.
///     #. Call onNotification with StateValid for the subscriber.
///     #. Check that the number of active subscribers on the current layer is still set to 3.
///
/// **Expected Result:**
///     #. Expectation is that no subscriber is deactivated in this case.
///
/// @endverbatim
TEST_F(LoanPublisherPtmpLayer_UT, onNotification_StateValid)
{
    testLayer.activateSubscriber(ptmpEndpoint, 0);
    testLayer.activateSubscriber(ptmpEndpoint, 1);

    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);

    EXPECT_CALL(testLayer.getCreditor(), reclaim).Times(0);
    testLayer.onNotification<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint, LayerStateChange::kValid, subscriber0);
    // No subscriber should be deactivated
    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);
}

/// @addtogroup LoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call onNotification with StateInvalid.**
///
/// **Test Steps**
///     #. Activate the first subscriber.
///     #. Activate the second subscriber.
///     #. Check that the number of active subscribers on the current layer is set to 3.
///     #. Expect that the creditor performs a single reclaim for the debitor with ID 0.
///     #. Call onNotification with StateInvalid for the subscriber0.
///     #. Check that the number of active subscribers on the current layer is 2.
///     #. Check that there are still active subscribers.
///     #. Verify and clear all expectations on the ptmpEndpoint.
///     #. Expect that the creditor performs exactly one reclaim for the debitor with ID 1.
///     #. Call onNotification with StateInvalid for the subscriber1.
///     #. Check that the number of active subscribers on the current layer is 0.
///     #. Check that there are no active subscribers.
///
/// **Expected Result:**
///     #. Expectation is that no subscriber is deactivated in this case.
///
/// @endverbatim
TEST_F(LoanPublisherPtmpLayer_UT, onNotification_StateInvalid)
{
    // activate subscriber 0 & 1
    testLayer.activateSubscriber(ptmpEndpoint, 0);
    testLayer.activateSubscriber(ptmpEndpoint, 1);
    ASSERT_EQ(testLayer.activeSubscribers_, 0b11);

    EXPECT_CALL(testLayer.getCreditor(), reclaim(0)).Times(1);
    testLayer.onNotification<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint,
                                                                   LayerStateChange::kInvalid,
                                                                   subscriber0);
    // Subscriber from index 0 should be deactivated
    ASSERT_EQ(testLayer.activeSubscribers_, 0b10);
    ASSERT_TRUE(testLayer.hasSubscribers());

    testing::Mock::VerifyAndClearExpectations(&ptmpEndpoint);

    EXPECT_CALL(testLayer.getCreditor(), reclaim(1)).Times(1);
    testLayer.onNotification<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint,
                                                                   LayerStateChange::kInvalid,
                                                                   subscriber1);
    // Subscriber from index 1 should be deactivated
    ASSERT_EQ(testLayer.activeSubscribers_, 0b00);
    ASSERT_FALSE(testLayer.hasSubscribers());
}

/// @addtogroup LoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call onNotification with StateInvalid and with hasSubscribers callback.**
///
/// **Test Steps**
///     #. Register the hasSubscribers callback on the current test layer.
///     #. Activate the first subscriber.
///     #. Expect that the creditor performs a single reclaim.
///     #. Call onNotification with StateInvalid for the subscriber0. The callback should be called with false as argument.
///     #. Expect that the creditor performs a single reclaim.
///     #. Call onNotification with StateInvalid for the subscriber0. The callback should not be called at all (since the StateInvalid notification is for an already deactivated subscriber).
///
/// **Expected Result:**
///     #. Expectation is that:
///         - if the subscriber is active and it receives StateInvalid notification, then it will be deactivated and will call the callback.
///         - if the subscriber is deactivated and it receives StateInvalid notification, then it will remain deactivated and will not call the callback.
///
/// @endverbatim
TEST_F(LoanPublisherPtmpLayer_UT, onNotification_StateInvalid_CallHasSubscribersCbk)
{
    MockFunctionWrapper<void(bool)> hasSubscribersCbk;
    testLayer.registerHasSubscribersCbk(hasSubscribersCbk.asCommand());

    // StateInvalid notification for the last active subscriber shall call hasSubscribersCbk(false)
    {
        testLayer.activateSubscriber(ptmpEndpoint, 0);

        EXPECT_CALL(testLayer.getCreditor(), reclaim(0)).Times(1);
        EXPECT_CALL(hasSubscribersCbk, Call(false));
        testLayer.onNotification<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint,
                                                                       LayerStateChange::kInvalid,
                                                                       subscriber0);
    }

    // StateInvalid notification for an already deactivated subscriber shall not call hasSubscribersCbk again
    {
        EXPECT_CALL(testLayer.getCreditor(), reclaim(0)).Times(1);
        EXPECT_CALL(hasSubscribersCbk, Call(false)).Times(0);
        testLayer.onNotification<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint,
                                                                       LayerStateChange::kInvalid,
                                                                       subscriber0);
    }
}

/// @addtogroup LoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Creditor's restitution of a loan.**
///
/// **Test Steps**
///     #. Call onNotification with StateInvalid for the subscriber.
///
/// **Expected Result:**
///     #. Expectation is that the onNotification method in the layer state kInvalid works correctly.
///
/// @endverbatim
TEST_F(LoanPublisherPtmpLayer_UT, onNotification_OtherVersion)
{
    testLayer.onNotification<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint, LayerStateChange::kInvalid);
}


/// @addtogroup LoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Creditor's restitution of a loan.**
///
/// **Test Steps**
///     #. State that the restitution of the current creditor will succeed.
///     #. Expect that the restitution of the loan ID succeeds (the operation returns kOk code).
///
/// **Expected Result:**
///     #. Expectation is that the loan is being restituted correctly.
///
/// @endverbatim
TEST_F(LoanPublisherPtmpLayer_UT, restitute)
{
    EXPECT_CALL(testLayer.getCreditor(), restitute).WillOnce(Return(ReturnCode::kOk));
    EXPECT_EQ(testLayer.restitute(loanId), ReturnCode::kOk);
}

/// @addtogroup LoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Creditor's restitution of a loan under multiple subscribers on the same endpoint.**
///
/// **Test Steps**
///     #. Activate 6 different subscribers on the same endpoint.
///     #. Set, for each subscriber, its maxSampleCount to 1.
///     #. Fetch the active subscribers with the free slots from the current endpoint.
///     #. Compute the value that is going to be checked: (maxSampleCount << idx) for each subscriber, and each result bitwise-or-ed.
///     #. Expect that the result is correct (the slots are set correctly).
///
/// **Expected Result:**
///     #.  The expectation is that the active subscribers with freeslots value is correct against the checked value.
///
/// @endverbatim
TEST_F(LoanPublisherPtmpLayer_UT, getActiveSubscribersWithFreeSlots)
{
    testLayer.activateSubscriber(ptmpEndpoint, 0);
    testLayer.activateSubscriber(ptmpEndpoint, 1);
    testLayer.activateSubscriber(ptmpEndpoint, 2);
    testLayer.activateSubscriber(ptmpEndpoint, 17);
    testLayer.activateSubscriber(ptmpEndpoint, 33);
    testLayer.activateSubscriber(ptmpEndpoint, 62);

    ptmpEndpoint.getEndpointEntries()[0].endpoint_->getAppLayer().maxSampleCount().set(1UL);
    ptmpEndpoint.getEndpointEntries()[1].endpoint_->getAppLayer().maxSampleCount().set(1UL);
    ptmpEndpoint.getEndpointEntries()[2].endpoint_->getAppLayer().maxSampleCount().set(1UL);
    ptmpEndpoint.getEndpointEntries()[17].endpoint_->getAppLayer().maxSampleCount().set(1UL);
    ptmpEndpoint.getEndpointEntries()[33].endpoint_->getAppLayer().maxSampleCount().set(1UL);
    ptmpEndpoint.getEndpointEntries()[62].endpoint_->getAppLayer().maxSampleCount().set(1UL);

    auto ret       = testLayer.getActiveSubscribersWithFreeSlots(ptmpEndpoint);
    uint64_t check = (1UL << 0) | (1UL << 1) | (1UL << 2) | (1UL << 17) | (1UL << 33) | (1UL << 62);
    EXPECT_TRUE((ret & 0xFFFF'FFFF'FFFF'FFFF) == check);
}

/// @addtogroup LoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send data while publisher is not offering.**
///
/// **Test Steps**
///     #. Activate 2 different subscribers on the same endpoint.
///     #. State that no loan is involved.
///     #. Check that the attempt to send the datagram in this case will lead to the kServiceNotOffered return code (as intended).
///
/// **Expected Result:**
///     #. Expectation is that getEndpointEntries will not be called to be able to send datagrams and sendData return ReturnCode::kServiceNotOffered.
///
/// @endverbatim
TEST_F(LoanPublisherPtmpLayer_UT, sendData_not_offering)
{
    testLayer.activateSubscriber(ptmpEndpoint, 0);
    testLayer.activateSubscriber(ptmpEndpoint, 1);

    EXPECT_CALL(testLayer.getCreditor(), loan_).Times(0);
    SamplePtr<uint64_t> sample;
    EXPECT_EQ(testLayer.sendData(ptmpEndpoint, sample, false), ReturnCode::kServiceNotOffered);
}

/// @addtogroup LoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send data without active subscribers.**
///
/// **Test Steps**
///     #. State that no loan is involved.
///     #. Check that the attempt to send the datagram in this case will lead to the kOk return code (as intended).
///
/// **Expected Result:**
///     #. Expectation is that getEndpointEntries will not be called to be able to send datagrams and sendData return ReturnCode::kOk.
///
/// @endverbatim
TEST_F(LoanPublisherPtmpLayer_UT, sendData_no_subscribers)
{
    EXPECT_CALL(testLayer.getCreditor(), loan_).Times(0);
    SamplePtr<uint64_t> sample;
    EXPECT_EQ(testLayer.sendData(ptmpEndpoint, sample, true), ReturnCode::kOk);
}

/// @addtogroup LoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send data with one fail sendDatagram.**
///
/// **Test Steps**
///     #. Activate the 2 subscribers on the same endpoint.
///     #. Set, for both subscribers, the maxSampleCount to 1.
///     #. Expect that the current creditor will contain a loan.
///     #. Try to send the data on both subscribers' sockets.
///     #. Only one restitution will be done for subscriber 1.
///     #. Try to send the data on the current test layer. Check that it fails.
///
/// **Expected Result:**
///     #. Expectation is that when only the subscriber 1 cannot send the data, the restitution will be done only for it.
///        And finally, the sending of the datagram through the current layer will fail because of the subscriber 0.
///
/// @endverbatim
TEST_F(LoanPublisherPtmpLayer_UT, sendData_DatagramSendFail)
{
    // activate subscriber 0 & 1
    testLayer.activateSubscriber(ptmpEndpoint, 0);
    testLayer.activateSubscriber(ptmpEndpoint, 1);

    subscriber0.getLayer<static_cast<size_t>(LayerType::kApp)>().maxSampleCount().set(1UL);
    subscriber1.getLayer<static_cast<size_t>(LayerType::kApp)>().maxSampleCount().set(1UL);

    EXPECT_CALL(testLayer.getCreditor(), loan_).WillOnce(ReturnRef(loanId));

    // Subscriber 1 sendDatagram will fail
    EXPECT_CALL(sockets[0], trySend_).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(sockets[1], trySend_).WillOnce(Return(ReturnCode::kGeneralError));

    // Only one restitute will be called for subscriber 1
    EXPECT_CALL(testLayer.getCreditor(), restitute).WillOnce(Return(ReturnCode::kOk));

    SamplePtr<uint64_t> sample;
    EXPECT_EQ(testLayer.sendData(ptmpEndpoint, sample, true), ReturnCode::kNetworkError);
}

/// @addtogroup LoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: sendData with one fail sendDatagram and then a successful again.**
///
/// **Test Steps**
///     #. Activate the 3 subscribers on the same endpoint.
///     #. Set, for all subscribers, the maxSampleCount to 1.
///     #. Expect that the current creditor will contain a loan.
///     #. Try to send the data on all subscribers' sockets.
///     #. Only one restitution will be done for subscriber 1.
///     #. Try to send the data on the current test layer. Check that it fails.
///
/// **Expected Result:**
///     #. Expectation is that when sending the datagram fails for the subscriber 1 but not for the others,
///        a restitution will be made for that subscriber and sending the data through the current layer will
///        fail.
///
/// @endverbatim
TEST_F(LoanPublisherPtmpLayer_UT, sendData_DatagramSendFail2)
{
    // activate subscriber 0, 1 & 2
    testLayer.activateSubscriber(ptmpEndpoint, 0);
    testLayer.activateSubscriber(ptmpEndpoint, 1);
    testLayer.activateSubscriber(ptmpEndpoint, 2);

    subscriber0.getLayer<static_cast<size_t>(LayerType::kApp)>().maxSampleCount().set(1UL);
    subscriber1.getLayer<static_cast<size_t>(LayerType::kApp)>().maxSampleCount().set(1UL);
    subscriber2.getLayer<static_cast<size_t>(LayerType::kApp)>().maxSampleCount().set(1UL);

    EXPECT_CALL(testLayer.getCreditor(), loan_).WillOnce(ReturnRef(loanId));

    // Subscriber 1 sendDatagram will fail
    EXPECT_CALL(sockets[0], trySend_).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(sockets[1], trySend_).WillOnce(Return(ReturnCode::kGeneralError));
    EXPECT_CALL(sockets[2], trySend_).WillOnce(Return(ReturnCode::kOk));

    // Only 1 restitute will be called for subscriber 1
    EXPECT_CALL(testLayer.getCreditor(), restitute).WillOnce(Return(ReturnCode::kOk));

    SamplePtr<uint64_t> sample;
    EXPECT_EQ(testLayer.sendData(ptmpEndpoint, sample, true), ReturnCode::kNetworkError);
}

/// @addtogroup LoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: sendData with max Sample Count reaching the limit.**
///
/// **Test Steps**
///     #. Activate both subscribers on the same endpoint.
///     #. Set, for all subscribers, the maxSampleCount to 1.
///     #. Expect that the current creditor will continuously fetch the loans IDs (no restitutions will take place).
///     #. Try to send the data on all subscribers' sockets.
///     #. Expect that sending the data happens successfully at the first attempt.
///     #. Try to send the data (2 more attempts). The kBusy return code will be yielded, thus sending is not possible in this case.
///
/// **Expected Result:**
///     #. Expectation is that nothing is being sent after the limit is reached and sendData returns ReturnCode::kBusy.
///
/// @endverbatim
TEST_F(LoanPublisherPtmpLayer_UT, sendData_maxSampleCountFull)
{
    // activate subscriber 0 & 1
    testLayer.activateSubscriber(ptmpEndpoint, 0);
    testLayer.activateSubscriber(ptmpEndpoint, 1);

    subscriber0.getLayer<static_cast<size_t>(LayerType::kApp)>().maxSampleCount().set(1UL);
    subscriber1.getLayer<static_cast<size_t>(LayerType::kApp)>().maxSampleCount().set(1UL);

    EXPECT_CALL(testLayer.getCreditor(), loan_).WillRepeatedly(ReturnRef(loanId));

    // Subscriber sendDatagram will succeed once
    EXPECT_CALL(sockets[0], trySend_).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(sockets[1], trySend_).WillOnce(Return(ReturnCode::kOk));

    SamplePtr<uint64_t> sample;
    EXPECT_EQ(testLayer.sendData(ptmpEndpoint, sample, true), ReturnCode::kOk);
    // The following calls are not allowed to trigger a trySend_. These calls reach the else branch of
    // activeSubscribersWithFreeSlots and sendData if clause.
    EXPECT_EQ(testLayer.sendData(ptmpEndpoint, sample, true), ReturnCode::kBusy);
    EXPECT_EQ(testLayer.sendData(ptmpEndpoint, sample, true), ReturnCode::kBusy);
}

/// @addtogroup LoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: sendData with all sendDatagram succeeding.**
///
/// **Test Steps**
///     #. Activate both subscribers on the same endpoint.
///     #. Set, for the first subscriber, its max sample count to 1.
///     #. Set, for the second subscriber, its max sample count to 2.
///     #. Expect that the current creditor will continuously fetch the loans IDs (no restitutions will take place).
///     #. Try to send the data on all subscribers' sockets. On the first socket (for the first subscriber), one time and for the second subscriber, 2 times.
///     #. Expect that sending the data happens successfully at the first and the second attempt.
///     #. Try to send the data (1 more attempt). The kBusy return code will be yielded, thus sending is not possible in this case.
///
/// **Expected Result:**
///     #. Expectation is that nothing is being sent after the limit is reached and sendData returns ReturnCode::kBusy.
///
/// @endverbatim
TEST_F(LoanPublisherPtmpLayer_UT, sendData_Ok)
{
    // activate subscriber 0 & 1
    testLayer.activateSubscriber(ptmpEndpoint, 0);
    testLayer.activateSubscriber(ptmpEndpoint, 1);

    subscriber0.getLayer<static_cast<size_t>(LayerType::kApp)>().maxSampleCount().set(1UL);
    subscriber1.getLayer<static_cast<size_t>(LayerType::kApp)>().maxSampleCount().set(2UL);

    EXPECT_CALL(testLayer.getCreditor(), loan_).Times(2).WillRepeatedly(ReturnRef(loanId));

    // Send datagram will succeed for both subscribers
    EXPECT_CALL(sockets[0], trySend_).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(sockets[1], trySend_).Times(2).WillRepeatedly(Return(ReturnCode::kOk));

    EXPECT_CALL(testLayer.getCreditor(), restitute).Times(0);

    SamplePtr<uint64_t> sample;
    EXPECT_EQ(testLayer.sendData(ptmpEndpoint, sample, true), ReturnCode::kOk);
    EXPECT_EQ(testLayer.sendData(ptmpEndpoint, sample, true), ReturnCode::kOk);
    // This send will return busy as no subscriber has a free slot
    EXPECT_EQ(testLayer.sendData(ptmpEndpoint, sample, true), ReturnCode::kBusy);
}


/// @addtogroup LoanPublisherPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The limitation of idx of endpoint is working**
///
/// **Test Steps**
///     #. Get endpoints and send notification to reach max.
///     #. Check the idx.
///
/// **Expected Result:**
///     #. The idx are overflow and become 0U.
///
/// @endverbatim
TEST_F(LoanPublisherPtmpLayer_UT, onNotification_InvalidStateIdx_overflow)
{
    int i, max;
    max = 256;
    for (i = 0; i <= max; i++)
    {
        PtpEndpoint& e = *ptmpEndpoint.getEndpointEntries()[i].endpoint_;
        EXPECT_CALL(testLayer.getCreditor(), reclaim(static_cast<loan::DebitorId>(i)));
        testLayer.onNotification<static_cast<size_t>(LayerType::kApp)>(ptmpEndpoint, LayerStateChange::kInvalid, e);
        if (i == max)
        {
            EXPECT_EQ(ptmpEndpoint.idx(e), 0U);
        }
    }
}

} // namespace pub_sub_ut
} // namespace test
