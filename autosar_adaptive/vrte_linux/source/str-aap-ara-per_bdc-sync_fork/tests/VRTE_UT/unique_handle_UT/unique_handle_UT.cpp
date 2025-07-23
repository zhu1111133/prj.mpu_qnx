/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "tests/mocks/mock_exit.h"
#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#define private public
#include "ara/per/unique_handle.h"
#undef private
#include "tests/mocks/unmock_exit.h"

using ::testing::_;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

///
/// @brief mock for tests to recognize destructor of "TestItem"
///

class MockItem
{
public:
    MOCK_CONST_METHOD0(destruct, void());
};

/// @brief mock pointer

MockItem* mockItemPtr = nullptr;

///
/// @brief test item class for tests
///

class TestItem
{
public:
    TestItem()
    {
        m_value = rand();
    }

    bool
    operator==(const TestItem& mi) const
    {
        return m_value == mi.m_value;
    }

    TestItem(const TestItem& mi)
    {
        m_value = mi.m_value;
    }

    ~TestItem()
    {
        destruct();
    }

    void
    destruct()
    {
        mockItemPtr->destruct();
    }

    int m_value;
};

///
/// @brief google test class
///

class unique_handle_UT : public testing::Test
{
public:
    static void
    SetUpTestCase()
    {
        mockItemPtr = new MockItem();
        mockExitPtr = new MockExit();
    }

    static void
    TearDownTestCase()
    {
        delete mockItemPtr;
        delete mockExitPtr;
    }

    void
    SetUp() override
    { }

    void
    TearDown() override
    {
        Mock::VerifyAndClearExpectations(mockItemPtr);
        Mock::VerifyAndClearExpectations(mockExitPtr);
    }
};

///
/// @brief default constructor
///

TEST_F(unique_handle_UT, DefaultConstructor)
{
    ara::per::UniqueHandle<TestItem> handle;
    EXPECT_FALSE(handle);
}

///
/// @brief create unique handle
///

TEST_F(unique_handle_UT, CreateUniqueHandle)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    EXPECT_NO_THROW(ara::per::UniqueHandle<TestItem> handle(mock_item));
}

///
/// @brief check move constructor of unique handle
///

TEST_F(unique_handle_UT, MoveConstructorUniqueHandle)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    ara::per::UniqueHandle<TestItem> handle(mock_item);
    EXPECT_NO_THROW(auto handle2 = std::move(handle));
}

///
/// @brief check moving around unique handle
///

TEST_F(unique_handle_UT, MoveAssignmentUniqueHandle)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    ara::per::UniqueHandle<TestItem> handle(mock_item);
    ara::per::UniqueHandle<TestItem> handle2(nullptr);
    EXPECT_NO_THROW(handle2 = std::move(handle));
}

///
/// @brief check operator bool with valid pointer and nullptr
///

TEST_F(unique_handle_UT, OperatorBool)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    ara::per::UniqueHandle<TestItem> handle(mock_item);
    ara::per::UniqueHandle<TestItem> handle2(nullptr);
    EXPECT_TRUE(handle);
    EXPECT_FALSE(handle2);
}

///
/// @brief use reference of item
///

TEST_F(unique_handle_UT, Derefer)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    ara::per::UniqueHandle<TestItem> handle(mock_item);
    ara::per::UniqueHandle<TestItem> handle2(nullptr);
    EXPECT_EQ(mock_item, handle.operator->());
    EXPECT_EQ(nullptr, handle2.operator->());
}

///
/// @brief use const reference item
///

TEST_F(unique_handle_UT, ConstDerefer)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    const ara::per::UniqueHandle<TestItem> handle(mock_item);
    const ara::per::UniqueHandle<TestItem> handle2(nullptr);
    EXPECT_EQ(mock_item, handle.operator->());
    EXPECT_EQ(nullptr, handle2.operator->());
}

///
/// @brief use item
///

TEST_F(unique_handle_UT, UseItem)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(2);
    ara::per::UniqueHandle<TestItem> handle(mock_item);
    ara::per::UniqueHandle<TestItem> handle2(nullptr);
    TestItem item = (*handle);
    EXPECT_CALL(*mockExitPtr, Exit);
    CATCH_EXIT((*handle2));
    EXPECT_EQ(item, *mock_item);
}

///
/// @brief use const item
///

TEST_F(unique_handle_UT, UseConstItem)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(2);
    const ara::per::UniqueHandle<TestItem> handle(mock_item);
    const ara::per::UniqueHandle<TestItem> handle2(nullptr);
    const TestItem item = (*handle);
    EXPECT_CALL(*mockExitPtr, Exit);
    CATCH_EXIT(*handle2);
    EXPECT_EQ(item, *mock_item);
}

///
/// @brief contruct handle and move it around
///

TEST_F(unique_handle_UT, MoveItemAround)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);

    ara::per::UniqueHandle<TestItem> handle(mock_item);
    ara::per::UniqueHandle<TestItem> handle2(nullptr);
    ara::per::UniqueHandle<TestItem> handle3(nullptr);
    EXPECT_TRUE(handle);
    EXPECT_FALSE(handle2);
    EXPECT_FALSE(handle3);
    EXPECT_EQ(mock_item, handle.operator->());
    EXPECT_EQ(nullptr, handle2.operator->());
    EXPECT_EQ(nullptr, handle3.operator->());

    handle2 = std::move(handle);
    EXPECT_FALSE(handle);
    EXPECT_TRUE(handle2);
    EXPECT_FALSE(handle3);
    EXPECT_EQ(nullptr, handle.operator->());
    EXPECT_EQ(mock_item, handle2.operator->());
    EXPECT_EQ(nullptr, handle3.operator->());

    handle3 = std::move(handle2);
    EXPECT_FALSE(handle);
    EXPECT_FALSE(handle2);
    EXPECT_TRUE(handle3);
    EXPECT_EQ(nullptr, handle.operator->());
    EXPECT_EQ(nullptr, handle2.operator->());
    EXPECT_EQ(mock_item, handle3.operator->());
}

#ifdef UNIQUE_HANDLE_SUPPORT_STD

///
/// @brief use std::unique_ptr for contructing handle and move it around
///

TEST_F(unique_handle_UT, MoveItemAroundWithStdUnique)
{
    auto mock_item = new TestItem();
    auto mock_unique_pointer = std::unique_ptr<TestItem>(mock_item);
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);

    ara::per::UniqueHandle<TestItem> handle(std::move(mock_unique_pointer));
    ara::per::UniqueHandle<TestItem> handle2(nullptr);
    ara::per::UniqueHandle<TestItem> handle3(nullptr);
    EXPECT_TRUE(handle);
    EXPECT_FALSE(handle2);
    EXPECT_FALSE(handle3);
    EXPECT_EQ(mock_item, handle.operator->());
    EXPECT_EQ(nullptr, handle2.operator->());
    EXPECT_EQ(nullptr, handle3.operator->());

    handle2 = std::move(handle);
    EXPECT_FALSE(handle);
    EXPECT_TRUE(handle2);
    EXPECT_FALSE(handle3);
    EXPECT_EQ(nullptr, handle.operator->());
    EXPECT_EQ(mock_item, handle2.operator->());
    EXPECT_EQ(nullptr, handle3.operator->());

    handle3 = std::move(handle2);
    EXPECT_FALSE(handle);
    EXPECT_FALSE(handle2);
    EXPECT_TRUE(handle3);
    EXPECT_EQ(nullptr, handle.operator->());
    EXPECT_EQ(nullptr, handle2.operator->());
    EXPECT_EQ(mock_item, handle3.operator->());
}

#endif

///
/// @brief generic main for tests
///
/// @param[in] argc number of arguments
/// @param[in] argv argument list
/// @return 0 if all tests run successfully
///

int
main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
