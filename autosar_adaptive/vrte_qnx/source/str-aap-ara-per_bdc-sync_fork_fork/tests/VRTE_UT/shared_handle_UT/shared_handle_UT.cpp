/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <ara/core/abort.h>

#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace ara
{
namespace core
{
void
stub_abort(const char* text) noexcept
{
    // do nothing
    return;
};
}  // namespace core
}  // namespace ara

#define private public
#define Abort stub_abort
#include "ara/per/shared_handle.h"
#undef private

/// @warning include this after shared_handle because it also includes shared_handle
#include "ara/per/handle_factory.h"

#include <stdlib.h>

using ::testing::_;
using ::testing::Invoke;
using ::testing::KilledBySignal;
using ::testing::Mock;
using ::testing::Return;

using namespace ara::per;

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

namespace shar_hand_ut
{

/// @brief Unit Tests of the Shared Handle class implementation
///
/// @page SharHandUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SharHand_UT
///      :id: TS_UT_TS_CT_SHARHAND
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  Shared Handle Framework implementation together with its Functions are
///  tested.
///
/// @endverbatim
/// @}

class shared_handle_UT : public testing::Test
{
public:
    static void
    SetUpTestSuite()
    {
        mockItemPtr = new MockItem();
    }

    static void
    TearDownTestSuite()
    {
        delete mockItemPtr;
    }

    void
    TearDown() override
    {
        Mock::VerifyAndClearExpectations(mockItemPtr);
    }
};

/// @brief default constructor
TEST_F(shared_handle_UT, DefaultConstructor)
{
    ara::per::SharedHandle<TestItem> handle;
    EXPECT_FALSE(handle);
}

/// @brief create shared handle
TEST_F(shared_handle_UT, CreateSharedHandle)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    SharedHandle<TestItem> handle = HandleFactory::CreateSharedHandle(std::shared_ptr<TestItem>(mock_item));
}

/// @brief check move constructor of shared handle
TEST_F(shared_handle_UT, MoveConstructorSharedHandle)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    SharedHandle<TestItem> handle = HandleFactory::CreateSharedHandle(std::shared_ptr<TestItem>(mock_item));
    EXPECT_NO_THROW(auto handle2 = std::move(handle));
}

/// @brief check copy constructor of shared handle
TEST_F(shared_handle_UT, CopyConstructorSharedHandle)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    SharedHandle<TestItem> handle = HandleFactory::CreateSharedHandle(std::shared_ptr<TestItem>(mock_item));
    SharedHandle<TestItem> handle2(handle);
    EXPECT_EQ(handle.operator->(), handle2.operator->());
}

/// @brief check move assignment of shared handle
TEST_F(shared_handle_UT, MoveAssignmentSharedHandle)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    SharedHandle<TestItem> handle = HandleFactory::CreateSharedHandle(std::shared_ptr<TestItem>(mock_item));
    ;
    SharedHandle<TestItem> handle2(nullptr);
    EXPECT_NO_THROW(handle2 = std::move(handle));
    EXPECT_FALSE(handle);
    EXPECT_EQ(mock_item, handle2.operator->());
}

/// @brief check move assignment of shared handle to itself
TEST_F(shared_handle_UT, MoveAssignmentSharedHandleToItself)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    SharedHandle<TestItem> handle = HandleFactory::CreateSharedHandle(std::shared_ptr<TestItem>(mock_item));
    ;
    EXPECT_NO_THROW(handle = std::move(handle));
    EXPECT_EQ(mock_item, handle.operator->());
}

/// @brief check copy assignment of shared handle
TEST_F(shared_handle_UT, CopyAssignmentSharedHandle)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    SharedHandle<TestItem> handle = HandleFactory::CreateSharedHandle(std::shared_ptr<TestItem>(mock_item));
    ;
    SharedHandle<TestItem> handle2(nullptr);
    EXPECT_FALSE(handle2);
    EXPECT_NO_THROW(handle2 = handle);
    EXPECT_EQ(mock_item, handle.operator->());
    EXPECT_EQ(mock_item, handle2.operator->());
}

/// @brief check move assignment of shared handle to itself
TEST_F(shared_handle_UT, CopyAssignmentSharedHandleToItself)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    SharedHandle<TestItem> handle = HandleFactory::CreateSharedHandle(std::shared_ptr<TestItem>(mock_item));
    ;
    EXPECT_EQ(mock_item, handle.operator->());
    EXPECT_NO_THROW(handle = handle);
    EXPECT_EQ(mock_item, handle.operator->());
}

/// @brief check operator bool with valid pointer and nullptr
TEST_F(shared_handle_UT, OperatorBool)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    SharedHandle<TestItem> handle = HandleFactory::CreateSharedHandle(std::shared_ptr<TestItem>(mock_item));
    SharedHandle<TestItem> handle2(nullptr);
    EXPECT_TRUE(handle);
    EXPECT_FALSE(handle2);
}

/// @brief use item
TEST_F(shared_handle_UT, UseItem)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(2);
    SharedHandle<TestItem> handle = HandleFactory::CreateSharedHandle(std::shared_ptr<TestItem>(mock_item));
    TestItem item = (*handle);
    EXPECT_EQ(item, *mock_item);
}

/// @brief use const item
TEST_F(shared_handle_UT, UseConstItem)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(2);
    const SharedHandle<TestItem> handle = HandleFactory::CreateSharedHandle(std::shared_ptr<TestItem>(mock_item));
    const TestItem item = (*handle);
    EXPECT_EQ(item, *mock_item);
}

/// @brief contruct handle and move it around
TEST_F(shared_handle_UT, MoveItemAround)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);

    SharedHandle<TestItem> handle = HandleFactory::CreateSharedHandle(std::shared_ptr<TestItem>(mock_item));
    SharedHandle<TestItem> handle2(nullptr);
    SharedHandle<TestItem> handle3(nullptr);
    EXPECT_TRUE(handle);
    EXPECT_FALSE(handle2);
    EXPECT_FALSE(handle3);
    EXPECT_EQ(mock_item, handle.operator->());

    handle2 = std::move(handle);
    EXPECT_FALSE(handle);
    EXPECT_TRUE(handle2);
    EXPECT_FALSE(handle3);
    EXPECT_EQ(mock_item, handle2.operator->());

    handle3 = std::move(handle2);
    EXPECT_FALSE(handle);
    EXPECT_FALSE(handle2);
    EXPECT_TRUE(handle3);
    EXPECT_EQ(mock_item, handle3.operator->());
}

///
/// @brief call the const arrow operator
///

TEST_F(shared_handle_UT, CallConstArrowOperator)
{
    auto mock_item = new TestItem();
    EXPECT_CALL(*mockItemPtr, destruct()).Times(1);
    const SharedHandle<TestItem> handle = HandleFactory::CreateSharedHandle(std::shared_ptr<TestItem>(mock_item));
    handle.operator->();
}

TEST_F(shared_handle_UT, NullptrIndirectionAborts)
{
    SharedHandle<TestItem> handle(nullptr);
    handle.operator*();
}

TEST_F(shared_handle_UT, NullptrConstIndirectionAborts)
{
    const SharedHandle<TestItem> handle(nullptr);
    handle.operator*();
}

TEST_F(shared_handle_UT, NullptrDereferenceAborts)
{
    SharedHandle<TestItem> handle(nullptr);
    handle.operator->();
}

TEST_F(shared_handle_UT, NullptrConstDereferenceAborts)
{
    const SharedHandle<TestItem> handle(nullptr);
    handle.operator->();
}

}  // namespace shar_hand_ut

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
