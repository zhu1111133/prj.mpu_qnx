/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Unit under Test
#define protected public
#include "pipc/utils/Registry.hpp"
#undef protected

// Other includes
#include <gtest/gtest.h>
#include <iostream>

using namespace ::testing;
using namespace pipc;

namespace test
{
namespace utils_ut
{
/**
 * @brief Test entry, which offers getKey and setKey methods.
 */
struct TestEntry
{
    size_t getKey()
    {
        return value;
    }

    void setKey(size_t val)
    {
        value = val;
    }
    size_t value;
};

/**
 * @brief Basic function test.
 */
class Registry_UT : public ::testing::Test
{
public:
    using TestRegistry = utils::Registry<size_t, TestEntry, 10>;

    Registry_UT()
    {
    }

    /** @brief Unit Under Test. */
    TestRegistry registry;
};

/**
 * @test Check that keys are treated as UUIDs for the registry.
 */
TEST_F(Registry_UT, UUIDs)
{
    bool created = false;

    // Getting "42" once shall return a new entry
    auto entry = registry.get(42, created);
    ASSERT_EQ(registry.size(), 1U);
    ASSERT_TRUE(created);
    ASSERT_NE(entry, nullptr);
    ASSERT_EQ(entry->value, 42);

    // Getting "42" a second time shall return the same entry
    auto entry2 = registry.get(42, created);
    ASSERT_EQ(registry.size(), 1U);
    ASSERT_FALSE(created);
    ASSERT_EQ(entry, entry2);

    // Getting "43" shall return a new entry
    auto entry3 = registry.get(43, created);
    ASSERT_EQ(entry3->value, 43);
    ASSERT_EQ(registry.size(), 2U);
    ASSERT_TRUE(created);
    ASSERT_NE(entry3, entry2);
}

/**
 * @test Check that overflows are handled correctly.
 */
TEST_F(Registry_UT, Overflow)
{
    bool created = false;

    // Fill up the registry
    for (size_t i = 0; i < registry.capacity(); i++)
    {
        static_cast<void>(registry.get(i, created));
        ASSERT_TRUE(created);
    }

    // Trying to add another entry shall fail
    auto entry = registry.get(registry.capacity(), created);
    ASSERT_FALSE(created);
    ASSERT_EQ(entry, nullptr);
}

/**
 * @test Check find functionality
 */
TEST_F(Registry_UT, FindElement)
{
    // Fill up the registry
    for (size_t i = 0; i < registry.capacity(); i++)
    {
        bool created = false;
        static_cast<void>(registry.get(i + 1, created));
        ASSERT_TRUE(created);
    }

    // First element
    TestEntry* entry = registry.find(1);
    ASSERT_TRUE(entry != nullptr);
    EXPECT_EQ(entry->value, 1);

    // Mid element
    entry = registry.find(6);
    ASSERT_TRUE(entry != nullptr);
    EXPECT_EQ(entry->value, 6);

    // Last element
    entry = registry.find(10);
    ASSERT_TRUE(entry != nullptr);
    EXPECT_EQ(entry->value, 10);

    // Inexistent element
    entry = registry.find(12);
    ASSERT_TRUE(entry == nullptr);
}

/**
 * @test Iterators.
 */
TEST_F(Registry_UT, Iterators)
{
    // Fill up the registry
    for (size_t i = 0; i < registry.capacity(); i++)
    {
        bool created = false;
        auto elem    = registry.get(i, created);
        ASSERT_TRUE(created);
        elem->value = i;
    }

    // Iterate as mutable values
    {
        size_t i = 0;
        for (auto& entry : registry)
        {
            ASSERT_EQ(entry.value, i);
            entry.value++;
            i++;
        }
    }

    // Iterate as const values
    {
        size_t i = 0;
        for (auto& entry : static_cast<const TestRegistry&>(registry))
        {
            ASSERT_EQ(entry.value, i + 1);
            i++;
        }
    }
}

/**
 * @test Call to get.
 */
TEST_F(Registry_UT, get)
{
    // Fill up the registry
    for (size_t i = 0; i < registry.capacity(); i++)
    {
        auto elem = registry.get(i);
        ASSERT_TRUE(elem);
    }

    // Adding another entry shall fail
    auto elem = registry.get(registry.capacity());
    ASSERT_FALSE(elem);
}

/**
 * @test Call to reset.
 */
TEST_F(Registry_UT, reset)
{
    // Fill up the registry
    for (size_t i = 0; i < registry.capacity(); i++)
    {
        auto elem = registry.get(i);
        ASSERT_TRUE(elem);
    }
    ASSERT_EQ(registry.size(), registry.capacity());

    // Reset everything
    registry.reset();
    ASSERT_EQ(registry.size(), 0U);
}

} // namespace utils_ut
} // namespace test
