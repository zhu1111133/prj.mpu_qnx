//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Unit Under Test
#include "pipc/utils/Optional.hpp"

// Other includes
#include "MockClass.hpp"

#include <gtest/gtest.h>
#include <iostream>

using namespace pipc;
using namespace utils;

namespace test
{
namespace utils_ut
{
/**
 * @brief A class that is not throwing exceptions during construction or
 *        assignment.
 */
class NoexceptTestClass
{
public:
    NoexceptTestClass() noexcept
    {
    }
    NoexceptTestClass(size_t) noexcept
    {
    }
    NoexceptTestClass(double) noexcept(false)
    {
    }
    NoexceptTestClass(const NoexceptTestClass&) noexcept
    {
    }
    NoexceptTestClass(NoexceptTestClass&&) noexcept
    {
    }
    NoexceptTestClass& operator=(const NoexceptTestClass&) noexcept
    {
        return *this;
    }
    NoexceptTestClass& operator=(NoexceptTestClass&&) noexcept
    {
        return *this;
    }
};

/// @defgroup Optional_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Optional_UT
///     :id: TS_UT_Optional
///     :status: accepted
///     :tests: SC_PIPC_UTILS
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of Optional.
///
///     **Test Design**
///
///         Call various member functions of a Optional instance.
///
///     .. doxygengroup:: Optional_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class Optional_UT : public testing::Test
{
public:
    Optional_UT()
    {
        MockClass::ResetCounters();
        MockClass::ResetThrowExceptionFlags();
    }

    ~Optional_UT()
    {
        // Whatever we have done, final constructor count
        // always needs to match destructor count
        optional.reset();
        otherOptional.reset();
        size_t constructorSum = MockClass::ConstructorCnt + MockClass::CopyConstructorCnt
                                + MockClass::MoveConstructorCnt;
        EXPECT_EQ(constructorSum, MockClass::DestructorCnt);
    }

    /** @brief Unit under Test. */
    Optional<MockClass> optional;
    Optional<MockClass> otherOptional;
};

/// @addtogroup Optional_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the copy constructor**
///
/// **Test Steps**
///  #. Construct an Optional instance via copy from an empty Optional.
///  #. Construct an Optional instance via copy from a non empty Optional.
///
/// **Expected Result**
///  #. The first copy constructor call did not call any members of the
///     value type.
///  #. After the second copy constructor call:
///
///     #. The Optional instance contains a value.
///     #. The Optional instance contains the same value as the source.
///     #. The source Optional was not moved.
///     #. The destructor of the contained value is called when the Optional
///        instance goes out of scope.
///
/// @endverbatim
TEST_F(Optional_UT, CopyConstructor)
{
    // Copy constructor with empty Optional
    {
        Optional<MockClass> newOptional{otherOptional};
    }

    // Copy constructor with valid Optional
    {
        otherOptional.emplace(43);
        Optional<MockClass> newOptional{otherOptional};
        EXPECT_TRUE(newOptional);
        EXPECT_TRUE(otherOptional);
        EXPECT_EQ(newOptional->id, 43);
        EXPECT_EQ(otherOptional->id, 43);
        EXPECT_FALSE(otherOptional->movedFrom);
        EXPECT_CALL(*newOptional, destructor);
    }

    EXPECT_CALL(*otherOptional, destructor);
}

/// @addtogroup Optional_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the copy assignment operator**
///
/// **Test Steps**
///  #. Copy assign an empty Optional to an empty Optional.
///  #. Copy assign an empty Optional to a non empty Optional.
///  #. Copy assign a non empty Optional to an empty Optional.
///  #. Copy assign a non empty Optional to a non empty Optional.
///
/// **Expected Result**
///  #. The first assignment did not call the destructor.
///  #. The second assignment called the destructor in the previously contained
///     value.
///  #. After the third assignment:
///
///     #. The Optional instance contains a value.
///     #. The Optional instance contains the same value as the source.
///     #. The source Optional was not moved.
///
///  #. After the fourth assignment:
///
///     #. The Optional instance contains a value.
///     #. The Optional instance contains the same value as the source.
///     #. The source Optional was not moved.
///
///  #. The destructor of the contained value is called when the Optional
///     instance goes out of scope.
///
/// @endverbatim
TEST_F(Optional_UT, CopyAssignment)
{
    // Copy assignment with empty to empty Optional
    optional = otherOptional;
    EXPECT_FALSE(optional);

    // Copy assignment with empty to non empty Optional
    optional.emplace(42);
    EXPECT_CALL(*optional, destructor);
    optional = otherOptional;
    EXPECT_FALSE(optional);

    // Copy assignment with non empty to empty Optional
    otherOptional.emplace(43);
    optional = otherOptional;
    EXPECT_TRUE(optional);
    EXPECT_TRUE(otherOptional);
    EXPECT_EQ(optional->id, 43);
    EXPECT_EQ(otherOptional->id, 43);
    EXPECT_FALSE(otherOptional->movedFrom);

    // Copy assignment with non empty to non empty Optional
    otherOptional->id = 42;

    EXPECT_CALL(*optional, copyAssignment);
    optional = otherOptional;
    EXPECT_TRUE(optional);
    EXPECT_TRUE(otherOptional);
    EXPECT_EQ(optional->id, 42);
    EXPECT_EQ(otherOptional->id, 42);
    EXPECT_FALSE(otherOptional->movedFrom);

    EXPECT_CALL(*optional, destructor);
    EXPECT_CALL(*otherOptional, destructor);
}

/// @addtogroup Optional_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the move constructor**
///
/// **Test Steps**
///  #. Construct an Optional instance via move from an empty Optional.
///  #. Construct an Optional instance via move from a non empty Optional.
///
/// **Expected Result**
///  #. The first move constructor call did not call any members of the
///     value type.
///  #. After the second move constructor call:
///
///     #. The Optional instance contains a value.
///     #. The source Optional still contains a value.
///     #. The contained value in the source Optional was moved.
///     #. The Optional instance contains the value of the source.
///     #. The destructor of the contained value is called when the Optional
///        instance goes out of scope.
///
/// @endverbatim
TEST_F(Optional_UT, MoveConstructor)
{
    // Move constructor with empty Optional
    {
        Optional<MockClass> newOptional{std::move(otherOptional)};
    }

    // Move constructor with valid Optional
    {
        otherOptional.emplace(43);

        Optional<MockClass> newOptional{std::move(otherOptional)};
        EXPECT_TRUE(newOptional);
        EXPECT_TRUE(otherOptional);
        EXPECT_TRUE(otherOptional->movedFrom);
        EXPECT_EQ(newOptional->id, 43);
        EXPECT_EQ(otherOptional->id, 43);
        EXPECT_CALL(*newOptional, destructor);
    }

    EXPECT_CALL(*otherOptional, destructor);
}

/// @addtogroup Optional_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the move assignment operator**
///
/// **Test Steps**
///  #. Move assign an empty Optional to an empty Optional.
///  #. Move assign an empty Optional to a non empty Optional.
///  #. Move assign a non empty Optional to an empty Optional.
///  #. Move assign a non empty Optional to a non empty Optional.
///
/// **Expected Result**
///  #. The first assignment did not call the destructor.
///  #. The second assignment called the destructor in the previously contained
///     value.
///  #. After the third assignment:
///
///     #. The Optional instance contains a value.
///     #. The Optional instance contains the value of the source.
///     #. The source Optional contains a value.
///     #. The source Optional was moved.
///
///  #. After the fourth assignment:
///
///     #. The Optional instance contains a value.
///     #. The Optional instance contains the value of the source.
///     #. The source Optional contains a value.
///     #. The source Optional was moved.
///
///  #. The destructors of the contained values are called when the Optional
///     instances go out of scope.
///
/// @endverbatim
TEST_F(Optional_UT, MoveAssignment)
{
    // Move assignment with empty to empty Optional
    optional = std::move(otherOptional);
    EXPECT_FALSE(optional);

    // Move assignment with empty to non empty Optional
    optional.emplace(42);
    EXPECT_CALL(*optional, destructor);
    optional = std::move(otherOptional);
    EXPECT_FALSE(optional);

    // Move assignment with non empty to empty Optional
    otherOptional.emplace(43);
    optional = std::move(otherOptional);
    EXPECT_TRUE(optional);
    EXPECT_TRUE(otherOptional);
    EXPECT_TRUE(otherOptional->movedFrom);
    EXPECT_EQ(optional->id, 43);
    EXPECT_EQ(otherOptional->id, 43);

    // Move assignment with non empty to non empty Optional
    EXPECT_CALL(*otherOptional, destructor);
    otherOptional.emplace(42);

    EXPECT_CALL(*optional, moveAssignment);
    optional = std::move(otherOptional);
    EXPECT_TRUE(optional);
    EXPECT_TRUE(otherOptional);
    EXPECT_TRUE(otherOptional->movedFrom);
    EXPECT_EQ(optional->id, 42);
    EXPECT_EQ(otherOptional->id, 42);

    EXPECT_CALL(*otherOptional, destructor);
    EXPECT_CALL(*optional, destructor);
}

/// @addtogroup Optional_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the value copy constructor**
///
/// **Test Steps**
///  #. Construct an Optional instance via copy from a value.
///
/// **Expected Result**
///  #. The Optional instance contains a value.
///  #. The Optional instance contains the same value as the source.
///  #. The destructor of the contained value is called when the Optional
///     instance goes out of scope.
///
/// @endverbatim
TEST_F(Optional_UT, Value_CopyConstructor)
{
    auto tmp = MockClass{42};

    Optional<MockClass> newOptional{tmp};
    EXPECT_TRUE(newOptional);
    EXPECT_EQ(newOptional->id, 42);

    EXPECT_CALL(tmp, destructor);
    EXPECT_CALL(*newOptional, destructor);
}

/// @addtogroup Optional_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the value move constructor**
///
/// **Test Steps**
///  #. Construct an Optional instance via move from a value.
///
/// **Expected Result**
///  #. The Optional instance contains a value.
///  #. The source value was moved.
///  #. The Optional instance contains the value of the source.
///  #. The destructor of the contained value is called when the Optional
///     instance goes out of scope.
///
/// @endverbatim
TEST_F(Optional_UT, Value_MoveConstructor)
{
    auto tmp = MockClass{42};

    Optional<MockClass> newOptional{std::move(tmp)};
    EXPECT_TRUE(newOptional);
    EXPECT_TRUE(tmp.movedFrom);
    EXPECT_EQ(newOptional->id, 42);
    EXPECT_EQ(tmp.id, 42);

    EXPECT_CALL(tmp, destructor);
    EXPECT_CALL(*newOptional, destructor);
}

/// @addtogroup Optional_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the emplace function**
///
/// **Test Steps**
///  #. Construct an Optional by calling emplace with constructor arguments.
///  #. Construct an Optional by calling emplace with a value via copy.
///  #. Construct an Optional by calling emplace with a value via move.
///
/// **Expected Result**
///  #. After first construction:
///
///     #. The Optional contains a value with the field set to the value passed
///        as constructor argument.
///     #. The constructor of the contained value was called.
///
///  #. After the second construction:
///
///     #. The destructor of the contained value was called.
///     #. The copy constructor of the contained value was called.
///     #. The field of the Optional's value was updated.
///     #. The source value was not moved.
///
///  #. After the third construction:
///
///     #. The destructor of the contained value was called.
///     #. The move constructor of the contained value was called.
///     #. The field of the Optional's value was updated.
///     #. The source value was moved.
///
/// @endverbatim
TEST_F(Optional_UT, Value_Emplace)
{
    // Normal construction
    optional.emplace(42);
    EXPECT_EQ(optional->id, 42);
    EXPECT_EQ(MockClass::ConstructorCnt, 1);
    EXPECT_EQ(MockClass::CopyConstructorCnt, 0);
    EXPECT_EQ(MockClass::MoveConstructorCnt, 0);
    EXPECT_EQ(MockClass::DestructorCnt, 0);

    // Reset & copy construction
    EXPECT_CALL(*optional, destructor);
    MockClass copyMe{43};
    optional.emplace(copyMe);
    EXPECT_EQ(optional->id, 43);
    EXPECT_EQ(copyMe.id, 43);
    EXPECT_FALSE(copyMe.movedFrom);
    EXPECT_EQ(MockClass::ConstructorCnt, 2);
    EXPECT_EQ(MockClass::CopyConstructorCnt, 1);
    EXPECT_EQ(MockClass::MoveConstructorCnt, 0);
    EXPECT_EQ(MockClass::DestructorCnt, 1);

    // Reset & move construction
    MockClass moveMe{44};
    EXPECT_CALL(*optional, destructor);
    optional.emplace(std::move(moveMe));
    EXPECT_EQ(optional->id, 44);
    EXPECT_EQ(moveMe.id, 44);
    EXPECT_TRUE(moveMe.movedFrom);
    EXPECT_EQ(MockClass::ConstructorCnt, 3);
    EXPECT_EQ(MockClass::CopyConstructorCnt, 1);
    EXPECT_EQ(MockClass::MoveConstructorCnt, 1);
    EXPECT_EQ(MockClass::DestructorCnt, 2);

    EXPECT_CALL(*optional, destructor);
    EXPECT_CALL(copyMe, destructor);
    EXPECT_CALL(moveMe, destructor);
}

/// @addtogroup Optional_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the value copy assignment operator**
///
/// **Test Steps**
///  #. Copy assign a value to an empty Optional.
///
/// **Expected Result**
///  #. The Optional's value is the same as the source value.
///  #. The source value was not moved.
///
/// @endverbatim
TEST_F(Optional_UT, Value_CopyAssignment)
{
    // Copy assignment
    MockClass copyMe{42};
    optional = copyMe;
    EXPECT_EQ(copyMe.id, 42);
    EXPECT_EQ(optional->id, 42);
    EXPECT_FALSE(copyMe.movedFrom);

    EXPECT_CALL(*optional, destructor);
    EXPECT_CALL(copyMe, destructor);
}

/// @addtogroup Optional_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the value move assignment operator**
///
/// **Test Steps**
///  #. Move assign a value to an empty Optional.
///  #. Move assign a value to a non empty Optional.
///
/// **Expected Result**
///  #. After the first assignment:
///
///     #. The Optional's value is the same as the source value.
///     #. The source value was moved.
///
///  #. After the second assignment:
///
///     #. The Optional's value is the same as the source value.
///     #. The source value was moved.
///
/// @endverbatim
TEST_F(Optional_UT, Value_MoveAssignment)
{
    MockClass moveMe{43};
    optional = std::move(moveMe);
    EXPECT_EQ(moveMe.id, 43);
    EXPECT_EQ(optional->id, 43);
    EXPECT_TRUE(moveMe.movedFrom);

    MockClass moveMe2{42};
    EXPECT_CALL(*optional, moveAssignment);
    optional = std::move(moveMe2);
    EXPECT_EQ(moveMe2.id, 42);
    EXPECT_EQ(optional->id, 42);
    EXPECT_TRUE(moveMe.movedFrom);

    EXPECT_CALL(*optional, destructor);
    EXPECT_CALL(moveMe, destructor);
    EXPECT_CALL(moveMe2, destructor);
}

/// @addtogroup Optional_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the comparison operator**
///
/// **Test Steps**
///  #. Compare two empty Optionals.
///  #. Compare an empty Optional with a value.
///  #. Compare an empty Optional with a non empty one.
///  #. Compare two non empty Optionals.
///  #. Compare a non empty Optional with a value.
///
/// **Expected Result**
///  #. The first comparison yields equality.
///  #. The second comparison yields inequality.
///  #. The third comparison yields inequality.
///  #. The fourth comparison yields equality.
///  #. The fifth comparison yields equality.
///
/// @endverbatim
TEST_F(Optional_UT, Comparison)
{
    // Two empty Optionals
    EXPECT_EQ(optional, otherOptional);

    // One empty Optional and one value
    MockClass value{42};
    EXPECT_NE(optional, value);

    // One empty Optional and one valid
    optional.emplace(42);
    EXPECT_NE(optional, otherOptional);

    // Two valid same Optionals
    otherOptional.emplace(42);
    EXPECT_EQ(optional, otherOptional);

    // One valid Optional and one value
    EXPECT_EQ(optional, value);

    EXPECT_CALL(value, destructor);
    EXPECT_CALL(*optional, destructor);
    EXPECT_CALL(*otherOptional, destructor);
}

/// @addtogroup Optional_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the value function**
///
/// **Test Steps**
///  #. Copy assign a value to an Optional.
///  #. Call value() on the Optional.
///  #. Take a const address of the Optional and call value() on it.
///
/// **Expected Result**
///  #. The result of both calls equals the assigned value.
///
/// @endverbatim
TEST_F(Optional_UT, Value)
{
    MockClass value{42};
    optional = value;

    EXPECT_EQ(optional.value(), value);
    EXPECT_EQ(static_cast<const Optional<MockClass>*>(&optional)->value(), value);

    EXPECT_CALL(value, destructor);
    EXPECT_CALL(*optional, destructor);
}

/// @addtogroup Optional_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the noexcept specifier**
///
/// **Test Steps**
///  #. Check that the noexcept specifier for each function of Optional depends on
///     whether the constructor of the template type throws exceptions.
///
/// **Expected Result**
///  #. The noexcept specifier for each function of Optional is true
///     if the constructor of the template type is declared to not throw any exceptions.
///
/// @endverbatim
TEST_F(Optional_UT, CheckNoexceptSpecifier)
{
    {
        NoexceptTestClass value;
        // Copy constructor
        EXPECT_TRUE(std::is_nothrow_copy_constructible<Optional<NoexceptTestClass>>::value);
        // Copy assignment
        EXPECT_TRUE(std::is_nothrow_copy_assignable<Optional<NoexceptTestClass>>::value);
        // Move constructor
        EXPECT_TRUE(std::is_nothrow_move_constructible<Optional<NoexceptTestClass>>::value);
        // Move assignment
        EXPECT_TRUE(std::is_nothrow_move_assignable<Optional<NoexceptTestClass>>::value);
        // Copy constructor with a value
        EXPECT_TRUE(noexcept(Optional<NoexceptTestClass>(value)));
        // Copy assignment with a value
        EXPECT_TRUE(noexcept(Optional<NoexceptTestClass>() = value));
        // Copy assignment with a value
        EXPECT_TRUE(noexcept(Optional<NoexceptTestClass>() = std::move(NoexceptTestClass())));
        // Emplacement with default construction
        EXPECT_TRUE(noexcept(Optional<NoexceptTestClass>().emplace()));
        // Emplacement with normal construction (size_t)
        EXPECT_TRUE(noexcept(Optional<NoexceptTestClass>().emplace(static_cast<size_t>(1))));
        // Emplacement with normal construction (double)
        EXPECT_FALSE(noexcept(Optional<NoexceptTestClass>().emplace(1.0)));
        // Emplacement with copy construction
        EXPECT_TRUE(noexcept(Optional<NoexceptTestClass>().emplace(value)));
        // Emplacement with move construction
        EXPECT_TRUE(noexcept(Optional<NoexceptTestClass>().emplace(std::move(NoexceptTestClass()))));
    }

    {
        MockClass value;
        EXPECT_CALL(value, destructor);
        // Copy constructor
        EXPECT_FALSE(std::is_nothrow_copy_constructible<Optional<MockClass>>::value);
        // Copy assignment
        EXPECT_FALSE(std::is_nothrow_copy_assignable<Optional<MockClass>>::value);
        // Move constructor
        EXPECT_FALSE(std::is_nothrow_move_constructible<Optional<MockClass>>::value);
        // Move assignment
        EXPECT_FALSE(std::is_nothrow_move_assignable<Optional<MockClass>>::value);
        // Copy constructor with a value
        EXPECT_FALSE(noexcept(Optional<MockClass>(value)));
        // Copy assignment with a value
        EXPECT_FALSE(noexcept(Optional<MockClass>() = value));
        // Copy assignment with a value
        EXPECT_FALSE(noexcept(Optional<MockClass>() = std::move(MockClass())));
        // Emplacement with default construction
        EXPECT_FALSE(noexcept(Optional<MockClass>().emplace()));
        // Emplacement with normal construction
        EXPECT_FALSE(noexcept(Optional<MockClass>().emplace(1)));
        // Emplacement with copy construction
        EXPECT_FALSE(noexcept(Optional<MockClass>().emplace(value)));
        // Emplacement with move construction
        EXPECT_FALSE(noexcept(Optional<MockClass>().emplace(std::move(MockClass()))));
    }
}

/// @defgroup VoidOptional_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: VoidOptional_UT
///     :id: TS_UT_VoidOptional
///     :status: accepted
///     :tests: SC_PIPC_UTILS
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of Optional with void values.
///
///     **Test Design**
///
///         Call various member functions of a Optional<void> instance.
///
///     .. doxygengroup:: VoidOptional_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class VoidOptional_UT : public testing::Test
{
public:
    /** @brief Unit under Test. */
    Optional<void> optional;
    Optional<void> otherOptional;
};

/// @addtogroup VoidOptional_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the emplace function**
///
/// **Test Steps**
///  #. Construct an Optional by calling emplace with true.
///  #. Construct an Optional by calling emplace with false via copy.
///  #. Construct an Optional by calling emplace with true via move.
///
/// **Expected Result**
///  #. After first construction the Optional contains a value.
///  #. After the second construction the Optional contains no value.
///  #. After the third construction the Optional contains a value.
///
/// @endverbatim
TEST_F(VoidOptional_UT, Emplace)
{
    EXPECT_FALSE(optional);
    bool value = true;

    // Normal construction
    optional.emplace(true);
    EXPECT_TRUE(optional);

    // Reset & copy construction
    value = false;
    optional.emplace(value);
    EXPECT_FALSE(optional);

    // Reset & move construction
    value = true;
    optional.emplace(std::move(value));
    EXPECT_TRUE(optional);
}

/// @addtogroup VoidOptional_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the assignment**
///
/// **Test Steps**
///  #. Copy assign true to an empty Optional.
///  #. Copy assign false to a non empty Optional.
///  #. Move assign true to an empty Optional.
///  #. Copy assign a non empty Optional to a non empty Optional.
///  #. Copy assign an empty Optional to a non empty Optional.
///
/// **Expected Result**
///  #. After first assignment the Optional contains a value.
///  #. After second assignment the Optional contains no value.
///  #. After third assignment the Optional contains a value.
///  #. After fourth assignment the Optional contains a value.
///  #. After fifth assignment the Optional contains no value.
///
/// @endverbatim
TEST_F(VoidOptional_UT, Assignment)
{
    EXPECT_FALSE(optional);
    bool value = true;

    optional = value;
    EXPECT_TRUE(optional);

    optional = false;
    EXPECT_FALSE(optional);

    optional = std::move(value);
    EXPECT_TRUE(optional);

    optional = Optional<void>(true);
    EXPECT_TRUE(optional);

    optional = otherOptional;
    EXPECT_FALSE(optional);
}

/// @addtogroup VoidOptional_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the assignment**
///
/// **Test Steps**
///  #. Compare two empty Optionals.
///  #. Compare a non empty and an empty Optional.
///  #. Compare two non empty Optionals.
///
/// **Expected Result**
///  #. The first comparison indicated equality.
///  #. The second comparison indicated inequality.
///  #. The third comparison indicated equality.
///  #. The fourth comparison indicated equality.
///
/// @endverbatim
TEST_F(VoidOptional_UT, Comparison)
{
    EXPECT_EQ(optional, otherOptional);
    optional = true;
    EXPECT_NE(optional, otherOptional);
    otherOptional = true;
    EXPECT_EQ(optional, otherOptional);
}

/// @addtogroup VoidOptional_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the value function**
///
/// **Test Steps**
///  #. Call value() on a non empty Optional.
///  #. Take a const address of a non empty Optional and call value() on it.
///
/// **Expected Result**
///  #. Both calls return the Void singleton.
///
/// @endverbatim
TEST_F(VoidOptional_UT, Value)
{
    optional = true;

    EXPECT_EQ(&optional.value(), &internal::Void::get());
    EXPECT_EQ(&static_cast<const Optional<void>*>(&optional)->value(), &internal::Void::get());
}

/// @addtogroup VoidOptional_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the assignment**
///
/// **Test Steps**
///  #. Copy assign true to an Optional.
///  #. Call reset() on the Optional.
///
/// **Expected Result**
///  #. After the assignment the Optional contains a value.
///  #. After the reset() call the Optional is empty.
///
/// @endverbatim
TEST_F(VoidOptional_UT, reset)
{
    EXPECT_FALSE(optional);
    optional = true;
    EXPECT_TRUE(optional);
    optional.reset();
    EXPECT_FALSE(optional);
}

} // namespace utils_ut
} // namespace test
