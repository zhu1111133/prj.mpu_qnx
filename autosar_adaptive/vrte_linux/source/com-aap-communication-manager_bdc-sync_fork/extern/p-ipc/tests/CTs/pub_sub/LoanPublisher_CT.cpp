/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
// Common includes for this test
#include "Common.hpp"
#include "pipc/Config.hpp"

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/LoanPublisher.hpp"
#undef private
#undef protected
#include "pipc/utils/Optional.hpp"

using namespace loan;

static ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace pub_sub_ct
{
/**
 * @brief Basic function tests for a Subscriber.
 * @defgroup CT_LoanPublisher_Tests CT LoanPublisher Tests
 * @verbatim embed:rst:leading-asterisks
 * .. test_spec:: CT_LoanPublisher
 *     :id: TS_CT_LoanPublisher
 *     :status: new
 *     :tests: SC_PIPC_PUB_SUB
 *
 *         **Test Design**
 *
 *            Testing the public APIs of Subscriber and message send/receive functions for zero copy case
 * @endverbatim
 */
class LoanPublisher_CT : public ::testing::Test
{
public:
    LoanPublisher_CT()
    {
        EXPECT_CALL(rte::StandaloneRuntime::GetInstance().getDispatcher(), registerCbk).WillOnce(Return(PublisherPort));
        EXPECT_CALL(rte::StandaloneRuntime::GetInstance().getDispatcher(), unregisterCbk(PublisherPort));
        publisher.emplace(MyProviderId);
    }

    /** @brief One socket to the subscriber. */
    Socket socket0;

    /**
     * @brief Unit under test.
     *
     * Needs to be in the test, as we need to add the EXPECT_CALLs for the MsgDispatcher first.
     * We can change this if we have optional...
     */
    utils::Optional<rte::App<LoanPublisher<size_t>>> publisher;

    static constexpr Port PublisherPort  = 10;
    static constexpr Port SubscriberPort = 11;
};

/**
 * @test Proper initialization.
 */
TEST_F(LoanPublisher_CT, Initialization)
{
    // Construction with a standalone runtime shall lead to immediate idle state
    EXPECT_EQ(publisher->getSessionLayer().state_, protocol::LayerState::kIdle);

    // Allocation shall also work immediately
    ASSERT_TRUE(publisher->allocate());

    // Starting to offer shall change the state accordingly
    ASSERT_EQ(publisher->startOffer(), ReturnCode::kOk);
    EXPECT_EQ(publisher->getSessionLayer().state_, protocol::LayerState::kValid);
}

/**
 * @test Subscribe 1 subscriber and then send something.
 */
TEST_F(LoanPublisher_CT, SubscribeThenSend)
{
    publisher->startOffer();

    // Connect & subscribe
    ConnectThenSubscribe(*publisher, socket0, SubscriberPort, 0);
    ASSERT_TRUE(publisher->hasSubscribers());

    // Now publish something and capture the loan message to send it back
    Datagram<LoanMsg> loanMsg;
    EXPECT_CALL(socket0, trySend_(_)).WillOnce(WithArg<0>(Invoke([&](const void* msg) {
        const Datagram<LoanMsg>* tmp = reinterpret_cast<const Datagram<LoanMsg>*>(msg);
        loanMsg                      = *tmp;
        static_cast<void>(msg);
        return ReturnCode::kOk;
    })));
    publisher->send(42);
    ASSERT_EQ(publisher->getAppLayer().getCreditor().getActiveLoans(), 1);

    // Now send the restitution
    publisher->receiveRestitution(socket0, loanMsg);
    ASSERT_EQ(publisher->getAppLayer().getCreditor().getActiveLoans(), 0);
}

} // namespace pub_sub_ct
} // namespace test
