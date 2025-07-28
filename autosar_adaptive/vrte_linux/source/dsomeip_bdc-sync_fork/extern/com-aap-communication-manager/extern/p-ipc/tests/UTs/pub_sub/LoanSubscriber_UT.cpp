/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// HINT: We need to stub MsgDispatcher, as the Mock_IRuntime returns a MsgDispatcher reference.
#include "mockins/pipc/loan/Debitor.hpp"
#include "mockins/pipc/network/Socket.hpp"

// Mocks

// Unit Under Test
#define private public
#include "pipc/pub_sub/LoanSubscriber.hpp"
#undef private
#include "DataContainer.hpp"
#include "pipc/loan/SamplePool.hpp"

#include <gtest/gtest.h>

using namespace pipc;
using namespace ::testing;
using namespace pub_sub;

static constexpr session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace pub_sub_ut
{
/**
 * @brief Basic function tests for a LoanSubscriber.
 */
class LoanSubscriber_UT : public ::testing::Test
{
public:
    using SamplePtr = loan::LoanedSamplePtr<const utils::Placeholder>;

    /** @brief A stub socket. */
    network::Socket socket;

    /**
     * @brief Unit under test.
     */
    pub_sub::LoanSubscriber<utils::Placeholder> loanSubscriber{MyProviderId};
};


/**
 * @test Check getMailboxMaxSize.
 *
 */
TEST_F(LoanSubscriber_UT, getMailboxMaxSize)
{
    size_t boxSize = loanSubscriber.getMailboxMaxSize();
    ASSERT_EQ(boxSize, PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS);
}

/**
 * @test Calling tryReceive with an empty mailbox.
 */
TEST_F(LoanSubscriber_UT, tryReceive_NoMsg)
{
    SamplePtr ptr;
    ASSERT_FALSE(loanSubscriber.tryReceive(ptr));
}

/**
 * @test Calling tryReceive with a non-empty mailbox.
 */
TEST_F(LoanSubscriber_UT, tryReceive_GotMsg)
{
    SamplePtr ptr1, ptr2;
    // add a message in the mailbox
    ASSERT_EQ(loanSubscriber.getAppLayer().getMailbox().try_push(std::move(ptr1)), ReturnCode::kOk);
    ASSERT_TRUE(loanSubscriber.tryReceive(ptr2));
}

/**
 * @test Constructor with stride provided.
 */
TEST_F(LoanSubscriber_UT, Constructor_SpecificStride)
{
    pub_sub::LoanSubscriber<utils::Placeholder> tmp{MyProviderId, rte::StandaloneRuntime::GetInstance(), 4};
}

} // namespace pub_sub_ut
} // namespace test
