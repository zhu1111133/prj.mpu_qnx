/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/loan/Debitor.hpp"
#include "mockins/pipc/protocol/Protocol.hpp"

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/LoanSubscriberPtpLayer.hpp"
#undef private
#undef protected

#include "gtest/gtest.h"

using namespace pipc;
using namespace protocol;
using namespace protocol::mock;
using namespace pub_sub;
using namespace ::testing;

namespace test
{
namespace pub_sub_ut
{
/**
 * @brief Basic function tests for LoanSubscriberPtpLayer.
 */
class LoanSubscriberPtpLayer_UT : public ::testing::Test
{
public:
    /** @brief Unit under test. */
    LoanSubscriberPtpLayer loanSubscriberPtpLayer;
};

/**
 * @test Check onNotification with all possible events.
 */
TEST_F(LoanSubscriberPtpLayer_UT, onNotification)
{
    PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, Mock_DefaultLayer, pub_sub::SubscriberPtpLayer> endpoint;
    loan::LoanedSamplePtr<const protocol::Placeholder> ptr1, tmp;

    // state change kIdle , there should be samples in mailbox
    loanSubscriberPtpLayer.mailbox_.try_push(std::move(ptr1));
    loanSubscriberPtpLayer.onNotification<protocol::kApp>(endpoint, LayerStateChange::kIdle);
    ASSERT_EQ(loanSubscriberPtpLayer.mailbox_.try_pop(tmp), ReturnCode::kOk);

    // state change kValid , there should be samples in mailbox
    loanSubscriberPtpLayer.mailbox_.try_push(std::move(ptr1));
    loanSubscriberPtpLayer.onNotification<protocol::kApp>(endpoint, LayerStateChange::kValid);
    ASSERT_EQ(loanSubscriberPtpLayer.mailbox_.try_pop(tmp), ReturnCode::kOk);

    // state change kInvalid , mailbox should be cleaned
    loanSubscriberPtpLayer.mailbox_.try_push(std::move(ptr1));
    loanSubscriberPtpLayer.onNotification<protocol::kApp>(endpoint, LayerStateChange::kInvalid);
    ASSERT_EQ(loanSubscriberPtpLayer.mailbox_.try_pop(tmp), ReturnCode::kQueueEmpty);
}

} // namespace pub_sub_ut
} // namespace test
