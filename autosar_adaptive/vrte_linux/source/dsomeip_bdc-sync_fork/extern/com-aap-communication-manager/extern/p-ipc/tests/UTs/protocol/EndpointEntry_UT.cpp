/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

// Unit under Test
#define private public
#define protected public
#include "pipc/protocol/EndpointEntry.hpp"
#undef private
#undef protected

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc::protocol;

namespace test
{
namespace protocol_ut
{
struct TestEndpoint
{
    ~TestEndpoint()
    {
        init = false;
    }

    volatile bool init{true};
};

/**
 * @brief Basic function test.
 */
class EndpointEntry_UT : public ::testing::Test
{
public:
    EndpointEntry_UT()
    {
        // Make sure the TestEndpoint init flag is false before construction
        endpointEntry.getEndpoint().init = false;
    }

    /** @brief Unit under Test. */
    EndpointEntry<TestEndpoint> endpointEntry;
};

/** @brief Test initial state of the endpoint entry. */
TEST_F(EndpointEntry_UT, initialState)
{
    ASSERT_FALSE(endpointEntry.isValid());
    ASSERT_EQ(endpointEntry.refCount_, 0U);
}

/** @brief Test allocation and invalidation scenarios. */
TEST_F(EndpointEntry_UT, allocation_invalidation)
{
    // Immediate invalidation
    {
        ASSERT_TRUE(endpointEntry.tryAllocate());
        ASSERT_TRUE(endpointEntry.getEndpoint().init);
        ASSERT_EQ(endpointEntry.refCount_, 1U);

        endpointEntry.invalidate();

        ASSERT_FALSE(endpointEntry.isValid());
        ASSERT_FALSE(endpointEntry.getEndpoint().init);
        ASSERT_EQ(endpointEntry.refCount_, 0U);
    }

    // Increment refCount and then invalidate
    {
        ASSERT_TRUE(endpointEntry.tryAllocate());
        ASSERT_TRUE(endpointEntry.getEndpoint().init);
        endpointEntry.incrementRefCount();
        ASSERT_EQ(endpointEntry.refCount_, 2U);

        endpointEntry.invalidate();

        ASSERT_FALSE(endpointEntry.isValid());
        ASSERT_TRUE(endpointEntry.getEndpoint().init);
        ASSERT_EQ(endpointEntry.refCount_, 1U);

        endpointEntry.decrementRefCount();

        ASSERT_FALSE(endpointEntry.isValid());
        ASSERT_FALSE(endpointEntry.getEndpoint().init);
        ASSERT_EQ(endpointEntry.refCount_, 0U);
    }
}

} // namespace protocol_ut
} // namespace test
