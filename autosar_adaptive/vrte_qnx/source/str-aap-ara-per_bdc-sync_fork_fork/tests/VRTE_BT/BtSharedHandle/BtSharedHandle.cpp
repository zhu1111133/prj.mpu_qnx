/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <ara/per/shared_handle.h>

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

class BtSharedHandle : public testing::Test
{ };

/// @brief SharedHandle constructed
TEST_F(BtSharedHandle, S1_Constructed)
{
    // Construct a SharedHandle from a mock item
    auto mockItem = new MockItem();
    EXPECT_CALL(*mockItem, destruct()).Times(1);
    SharedHandle<MockItem> handle = HandleFactory::CreateSharedHandle(std::shared_ptr<MockItem>(mockItem));
}

/// @brief SharedHandle move constructed
TEST_F(BtSharedHandle, S2_MoveConstructed)
{
    // Construct a SharedHandle from a mock item
    auto mockItem = new MockItem();
    EXPECT_CALL(*mockItem, destruct()).Times(1);
    SharedHandle<MockItem> handle = HandleFactory::CreateSharedHandle(std::shared_ptr<MockItem>(mockItem));

    // Construct a SharedHandle by move-assigning from the previously created one
    SharedHandle<MockItem> newHandle(std::move(handle));
    EXPECT_EQ(mockItem, newHandle.operator->());
    EXPECT_TRUE(newHandle);
    EXPECT_FALSE(handle);
}

/// @brief SharedHandle copy constructed
TEST_F(BtSharedHandle, S3_CopyConstructed)
{
    // Construct a SharedHandle from a mock item
    auto mockItem = new MockItem();
    EXPECT_CALL(*mockItem, destruct()).Times(1);
    SharedHandle<MockItem> handle = HandleFactory::CreateSharedHandle(std::shared_ptr<MockItem>(mockItem));

    // Copy-construct the old SharedHandle into the new SharedHandle
    SharedHandle<MockItem> newHandle(handle);
    EXPECT_EQ(handle.operator->(), newHandle.operator->());
}

/// @brief SharedHandle move assigned
TEST_F(BtSharedHandle, S4_MoveAssigned)
{
    // Construct a SharedHandle from a mock item
    auto mockItem = new MockItem();
    EXPECT_CALL(*mockItem, destruct()).Times(1);
    SharedHandle<MockItem> handle = HandleFactory::CreateSharedHandle(std::shared_ptr<MockItem>(mockItem));

    // Construct a SharedHandle<MockItem> from a nullptr
    SharedHandle<MockItem> newHandle(nullptr);

    // Move-assign the old SharedHandle into the new SharedHandle
    EXPECT_NO_THROW(newHandle = std::move(handle));
    EXPECT_FALSE(handle);
    EXPECT_EQ(mockItem, newHandle.operator->());
}

/// @brief SharedHandle copy assigned
TEST_F(BtSharedHandle, S5_CopyAssigned)
{
    // Construct a SharedHandle from a mock item
    auto mockItem = new MockItem();
    EXPECT_CALL(*mockItem, destruct()).Times(1);
    SharedHandle<MockItem> handle = HandleFactory::CreateSharedHandle(std::shared_ptr<MockItem>(mockItem));

    // Construct a SharedHandle<MockItem> from a nullptr
    SharedHandle<MockItem> newHandle(nullptr);
    EXPECT_FALSE(newHandle);

    // Copy-assign the old SharedHandle into the new SharedHandle
    newHandle = handle;
    EXPECT_EQ(mockItem, handle.operator->());
    EXPECT_EQ(mockItem, newHandle.operator->());
}

/// @brief SharedHandle checked for validity
TEST_F(BtSharedHandle, S6_CheckedForValidity)
{
    // Construct a SharedHandle from a mock item
    auto mockItem = new MockItem();
    EXPECT_CALL(*mockItem, destruct()).Times(1);
    SharedHandle<MockItem> validHandle = HandleFactory::CreateSharedHandle(std::shared_ptr<MockItem>(mockItem));

    // Construct an invalid SharedHandle<MockItem> from a nullptr
    SharedHandle<MockItem> invalidHandle(nullptr);

    // Check the validity of the constructed SharedHandles
    EXPECT_TRUE(validHandle);
    EXPECT_FALSE(invalidHandle);
}

/// @brief SharedHandle accessed by pointer
TEST_F(BtSharedHandle, S7_AccessedByPointer)
{
    // Construct a non-const SharedHandle from a mock item
    auto mockItem = new MockItem();
    EXPECT_CALL(*mockItem, destruct()).Times(1);
    SharedHandle<MockItem> handle = HandleFactory::CreateSharedHandle(std::shared_ptr<MockItem>(mockItem));

    // Call derefencing operator ->
    EXPECT_EQ(mockItem, handle.operator->());
}

/// @brief SharedHandle accessed by const pointer
TEST_F(BtSharedHandle, S8_AccessedByConstPointer)
{
    // Construct a const SharedHandle from a mock item
    auto mockItem = new MockItem();
    EXPECT_CALL(*mockItem, destruct()).Times(1);
    const SharedHandle<MockItem> handle = HandleFactory::CreateSharedHandle(std::shared_ptr<MockItem>(mockItem));

    // Call derefencing operator ->
    EXPECT_EQ(mockItem, handle.operator->());
}

/// @brief SharedHandle accessed by reference
TEST_F(BtSharedHandle, S9_AccessedByReference)
{
    // Construct a non-const SharedHandle from a mock item
    auto mockItem = new MockItem();
    EXPECT_CALL(*mockItem, destruct()).Times(1);
    SharedHandle<MockItem> handle = HandleFactory::CreateSharedHandle(std::shared_ptr<MockItem>(mockItem));

    // Construct a non-const mock item object from a reference to the SharedHandle
    MockItem newMockItem = (*handle);
    EXPECT_EQ(newMockItem, *mockItem);
    EXPECT_CALL(newMockItem, destruct()).Times(1);
}

/// @brief SharedHandle accessed by const reference
TEST_F(BtSharedHandle, S10_AccessedByConstReference)
{
    // Construct a const SharedHandle from a mock item
    auto mockItem = new MockItem();
    EXPECT_CALL(*mockItem, destruct()).Times(1);
    const SharedHandle<MockItem> handle = HandleFactory::CreateSharedHandle(std::shared_ptr<MockItem>(mockItem));

    // Construct a const mock item object from a reference to the SharedHandle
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
