/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/pub_sub/PublisherPtmpLayer.hpp"
// Stubbing the provider should be after the stubbed PublisherPtmpLayer
#include "mockins/pipc/rte/Provider.hpp"

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/PublisherBase.hpp"
#undef private
#undef protected

#include "gtest/gtest.h"

using namespace pipc;
using namespace pub_sub;
using namespace ::testing;

namespace test
{
namespace pub_sub_ut
{
/**
 * @brief Basic function tests for a Publisher.
 */
class PublisherBase_UT : public ::testing::Test
{
public:
    /**
     * @brief Unit under test.
     */
    pub_sub::internal::PublisherBase<> publisher;
};

/**
 * @test Calling hasSubscribers calls the configured layer hasSubscribers() .
 */
TEST_F(PublisherBase_UT, hasSubscribers)
{
    EXPECT_CALL(publisher.getAppLayer(), hasSubscribers()).WillOnce(Return(true));
    publisher.hasSubscribers();
}

/**
 * @test Call to registerHasSubscribersCbk.
 */
TEST_F(PublisherBase_UT, registerHasSubscribersCbk)
{
    EXPECT_CALL(publisher.getAppLayer(), registerHasSubscribersCbk);
    publisher.registerHasSubscribersCbk({});
}

/**
 * @test Call to unregisterHasSubscribersCbk.
 */
TEST_F(PublisherBase_UT, unregisterHasSubscribersCbk)
{
    EXPECT_CALL(publisher.getAppLayer(), unregisterHasSubscribersCbk);
    publisher.unregisterHasSubscribersCbk();
}

/**
 * @test Call to startOfferSubscription.
 */
TEST_F(PublisherBase_UT, startOfferSubscription)
{
    EXPECT_CALL(publisher.getAppLayer(), startOfferSubscription_);
    publisher.startOfferSubscription();
}

/**
 * @test Call to stopOfferSubscription.
 */
TEST_F(PublisherBase_UT, stopOfferSubscription)
{
    EXPECT_CALL(publisher.getAppLayer(), stopOfferSubscription_);
    publisher.stopOfferSubscription();
}

} // namespace pub_sub_ut
} // namespace test
