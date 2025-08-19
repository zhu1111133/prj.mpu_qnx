/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
// Common includes for this UT
#include "Common.hpp"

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
/**
 * @brief Basic function test.
 * @defgroup CT_LoanSubscriberBase_Tests CT LoanSubscriberBase Tests
 * @verbatim embed:rst:leading-asterisks
 * .. test_spec:: CT_LoanSubscriberBase
 *     :id: TS_CT_LoanSubscriberBase
 *     :status: new
 *     :tests: SC_PIPC_PUB_SUB
 *
 *         **Test Design**
 *
 *            Testing the subscriber base for zero copy case.
 * @endverbatim
 */
class LoanSubscriberBase_CT : public ::testing::Test
{
public:
    LoanSubscriberBase_CT()
    {
        EXPECT_CALL(rte::StandaloneRuntime::GetInstance().getDispatcher(), registerCbk).WillOnce(Return(SubscriberPort));
        EXPECT_CALL(rte::StandaloneRuntime::GetInstance().getDispatcher(), unregisterCbk(SubscriberPort));
        subscriber.emplace(MyProviderId, rte::StandaloneRuntime::GetInstance(), Stride);
        samplePool.init(MyProviderId.toString());
        samplePool.create(0600);
    }

    /** @brief One socket of the publisher. */
    Socket socket0;

    /**
     * @brief Unit under test.
     */
    utils::Optional<rte::App<LoanSubscriberBase>> subscriber;

    /** @brief The publisher's SamplePool. */
    SamplePool<size_t, PIPC_MAX_CONCURRENT_PUBLISHER_MSGS> samplePool;

    const Port PublisherPort  = 42;
    const Port SubscriberPort = 1;
    const SessionId sessionId = 2;
    const size_t Stride       = sizeof(size_t);
};

/**
 * @test Initialize first and then subscribe.
 */
TEST_F(LoanSubscriberBase_CT, ReceiveDatagram_OK)
{
    InitThenSubscribe(*subscriber, socket0, PublisherPort, sessionId);

    subscriber->registerEventReceivedCbk([this] { std::cout << "Received loan" << std::endl; });

    auto sample = samplePool.allocate();
    ASSERT_TRUE(sample);
    *sample = 42;
    Datagram<LoanMsg> msg;
    msg.header().dstPort = SubscriberPort;
    msg.payload()        = sample.getSampleId();
    LoanSubscriberBase::ReceiveLoan(*subscriber, socket0, &msg);

    LoanedSamplePtr<const utils::Placeholder> loanedSample;
    subscriber->getAppLayer().getMailbox().try_pop(loanedSample);
    ASSERT_TRUE(loanedSample);
    const size_t* tmp = reinterpret_cast<const size_t*>(loanedSample.get());
    ASSERT_EQ(*tmp, 42);

    // The loan will be restituted upon destruction of loanedSample and disconnect message sent since we are connected
    EXPECT_CALL(socket0, trySend_).Times(2);
}

/**
 * @test ReceiveLoan without subscription.
 */
TEST_F(LoanSubscriberBase_CT, ReceiveDatagram_NoSubscription)
{
    auto sample = samplePool.allocate();
    ASSERT_TRUE(sample);
    *sample = 42;
    Datagram<LoanMsg> msg;
    msg.header().dstPort = SubscriberPort;
    msg.payload()        = sample.getSampleId();
    LoanSubscriberBase::ReceiveLoan(*subscriber, socket0, &msg);
}

} // namespace pub_sub_ct
} // namespace test
