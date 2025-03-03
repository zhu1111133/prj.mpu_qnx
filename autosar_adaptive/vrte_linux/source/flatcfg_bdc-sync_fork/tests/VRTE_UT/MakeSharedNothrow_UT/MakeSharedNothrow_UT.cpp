/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include "memory/make_shared.h"

#include "stub_abort.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <cstdlib>
#include <limits>
#include <memory>
#include <new>
#include <string>
#include <type_traits>
#include <utility>

/// @brief Mocking class to check destructor is called
class MockDestructor
{
public:
    MOCK_METHOD(void, onDestructor, ());
    ~MockDestructor() noexcept { onDestructor(); }
};

/// @brief Mocking class to check when new/delete (nothrow) operators are called
class MockOperatorsNewDeleteNothrow
{
public:
    MOCK_METHOD(void, onOperatorNewNothrow, (), (noexcept));
    MOCK_METHOD(void, onOperatorNewNothrowOOM, (), (noexcept));
    MOCK_METHOD(void, onOperatorDeleteNothrow, (), (noexcept));
};

/// @brief Test suite fixture
class MakeSharedNothrow_UT : public ::testing::Test
{
public:
    // flag variable to simulate out of memory conditions in ::operator new(nothrow)
    static std::size_t s_operatorNewNothrowRemainingBytes;

    // std::unique_ptr used so that fresh mock object can be used in each test
    static std::unique_ptr<MockOperatorsNewDeleteNothrow> s_mockOperatorsNewDeleteNothrow;

protected:
    /// @brief Run once before every test in suite
    void SetUp() override
    {
        // ensure ::operator new(nothrow) works correctly at start of test
        s_operatorNewNothrowRemainingBytes = std::numeric_limits<std::size_t>::max();

        // make a fresh mock pointer for each test
        ASSERT_EQ(nullptr, s_mockOperatorsNewDeleteNothrow);
        s_mockOperatorsNewDeleteNothrow = std::make_unique<MockOperatorsNewDeleteNothrow>();
    }

    /// @brief Run once after every test in suite
    void TearDown() override
    {
        // ensure ::operator new(nothrow) works correctly for any cleanup necessary
        s_operatorNewNothrowRemainingBytes = std::numeric_limits<std::size_t>::max();

        // delete mock pointer after each test
        ASSERT_NE(nullptr, s_mockOperatorsNewDeleteNothrow);
        s_mockOperatorsNewDeleteNothrow.reset();
    }
};

// initialise static members
std::size_t MakeSharedNothrow_UT::s_operatorNewNothrowRemainingBytes = std::numeric_limits<std::size_t>::max();
std::unique_ptr<MockOperatorsNewDeleteNothrow> MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow = nullptr;

/// @brief Override ::operator new(nothrow) to call mocked method and check OOM
[[nodiscard]] void* operator new(std::size_t count, const std::nothrow_t&) noexcept
{
    /// @note Cannot use ASSERT_* macros in non-void non-test function
    // ASSERT_NE(nullptr, MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow);
    if (MakeSharedNothrow_UT::s_operatorNewNothrowRemainingBytes < count)
    {
        MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow->onOperatorNewNothrowOOM();
        return nullptr;
    }
    else
    {
        try
        {
            // use throwing new to implement
            void* ret = ::operator new(count);
            MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow->onOperatorNewNothrow();
            MakeSharedNothrow_UT::s_operatorNewNothrowRemainingBytes -= count;
            return ret;
        }
        catch (const std::bad_alloc&)
        {
            MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow->onOperatorNewNothrowOOM();
            return nullptr;
        }
    }
}

/// @brief Override ::operator delete(nothrow) to call mocked method
void operator delete(void* ptr, const std::nothrow_t&) noexcept
{
    ASSERT_NE(nullptr, MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow);
    MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow->onOperatorDeleteNothrow();
    // using "throwing" delete since we used new (nothrow) to implement ::operator new(nothrow)
    ::operator delete(ptr);
}

/// @brief makeSharedNothrow<T>(Args&&...) requires T{Args...} be nothrow_constructible
/// @note Skipped because not sure how to implement
TEST_F(MakeSharedNothrow_UT, VarTArgsNothrowConstructible)
{
    using namespace memory;

    /// @attention Skipped test
    GTEST_SKIP() << "Skipped because not sure how to implement IsValidSpecialisation for template functions";

    // check with T=int
    constexpr bool is_nothrow_constructible_int_int = std::is_nothrow_constructible<int, const int&>::value;
    EXPECT_TRUE(is_nothrow_constructible_int_int);
    // TODO

    // check with T=std::string
    constexpr bool is_nothrow_constructible_string_string
        = std::is_nothrow_constructible<std::string, const std::string&>::value;
    EXPECT_FALSE(is_nothrow_constructible_string_string);
    // TODO
}

/// @brief makeSharedNothrow<T>(Args&&...) is noexcept
TEST_F(MakeSharedNothrow_UT, VarTArgsIsNoexcept)
{
    using namespace memory;

    // check noexcept
    EXPECT_TRUE(noexcept(makeSharedNothrow<int>(5)));
    EXPECT_TRUE(noexcept(makeSharedNothrow<double>(5.0)));
}

/// @brief makeSharedNothrow<T>(Args&&...) succeeds
TEST_F(MakeSharedNothrow_UT, VarTArgsSuccess)
{
    using namespace memory;
    using namespace testing;

    // setup expectations
    InSequence seq;
    // allocate T*, then allocate shared_ptr internal state
    EXPECT_CALL(*MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow, onOperatorNewNothrow).Times(2);
    // deallocate above in same order
    EXPECT_CALL(*MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow, onOperatorDeleteNothrow).Times(2);

    // run
    auto sp = makeSharedNothrow<int>(5);
    EXPECT_NE(nullptr, sp);
}

/// @brief makeSharedNothrow<T>(Args&&...) returns nullptr on OOM for T allocation
TEST_F(MakeSharedNothrow_UT, VarTArgsNewTOOM)
{
    using namespace memory;
    using namespace testing;

    // set OOM
    MakeSharedNothrow_UT::s_operatorNewNothrowRemainingBytes = 0U;

    // setup expectations
    InSequence seq;
    // try to allocate T*, fail, and do no further allocations or deallocations
    EXPECT_CALL(*MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow, onOperatorNewNothrowOOM).Times(1);

    // run
    auto sp = makeSharedNothrow<int>(5);
    EXPECT_EQ(nullptr, sp);
}

/// @brief makeSharedNothrow<T>(Args&&) returns nullptr on OOM for shared_ptr internal allocation but T allocation
/// succeeds
TEST_F(MakeSharedNothrow_UT, VarTArgsNewSpOOM)
{
    using namespace memory;
    using namespace testing;

    // set OOM after int is allocated
    ASSERT_EQ(sizeof(int), alignof(int));
    MakeSharedNothrow_UT::s_operatorNewNothrowRemainingBytes = sizeof(int);

    // setup expectations
    InSequence seq;
    // allocate T* (success)
    EXPECT_CALL(*MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow, onOperatorNewNothrow).Times(1);
    // try to allocate shared_ptr internal state but fail
    EXPECT_CALL(*MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow, onOperatorNewNothrowOOM).Times(1);
    // deallocate T*
    EXPECT_CALL(*MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow, onOperatorDeleteNothrow).Times(1);

    // run
    auto sp = makeSharedNothrow<int>(5);
    EXPECT_EQ(nullptr, sp);
}

/// @brief makeSharedNothrow(T*, Delete) requires Delete be nothrow_copy_constructible
/// @note Skipped because not sure how to implement
TEST_F(MakeSharedNothrow_UT, VarTDeleteNothrowCopyConstructible)
{
    /// @attention Skipped test
    GTEST_SKIP() << "Skipped because not sure how to implement IsValidSpecialisation for template functions";
}

/// @brief makeSharedNothrow(T*, Delete) is noexcept
TEST_F(MakeSharedNothrow_UT, VarTDeleteIsNoexcept)
{
    using namespace memory;

    // check noexcept
    EXPECT_TRUE(noexcept(makeSharedNothrow(std::declval<int*>(), std::free)));
    EXPECT_TRUE(noexcept(makeSharedNothrow(std::declval<double*>(), std::free)));
}

/// @brief makeSharedNothrow(T*, Delete) succeeds
TEST_F(MakeSharedNothrow_UT, VarTDeleteSuccess)
{
    using namespace memory;
    using namespace testing;

    // create expectation just for this allocation
    EXPECT_CALL(*MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow, onOperatorNewNothrow).Times(1);
    // create mock object
    auto* mock = new (std::nothrow) MockDestructor;
    ASSERT_NE(nullptr, mock);

    // setup expectations
    InSequence seq;
    // allocate shared_ptr internal state
    EXPECT_CALL(*MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow, onOperatorNewNothrow).Times(1);
    // destroy T*
    EXPECT_CALL(*mock, onDestructor).Times(1);
    // deallocate above in same order
    EXPECT_CALL(*MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow, onOperatorDeleteNothrow).Times(2);

    // run
    auto sp = makeSharedNothrow(mock, default_delete_nothrow<MockDestructor> {});
    EXPECT_NE(nullptr, sp);
}

/// @brief makeSharedNothrow(T*, Delete) returns nullptr on OOM for shared_ptr internal allocation and deletes T using
/// Delete
TEST_F(MakeSharedNothrow_UT, VarTDeleteNewSpOOM)
{
    using namespace memory;
    using namespace testing;

    // create expectation just for this allocation
    EXPECT_CALL(*MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow, onOperatorNewNothrow).Times(1);
    // create mock object
    auto* mock = new (std::nothrow) MockDestructor;
    ASSERT_NE(nullptr, mock);

    // set OOM
    MakeSharedNothrow_UT::s_operatorNewNothrowRemainingBytes = 0U;

    // setup expectations
    InSequence seq;
    // try to allocate shared_ptr internal state but fail
    EXPECT_CALL(*MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow, onOperatorNewNothrowOOM).Times(1);
    // destroy T*
    EXPECT_CALL(*mock, onDestructor).Times(1);
    // deallocate T*
    EXPECT_CALL(*MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow, onOperatorDeleteNothrow).Times(1);

    auto sp = makeSharedNothrow(mock, default_delete_nothrow<MockDestructor> {});
    EXPECT_EQ(nullptr, sp);
}

/// @brief makeSharedNothrow(T*) is noexcept
TEST_F(MakeSharedNothrow_UT, VarTIsNoexcept)
{
    using namespace memory;

    // check noexcept
    EXPECT_TRUE(noexcept(makeSharedNothrow(std::declval<int*>())));
    EXPECT_TRUE(noexcept(makeSharedNothrow(std::declval<double*>())));
}

/// @brief makeSharedNothrow(T*) succeeds
TEST_F(MakeSharedNothrow_UT, VarTSuccess)
{
    using namespace memory;
    using namespace testing;

    // cannot expect call from throwing new (can't mock)
    // create mock object
    MockDestructor* mock = nullptr;
    ASSERT_NO_THROW(mock = new MockDestructor);

    // setup expectations
    InSequence seq;
    // allocate shared_ptr internal state
    EXPECT_CALL(*MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow, onOperatorNewNothrow).Times(1);
    // destroy T*
    EXPECT_CALL(*mock, onDestructor).Times(1);
    // cannot expect call from throwing delete (cannot mock throwing new)
    // deallocate shared_ptr internal state
    EXPECT_CALL(*MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow, onOperatorDeleteNothrow).Times(1);

    // run
    auto sp = makeSharedNothrow(mock);
    EXPECT_NE(nullptr, sp);
}

/// @brief makeSharedNothrow(T*) returns nullptr on OOM and deletes T using std::default_delete<T>
TEST_F(MakeSharedNothrow_UT, VarTNewSpOOM)
{
    using namespace memory;
    using namespace testing;

    // cannot expect call from throwing new (can't mock)
    // create mock object
    MockDestructor* mock = nullptr;
    ASSERT_NO_THROW(mock = new MockDestructor);

    // set OOM
    MakeSharedNothrow_UT::s_operatorNewNothrowRemainingBytes = 0U;

    // setup expectations
    InSequence seq;
    // try to allocate shared_ptr internal state but fail
    EXPECT_CALL(*MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow, onOperatorNewNothrowOOM).Times(1);
    // destroy T*
    EXPECT_CALL(*mock, onDestructor).Times(1);
    // cannot expect call from throwing delete (cannot mock throwing new)

    // run
    auto sp = makeSharedNothrow(mock);
    EXPECT_EQ(nullptr, sp);
}

/// @brief makeSharedNothrow(nullptr_t, Delete) requires Delete be nothrow_copy_constructible
/// @note Skipped because not sure how to implement
TEST_F(MakeSharedNothrow_UT, VarNullptrDeleteNothrowCopyConstructible)
{
    /// @attention Skipped test
    GTEST_SKIP() << "Skipped because not sure how to implement IsValidSpecialisation for template functions";
}

/// @brief makeSharedNothrow(nullptr_t, Delete) is noexcept
TEST_F(MakeSharedNothrow_UT, VarNullptrDeleteIsNoexcept)
{
    using namespace memory;

    // check noexcept
    EXPECT_TRUE(noexcept(makeSharedNothrow<int>(nullptr, std::free)));
    EXPECT_TRUE(noexcept(makeSharedNothrow<double>(nullptr, std::free)));
}

/// @brief makeSharedNothrow(nullptr_t, Delete) returns nullptr
TEST_F(MakeSharedNothrow_UT, VarNullptrDeleteSuccess)
{
    using namespace memory;

    // setup empty expectations
    // perform no allocation
    EXPECT_CALL(*MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow, onOperatorNewNothrow).Times(0);
    EXPECT_CALL(*MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow, onOperatorNewNothrowOOM).Times(0);
    // perform no deallocation
    EXPECT_CALL(*MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow, onOperatorDeleteNothrow).Times(0);

    // run
    auto sp = makeSharedNothrow<int>(nullptr, std::free);
    EXPECT_EQ(nullptr, sp);
}

/// @brief makeSharedNothrow(nullptr_t) is noexcept
TEST_F(MakeSharedNothrow_UT, VarNullptrIsNoexcept)
{
    using namespace memory;

    // check noexcept
    EXPECT_TRUE(noexcept(makeSharedNothrow<int>(nullptr)));
    EXPECT_TRUE(noexcept(makeSharedNothrow<double>(nullptr)));
}

/// @brief makeSharedNothrow(nullptr_t) returns nullptr
TEST_F(MakeSharedNothrow_UT, VarNullptrSuccess)
{
    using namespace memory;

    // setup empty expectations
    // perform no allocation
    EXPECT_CALL(*MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow, onOperatorNewNothrow).Times(0);
    EXPECT_CALL(*MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow, onOperatorNewNothrowOOM).Times(0);
    // perform no deallocation
    EXPECT_CALL(*MakeSharedNothrow_UT::s_mockOperatorsNewDeleteNothrow, onOperatorDeleteNothrow).Times(0);

    // run
    auto sp = makeSharedNothrow<int>(nullptr);
    EXPECT_EQ(nullptr, sp);
}

/// @brief Generic main for tests, returns 0 if all tests run successfully
int main(int argc, char** argv)
{
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}
