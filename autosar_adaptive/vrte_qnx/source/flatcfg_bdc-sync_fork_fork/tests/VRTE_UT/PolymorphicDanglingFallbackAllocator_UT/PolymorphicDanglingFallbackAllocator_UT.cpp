/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include "flatcfg/memory_resource.h"

#include "tests/mocks/stub_abort.h"

#include <gtest/gtest.h>

/// @brief Test suite fixture
class PolymorphicDanglingFallbackAllocator_UT : public ::testing::Test
{
};

/// @brief polymorphic_dangling_fallback_allocator is constructed without fallback
TEST_F(PolymorphicDanglingFallbackAllocator_UT, AllocateNullptr)
{
    memory::polymorphic_dangling_fallback_allocator<uint64_t> testObject(nullptr);

    // allocate
    ASSERT_NE(testObject.allocate(1), nullptr);
}

/// @brief allocate(...) returns nullptr when passed too large size
TEST_F(PolymorphicDanglingFallbackAllocator_UT, AllocateArraySizeOverflows)
{
    memory::concurrent_unique_resource<8, 8> cr;
    memory::memory_resource& mr = cr;
    memory::polymorphic_dangling_fallback_allocator<uint64_t> testObject(&mr);

    // allocate
    ASSERT_EQ(testObject.allocate(18446744073709551615ULL), nullptr);
}

/// @brief deallocate(...) succeeds when passing ptr == nullptr
TEST_F(PolymorphicDanglingFallbackAllocator_UT, DeallocateWithNullptr)
{
    memory::concurrent_unique_resource<8, 8> cr;
    memory::memory_resource& mr = cr;
    memory::polymorphic_dangling_fallback_allocator<uint64_t> testObject(&mr);

    // allocate
    void* ptr = testObject.allocate(8);
    ASSERT_NE(ptr, nullptr);

    // deallocate - return value is void so nothing to check, but test is needed for 100% CTC++ coverage
    testObject.deallocate(nullptr, 8);
}

/// @brief polymorphic_dangling_fallback_allocator equality comparison operator usage
TEST_F(PolymorphicDanglingFallbackAllocator_UT, EqualityComparison)
{
    memory::polymorphic_dangling_fallback_allocator<uint64_t> testObject1(nullptr);
    memory::polymorphic_dangling_fallback_allocator<uint64_t> testObject2(nullptr);

    // equality comparison
    ASSERT_EQ(testObject1, testObject2);
}

/// @brief polymorphic_dangling_fallback_allocator inequality comparison operator usage
TEST_F(PolymorphicDanglingFallbackAllocator_UT, InequalityComparison)
{
    memory::polymorphic_dangling_fallback_allocator<uint64_t> testObject1(nullptr);
    memory::concurrent_unique_resource<8, 8> cr;
    memory::memory_resource& mr = cr;
    memory::polymorphic_dangling_fallback_allocator<uint64_t> testObject2(&mr);

    // equality comparison
    ASSERT_TRUE(testObject1 != testObject2);
}

/// @brief Death test suite fixture - GTest documentation recommends separate fixture for death tests with a name
///        matching *DeathTest
class PolymorphicDanglingFallbackAllocator_UT_DeathTest : public ::testing::Test
{
};

/// @brief deallocate(...) aborts if array size overflows
TEST_F(PolymorphicDanglingFallbackAllocator_UT_DeathTest, DeallocateArraySizeOverflows)
{
    memory::concurrent_unique_resource<8, 8> cr;
    memory::memory_resource& mr = cr;
    memory::polymorphic_dangling_fallback_allocator<uint64_t> testObject(&mr);

    // allocate
    void* ptr = testObject.allocate(8);
    ASSERT_NE(ptr, nullptr);

    // deallocate - aborts
    ASSERT_EXIT({ testObject.deallocate(ptr, 18446744073709551615ULL); },
                ::testing::ExitedWithCode(STUB_ARA_CORE_ABORT_EXIT_CODE),
                ".*");
}

/// @brief Generic main for tests, returns 0 if all tests run successfully
int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}