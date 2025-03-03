#define private public
#include "pipc/utils/ObjectPool.hpp"
#undef private
#include "DataContainer.hpp"

#include <gtest/gtest.h>
#include <iostream>

using TEST_DATA = DataContainer<8, false>;

using namespace pipc;
using namespace utils;

/**
 * @brief Basic function test.
 */
class T_ObjectPool_UT : public testing::Test
{
public:
    T_ObjectPool_UT()
    {
    }

    utils::ObjectPool<TEST_DATA, 1> objectPool;
};

/**
 * @test Basic test.
 */
TEST_F(T_ObjectPool_UT, BasicTest)
{
    TEST_DATA* data;
    {
        // Check for correct allocation and object initialization
        auto ptr = objectPool.allocate(42);
        ASSERT_NE(ptr.get(), nullptr);
        ASSERT_EQ(ptr->payload[0], 42);
        data = ptr.get();

        // A second try to allocate shall fail
        auto ptr2 = objectPool.allocate(43);
        ASSERT_FALSE(ptr2);
    }
    // Confirm that deconstructor is called
    ASSERT_EQ(data->payload[0], 0);
}
