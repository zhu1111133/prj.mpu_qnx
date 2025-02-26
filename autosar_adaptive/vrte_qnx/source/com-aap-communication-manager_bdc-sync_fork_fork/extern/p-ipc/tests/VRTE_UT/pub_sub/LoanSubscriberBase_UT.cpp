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

// HINT: We need to stub MsgDispatcher, as the Mock_IRuntime returns a MsgDispatcher reference.
#include "mockins/pipc/loan/Debitor.hpp"
#include "mockins/pipc/network/Socket.hpp"
#include "pipc/ReturnCode.hpp"

// Mocks

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/LoanSubscriberBase.hpp"
#undef private
#undef protected
#include "DataContainer.hpp"
#include "MockFunctionWrapper.hpp"
#include "pipc/utils/Optional.hpp"

#include <gtest/gtest.h>

using namespace pipc;
using namespace transport;
using namespace ::testing;
using namespace pub_sub;

static constexpr session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace pub_sub_ut
{
/// @defgroup LoanSubscriberBase_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanSubscriberBase_UT
///     :id: TS_UT_LoanSubscriberBase
///     :status: accepted
///     :tests: SC_PIPC_PUB_SUB
///     :tags: test_equi_class, test_boundary, test_interface
///
///     **Test Design**
///
///         The test is checking the public methods of the LoanSubscriberBase class, mainly referring to the registration and the loan restitution mechanisms.
///         So, following test cases are revised in this test:
///
///         - performing the registration for a standalone-initialised loan subscriber
///         - sending the restitution in the case when
///             - it succeeds
///             - it fails
///             - it is not called (nullptr is used for the loan subscriber)
///
///         - receiving loan if
///             - debitor returns an invalid sample
///             - socket is \"wrong\"
///             - not subscribed
///             - subscription is pending
///             - good case (everything works fine)
///             - mailbox is full
///
///     **Test techniques rationale**
///
///         - **equi class testing**: applicable. In some of the functions that are being tested, different classes are identified. See extended rationale.
///         - **boundary testing**: applicable. Different superior limits are being tested (for the class constructors, for example).
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The return value of the public class functions is asserted. See extended rationale.
///
///     *Extended test techniques rationale*
///
///         - void pipc::pub_sub::internal::LoanSubscriberBase<NSubscribers, PtmpLayer, PtpLayer>::doRegistration()
///             - equi class testing: not applicable. The function is performing the registration of the current subscriber.
///             - boundary testing: not applicable. The method does not define what are the values that are allowed and not allowed.
///             - interface testing: not applicable. The method is just invoked, its return value is not checked.
///
///         - void pipc::pub_sub::LoanSubscriberBase::sendRestitution(pipc::pub_sub::LoanSubscriberBase::LoanMsg msg)
///             - equi class testing: applicable. Following equi classes are identified:
///                 - sending the restitution in the case when
///                     - it succeeds (therefore, loan is restituted)
///                     - it fails (loan will not be restituted)
///                     - invalid argument(s) provided (nullptr is used for the loan subscriber, so, like in the previous case, loan won't be restituted)
///
///               In this UT, all equi classes are being tested.
///             - boundary testing: not applicable. The method does not define what are the values that are allowed and not allowed.
///             - interface testing: not applicable. The return value of the method is not being checked, the method is just called under different scenarios.
///
///         - void pipc::pub_sub::LoanSubscriberBase::receiveLoan(pipc::network::mockin::Socket \&socket, transport::Datagram<LoanMsg> msg)
///             - equi class testing: applicable. Following equi classes are identified:
///                 - receiving loan if
///                     - debitor returns an invalid sample
///                     - socket is \"wrong\"
///                     - not subscribed
///                     - subscription is pending
///                     - good case (everything works fine)
///                     - mailbox is full
///
///
///             - boundary testing: applicable. It is tested in the last subclass of the equi classes mentioned above (when the mailbox becomes full). In this case, a loan will be restituted.
///             - interface testing: not applicable. The return value of the method is not being checked, the method is just called under different scenarios.
///
///         - pipc::ReturnCode pipc::pub_sub::LoanSubscriberPtpLayer::Mailbox::try_pop(pipc::pub_sub::LoanSubscriberPtpLayer::SamplePtr \&v)
///             - equi class testing: applicable. Following equi classes are identified:
///                 - popping when mailbox is empty
///                 - popping when mailbox is not empty
///
///               In this UT, both equi classes are being tested.
///             - boundary testing: not applicable. The method does not define what are the values that are allowed and not allowed.
///             - interface testing: applicable. The return code of the function is verified in the case of both equi classes (being kQueueEmpty in first case and kOk in the second case).
///
///         - size_t pipc::pub_sub::MaxSampleCount::get()
///             - equi class testing: applicable. Following equi classes are identified:
///                 - get() \-\> val if val\>0 and val\<=*PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS* (maximum allowed)
///                 - get() \-\> *PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS* if val\>*PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS* (maximum allowed)
///
///               In this UT, both equi classes are being tested.
///             - boundary testing: applicable. It is tested in the last subclass of the equi classes mentioned above (when subscriber is subscribing with value *PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS* \+ 5, that is greater than maximum allowed). In this case, the maxSampleCount remains set at *PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS*.
///             - interface testing: applicable. The return code of the function is verified in the case of both equi classes.
///
///         - pipc::ReturnCode pipc::pub_sub::LoanSubscriberPtpLayer::Mailbox::try_push<pipc::pub_sub::LoanSubscriberPtpLayer::SamplePtr, void>(pipc::pub_sub::LoanSubscriberPtpLayer::SamplePtr \&&v)
///             - equi class testing: applicable. Following equi classes are identified:
///                 - pushing if the queue is full (thus, kQueueFull code will be returned).
///                 - pushing if the queue is not full (or even empty); thus, kOk will be returned.
///
///               In this UT, just the second equi class is being tested.
///             - boundary testing: applicable. The mailbox is being filled with samples, and therefore, after becoming full, a restitution should be sent.
///             - interface testing: applicable. The return code of the function is verified in the case of second equi class.
///
///
///     .. doxygengroup:: LoanSubscriberBase_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class LoanSubscriberBase_UT : public ::testing::Test
{
public:
    /** @brief A stub socket. */
    network::Socket socket;

    /**
     * @brief Unit under test.
     */
    LoanSubscriberBase loanSubscriberBase{MyProviderId, rte::StandaloneRuntime::GetInstance(), sizeof(size_t)};
};

/// @addtogroup LoanSubscriberBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call doRegistration.**
///
/// **Test Steps**
///     #. Call the doRegistration method. Make sure it succeeds.
///
/// **Expected Result**
///     #. Expectation is that the doRegistration method works accordingly.
///
/// @endverbatim
TEST_F(LoanSubscriberBase_UT, doRegistration)
{
    loanSubscriberBase.doRegistration();
}

/// @addtogroup LoanSubscriberBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the subscribe mechanism.**
///
/// **Test Steps**
///     #. Subscribe with max sample count of 2.
///     #. Check that the max sample count for the current loan subscriber is set to 2.
///     #. Subscribe with a value (set to 15) bigger than the highest allowed (maxSubscriberSlots).
///     #. Check that in this case, MaxSampleCount should be capped to maxSubscriberSlots.
/// 
/// **Expected Result**
///     #. Expectation is that:
///         #. in the case when subscribe is done with a value which is smaller than maximum allowed, then the MaxSampleCount is set to that value.
///         #. in the case when subscribe is done with a value which is bigger than (or equal with) maximum allowed, then the MaxSampleCount should be capped to maxSubscriberSlots.
///
/// @endverbatim
TEST_F(LoanSubscriberBase_UT, subscribe)
{
    loanSubscriberBase.subscribe(2UL);
    EXPECT_EQ(loanSubscriberBase.getAppLayer().maxSampleCount().get(), 2UL);

    // subscribe with a value bigger than maxSubscriberSlots
    LoanSubscriberConfiguration config{sizeof(size_t), 10U, 10U};
    LoanSubscriberBase loanSubscriberBase2{MyProviderId, rte::StandaloneRuntime::GetInstance(), config};

    loanSubscriberBase2.subscribe(15U);
    // MaxSampleCount should be capped to maxSubscriberSlots
    EXPECT_EQ(loanSubscriberBase2.getAppLayer().maxSampleCount().get(), 10U);
}

/// @addtogroup LoanSubscriberBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the send restitution mechanism (succeeding).**
///
/// **Test Steps**
///     #. Expect that the debitor is fetched on the current layer.
///     #. Notify the subscriber that a provider is available.
///     #. Expect that the loan is being restituted.
/// 
/// **Expected Result**
///     #. Expectation is that debitor (subscriber) debits the creditor and after that the loan is restituted, being sent.
///
/// @endverbatim
TEST_F(LoanSubscriberBase_UT, SendRestitution)
{
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), openSampleStorage);
    loanSubscriberBase.onProviderOnline(socket, 42);

    EXPECT_CALL(socket, trySend_);
    loanSubscriberBase.sendRestitution(23);
}

/// @addtogroup LoanSubscriberBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the send restitution mechanism (failing).**
///
/// **Test Steps**
///     #. Expect that the debitor is fetched on the current layer.
///     #. Notify the subscriber that a provider is available.
///     #. Expect that the loan will not be restituted (the operation ends with error)
///     #. Send the restitution.
/// 
/// **Expected Result**
///     #. Expectation is that debitor (subscriber) debits the creditor and after that, if the sending fails then the loan won't be restituted.
///
/// @endverbatim
TEST_F(LoanSubscriberBase_UT, SendRestitution_ErrorEndpointSendDatagram)
{
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), openSampleStorage);
    loanSubscriberBase.onProviderOnline(socket, 42);

    EXPECT_CALL(socket, trySend_).WillOnce(Return(ReturnCode::kGeneralError));
    // EXPECT_CALL to PIPC_LOG_ERROR
    loanSubscriberBase.sendRestitution(23);
}

/// @addtogroup LoanSubscriberBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the send restitution mechanism (with wrong arguments).**
///
/// **Test Steps**
///     #. Construct the payload for the current message. Set it to 23.
///     #. Fetch the loan ID from the payload.
///     #. Send the restitution from an undefined subscriber (set to nullptr) and with the loan ID fetched at the previous steps.
/// 
/// **Expected Result**
///     #. Expectation is that restitution is not possible, therefore the loan won't be restituted (due to the invalid arguments).
///
/// @endverbatim
TEST_F(LoanSubscriberBase_UT, SendRestitution_NoCall)
{
    EXPECT_CALL(socket, trySend_).Times(0);
    // EXPECT_CALL to PIPC_LOG_ERROR
    transport::Datagram<loan::LoanMsg> msg;
    msg.payload()             = 23;
    pipc::loan::LoanId loanId = msg.payload();
    loanSubscriberBase.SendRestitution(nullptr, loanId);
}

/// @addtogroup LoanSubscriberBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calling receiveLoan with Debitor returning an invalid samplePtr.**
///
/// **Test Steps**
///     #. Construct the payload for the current message. Set it to 23.
///     #. Expect that the debitor is fetched on the current layer.
///     #. Notify the subscriber that a provider is available.
///     #. Receive the current loan from the creditor.
///     #. Check that after receiving the loan, the mailbox is empty.
///
/// **Expected Result**
///     #. Expectation is that after the loan is restituted, the mailbox is empty.
///
/// @endverbatim
TEST_F(LoanSubscriberBase_UT, receiveLoan_Err_nullSamplePtr)
{
    loan::LoanedSamplePtr<const protocol::Placeholder> tmp;
    transport::Datagram<loan::LoanMsg> msg;
    msg.payload() = 23;
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), openSampleStorage);
    loanSubscriberBase.onProviderOnline(socket, 42);

    loanSubscriberBase.receiveLoan(socket, msg);
    // mailbox should be empty
    ASSERT_EQ(loanSubscriberBase.getAppLayer().getMailbox().try_pop(tmp), ReturnCode::kQueueEmpty);
}

/// @addtogroup LoanSubscriberBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calling receiveLoan with a "wrong" socket.**
///
/// **Test Steps**
///     #. Construct the payload for the current message. Set it to 23.
///     #. Expect that the debitor is fetched on the current layer.
///     #. Notify the subscriber that a provider is available.
///     #. Receive the current loan from the creditor on the wrong socket.
///     #. Check that after receiving the loan, the mailbox is empty.
///
/// **Expected Result**
///     #. Expectation is that after the loan is restituted, and if the socket is "wrong", the mailbox is empty.
///
/// @endverbatim
TEST_F(LoanSubscriberBase_UT, receiveLoan_Err_WrongSocket)
{
    loan::LoanedSamplePtr<const protocol::Placeholder> tmp;
    transport::Datagram<loan::LoanMsg> msg;
    msg.payload() = 23;
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), openSampleStorage);
    loanSubscriberBase.onProviderOnline(socket, 42);
    utils::Placeholder data;
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), getSamplePtr_).WillOnce(Return(&data));

    network::Socket wrongSocket;
    loanSubscriberBase.receiveLoan(wrongSocket, msg);
    // mailbox should be empty
    ASSERT_EQ(loanSubscriberBase.getAppLayer().getMailbox().try_pop(tmp), ReturnCode::kQueueEmpty);
}

/// @addtogroup LoanSubscriberBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calling receiveLoan while not subscribed.**
///
/// **Test Steps**
///     #. Construct the payload for the current message. Set it to 23.
///     #. Expect that the debitor is fetched on the current layer.
///     #. Notify the subscriber that a provider is available.
///     #. Receive the current loan from the creditor.
///     #. Check that after receiving the loan, the mailbox is empty.
///
/// **Expected Result**
///     #. Expectation is that after the loan is restituted, and if not subscribed, the mailbox is empty.
///
/// @endverbatim
TEST_F(LoanSubscriberBase_UT, receiveLoan_Err_NotSubscribed)
{
    loan::LoanedSamplePtr<const protocol::Placeholder> tmp;
    transport::Datagram<loan::LoanMsg> msg;
    msg.payload() = 23;
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), openSampleStorage);
    loanSubscriberBase.onProviderOnline(socket, 42);
    utils::Placeholder data;
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), getSamplePtr_).WillOnce(Return(&data));

    loanSubscriberBase.receiveLoan(socket, msg);
    // mailbox should be empty
    ASSERT_EQ(loanSubscriberBase.getAppLayer().getMailbox().try_pop(tmp), ReturnCode::kQueueEmpty);
}

/// @addtogroup LoanSubscriberBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calling receiveLoan while subscription is pending.**
///
/// **Test Steps**
///     #. Construct the payload for the current message. Set it to 23.
///     #. Expect that the debitor is fetched on the current layer.
///     #. Notify the subscriber that a provider is available.
///     #. Set the state of the current subscriber to kSubscriptionPending.
///     #. Receive the current loan from the creditor.
///     #. Check that after receiving the loan, the mailbox is empty.
///
/// **Expected Result**
///     #. Expectation is that after the loan is restituted, and if in subscription pending, the mailbox is empty.
///
/// @endverbatim
TEST_F(LoanSubscriberBase_UT, receiveLoan_Err_SubscriptionPending)
{
    loan::LoanedSamplePtr<const protocol::Placeholder> tmp;
    transport::Datagram<loan::LoanMsg> msg;
    msg.payload() = 23;
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), openSampleStorage);

    loanSubscriberBase.onProviderOnline(socket, 42);
    loanSubscriberBase.getAppLayer().subscriptionState_ = SubscriberPublicState::kSubscriptionPending;
    utils::Placeholder data;
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), getSamplePtr_).WillOnce(Return(&data));

    loanSubscriberBase.receiveLoan(socket, msg);
    // mailbox should be empty
    ASSERT_EQ(loanSubscriberBase.getAppLayer().getMailbox().try_pop(tmp), ReturnCode::kQueueEmpty);
}

/// @addtogroup LoanSubscriberBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calling receiveLoan in the "good case".**
///
/// **Test Steps**
///     #. Construct the payload for the current message. Set it to 23.
///     #. Expect that the debitor is fetched on the current layer.
///     #. Notify the subscriber that a provider is available.
///     #. Set the state of the current subscriber to kSubscribed.
///     #. Expect that the debitor can continuously receive loans.
///     #. Receive the current loan from the creditor in the following cases:
///         #. without receive handler: check that after receiving the loan, the mailbox should contain at least one message. 
///         #. with a receive handler (registered on the subscriber object): check that after receiving the loan, the mailbox should contain at least one message. 
///
/// **Expected Result**
///     #. Expectation is that after the loan is received (with or without a receive handler), the mailbox will not be empty and will contain at least one message.
///
/// @endverbatim
TEST_F(LoanSubscriberBase_UT, receiveLoan_Ok)
{
    loan::LoanedSamplePtr<const protocol::Placeholder> tmp;
    transport::Datagram<loan::LoanMsg> msg;
    msg.payload() = 23;
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), openSampleStorage);
    loanSubscriberBase.onProviderOnline(socket, 42);
    loanSubscriberBase.getAppLayer().subscriptionState_ = SubscriberPublicState::kSubscribed;
    utils::Placeholder data;
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), getSamplePtr_).WillRepeatedly(Return(&data));

    // Call one without a receiveHandler
    loanSubscriberBase.receiveLoan(socket, msg);
    // mailbox should contain a msg
    ASSERT_EQ(loanSubscriberBase.getAppLayer().getMailbox().try_pop(tmp), ReturnCode::kOk);

    // Now do the same with a receiveHandler
    MockFunctionWrapper<void()> eventReceiveHandler;
    loanSubscriberBase.registerEventReceivedCbk(eventReceiveHandler.asCommand());
    EXPECT_CALL(eventReceiveHandler, Call);
    loanSubscriberBase.receiveLoan(socket, msg);
    // mailbox should contain a msg
    ASSERT_EQ(loanSubscriberBase.getAppLayer().getMailbox().try_pop(tmp), ReturnCode::kOk);
}

/// @addtogroup LoanSubscriberBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calling receiveLoan in the "good case" (coverage reasons only).**
///
/// **Test Steps**
///     #. Call the ReceiveLoan method.
///
/// **Expected Result**
///     #. Expectation is that method works accordingly.
///
/// @endverbatim
TEST_F(LoanSubscriberBase_UT, ReceiveLoan)
{
    transport::Datagram<loan::LoanMsg> msg;
    pub_sub::LoanSubscriberBase::ReceiveLoan(loanSubscriberBase, socket, msg);
}

/// @addtogroup LoanSubscriberBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calling receiveLoan with the mailbox full.**
///
/// **Test Steps**
///     #. Construct the payload for the current message. Set it to 23.
///     #. Expect that the debitor is fetched on the current layer.
///     #. Notify the subscriber that a provider is available.
///     #. Set the state of the current subscriber to kSubscribed.
///     #. Expect that the debitor can continuously receive loans.
///     #. Fill up the mailbox with messages. Stop when *PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS* is reached (that is the maximum value allowed).
///     #. Mailbox queue is full. Expect that a restitution should be sent.
///
/// **Expected Result**
///     #. Expectation is that when the mailbox queue is full, a restitution should be sent.
///
/// @endverbatim
TEST_F(LoanSubscriberBase_UT, receiveLoan_Err_MailboxFull)
{
    transport::Datagram<loan::LoanMsg> msg;
    msg.payload() = 23;
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), openSampleStorage);
    loanSubscriberBase.onProviderOnline(socket, 42);
    loanSubscriberBase.getAppLayer().subscriptionState_ = SubscriberPublicState::kSubscribed;
    utils::Placeholder data;
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), getSamplePtr_).WillRepeatedly(Return(&data));

    // fill up the mailbox with messages
    for (uint8_t i = 0; i < PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS; i++)
    {
        loan::LoanedSamplePtr<const protocol::Placeholder> ptr;
        ASSERT_EQ(loanSubscriberBase.getAppLayer().getMailbox().try_push(std::move(ptr)), ReturnCode::kOk);
    }

    // Mailbox queue is full , a restitution should be sent
    EXPECT_CALL(socket, trySend_).Times(1);
    loanSubscriberBase.receiveLoan(socket, msg);
}

} // namespace pub_sub_ut
} // namespace test
