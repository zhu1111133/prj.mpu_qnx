#define private public
#include "pipc/utils/MemPool.hpp"
#undef private
#include <functional>
#include <gtest/gtest.h>
#include <iostream>

#define TEST_DATA uint64_t

using namespace pipc;
using namespace utils;

/**
 * @brief Basic function test.
 */
class T_MemPool_UT : public testing::Test
{
public:
    T_MemPool_UT()
    {
    }

    utils::MemPool<32, 2> memPool;
};

/**
 * @test Basic test.
 */
TEST_F(T_MemPool_UT, BasicTest)
{
    // First two allocation shall work
    auto ptr = memPool.allocate();
    ASSERT_NE(ptr, nullptr);
    auto ptr2 = memPool.allocate();
    ASSERT_NE(ptr2, nullptr);
    // A third allocation shall fail
    auto ptr3 = memPool.allocate();
    ASSERT_EQ(ptr3, nullptr);

    // All addresses must be unique
    ASSERT_NE(ptr, ptr2);
    ASSERT_NE(ptr, ptr3);
    ASSERT_NE(ptr2, ptr3);

    // Deallocate and allocate again
    memPool.deallocate(ptr);
    memPool.deallocate(ptr2);
    ptr  = memPool.allocate();
    ptr2 = memPool.allocate();
    ASSERT_NE(ptr, nullptr);
    ASSERT_NE(ptr2, nullptr);
    ASSERT_NE(ptr, ptr2);
}

/**
 * @test Allocate via idx.
 */
TEST_F(T_MemPool_UT, allocate_idx)
{
    // First two allocation shall work
    uint16_t idx, idx2, idx3;
    auto ptr = memPool.allocate(idx);
    ASSERT_NE(ptr, nullptr);
    auto ptr2 = memPool.allocate(idx2);
    ASSERT_NE(ptr2, nullptr);
    // A third allocation shall fail
    auto ptr3 = memPool.allocate(idx3);
    ASSERT_EQ(ptr3, nullptr);

    // All addresses must be unique
    ASSERT_NE(ptr, ptr2);
    ASSERT_NE(ptr, ptr3);
    ASSERT_NE(ptr2, ptr3);

    // Deallocate and allocate again
    memPool.deallocate(idx);
    memPool.deallocate(idx2);
    ptr  = memPool.allocate();
    ptr2 = memPool.allocate();
    ASSERT_NE(ptr, nullptr);
    ASSERT_NE(ptr2, nullptr);
    ASSERT_NE(ptr, ptr2);
}
