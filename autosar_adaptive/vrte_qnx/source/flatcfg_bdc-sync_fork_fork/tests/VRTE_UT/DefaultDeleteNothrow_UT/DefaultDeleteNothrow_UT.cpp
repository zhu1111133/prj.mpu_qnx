/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include "flatcfg/memory_resource.h"

#include "tests/mocks/stub_abort.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <memory>
#include <new>
#include <type_traits>
#include <utility>

/// @brief Mocking class to check destructor is called
class MockDestructor
{
public:
    MOCK_METHOD(void, onDestructor, ());
    ~MockDestructor() noexcept { onDestructor(); }
};

/// @brief Mocking class to check when ::operator delete(nothrow) is called
class MockOperatorDeleteNothrow
{
public:
    MOCK_METHOD(void, onOperatorDeleteNothrow, (), (noexcept));
};

/// @brief Test suite fixture
class DefaultDeleteNothrow_UT : public ::testing::Test
{
public:
    // std::unique_ptr used so that fresh mock object can be used in each test
    static std::unique_ptr<MockOperatorDeleteNothrow> s_mockOperatorDeleteNothrow;

protected:
    /// @brief Run once before every test in suite
    void SetUp() override
    {
        // make a fresh mock pointer for each test
        ASSERT_EQ(nullptr, s_mockOperatorDeleteNothrow);
        s_mockOperatorDeleteNothrow = std::make_unique<MockOperatorDeleteNothrow>();
    }

    /// @brief Run once after every test in suite
    void TearDown() override
    {
        // delete mock pointer after each test
        ASSERT_NE(nullptr, s_mockOperatorDeleteNothrow);
        s_mockOperatorDeleteNothrow.reset();
    }
};

// initialise static members
std::unique_ptr<MockOperatorDeleteNothrow> DefaultDeleteNothrow_UT::s_mockOperatorDeleteNothrow = nullptr;

/// @brief Override ::operator delete(nothrow) to call the mocked method
void operator delete(void* ptr, const std::nothrow_t&) noexcept
{
    // call mocked method
    ASSERT_NE(nullptr, DefaultDeleteNothrow_UT::s_mockOperatorDeleteNothrow);
    DefaultDeleteNothrow_UT::s_mockOperatorDeleteNothrow->onOperatorDeleteNothrow();
    // use "throwing" delete to implement
    ::operator delete(ptr);
}

/// @brief Override ::operator new(nothrow) to match ::operator delete(nothrow)
[[nodiscard]] void* operator new(std::size_t count, const std::nothrow_t&) noexcept
{
    // use throwing new since we used "throwing" delete to implement ::operator delete(nothrow)
    try
    {
        return ::operator new(count);
    }
    catch (const std::bad_alloc& exc)
    {
        return nullptr;
    }
}

/// @brief Public default_delete_nothrow<T> API is noexcept
TEST_F(DefaultDeleteNothrow_UT, IsNoexcept)
{
    using namespace memory;

    // use non-trivial T with throwing constructor
    using T = std::string;
    using ddnt_t = default_delete_nothrow<T>;

    // constructors
    EXPECT_TRUE(std::is_nothrow_default_constructible<ddnt_t>::value);
    EXPECT_TRUE(std::is_nothrow_copy_constructible<ddnt_t>::value);

    // operator
    EXPECT_TRUE(noexcept(std::declval<ddnt_t>().operator()(std::declval<T*>())));
}

/// @brief Default and copy construct
TEST_F(DefaultDeleteNothrow_UT, Constructors)
{
    using namespace memory;

    // default constructor
    const default_delete_nothrow<int> d1;

    // copy constructor
    const default_delete_nothrow<int> d2(d1);
}

/// @brief <T>::operator()(T*) calls ~T() and then ::operator delete(nothrow)
TEST_F(DefaultDeleteNothrow_UT, CallOperatorDestroysDeletes)
{
    using namespace memory;
    using namespace testing;

    // allocate nothrow
    auto* mp = new (std::nothrow) MockDestructor;
    ASSERT_NE(nullptr, mp);

    // setup expectations
    InSequence seq;
    EXPECT_CALL(*mp, onDestructor).Times(1);
    EXPECT_CALL(*DefaultDeleteNothrow_UT::s_mockOperatorDeleteNothrow, onOperatorDeleteNothrow).Times(1);

    // operator()
    auto d = default_delete_nothrow<MockDestructor> {};
    d(mp);
}

/// @brief default_delete_nothrow<T[]> array type constructor is deleted
TEST_F(DefaultDeleteNothrow_UT, ArrayTypeNotConstructible)
{
    using namespace memory;

    // same T used for non-array test
    using T = std::string;
    using ddnt_arr_t = default_delete_nothrow<T[]>;

    ASSERT_FALSE(std::is_default_constructible<ddnt_arr_t>::value);
}

/// @brief Generic main for tests, returns 0 if all tests run successfully
int main(int argc, char** argv)
{
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}
