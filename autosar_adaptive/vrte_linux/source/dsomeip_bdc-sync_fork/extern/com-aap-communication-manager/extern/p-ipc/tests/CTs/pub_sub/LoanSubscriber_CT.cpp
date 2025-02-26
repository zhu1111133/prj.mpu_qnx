/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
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

static ProviderId MyProviderId{1, 2, 3};

#define STRIDE_TOO_SMALL 2

namespace test
{
namespace pub_sub_ct
{
/**
 * @brief Basic function tests for a LoanSubscriber.
 *
 * @defgroup CT_LoanSubscriber_Tests CT LoanSubscriber Tests
 * @verbatim embed:rst:leading-asterisks
 * .. test_spec:: CT_LoanSubscriber
 *     :id: TS_CT_LoanSubscriber
 *     :status: new
 *     :tests: SC_PIPC_PUB_SUB
 *
 *         **Test Design**
 *
 *            Testing the public APIs of Subscriber and message send/receive functions.
 * @endverbatim
 */
class LoanSubscriber_CT : public ::testing::Test
{
public:
    LoanSubscriber_CT()
    {
        samplePool.create(0600);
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

    loan::SamplePool<size_t, 32> samplePool{MyProviderId.toString()};

    const Port publisherPort  = 42;
    const Port subscriberPort = PIPC_MAX_STATIC_PORTS;
    const SessionId sessionId = 123;
};

/**
 * @test Receive a datagram while being subscribed. Provide a too small stride.
 */
TEST_F(LoanSubscriber_CT, ReceiveValue_OK_InvalidStride)
{
    SetupSubscriber(STRIDE_TOO_SMALL);
    InitThenSubscribe(*subscriber, socket0, publisherPort, sessionId);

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

    // On destruction socket receives disconnect notification and also loanMsg to restitute sample
    EXPECT_CALL(socket0, trySend_).Times(2);
}

/**
 * @test Receive a datagram while being subscribed but no loan was put in subscriber queue.
 */
TEST_F(LoanSubscriber_CT, ReceiveValue_OK_NoLoanInMailbox)
{
    SetupSubscriber();
    InitThenSubscribe(*subscriber, socket0, publisherPort, sessionId);

    // no loan was received by subscriber so mailbox is empty here

    loan::LoanedSamplePtr<const size_t> val;
    // so try receive fails
    ASSERT_FALSE(subscriber->tryReceive(val));

    // On destruction socket receives disconnect notification
    EXPECT_CALL(socket0, trySend_);
}

/**
 * @test Receive a datagram while being subscribed with default stride.
 */
TEST_F(LoanSubscriber_CT, ReceiveValue_OK_DefaultStride)
{
    SetupSubscriber();
    InitThenSubscribe(*subscriber, socket0, publisherPort, sessionId);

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

    // On destruction socket receives disconnect notification and also loanMsg to restitute sample
    EXPECT_CALL(socket0, trySend_).Times(2);
}

} // namespace pub_sub_ct
} // namespace test
