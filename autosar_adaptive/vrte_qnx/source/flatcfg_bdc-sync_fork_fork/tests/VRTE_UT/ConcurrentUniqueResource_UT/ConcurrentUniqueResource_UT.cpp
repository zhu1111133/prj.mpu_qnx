/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include "flatcfg/memory_resource.h"

#include "tests/mocks/stub_abort.h"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <type_traits>
#include <utility>
#include <gtest/gtest.h>

/// @brief Test suite fixture
class ConcurrentUniqueResource_UT : public ::testing::Test
{
};

/// @brief Memory resource public API is noexcept
TEST_F(ConcurrentUniqueResource_UT, IsNoexcept)
{
    // use random number for Bytes template param since it shouldn't affect result
    // Align template param must be a power of 2
    using cur_t = memory::concurrent_unique_resource<37823, 1024>;

    // constructor
    EXPECT_TRUE(std::is_nothrow_default_constructible<cur_t>::value);

    // member function
    EXPECT_TRUE(noexcept(std::declval<const cur_t&>().in_use()));

    // other do_* member functions are protected, but are effectively tested in UTMemoryResource
}

/// @brief do_allocate(...) returns suitably sized and aligned internal pointer when passed valid size and align
TEST_F(ConcurrentUniqueResource_UT, DoAllocateReturnsSuitableInternalPointer)
{
    // normal resource
    memory::concurrent_unique_resource<130, 128> cr;
    memory::memory_resource& mr = cr;
    EXPECT_GE(sizeof(decltype(cr)), 130);

    // do_allocate
    void* ptr = mr.allocate(130, 128);

    // check return value
    ASSERT_NE(ptr, nullptr);
    EXPECT_EQ(reinterpret_cast<uintptr_t>(ptr) % 128U, 0U);
    EXPECT_TRUE(std::greater_equal<void> {}(ptr, &cr));  // don't use ASSERT_GE, we need std::greater_equal
    EXPECT_TRUE(std::less_equal<void> {}(ptr, &cr + 1)); // don't use ASSERT_LE, we need std::less_equal
}

/// @brief do_allocate(...) returns nullptr when passed too large size
TEST_F(ConcurrentUniqueResource_UT, DoAllocateBigSize)
{
    // normal resource
    memory::concurrent_unique_resource<8, 8> cr;
    memory::memory_resource& mr = cr;

    // do_allocate
    ASSERT_EQ(nullptr, mr.allocate(9, 8));
}

/// @brief do_allocate(...) returns nullptr when passed too large align
TEST_F(ConcurrentUniqueResource_UT, DoAllocateBigAlign)
{
    // normal resource
    memory::concurrent_unique_resource<8, 8> cr;
    memory::memory_resource& mr = cr;

    // do_allocate
    ASSERT_EQ(nullptr, mr.allocate(8, 16));
}

/// @brief do_allocate(...) returns nullptr when passed non-pow2 align
TEST_F(ConcurrentUniqueResource_UT, DoAllocateNonPow2Align)
{
    // normal resource
    memory::concurrent_unique_resource<4, 4> cr;
    memory::memory_resource& mr = cr;

    // do_allocate
    ASSERT_EQ(nullptr, mr.allocate(4, 3));
}

/// @brief do_allocate(...) returns nullptr if called directly after do_allocate
TEST_F(ConcurrentUniqueResource_UT, DoubleDoAllocate)
{
    // normal memory resource
    memory::concurrent_unique_resource<4, 4> cr;
    memory::memory_resource& mr = cr;

    // do_allocate
    ASSERT_NE(nullptr, mr.allocate(4, 4));
    ASSERT_EQ(nullptr, mr.allocate(4, 4));
}

/// @brief in_use(...) returns false after do_allocate(...) failure
TEST_F(ConcurrentUniqueResource_UT, DoAllocateInUse)
{
    // normal memory resource
    memory::concurrent_unique_resource<4, 4> cr;
    memory::memory_resource& mr = cr;

    // check
    ASSERT_EQ(nullptr, mr.allocate(5, 5));
    ASSERT_FALSE(cr.in_use());
}

/// @brief in_use(...) returns false before do_allocate(...), true after do_allocate(...), and false after
/// do_deallocate(...)
TEST_F(ConcurrentUniqueResource_UT, DoAllocateDeallocateAllocateInUse)
{
    // normal memory resource
    memory::concurrent_unique_resource<4, 4> cr;
    memory::memory_resource& mr = cr;

    // before any allocation
    ASSERT_FALSE(cr.in_use());

    // do_allocate
    void* ptr = mr.allocate(4, 4);
    ASSERT_NE(nullptr, ptr);
    ASSERT_TRUE(cr.in_use());

    // do_deallocate
    mr.deallocate(ptr, 4, 4);
    ASSERT_FALSE(cr.in_use());
}

/// @brief do_owns(...) returns true for pointer returned from do_allocate(...)
TEST_F(ConcurrentUniqueResource_UT, DoAllocateOwned)
{
    // normal memory resource
    memory::concurrent_unique_resource<4, 4> cr;
    memory::memory_resource& mr = cr;

    // check
    void* ptr = mr.allocate(4, 4);
    ASSERT_NE(nullptr, ptr);
    ASSERT_TRUE(mr.owns(ptr));
}

/// @brief do_owns(...) returns false for pointer returned from do_allocate(...) after do_deallocate(...) is called
TEST_F(ConcurrentUniqueResource_UT, DoAllocateDeallocateNotOwned)
{
    // normal memory resource
    memory::concurrent_unique_resource<4, 4> cr;
    memory::memory_resource& mr = cr;

    // do_allocate
    void* ptr = mr.allocate(4, 4);
    ASSERT_NE(nullptr, ptr);
    ASSERT_TRUE(mr.owns(ptr));

    // do_deallocate
    mr.deallocate(ptr, 4, 4);
    ASSERT_FALSE(mr.owns(ptr));
}

/// @brief do_owns(...) returns false for nullptr
TEST_F(ConcurrentUniqueResource_UT, NullptrNotOwned)
{
    // normal memory resource
    memory::concurrent_unique_resource<4, 4> cr;
    memory::memory_resource& mr = cr;

    // check
    ASSERT_FALSE(mr.owns(nullptr));
}

/// @brief do_is_equal(...) only returns true for same object
TEST_F(ConcurrentUniqueResource_UT, DoIsEqualChecksSameObject)
{
    // two normal memory resources
    memory::concurrent_unique_resource<4, 4> crA;
    memory::concurrent_unique_resource<4, 4> crB;
    memory::memory_resource& mrA = crA;
    memory::memory_resource& mrB = crB;

    // not equal to each other
    ASSERT_FALSE(mrA.is_equal(mrB));
    ASSERT_FALSE(mrB.is_equal(mrA));

    // equal to itself
    ASSERT_TRUE(mrA.is_equal(mrA));
    ASSERT_TRUE(mrB.is_equal(mrB));
}

/// @brief Death test suite fixture - GTest documentation recommends separate fixture for death tests with a name
///        matching *DeathTest
class ConcurrentUniqueResource_UT_DeathTest : public ::testing::Test
{
};

/// @brief do_deallocate(...) aborts if called twice on same pointer returned from do_allocate(...)
TEST_F(ConcurrentUniqueResource_UT_DeathTest, DoubleFree)
{
    // normal resource
    memory::concurrent_unique_resource<4, 4> cr;
    memory::memory_resource& mr = cr;

    // single free - ok
    void* ptr = mr.allocate(4, 4);
    ASSERT_NE(ptr, nullptr);
    mr.deallocate(ptr, 4, 4);

    // double free - abort
    ASSERT_EXIT({ mr.deallocate(ptr, 4, 4); }, ::testing::ExitedWithCode(STUB_ARA_CORE_ABORT_EXIT_CODE), ".*");
}

/// @brief do_deallocate(...) aborts if called on nullptr
TEST_F(ConcurrentUniqueResource_UT_DeathTest, DoDeallocateNullptr)
{
    // normal resource
    memory::concurrent_unique_resource<4, 4> cr;
    memory::memory_resource& mr = cr;

    // free nullptr - abort
    ASSERT_EXIT({ mr.deallocate(nullptr, 4, 4); }, ::testing::ExitedWithCode(STUB_ARA_CORE_ABORT_EXIT_CODE), ".*");
}

/// @brief do_deallocate(...) aborts if called on non-null pointer not returned from do_allocate(...)
TEST_F(ConcurrentUniqueResource_UT_DeathTest, DoDeallocateInvalidPtr)
{
    // normal resource
    memory::concurrent_unique_resource<4, 4> cr;
    memory::memory_resource& mr = cr;

    // free invalid pointer - abort
    ASSERT_EXIT({ mr.deallocate(&cr, 4, 4); }, ::testing::ExitedWithCode(STUB_ARA_CORE_ABORT_EXIT_CODE), ".*");
}

/// @brief do_deallocate(...) aborts if not passed size value passed to do_allocate(...)
TEST_F(ConcurrentUniqueResource_UT_DeathTest, DoDeallocateInvalidSize)
{
    // normal resource
    memory::concurrent_unique_resource<8, 8> cr;
    memory::memory_resource& mr = cr;

    // do_allocate
    void* ptr = mr.allocate(4, 4);
    ASSERT_NE(nullptr, ptr);

    // free invalid size
    ASSERT_EXIT({ mr.deallocate(ptr, 8, 4); }, ::testing::ExitedWithCode(STUB_ARA_CORE_ABORT_EXIT_CODE), ".*");
}

/// @brief do_deallocate(...) aborts if not passed align value passed to do_allocate(...)
TEST_F(ConcurrentUniqueResource_UT_DeathTest, DoDeallocateInvalidAlign)
{
    // normal resource
    memory::concurrent_unique_resource<8, 8> cr;
    memory::memory_resource& mr = cr;

    // do_allocate
    void* ptr = mr.allocate(4, 4);
    ASSERT_NE(nullptr, ptr);

    // free invalid align
    ASSERT_EXIT({ mr.deallocate(ptr, 4, 8); }, ::testing::ExitedWithCode(STUB_ARA_CORE_ABORT_EXIT_CODE), ".*");
}

/// @brief Generic main for tests, returns 0 if all tests run successfully
int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}