/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "tests/mocks/mock_exit.h"
#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#define private public
#include "ara/per/shared_handle.h"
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

class shared_handle_UT : public testing::Test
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

TEST_F(shared_handle_UT, DefaultConstructor)
{
    ara::per::SharedHandle<TestItem> handle;
    EXPECT_FALSE(handle);
}

///
/// @brief create shared handle
///

TEST_F(shared_handle_UT, CreateSharedHandle)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    EXPECT_NO_THROW(ara::per::SharedHandle<TestItem> handle(mock_item));
}

///
/// @brief check move constructor of shared handle
///

TEST_F(shared_handle_UT, MoveConstructorSharedHandle)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    ara::per::SharedHandle<TestItem> handle(mock_item);
    EXPECT_NO_THROW(auto handle2 = std::move(handle));
}

///
/// @brief check copy constructor of shared handle
///

TEST_F(shared_handle_UT, CopyConstructorSharedHandle)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    ara::per::SharedHandle<TestItem> handle(mock_item);
    ara::per::SharedHandle<TestItem> handle2(handle);
    EXPECT_EQ(handle.operator->(), handle2.operator->());
}

///
/// @brief check copy constructor of shared handle with bad item
///

TEST_F(shared_handle_UT, CopyConstructorSharedHandleBadShared)
{
    ara::per::SharedHandle<TestItem> handle(nullptr);
    delete handle.m_pointer;
    handle.m_pointer = nullptr;
    ara::per::SharedHandle<TestItem> handle2(handle);
    EXPECT_EQ(handle.operator->(), handle2.operator->());
}

///
/// @brief check move assignment of shared handle
///

TEST_F(shared_handle_UT, MoveAssignmentSharedHandle)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    ara::per::SharedHandle<TestItem> handle(mock_item);
    ara::per::SharedHandle<TestItem> handle2(nullptr);
    EXPECT_NO_THROW(handle2 = std::move(handle));
    EXPECT_EQ(nullptr, handle.operator->());
    EXPECT_EQ(mock_item, handle2.operator->());
}

///
/// @brief check move assignment of shared handle to itself
///

TEST_F(shared_handle_UT, MoveAssignmentSharedHandleToItself)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    ara::per::SharedHandle<TestItem> handle(mock_item);
    EXPECT_NO_THROW(handle = std::move(handle));
    EXPECT_EQ(mock_item, handle.operator->());
}

///
/// @brief check move assignment of shared handle with bad item
///

TEST_F(shared_handle_UT, MoveAssignmentSharedHandleBadShared)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    ara::per::SharedHandle<TestItem> handle(nullptr);
    delete handle.m_pointer;
    handle.m_pointer = nullptr;
    ara::per::SharedHandle<TestItem> handle3(nullptr);
    delete handle3.m_pointer;
    handle3.m_pointer = nullptr;
    ara::per::SharedHandle<TestItem> handle2(mock_item);
    EXPECT_NO_THROW(handle2 = std::move(handle));
    EXPECT_NO_THROW(handle = std::move(handle3));
    EXPECT_EQ(nullptr, handle.operator->());
    EXPECT_EQ(nullptr, handle2.operator->());
}

///
/// @brief check copy assignment of shared handle
///

TEST_F(shared_handle_UT, CopyAssignmentSharedHandle)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    ara::per::SharedHandle<TestItem> handle(mock_item);
    ara::per::SharedHandle<TestItem> handle2(nullptr);
    EXPECT_EQ(nullptr, handle2.operator->());
    EXPECT_NO_THROW(handle2 = handle);
    EXPECT_EQ(mock_item, handle.operator->());
    EXPECT_EQ(mock_item, handle2.operator->());
}

///
/// @brief check move assignment of shared handle to itself
///

TEST_F(shared_handle_UT, CopyAssignmentSharedHandleToItself)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    ara::per::SharedHandle<TestItem> handle(mock_item);
    EXPECT_EQ(mock_item, handle.operator->());
    EXPECT_NO_THROW(handle = handle);
    EXPECT_EQ(mock_item, handle.operator->());
}

///
/// @brief check copy assignment of shared handle with bad item
///

TEST_F(shared_handle_UT, CopyAssignmentSharedHandleBadShared)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    ara::per::SharedHandle<TestItem> handle(nullptr);
    delete handle.m_pointer;
    handle.m_pointer = nullptr;
    ara::per::SharedHandle<TestItem> handle2(mock_item);
    EXPECT_EQ(mock_item, handle2.operator->());
    EXPECT_NO_THROW(handle2 = handle);
    EXPECT_EQ(nullptr, handle.operator->());
    EXPECT_EQ(nullptr, handle2.operator->());
}

///
/// @brief check operator bool with valid pointer and nullptr
///

TEST_F(shared_handle_UT, OperatorBool)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    ara::per::SharedHandle<TestItem> handle(mock_item);
    ara::per::SharedHandle<TestItem> handle2(nullptr);
    EXPECT_TRUE(handle);
    EXPECT_FALSE(handle2);
}

///
/// @brief use reference of item
///

TEST_F(shared_handle_UT, Derefer)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    ara::per::SharedHandle<TestItem> handle(mock_item);
    ara::per::SharedHandle<TestItem> handle2(nullptr);
    // create bad shared pointer
    ara::per::SharedHandle<TestItem> handle3(nullptr);
    delete handle3.m_pointer;
    handle3.m_pointer = nullptr;
    EXPECT_EQ(mock_item, handle.operator->());
    EXPECT_EQ(nullptr, handle2.operator->());
    EXPECT_EQ(nullptr, handle3.operator->());
}

///
/// @brief use const reference item
///

TEST_F(shared_handle_UT, ConstDerefer)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    const ara::per::SharedHandle<TestItem> handle(mock_item);
    const ara::per::SharedHandle<TestItem> handle2(nullptr);
    // create bad shared pointer
    ara::per::SharedHandle<TestItem> handle_tmp(nullptr);
    delete handle_tmp.m_pointer;
    handle_tmp.m_pointer = nullptr;
    const ara::per::SharedHandle<TestItem>* handle3 = const_cast<const ara::per::SharedHandle<TestItem>*>(&handle_tmp);

    EXPECT_EQ(mock_item, handle.operator->());
    EXPECT_EQ(nullptr, handle2.operator->());
    EXPECT_EQ(nullptr, handle3->operator->());
}

///
/// @brief use item
///

TEST_F(shared_handle_UT, UseItem)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(2);
    ara::per::SharedHandle<TestItem> handle(mock_item);
    ara::per::SharedHandle<TestItem> handle2(nullptr);
    TestItem item = (*handle);
    EXPECT_CALL(*mockExitPtr, Exit);
    CATCH_EXIT((*handle2));
    EXPECT_EQ(item, *mock_item);
}

///
/// @brief use const item
///

TEST_F(shared_handle_UT, UseConstItem)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(2);
    const ara::per::SharedHandle<TestItem> handle(mock_item);
    const ara::per::SharedHandle<TestItem> handle2(nullptr);
    const TestItem item = (*handle);
    EXPECT_CALL(*mockExitPtr, Exit);
    CATCH_EXIT(*handle2);
    EXPECT_EQ(item, *mock_item);
}

///
/// @brief contruct handle and move it around
///

TEST_F(shared_handle_UT, MoveItemAround)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);

    ara::per::SharedHandle<TestItem> handle(mock_item);
    ara::per::SharedHandle<TestItem> handle2(nullptr);
    ara::per::SharedHandle<TestItem> handle3(nullptr);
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

#ifdef SHARED_HANDLE_SUPPORT_STD

///
/// @brief use std::shared_ptr for contructing handle and move it around
///

TEST_F(shared_handle_UT, MoveItemWithStdShared)
{
    auto mock_item = new TestItem();
    auto mock_shared_pointer = std::shared_ptr<TestItem>(mock_item);
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);

    ara::per::SharedHandle<TestItem> handle(mock_shared_pointer);
    ara::per::SharedHandle<TestItem> handle2(nullptr);
    ara::per::SharedHandle<TestItem> handle3(nullptr);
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
