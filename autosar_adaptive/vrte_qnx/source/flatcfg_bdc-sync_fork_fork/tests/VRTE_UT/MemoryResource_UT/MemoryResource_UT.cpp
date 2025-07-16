/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include "flatcfg/memory_resource.h"

#include "tests/mocks/stub_abort.h"

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <cstddef>
#include <memory>
#include <type_traits>
#include <utility>

/// @brief Helper memory_resource derived class to test deallocate (since it has no return value)
class HelperMemoryResource : public memory::memory_resource
{
public:
    /// @brief Flag set when do_deallocate is called
    bool m_calledDoDeallocate = false;

    /// @brief Sets flag so we can check function was called
    void do_deallocate(void*, std::size_t, std::size_t) noexcept override { m_calledDoDeallocate = true; }
};

/// @brief Mocking class for memory_resource, with the help of HelperMemoryResource
class MockMemoryResource : public HelperMemoryResource
{
public:
    MOCK_METHOD(void*, do_allocate, (std::size_t, std::size_t), (noexcept, override));
    MOCK_METHOD(void, do_deallocate, (void*, std::size_t, std::size_t), (noexcept, override));
    MOCK_METHOD(bool, do_owns, (const void*), (const, noexcept, override));
    MOCK_METHOD(bool, do_is_equal, (const memory::memory_resource&), (const, noexcept, override));
};

/// @brief Test suite fixture
class MemoryResource_UT : public ::testing::Test
{
};

/// @brief Memory resource is not copyable
TEST_F(MemoryResource_UT, IsNonCopyable) { ASSERT_FALSE(std::is_copy_constructible<memory::memory_resource>::value); }

/// @brief Memory resource is not movable
TEST_F(MemoryResource_UT, IsNonMovable) { ASSERT_FALSE(std::is_move_constructible<memory::memory_resource>::value); }

/// @brief Memory resource is not assignable
TEST_F(MemoryResource_UT, IsNonAssignable)
{
    EXPECT_FALSE(std::is_copy_assignable<memory::memory_resource>::value);
    EXPECT_FALSE(std::is_move_assignable<memory::memory_resource>::value);
}

/// @brief Memory resource public API is noexcept
TEST_F(MemoryResource_UT, IsNoexcept)
{
    using mr_t = memory::memory_resource;

    // constructor - will fail because memory_resource is abstract and not constructible
    // EXPECT_TRUE(std::is_nothrow_default_constructible<mr_t>::value);

    // member functions
    EXPECT_TRUE(noexcept(std::declval<mr_t>().allocate(0U, 0U)));
    EXPECT_TRUE(noexcept(std::declval<mr_t>().deallocate(nullptr, 0U, 0U)));
    EXPECT_TRUE(noexcept(std::declval<const mr_t&>().is_equal(std::declval<const mr_t&>())));
    EXPECT_TRUE(noexcept(std::declval<const mr_t&>().owns(nullptr)));

    // operators
    EXPECT_TRUE(noexcept(std::declval<const mr_t&>() == std::declval<const mr_t&>()));
    EXPECT_TRUE(noexcept(std::declval<const mr_t&>() != std::declval<const mr_t&>()));
}

/// @brief allocate(...) wraps do_allocate(...)
TEST_F(MemoryResource_UT, AllocateWrapsDoAllocate)
{
    using namespace memory;
    using namespace testing;

    // use NiceMock so that we don't get warning about not using EXPECT_CALL
    NiceMock<MockMemoryResource> mrMock;
    memory_resource& mr = mrMock;
    int obj = 0;
    void* retVal = &obj;

    ON_CALL(mrMock, do_allocate(4, 4)).WillByDefault(Return(retVal));

    // cannot use EXPECT_CALL because we call parent class, not derived mock class
    ASSERT_EQ(mr.allocate(4, 4), retVal);
}

/// @brief deallocate(...) wraps do_deallocate(...)
TEST_F(MemoryResource_UT, DeallocateWrapsDoDeallocate)
{
    using namespace memory;
    using namespace testing;

    // use NiceMock so that we don't get warning about not using EXPECT_CALL
    NiceMock<MockMemoryResource> mrMock;
    memory_resource& mr = mrMock;

    // delegate to HelperMemoryResource::do_deallocate and check flag instead of checking return value
    auto delegateDoDeallocate = [&mrMock](void* p, std::size_t b, std::size_t a) mutable {
        mrMock.HelperMemoryResource::do_deallocate(p, b, a);
    };
    ON_CALL(mrMock, do_deallocate).WillByDefault(delegateDoDeallocate);

    // ensure flag is not set
    ASSERT_FALSE(mrMock.m_calledDoDeallocate);

    // call parent class; should set flag
    mr.deallocate(nullptr, 4, 4);

    // check flag
    ASSERT_TRUE(mrMock.m_calledDoDeallocate);
}

/// @brief is_equal(...) wraps do_is_equal(...)
TEST_F(MemoryResource_UT, IsEqualWrapsDoIsEqual)
{
    using namespace memory;
    using namespace testing;

    // use NiceMock so that we don't get warning about not using EXPECT_CALL
    NiceMock<MockMemoryResource> mrMock;
    memory_resource& mr = mrMock;
    bool retVal = false;

    ON_CALL(mrMock, do_is_equal(Ref(mrMock))).WillByDefault(Return(retVal));

    // cannot use EXPECT_CALL because we call parent class, not derived mock class
    ASSERT_EQ(mr.is_equal(mr), retVal);
}

/// @brief owns(...) wraps do_owns(...)
TEST_F(MemoryResource_UT, OwnsWrapsDoOwns)
{
    using namespace memory;
    using namespace testing;

    // use NiceMock so that we don't get warning about not using EXPECT_CALL
    NiceMock<MockMemoryResource> mrMock;
    memory_resource& mr = mrMock;
    bool retVal = true;

    ON_CALL(mrMock, do_owns(nullptr)).WillByDefault(Return(retVal));

    // cannot use EXPECT_CALL because we call parent class, not derived mock class
    ASSERT_EQ(mr.owns(nullptr), retVal);
}

/// @brief Equality operators wrap do_is_equal(...)
TEST_F(MemoryResource_UT, EqualityOperatorsWrapDoIsEqual)
{
    using namespace memory;
    using namespace testing;

    // use NiceMock so that we don't get warning about not using EXPECT_CALL
    NiceMock<MockMemoryResource> mrMock;
    memory_resource& mr = mrMock;
    bool retVal = false;

    ON_CALL(mrMock, do_is_equal(Ref(mrMock))).WillByDefault(Return(retVal));

    // cannot use EXPECT_CALL because we call parent class, not derived mock class
    EXPECT_EQ((mr == mr), retVal);
    EXPECT_NE((mr != mr), retVal);
}

/// @brief Generic main for tests, returns 0 if all tests run successfully
int main(int argc, char** argv)
{
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}
