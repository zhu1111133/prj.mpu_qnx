/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <ara/per/unique_handle.h>

#include "tests/common/handle_factory.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdlib>

using ::testing::_;
using ::testing::Invoke;
using ::testing::Return;

using namespace ara::per;

class MockItem
{
public:
    MockItem()
    {
        m_value = std::rand();
    }

    bool
    operator==(const MockItem& mi) const
    {
        return m_value == mi.m_value;
    }

    MockItem(const MockItem& mi)
    {
        m_value = mi.m_value;
    }

    ~MockItem()
    {
        destruct();
    }

    MOCK_CONST_METHOD0(destruct, void());
    int m_value;
};

class BtUniqueHandle : public testing::Test
{ };

/// @brief UniqueHandle constructed
TEST_F(BtUniqueHandle, S1_Constructed)
{
    // Construct a UniqueHandle from a mock item
    auto mockItem = new MockItem();
    EXPECT_CALL(*mockItem, destruct()).Times(1);
    UniqueHandle<MockItem> handle = HandleFactory::CreateUniqueHandle(std::unique_ptr<MockItem>(mockItem));
}

/// @brief UniqueHandle move constructed
TEST_F(BtUniqueHandle, S2_MoveConstructed)
{
    // Construct a UniqueHandle from a mock item
    auto mockItem = new MockItem();
    EXPECT_CALL(*mockItem, destruct()).Times(1);
    UniqueHandle<MockItem> handle = HandleFactory::CreateUniqueHandle(std::unique_ptr<MockItem>(mockItem));
    ASSERT_TRUE(handle);

    // Construct a UniqueHandle by move-assigning from the previously created one
    UniqueHandle<MockItem> newHandle(std::move(handle));
    EXPECT_FALSE(handle);
    EXPECT_TRUE(newHandle);
    EXPECT_EQ(mockItem, newHandle.operator->());
}

/// @brief UniqueHandle copy constructed
TEST_F(BtUniqueHandle, S3_CopyConstructed)
{
    // Check that UniqueHandle can not be copy constructed
    EXPECT_FALSE(std::is_copy_constructible<UniqueHandle<MockItem>>());
}

/// @brief UniqueHandle move assigned
TEST_F(BtUniqueHandle, S4_MoveAssigned)
{
    // Construct a UniqueHandle from a mock item
    auto mockItem = new MockItem();
    EXPECT_CALL(*mockItem, destruct()).Times(1);
    UniqueHandle<MockItem> handle = HandleFactory::CreateUniqueHandle(std::unique_ptr<MockItem>(mockItem));
    ASSERT_TRUE(handle);

    // Construct a UniqueHandle<MockItem> from a nullptr
    UniqueHandle<MockItem> newHandle(nullptr);

    // Move-assign the old UniqueHandle into the new UniqueHandle
    newHandle = std::move(handle);
    EXPECT_FALSE(handle);
    EXPECT_TRUE(newHandle);
    EXPECT_EQ(mockItem, newHandle.operator->());
}

/// @brief UniqueHandle copy assigned
TEST_F(BtUniqueHandle, S5_CopyAssigned)
{
    // Check that UniqueHandle can not be copy assigned
    EXPECT_FALSE(std::is_copy_assignable<UniqueHandle<MockItem>>());
}

/// @brief UniqueHandle checked for validity
TEST_F(BtUniqueHandle, S6_CheckedForValidity)
{
    // Construct a UniqueHandle from a mock item
    auto mockItem = new MockItem();
    EXPECT_CALL(*mockItem, destruct()).Times(1);
    UniqueHandle<MockItem> validHandle = HandleFactory::CreateUniqueHandle(std::unique_ptr<MockItem>(mockItem));
    ;

    // Construct a UniqueHandle<MockItem> from a nullptr
    UniqueHandle<MockItem> invalidHandle(nullptr);

    // Check the validity of the constructed UniqueHandles
    EXPECT_TRUE(validHandle);
    EXPECT_FALSE(invalidHandle);
}

/// @brief UniqueHandle accessed by pointer
TEST_F(BtUniqueHandle, S7_AccessedByPointer)
{
    // Construct a non-const UniqueHandle from a mock item
    auto mockItem = new MockItem();
    EXPECT_CALL(*mockItem, destruct()).Times(1);
    UniqueHandle<MockItem> handle = HandleFactory::CreateUniqueHandle(std::unique_ptr<MockItem>(mockItem));

    // Call derefencing operator ->
    EXPECT_EQ(mockItem, handle.operator->());
}

/// @brief UniqueHandle accessed by const pointer
TEST_F(BtUniqueHandle, S8_AccessedByConstPointer)
{
    // Construct a const UniqueHandle from a mock item
    auto mockItem = new MockItem();
    EXPECT_CALL(*mockItem, destruct()).Times(1);
    const UniqueHandle<MockItem> handle = HandleFactory::CreateUniqueHandle(std::unique_ptr<MockItem>(mockItem));

    // Call derefencing operator ->
    EXPECT_EQ(mockItem, handle.operator->());
}

/// @brief UniqueHandle accessed by reference
TEST_F(BtUniqueHandle, S9_AccessedByReference)
{
    // Construct a non-const UniqueHandle from a mock item
    auto mockItem = new MockItem();
    EXPECT_CALL(*mockItem, destruct()).Times(1);
    UniqueHandle<MockItem> handle = HandleFactory::CreateUniqueHandle(std::unique_ptr<MockItem>(mockItem));

    // Construct a non-const mock item object from a reference to the UniqueHandle
    MockItem newMockItem = (*handle);
    EXPECT_EQ(newMockItem, *mockItem);
    EXPECT_CALL(newMockItem, destruct()).Times(1);
}

/// @brief UniqueHandle accessed by const reference
TEST_F(BtUniqueHandle, S10_AccessedByConstReference)
{
    // Construct a const UniqueHandle from a mock item
    auto mockItem = new MockItem();
    EXPECT_CALL(*mockItem, destruct()).Times(1);
    const UniqueHandle<MockItem> handle = HandleFactory::CreateUniqueHandle(std::unique_ptr<MockItem>(mockItem));

    // Construct a const mock item object from a reference to the UniqueHandle
    const MockItem newMockItem = (*handle);
    EXPECT_EQ(newMockItem, *mockItem);
    EXPECT_CALL(newMockItem, destruct()).Times(1);
}

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
