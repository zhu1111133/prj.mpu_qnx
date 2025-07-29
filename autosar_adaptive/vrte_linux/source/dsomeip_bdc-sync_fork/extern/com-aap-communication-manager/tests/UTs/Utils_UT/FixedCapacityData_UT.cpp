/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Unit Under Test
#define private public
#include "utils/FixedCapacityData.hpp"
#undef private

#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace com::utils;
using namespace ::testing;

namespace com
{
namespace utils
{
namespace testing
{
/**
 * @test Check the default constructor
 */
TEST(FixedCapacityData_UT, DefaultConstructor)
{
    // create a FixedCapacityData with capacity 16 and default alignment
    FixedCapacityData<16U> data;
    EXPECT_EQ(data.size_, 0U);
    EXPECT_EQ(alignof(data.storage_), alignof(data.size_));
}

/**
 * @test Check the constructor with given size
 */
TEST(FixedCapacityData_UT, ConstructorWithSize)
{
    // create a FixedCapacityData with capacity 32 and alignment 16
    FixedCapacityData<32U, 16U> data(16U);
    EXPECT_EQ(data.size_, 16U);
    EXPECT_EQ(alignof(data.storage_), 16U);

    // Test size()
    EXPECT_EQ(data.size(), data.size_);
}

/**
 * @test Check daca acces functions
 */
TEST(FixedCapacityData_UT, CheckData)
{
    FixedCapacityData<16U> data(10U);
    uint8_t* start_address = data.data();
    for (size_t i = 0U; i < data.size(); i++)
    {
        start_address[i] = static_cast<uint8_t>(i);
    }

    const uint8_t* start_address_const = data.data();
    for (size_t i = 0U; i < data.size(); i++)
    {
        EXPECT_EQ(start_address_const[i], i);
    }
}

} // namespace testing
} // namespace utils
} // namespace com
