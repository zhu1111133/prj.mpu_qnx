//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
// Common includes for this test
#include "Common.hpp"
#include "Messages.hpp"
#include "pipc/Config.hpp"

// Unit Under Test
#define private public
#define protected public
#include "pipc/loan/LoanedSamplePtr.hpp"
#include "pipc/loan/SamplePool.hpp"
#include "pipc/pub_sub/LoanSubscriber.hpp"
#undef private
#undef protected
#include "Matchers.hpp"
#include "pipc/utils/Optional.hpp"

using namespace loan;

static ProviderId MyProviderId{1, 2, 3};

#define STRIDE_TOO_SMALL 2

namespace test
{
namespace pub_sub_ct
{

/// @defgroup CT_Pub_Sub_LoanSubscriber
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanSubscriber_CT
///     :id: TS_CT_pub_sub_LoanSubscriber
///     :status: accepted
///     :tests: SC_PIPC_PUB_SUB, SWS_PIPC_00505
///     :tags: test_req_based, test_interface, test_equi_class, test_boundary
///
///      **Test Design**
///
///         This component test verify the initialization of LoanSubscriber in different configurations, with
///         or without specifying the stride value and to test the functions of the LoanSubscriber to receive loan
///         messages and subscribe.
///
///     **Test techniques rationale:**
///         - **equivalence classes method** is applicable, we test LoanSubscriber constructor with different values for stride and we try to get loaned messages from an empty and non-empty queue.
///         - **interface method** is applicable because we are checking the functions of the pub_sub components.
///         - **boundary testing method** is applicable, we test LoanSubscriber constructor with a smaller stride than minimum required value.
///         - **requirement based method** is applicable. The following requirement is traced SWS_PIPC_00505.
///
///    **Extended Test Method Rational**
///         - inline void receiveLoan(network::Socket& socket, transport::Datagram<LoanMsg> msg))
///             - equivalence class testing method: not applicable, the subscriber function to receive loaned messages test only one case, receiving messages from the same publisher with loaned messages that have similar values (the loaned messages have a payload between 0 and 2 and are sent to the same subscriber)
///             - boundary testing: not applicable, no limit values are considered.
///             - requirements testing: is applicable, the following requirement is traced SWS_PIPC_00505
///             - interface testing: is applicable, the tested methods are to verify the reception of loaned messages from the publisher.
///
///         - inline bool pipc::pub_sub::LoanSubscriber<size_t>::tryReceive(pipc::loan::LoanedSamplePtr<const size_t> &ptr)
///             - equivalence class testing method: is applicable, classes identified are:
///                 - try to get loaned messages from an empty queue
///                 - try to get loaned messages from a queue that contains elements
///
///             - boundary testing: not applicable, no limit values are considered.
///             - requirements testing: is applicable, the following requirement is traced SWS_PIPC_00505
///             - interface testing: is applicable, tested methods to receive loan messages from the mailbox of subscribers
///
///         - pipc::pub_sub::LoanSubscriber<T>::LoanSubscriber()/(pipc::session::ProviderId providerId, pipc::rte::IRuntime &runtime, size_t stride)
///             - equivalence class testing method: is applicable, Equivalence classes:
///                 - initialize LoanSubscriber with default constructor LoanSubscriber(), with default value for stride.
///                 - initialize LoanSubscriber with parameterized constructor LoanSubscriber(..., size_t stride), with a smaller stride than minimum required value.
///
///             - boundary testing: applicable, we test LoanSubscriber constructor with a smaller stride than minimum required value.
///             - requirements testing: not applicable, no requirements defined for this function in this CT. They are checked in COM, in tests.
///             - interface testing: is applicable, tested the constructors for LoanSubscriber.
///
///         .. doxygengroup:: CT_Pub_Sub_LoanSubscriber_Test_Cases
///             :project: PIPC
/// @endverbatim
class LoanSubscriber_CT : public ::testing::Test
{
public:
    LoanSubscriber_CT()
    {
        samplePool.create(0600);
    }

    ~LoanSubscriber_CT()
    {
        // On destruction socket receives disconnect notification
        EXPECT_CALL(socket0, trySend_(ContainsMsg(UserMsgs::DisconnectNotification())));
    }

    void SetupSubscriber()
    {
        EXPECT_CALL(rte::StandaloneRuntime::GetInstance().getDispatcher(), registerCbk).WillOnce(Return(subscriberPort));
        EXPECT_CALL(rte::StandaloneRuntime::GetInstance().getDispatcher(), unregisterCbk(subscriberPort));
        subscriber.emplace(MyProviderId);
    }

    void SetupSubscriber(size_t stride)
    {
        EXPECT_CALL(rte::StandaloneRuntime::GetInstance().getDispatcher(), registerCbk).WillOnce(Return(subscriberPort));
        EXPECT_CALL(rte::StandaloneRuntime::GetInstance().getDispatcher(), unregisterCbk(subscriberPort));
        subscriber.emplace(MyProviderId, rte::StandaloneRuntime::GetInstance(), stride);
    }

    /** @brief One socket to the publisher. */
    Socket socket0;

    /**
     * @brief Unit under test.
     *
     * Needs to be in the test, as we need to add the EXPECT_CALLs for the MsgDispatcher first.
     * We can change this if we have optional...
     */
    utils::Optional<rte::App<LoanSubscriber<size_t>>> subscriber;

    loan::SamplePool<size_t, 20U> samplePool{pipc::utils::StringView{MyProviderId.toString()}, 20U};

    const Port publisherPort  = 42;
    const Port subscriberPort = PIPC_MAX_STATIC_PORTS;
    const SessionId sessionId = 123;
};

/// @addtogroup CT_Pub_Sub_LoanSubscriber_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Receive a datagram while being subscribed. Provide a smaller stride than minimum required value.**
///
/// **Test Steps**
///  #. Initialize a subscriber with a smaller stride than minimum required value
///  #. Subscribe to publisher
///  #. Create datagram message, representing first sample equal to 42 and second sample equal to 1
///  #. Check if subscriber receive loaned sample in the correct order and the value received is 42
///  #. Check if send function will be called once
///
/// **Expected Result:**
///
///  Subcriber receive correct loaned sample equal with 42
///
/// @endverbatim
TEST_F(LoanSubscriber_CT, ReceiveValue_OK_InvalidStride)
{
    SetupSubscriber(STRIDE_TOO_SMALL);
    InitThenLoanSubscribe(*subscriber, socket0, publisherPort, sessionId, 1UL);

    // construct LoanId msg for second slot in samplePool
    size_t sampleId = 1; // second slot
    Datagram<loan::LoanId> msg;
    msg.header().dstPort = subscriberPort;
    msg.payload()        = static_cast<uint32_t>(sampleId);
    subscriber->receiveLoan(socket0, msg);

    samplePool.allocate();                               // first slot
    loan::SamplePtr<size_t> ptr = samplePool.allocate(); // second slot
    *ptr                        = 42;

    loan::LoanedSamplePtr<const size_t> val;
    ASSERT_TRUE(subscriber->tryReceive(val));
    ASSERT_EQ(*val, 42);

    // LoanSamplePtr destruction will lead to restitute msg
    EXPECT_CALL(socket0, trySend_).Times(1);
}

/// @addtogroup CT_Pub_Sub_LoanSubscriber_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Receive a datagram while being subscribed but no loan was put in subscriber queue**
///
/// **Test Steps**
///  #. Initialize a subscriber
///  #. Subscribe to publisher
///  #. Check if no loan sample is received from an empty mailbox
///
/// **Expected Result:**
///
/// No loan sample is received from an empty mailbox
///
/// @endverbatim
TEST_F(LoanSubscriber_CT, ReceiveValue_OK_NoLoanInMailbox)
{
    SetupSubscriber();
    InitThenLoanSubscribe(*subscriber, socket0, publisherPort, sessionId, 1UL);

    // no loan was received by subscriber so mailbox is empty here

    loan::LoanedSamplePtr<const size_t> val;
    // so try receive fails
    ASSERT_FALSE(subscriber->tryReceive(val));
}

/// @addtogroup CT_Pub_Sub_LoanSubscriber_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Receive multiple events while being subscribed.
///
/// **Test Steps**
///  #. Initialize a subscriber
///  #. Subscribe to publisher
///  #. Allocate memory for 3 samples from the sample pool containing the loan IDs
///  #. Checks if the allocation was successful for all 3 samples
///  #. Assigns the value of 0, 1 and 2 to the allocated samples
///  #. Sets the payload for 3 messages with the value of allocated samples (0, 1 and 2)
///  #. Subscriber receive 3 messages
///  #. Pull 3 messages from the subscriber mailbox
///  #. Check if the values for the returned messages are in the order 0, 1 and 2 from the subscriber's mailbox
///
/// **Expected Result:**
///
///  The messages returned by the subscriber appear in the same order 0, 1, 2 as they were received.
///
/// @endverbatim
//@ID{[SWS_PIPC_00505]}
TEST_F(LoanSubscriber_CT, ReceiveValue_OK_DefaultStride)
{
    SetupSubscriber();
    InitThenLoanSubscribe(*subscriber, socket0, publisherPort, sessionId, 1UL);

    SamplePtr<size_t> samples[3U];
    Datagram<loan::LoanId> msg;
    msg.header().dstPort = subscriberPort;
    for (size_t i = 0; i < 3; i++)
    {
        auto& sample = samples[i];
        sample       = samplePool.allocate();
        ASSERT_TRUE(sample);
        *sample       = i;
        msg.payload() = sample.getSampleId();
        subscriber->receiveLoan(socket0, msg);
    }

    for (size_t i = 0; i < 3; i++)
    {
        loan::LoanedSamplePtr<const size_t> val;
        ASSERT_TRUE(subscriber->tryReceive(val)) << "i = " << i;
        ASSERT_EQ(*val, i) << "i = " << i;
        // LoanSamplePtr destruction will lead to restitute msg
        EXPECT_CALL(socket0, trySend_).Times(1);
    }
}

} // namespace pub_sub_ct
} // namespace test
