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
#include "mockins/pipc/loan/Debitor.hpp"

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/LoanSubscriberPtpLayer.hpp"
#undef private
#undef protected

#include "pipc/network/PtpLayer.hpp"
#include "pipc/pub_sub/SubscriberPtpLayer.hpp"
#include "pipc/session/UserPtpLayer.hpp"
#include "pipc/transport/PtpLayer.hpp"

#include "gtest/gtest.h"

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
/// @defgroup LoanSubscriberPtpLayer_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanSubscriberPtpLayer_UT
///     :id: TS_UT_LoanSubscriberPtpLayer
///     :status: accepted
///     :tests: SC_PIPC_PUB_SUB
///     :tags: test_equi_class, test_boundary, test_interface
///
///     **Test Design**
///
///         The test is checking the public methods of the LoanSubscriberPtpLayer class, therefore resulting in the following test cases:
///
///         - pushing a sample into the mailbox
///         - getting the mailbox capacity
///         - setting the maxSampleCount value for the subscriber if
///             - value is in normal limits
///             - value exceeds maximum allowed limit (that is *PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS*)
///
///         - checking the maxSampleCount data type
///         - getting the maxSampleCount value for the subscriber
///         - getting the maxSampleCount for subscription indication value for the subscriber
///
///     **Test techniques rationale**
///
///         - **equi class testing**: applicable. Only in one of the functions that are being tested, 3 different classes are identified. See extended rationale.
///         - **boundary testing**: applicable. There are involved, for one of the methods that are being tested, bigger values than maximum allowed. See extended rationale.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The return value of the public class functions is asserted. See extended rationale.
///
///     *Extended test techniques rationale*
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
///         - void pipc::pub_sub::MaxSampleCount::set(size_t maxSampleCount, size_t maxSlots = 10UL)
///             - equi class testing: applicable. Following equi classes are identified:
///                 - maxSlots{valid}
///                     - maxSampleCount{\>=0 and \<=*PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS*} if this is the case, the value itself will be set.
///                     - maxSampleCount{\>*PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS*} if this is the case, the maximum allowed value (that is *PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS*) will be set.
///
///                 - maxSampleCount{invalid}, with the cases above.
///                 - maxSlots{invalid}, with the cases above.
///                 
///               In this UT, only the first equi class (with both subclasses) is being tested.
///             - boundary testing: applicable, as the second subclass of the first equi class above is being tested (value for maxSlots bigger than maximum allowed).
///             - interface testing: applicable. The underlying internal value that is being modified by the function is further asserted.
///
///         - pipc::pub_sub::MaxSampleCount \&pipc::pub_sub::LoanSubscriberPtpLayer::maxSampleCount()
///             - equi class testing: not applicable. The method just sets the maxSampleCount value.
///             - boundary testing: not applicable. No superior or inferior limits are involved for testing. 
///             - interface testing: applicable. The result returned by the method is being asserted.
///
///         - size_t pipc::pub_sub::LoanSubscriberPtpLayer::getMaxSampleCountForSubscriptionIndicationImpl()
///             - equi class testing: applicable. Identified equi classes:
///                 - returns the maxSampleCount for subscription indication that exceeds the maximum allowed value
///                 - returns the maxSampleCount for subscription indication that is in normal range of values (between 0 and *PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS*)
///
///               In this UT, both of the equi classes are being tested.
///             - boundary testing: applicable. In the first equi class, the maximum value is set, thus it is checked with the current get method, that returns the internal underlying value (that is stated to be set to the maximum allowed value) 
///             - interface testing: applicable. The result returned by the method is being asserted.
///
///         - size_t pipc::pub_sub::LoanSubscriberPtpLayer::Mailbox::capacity()
///             - equi class testing: not applicable. The method just returns the mailbox capacity.
///             - boundary testing: not applicable. The method just returns the mailbox capacity.
///             - interface testing: applicable. The result returned by the method is being asserted.
///
///
///     .. doxygengroup:: LoanSubscriberPtpLayer_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
using PtpEndpoint = PtpEndpoint<network::PtpLayer,
                                transport::PtpLayer,
                                session::UserPtpLayer,
                                pub_sub::SubscriberPtpLayer<LoanSubscriberPtpLayer>>;

/**
 * @brief Basic function tests for LoanSubscriberPtpLayer.
 */
class LoanSubscriberPtpLayer_UT : public ::testing::Test
{
public:
    PtpEndpoint endpoint;

    /** @brief Unit under test. */
    LoanSubscriberPtpLayer loanSubscriberPtpLayer;
};

/// @addtogroup LoanSubscriberPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the status of the mailbox under different scenarios (dictated by the layer current state).**
///
/// **Test Steps**
///     #. Add a loan sample to the mailbox. 
///     #. Change the layer state to kIdle.
///     #. Check that popping the mailbox is possible in this case, as it is not empty.
///     #. Add a loan sample to the mailbox.
///     #. Change the layer state to kValid.
///     #. Check that popping the mailbox is possible also in this case, as it is not empty.
///     #. Add a loan sample to the mailbox.
///     #. Change the layer state to kInvalid.
///     #. Check that popping the mailbox is not possible anymore in this case, since the state change triggered the mailbox to be cleaned.
///
/// **Expected Result**
///     #. Expectation is that, whether the layer is in states kIdle or kValid, the mailbox is not cleared and popping is successful in this case (mailbox is not empty).
///     #. However, in the case when the layer is in state kInvalid, then the mailbox cleanup is triggered and therefore popping fails (mailbox is empty). 
///
/// @endverbatim
TEST_F(LoanSubscriberPtpLayer_UT, onNotification)
{
    loan::LoanedSamplePtr<const protocol::Placeholder> ptr1, tmp;

    // state change kIdle , there should be samples in mailbox
    loanSubscriberPtpLayer.mailbox_.try_push(std::move(ptr1));
    loanSubscriberPtpLayer.onNotification<static_cast<size_t>(protocol::LayerType::kApp)>(endpoint,
                                                                                          LayerStateChange::kIdle);
    ASSERT_EQ(loanSubscriberPtpLayer.mailbox_.try_pop(tmp), ReturnCode::kOk);

    // state change kValid , there should be samples in mailbox
    loanSubscriberPtpLayer.mailbox_.try_push(std::move(ptr1));
    loanSubscriberPtpLayer.onNotification<static_cast<size_t>(protocol::LayerType::kApp)>(endpoint,
                                                                                          LayerStateChange::kValid);
    ASSERT_EQ(loanSubscriberPtpLayer.mailbox_.try_pop(tmp), ReturnCode::kOk);

    // state change kInvalid , mailbox should be cleaned
    loanSubscriberPtpLayer.mailbox_.try_push(std::move(ptr1));
    loanSubscriberPtpLayer.onNotification<static_cast<size_t>(protocol::LayerType::kApp)>(endpoint,
                                                                                          LayerStateChange::kInvalid);
    ASSERT_EQ(loanSubscriberPtpLayer.mailbox_.try_pop(tmp), ReturnCode::kQueueEmpty);
}

/// @addtogroup LoanSubscriberPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call handleReceivedMaxSampleCount under different scenarios (dictated by the received max sample count value).**
///
/// **Test Steps**
///     #. Acknowledge the max sample count received (set to 2).
///     #. Set the max sample count for current layer to 2.
///     #. Call the method for handling the received max sample count on the current message.
///     #. Check that the max sample count for current layer is set to 2.
///     #. Acknowledge the max sample count received (set to 1).
///     #. Set the max sample count for current layer to 2.
///     #. Call the method for handling the received max sample count on the current message.
///     #. Check that the max sample count for current layer is set to 1.
///     #. Acknowledge the max sample count received (set to 3). The acknowledged sample count is bigger than requested in this case.
///     #. Set the max sample count for current layer to 2.
///     #. Call the method for handling the received max sample count on the current message.
///     #. Check that the max sample count for current layer is set to 3.
///
/// **Expected Result**
///     #. Expectation is that the handling of the received max sample count works accordingly in each case:
///            #. acknowledged max sample count is bigger than requested
///            #. acknowledged max sample count is smaller than requested
///
/// @endverbatim
TEST_F(LoanSubscriberPtpLayer_UT, handleReceivedMaxSampleCount)
{
    PublisherMsg msg;

    // Acknowledged max sample count received.
    msg.emplace<PublisherMsgs::SubscriptionAcknowledge>({2UL});
    loanSubscriberPtpLayer.maxSampleCount().set(2UL);
    loanSubscriberPtpLayer.handleReceivedMaxSampleCountImpl(msg);
    EXPECT_EQ(loanSubscriberPtpLayer.maxSampleCount().maxSampleCount_, 2UL);

    // Acknowledged max sample count smaller than requested. We do not care about it because the restitute what we
    // receive. Set max sample count to the acknowledged value.
    msg.emplace<PublisherMsgs::SubscriptionAcknowledge>({1UL});
    loanSubscriberPtpLayer.maxSampleCount().set(2UL);
    loanSubscriberPtpLayer.handleReceivedMaxSampleCountImpl(msg);
    EXPECT_EQ(loanSubscriberPtpLayer.maxSampleCount().maxSampleCount_, 1UL);

    // Acknowledged max sample count bigger than requested. We do not care about it because the restitute what we
    // receive. Set max sample count to the acknowledged value.
    msg.emplace<PublisherMsgs::SubscriptionAcknowledge>({3UL});
    loanSubscriberPtpLayer.maxSampleCount().set(2UL);
    loanSubscriberPtpLayer.handleReceivedMaxSampleCountImpl(msg);
    EXPECT_EQ(loanSubscriberPtpLayer.maxSampleCount().maxSampleCount_, 3UL);
}

/// @addtogroup LoanSubscriberPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call getMaxSampleCount under bigger values than allowed and under allowed values.**
///
/// **Test Steps**
///     #. Set the max sample count for the current layer to 5 (allowed value).
///     #. Check that the max sample count for the subscription indication is currently set to 5 in this case.
///     #. Set the max sample count for the current layer to the PIPC maximum subscribers messages added by 5 (value is bigger than maximum allowed).
///
/// **Expected Result**
///     #. Expectation is that the max sample count for subscription indication:
///            #. is set to the maximum allowed value (*PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS*), if the provided value exceeds the maximum limit.
///            #. is set to the corresponding value, otherwise.
///
/// @endverbatim
TEST_F(LoanSubscriberPtpLayer_UT, getMaxSampleCountForSubscriptionIndicationImpl)
{
    loanSubscriberPtpLayer.maxSampleCount().set(5UL);
    EXPECT_EQ(loanSubscriberPtpLayer.getMaxSampleCountForSubscriptionIndicationImpl(), 5UL);

    loanSubscriberPtpLayer.maxSampleCount().set((PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS + 5UL));
    EXPECT_EQ(loanSubscriberPtpLayer.getMaxSampleCountForSubscriptionIndicationImpl(),
              PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS);
}

/// @addtogroup LoanSubscriberPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test the loan subscriber mailbox capacity.**
///
/// **Test Steps**
///     #. Fetch the loan subscriber's mailbox capacity.
///     #. Check that the capacity is set to *PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS*.
///
/// **Expected Result**
///     #. Expectation is that the capacity of the mailbox is set to *PIPC\_MAX\_CONCURRENT\_SUBSCRIBER\_MSGS*.
///
/// @endverbatim
TEST_F(LoanSubscriberPtpLayer_UT, getMailbox)
{
    ASSERT_EQ(loanSubscriberPtpLayer.getMailbox().capacity(), PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS);
}

/// @addtogroup LoanSubscriberPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check maxSampleCount**
///
/// **Test Steps**
///     #. Call maxSampleCount.
///
/// **Expected Result**
///     #. maxSampleCount returns MaxSampleCount\&.
///
/// @endverbatim
TEST_F(LoanSubscriberPtpLayer_UT, maxSampleCount)
{
    EXPECT_TRUE((std::is_same<MaxSampleCount&, decltype(loanSubscriberPtpLayer.maxSampleCount())>::value));
}

} // namespace pub_sub_ut
} // namespace test
