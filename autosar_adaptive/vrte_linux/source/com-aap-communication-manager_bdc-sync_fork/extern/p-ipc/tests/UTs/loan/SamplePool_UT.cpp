/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#define private public
#include "pipc/loan/SamplePool.hpp"
#undef private
#include "DataContainer.hpp"

#include <gtest/gtest.h>
#include <iostream>

using TEST_DATA = DataContainer<8U, true>;

using namespace pipc;
using namespace loan;
using namespace ::testing;

namespace test
{
namespace loan_ut
{
/**
 * @brief Basic function test.
 */
class T_SamplePool_UT : public ::testing::Test
{
public:
    T_SamplePool_UT()
    {
        pool.create(0600);
    }

    /** @brief Unit under Test. */
    SamplePool<TEST_DATA, 2U> pool{"my_sample_pool"};
};

/**
 * @test Some basic function tests.
 */
TEST_F(T_SamplePool_UT, BasicTest)
{
    // The free list should be full at the beginning
    ASSERT_TRUE(pool.freeList_.full());
    {
        // Allocate two samples and make sure they are distinct
        auto samplePtr = pool.allocate();
        ASSERT_TRUE(samplePtr);
        auto samplePtr2 = pool.allocate();
        ASSERT_TRUE(samplePtr2);
        ASSERT_NE(samplePtr.getSampleId(), samplePtr2.getSampleId());
        ASSERT_NE(samplePtr.get(), samplePtr2.get());
        // Make sure the sample IDs match the underlying mempool indices
        samplePtr->payload[0] = 42;
        ASSERT_EQ(*reinterpret_cast<uint64_t*>(reinterpret_cast<size_t>(pool.sampleStorage_.get())
                                               + samplePtr.getSampleId() * pool.stride_),
                  42);
        // The free list should be empty now
        ASSERT_TRUE(pool.freeList_.empty());
        // A third allocation must fail
        auto samplePtr3 = pool.allocate();
        ASSERT_FALSE(samplePtr3);
    }
    // Destroying the sample pointers shall free the slots again
    {
        auto samplePtr = pool.allocate();
        ASSERT_TRUE(samplePtr);
        auto samplePtr2 = pool.allocate();
        ASSERT_TRUE(samplePtr2);
    }
}

/**
 * @test Test the default constructor , init and capacity functions.
 */
TEST_F(T_SamplePool_UT, DefaultConstructor_init_capacity)
{
    // Default constructor
    SamplePool<TEST_DATA, 2U> samplePool;

    // Test init function on the intance created above
    const utils::StringView path("my_topic__my_samples");
    samplePool.init(path);
    ASSERT_EQ(samplePool.sampleStorage_.name_, "/" + path);
    ASSERT_EQ(samplePool.stride_, sizeof(TEST_DATA));

    // Capacity shall be 16 for 2 TEST_DATA of size 8
    ASSERT_EQ(samplePool.capacity(), 16);
}

/**
 * @test Calling open.
 */
TEST_F(T_SamplePool_UT, TestOpen)
{
    SamplePool<TEST_DATA, 2U> samplePool{"my_sample_pool"};
    ASSERT_TRUE(samplePool.freeList_.empty());
    samplePool.open();
    ASSERT_TRUE(samplePool.freeList_.full());
}

/**
 * @test Test stride too small is overwritten with valid stride.
 */
TEST_F(T_SamplePool_UT, TestStrideTooSmall)
{
    size_t strideTooSmall = 2;
    SamplePool<size_t, 2U> samplePool{"my_sample_pool", strideTooSmall};
    ASSERT_EQ(samplePool.stride_, sizeof(size_t));
}

} // namespace loan_ut
} // namespace test
