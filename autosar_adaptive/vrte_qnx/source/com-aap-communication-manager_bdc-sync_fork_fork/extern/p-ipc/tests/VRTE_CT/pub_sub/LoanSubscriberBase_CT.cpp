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
// Common includes for this UT
#include "Common.hpp"
#include "pipc/utils/Command.hpp"

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/LoanSubscriberBase.hpp"
#undef private
#undef protected
#include "pipc/loan/SamplePool.hpp"
#include "pipc/rte/StandaloneRuntime.hpp"
#include "pipc/utils/Optional.hpp"

using namespace loan;

static ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace pub_sub_ct
{
/// @defgroup CT_LoanSubscriberBase_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanSubscriberBase_CT
///     :id: TS_CT_LoanSubscriberBase
///     :status: accepted
///     :tests: SC_PIPC_PUB_SUB, SWS_PIPC_00505
///     :tags: test_interface, test_equi_class, test_boundary
///
///      **Test Design**
///
///         This component test verify the initialization of LoanSubscriberBase in different configurations,
///         with or without specifying the stride value or number of slots and to test the functions of the
///         LoanSubscriberBase to receive loan messages and subscribe.
///
///     **Test techniques rationale:**
///
///         - **equivalence classes method** is applicable, we test LoanSubscriberBase constructor with different number
///           of sample slots.
///         - **interface method**  is applicable because we are checking the functions of the pub_sub components.
///         - **boundary testing method** is applicable, we test LoanSubscriberBase constructor with sample slots that
///           exceeds the maximum supported value.
///         - **requirement based method** is applicable. The following requirement is traced SWS_PIPC_00505.
///
///     **Extended Test Method Rational**
///
///         - inline void pipc::pub_sub::LoanSubscriberBase::receiveLoan(pipc::network::mockin::Socket &socket,
///           pipc::transport::Datagram<pipc::pub_sub::LoanSubscriberBase::LoanMsg> msg)
///
///             - equivalence class testing method: not applicable, the subscriber function to receive loaned message
///               test only one case
///             - boundary testing: not applicable, no limit values are considered.
///             - requirements testing: not applicable, the following requirement is traced SWS_PIPC_00505.
///             - interface testing: is applicable, the tested methods are to verify the reception of loaned messages
///               from the publisher.
///
///         - pipc::pub_sub::LoanSubscriberBase::LoanSubscriberBase(pipc::session::ProviderId providerId,
///           pipc::rte::IRuntime &runtime, const pipc::pub_sub::LoanSubscriberConfiguration &subscriberConfiguration)
///
///             - equivalence class testing method: is applicable, Equivalence classes:
///
///                 - initialize LoanSubscriberBase with correct value for LoanSubscriberConfiguration{sizeof(size_t),
///                   10U, 10U}
///                 - initialize LoanSubscriberBase with wrong value for LoanSubscriberConfiguration{sizeof(size_t),
///                   30U, 20U}, with number of sample slots exceeds the maximum supported
///
///             - boundary testing: applicable, we test LoanSubscriberBase constructor with number of sample slots
///               exceeds the maximum supported.
///             - requirements testing: not applicable, the following requirement is traced SWS_PIPC_00505.
///             - interface testing: is applicable, tested constructors for LoanSubscriberBase.
///
///
///         .. doxygengroup:: CT_LoanSubscriberBase_Test_Cases
///             :project: PIPC
/// @endverbatim
class LoanSubscriberBase_CT : public ::testing::Test
{
public:
    LoanSubscriberBase_CT()
    {
        EXPECT_CALL(rte::StandaloneRuntime::GetInstance().getDispatcher(), registerCbk).WillOnce(Return(SubscriberPort));
        EXPECT_CALL(rte::StandaloneRuntime::GetInstance().getDispatcher(), unregisterCbk(SubscriberPort));
        subscriber.emplace(MyProviderId, rte::StandaloneRuntime::GetInstance(), Stride);
        samplePool.setPath(pipc::utils::StringView{MyProviderId.toString()});
        samplePool.create(0600);
    }

    /** @brief One socket of the publisher. */
    Socket socket0;

    /**
     * @brief Unit under test.
     */
    utils::Optional<rte::App<LoanSubscriberBase>> subscriber;

    /** @brief The publisher's SamplePool. */
    SamplePool<size_t, PIPC_MAX_CONCURRENT_PUBLISHER_MSGS> samplePool{PIPC_MAX_CONCURRENT_PUBLISHER_MSGS};

    const Port PublisherPort  = 42;
    const Port SubscriberPort = 1;
    const SessionId sessionId = 2;
    const size_t Stride       = sizeof(size_t);
};

/// @addtogroup CT_LoanSubscriberBase_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:  Initialize first and then subscribe**
///
/// **Test Steps**
///
///  #. Initialize a subscriber
///  #. Subscribe to publisher
///  #. Set an event receive callback
///  #. Allocate a sample
///  #. Check if allocation works for sample
///  #. Create loan message
///  #. Receive loan messages
///  #. Pop loanedSample from subscriber mailBox
///  #. Check if pop works for loanedSample
///  #. Check if the loan message is correct
///
/// **Expected Result:**
///
///   The loan will be restituted upon destruction of loanedSample and disconnect message sent since we are connected
///
/// @endverbatim
TEST_F(LoanSubscriberBase_CT, ReceiveDatagram_OK)
{
    InitThenLoanSubscribe(*subscriber, socket0, PublisherPort, sessionId, 1UL);

    subscriber->registerEventReceivedCbk(
        {pipc::utils::CreateWithLambda{}, [](decltype(*this)&) { PIPC_LOG_DEBUG() << "Received loan"; }, *this});

    auto sample = samplePool.allocate();
    ASSERT_TRUE(sample);
    *sample = 42;
    Datagram<LoanMsg> msg;
    msg.header().dstPort = SubscriberPort;
    msg.payload()        = sample.getSampleId();
    LoanSubscriberBase::ReceiveLoan(*subscriber, socket0, msg);

    LoanedSamplePtr<const utils::Placeholder> loanedSample;
    subscriber->getAppLayer().getMailbox().try_pop(loanedSample);
    ASSERT_TRUE(loanedSample);
    const size_t* tmp = reinterpret_cast<const size_t*>(loanedSample.get());
    ASSERT_EQ(*tmp, 42);

    // The loan will be restituted upon destruction of loanedSample and disconnect message sent since we are connected
    EXPECT_CALL(socket0, trySend_).Times(2);
}

/// @addtogroup CT_LoanSubscriberBase_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:  Receive loan message without subscription**
///
/// **Test Steps**
///
///  #. Allocate a sample
///  #. Check if allocation works for sample
///  #. Receive loan message
///
/// **Expected Result:**
///
///  Receive loan message correctly
///
///
/// @endverbatim
TEST_F(LoanSubscriberBase_CT, ReceiveDatagram_NoSubscription)
{
    auto sample = samplePool.allocate();
    ASSERT_TRUE(sample);
    *sample = 42;
    Datagram<LoanMsg> msg;
    msg.header().dstPort = SubscriberPort;
    msg.payload()        = sample.getSampleId();
    LoanSubscriberBase::ReceiveLoan(*subscriber, socket0, msg);
}

/// @addtogroup CT_LoanSubscriberBase_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test constructor with sample configuration.**
///
/// **Test Steps**
///
///  #. Create subscriber2 with sample configuration constructor
///  #. Check if subscriber2 stride is conform configuration
///  #. Check if subscriber2 sampleSlots is equal with 10
///  #. Create subscriber3  with sample configuration constructor that exceeds the maximum supported value of sampleSlots
///  #. Check if subscriber3 sampleSlots is equal with PIPC_MAX_CONCURRENT_PUBLISHER_MSGS(20U) not 30U
///
/// **Expected Result:**
///
/// Constructor with sample configuration works as intended, if the configuration exceeds the maximum supported
/// value of sampleSlots, constructor will set the maximum allowed value for sampleSlots
///
///
/// @endverbatim
TEST_F(LoanSubscriberBase_CT, ConstructorSampleConfig)
{
    LoanSubscriberConfiguration subscriberConfiguration2{sizeof(size_t), 10U, 10U};
    LoanSubscriberBase subscriber2{MyProviderId, rte::StandaloneRuntime::GetInstance(), subscriberConfiguration2};
    ASSERT_EQ(subscriber2.getAppLayer().getDebitor().stride_, subscriberConfiguration2.sampleSize);
    ASSERT_EQ(subscriber2.getAppLayer().getDebitor().sampleSlots_, subscriberConfiguration2.maxPublisherSlots);

    // check constructor in case no. of sample slots exceeds the maximum supported
    LoanSubscriberConfiguration subscriberConfiguration3{sizeof(size_t), 30U, 20U};
    LoanSubscriberBase subscriber3{MyProviderId, rte::StandaloneRuntime::GetInstance(), subscriberConfiguration3};
    ASSERT_EQ(subscriber3.getAppLayer().getDebitor().sampleSlots_, PIPC_MAX_CONCURRENT_PUBLISHER_MSGS);
}

} // namespace pub_sub_ct
} // namespace test
