/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2022. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 * its contents to others without explicit authorization is prohibited. Offenders will be held liable
 * for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 * model or design.
 *
 **********************************************************************************************************************
 */

#include "ara/core/internal/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <algorithm>
#include <string>
#include <utility>

#include "gmock/gmock.h"
#include "gtest/gtest.h"
EXCLUDE_COVERAGE_END

#define constexpr
#include "ara/core/array.h"
#undef constexpr

using ::testing::ContainerEq;
using ::testing::Each;
using ::testing::ElementsAre;
using ::testing::Eq;
using ::testing::Ne;

/// @brief Unit Test of class Array
///
/// @defgroup Array_Unit_Test Array Unit Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ArrayTest
///     :id: TS_UNIT_ARRAY
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_ARRAY
///     :tests: SWS_CORE_01201, SWS_CORE_01285, SWS_CORE_01262, SWS_CORE_01263, SWS_CORE_01264, SWS_CORE_01290, SWS_CORE_01291, SWS_CORE_01292, SWS_CORE_01293,
///             SWS_CORE_01294, SWS_CORE_01295, SWS_CORE_11200, SWS_CORE_01296, SWS_CORE_01242, SWS_CORE_01241, SWS_CORE_01280, SWS_CORE_01281, SWS_CORE_01210,
///             SWS_CORE_01211, SWS_CORE_01212, SWS_CORE_01213, SWS_CORE_01217, SWS_CORE_01218, SWS_CORE_01214, SWS_CORE_01215, SWS_CORE_01216, SWS_CORE_01219,
///             SWS_CORE_01220, SWS_CORE_01250, SWS_CORE_01251, SWS_CORE_01252, SWS_CORE_01253, SWS_CORE_01254, SWS_CORE_01255, SWS_CORE_01256, SWS_CORE_01257,
///             SWS_CORE_01258, SWS_CORE_01259, SWS_CORE_01260, SWS_CORE_01261, SWS_CORE_01282, SWS_CORE_01283, SWS_CORE_01284, SWS_CORE_01242, SWS_CORE_01265,
///             SWS_CORE_01266, SWS_CORE_01267, SWS_CORE_01268, SWS_CORE_01269, SWS_CORE_01270, SWS_CORE_01271, SWS_CORE_01272, SC_ARA_CORE_Array
///
///     **Test Scope**
///
///     | Verify the behaviour of Array. This tests all elements and methods of the class.
///
///     **Test Design**
///
///     | Googletest Framework is used.
///
///     **Test Result Overview**
///
///     | All test-cases must pass successfully, without reporting any errors.
///
///     .. doxygengroup:: Array_UT_Test_Cases
///         :project: ara-core
/// @endverbatim

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of Array TypeIsAvailableAndCompilable.
///
/// @endverbatim

TEST(ArrayTest, TypeIsAvailableAndCompilable) {
    ara::core::Array<uint8_t, 2> a1;
    ara::core::Array<std::string, 3> a2;

    a1.fill(9);
    a2.fill("Nine");

    EXPECT_THAT(a1, Each(9u));
    EXPECT_THAT(a2, Each("Nine"));

    SUCCEED();
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of Array AliasType.
///
/// @endverbatim

TEST(ArrayTest, AliasType) {
    static constexpr size_t Size = 2;
    using Type = uint8_t;
    using ArrayAra = ara::core::Array<Type, Size>;
    using ArrayStd = ara::core::Array<Type, Size>;
    Eq(std::is_same<ArrayAra, ArrayStd>::value);
    SUCCEED();
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of Array Size method.
///
/// @endverbatim

TEST(ArrayTest, SizeofArrayOperator) {
    ara::core::Array<int, 1> arr1;
    arr1.fill(5);
    std::size_t size_op = 1;
    EXPECT_EQ(arr1.size(), size_op);
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of Array Maximum size method.
///
/// @endverbatim

TEST(ArrayTest, MaxSizeArrayOperator) {
    ara::core::Array<std::uint8_t, 1> arr2;
    arr2.fill(5u);
    std::size_t max_array_size = 1;
    EXPECT_EQ(arr2.max_size(), max_array_size);
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of Array Empty method.
///
/// @endverbatim

TEST(ArrayTest, EmptyArrayOperator) {
    ara::core::Array<int, 0> arr3;
    EXPECT_EQ(arr3.empty(), true);

    ara::core::Array<int, 2> arr4;
    arr4.fill(10);
    arr4.fill(15);
    EXPECT_EQ(arr4.empty(), false);
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of Array ComparisonOperators.
///
/// @endverbatim

TEST(ArrayTest, ComparisonOperatorsWorkForSingleItem) {
    ara::core::Array<std::uint8_t, 1> const a1{13u};
    ara::core::Array<std::uint8_t, 1> const a2{13u};
    ara::core::Array<std::uint8_t, 1> const a3{37u};

    EXPECT_THAT(ara::core::operator==(a1, a2), true);
    EXPECT_THAT(ara::core::operator==(a1, a3), false);

    EXPECT_THAT(ara::core::operator!=(a1, a2), false);
    EXPECT_THAT(ara::core::operator!=(a1, a3), true);

    EXPECT_THAT(ara::core::operator<(a1, a2), false);
    EXPECT_THAT(ara::core::operator<(a1, a3), true);
    EXPECT_THAT(ara::core::operator<(a3, a1), false);

    EXPECT_THAT(ara::core::operator>(a1, a2), false);
    EXPECT_THAT(ara::core::operator>(a1, a3), false);
    EXPECT_THAT(ara::core::operator>(a3, a1), true);

    EXPECT_THAT(ara::core::operator<=(a1, a2), true);
    EXPECT_THAT(ara::core::operator<=(a1, a3), true);
    EXPECT_THAT(ara::core::operator<=(a2, a1), true);
    EXPECT_THAT(ara::core::operator<=(a3, a1), false);

    EXPECT_THAT(ara::core::operator>=(a1, a2), true);
    EXPECT_THAT(ara::core::operator>=(a1, a3), false);
    EXPECT_THAT(ara::core::operator>=(a2, a1), true);
    EXPECT_THAT(ara::core::operator>=(a3, a1), true);
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of Array ComparisonOperatorsWorkForMultipleItems.
///
/// @endverbatim

TEST(ArrayTest, ComparisonOperatorsWorkForMultipleItems) {
    ara::core::Array<int, 3> const a1{10, 15, 20};
    ara::core::Array<int, 3> const a2{10, 15, 20};
    ara::core::Array<int, 3> const a3{10, 15, 21};
    ara::core::Array<int, 3> const a4{11, 15, 20};

    EXPECT_THAT(ara::core::operator==(a1, a2), true);
    EXPECT_THAT(ara::core::operator==(a1, a3), false);
    EXPECT_THAT(ara::core::operator==(a1, a4), false);

    EXPECT_THAT(ara::core::operator!=(a1, a2), false);
    EXPECT_THAT(ara::core::operator!=(a1, a3), true);
    EXPECT_THAT(ara::core::operator!=(a1, a4), true);
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of Array ComparisonOperatorsWorkForZeroSize.
///
/// @endverbatim

TEST(ArrayTest, ComparisonOperatorsWorkForZeroSize) {
    ara::core::Array<int, 0> const a1{};
    ara::core::Array<int, 0> const a2{};
    EXPECT_THAT(ara::core::operator==(a1, a2), true);
    EXPECT_THAT(ara::core::operator!=(a1, a2), false);
    EXPECT_THAT(ara::core::operator<(a1, a2), false);
    EXPECT_THAT(ara::core::operator>(a1, a2), false);
    EXPECT_THAT(ara::core::operator<=(a1, a2), true);
    EXPECT_THAT(ara::core::operator>=(a1, a2), true);
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of Array GlobalSwap.
///
/// @endverbatim

TEST(ArrayTest, GlobalSwap) {
    ara::core::Array<std::uint8_t, 3> a1{13u, 20u, 103u};
    ara::core::Array<std::uint8_t, 3> a2{13u, 20u, 103u};
    ara::core::Array<std::uint8_t, 3> a3{37u, 55u, 255u};

    EXPECT_THAT(a1, ContainerEq(a2));
    EXPECT_THAT(a1, Ne(a3));

    ara::core::swap(a2, a3);

    EXPECT_THAT(a1, Ne(a2));
    EXPECT_THAT(a1, ContainerEq(a3));
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the contents of Array instances are swapped
///
/// @endverbatim

TEST(ArrayTest, SwapMember) {
    ara::core::Array<std::uint8_t, 3> a1{13u, 20u, 103u};
    ara::core::Array<std::uint8_t, 3> a2{13u, 20u, 103u};
    ara::core::Array<std::uint8_t, 3> a3{37u, 55u, 255u};

    EXPECT_THAT(a1, ContainerEq(a2));
    EXPECT_THAT(a1, Ne(a3));

    a2.swap(a3);

    EXPECT_THAT(a1, Ne(a2));
    EXPECT_THAT(a1, ContainerEq(a3));
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of std::sort using core::Array type.
///
/// @endverbatim

TEST(ArrayTest, Sort) {
    ara::core::Array<std::uint8_t, 4> actual{42u, 11u, 37u, 13u};
    ara::core::Array<std::uint8_t, 4> expected{11u, 13u, 37u, 42u};

    EXPECT_THAT(actual, Ne(expected));

    std::sort(actual.begin(), actual.end());

    EXPECT_THAT(actual, ContainerEq(expected));
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of Array fill() API.
///
/// @endverbatim

TEST(ArrayTest, FillWorks) {
    ara::core::Array<std::uint8_t, 4> actual{1u, 2u, 3u, 4u};
    ara::core::Array<std::uint8_t, 4> expected{42u, 42u, 42u, 42u};

    EXPECT_THAT(actual, Ne(expected));

    actual.fill(42u);

    EXPECT_THAT(actual, Each(42u));
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of specialized std::tuple_size for core::Array.
///
/// @endverbatim

TEST(ArrayTest, TupleSize) {
    ara::core::Array<int, 0> a0;
    constexpr std::size_t s0 = std::tuple_size<decltype(a0)>::value;
    EXPECT_THAT(s0, Eq(0));

    ara::core::Array<int, 4> a1{5, 6, 7, 8};
    constexpr std::size_t s1 = std::tuple_size<decltype(a1)>::value;
    EXPECT_THAT(s1, Eq(4));

    constexpr ara::core::Array<int, 0> const a0b;
    constexpr std::size_t s0b = std::tuple_size<decltype(a0b)>::value;
    EXPECT_THAT(s0b, Eq(0));

    constexpr ara::core::Array<int, 4> const a1b{5, 6, 7, 8};
    constexpr std::size_t s1b = std::tuple_size<decltype(a1b)>::value;
    EXPECT_THAT(s1b, Eq(4));

    using Arr = ara::core::Array<int, 5>;
    std::size_t s1c = (std::tuple_size<Arr>::value);
    EXPECT_EQ(s1c, 5);
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of specialized std::tuple_element for core::Array.
///
/// @endverbatim

/// @traceid{SWS_CORE_01281}
TEST(ArrayTest, TupleElement) {
    ara::core::Array<int, 4> a1{5, 6, 7, 8};
    using T0 = std::tuple_element<0, decltype(a1)>::type;
    using T1 = std::tuple_element<1, decltype(a1)>::type;

    bool t0IsInt = std::is_same<T0, int>::value;
    EXPECT_TRUE(t0IsInt);
    bool t1IsInt = std::is_same<T1, int>::value;
    EXPECT_TRUE(t1IsInt);

    ara::core::Array<int, 4> const a2{5, 6, 7, 8};
    using T2 = std::tuple_element<0, decltype(a2)>::type;

    bool t2IsInt = std::is_same<T2, int const>::value;
    EXPECT_TRUE(t2IsInt);

    using Arr = ara::core::Array<int, 3>;
    using T3 = std::tuple_element<0, Arr>::type;
    bool t3IsInt = std::is_same<T3, int>::value;
    EXPECT_TRUE(t3IsInt);

    using T4 = std::tuple_element<1, Arr>::type;
    bool t4IsInt = std::is_same<T4, int>::value;
    EXPECT_TRUE(t4IsInt);

    using T5 = std::tuple_element<2, Arr>::type;
    bool t5IsInt = std::is_same<T5, int>::value;
    EXPECT_TRUE(t5IsInt);
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the const and non-const Array reference type-aliases.
///
/// @endverbatim

TEST(ArrayTest, refTest) {
    using array_inst = ara::core::Array<int, 2>;

    EXPECT_EQ(true, (std::is_same<array_inst::reference, array_inst::value_type&>::value));

    EXPECT_EQ(true, (std::is_same<array_inst::const_reference, array_inst::value_type const&>::value));
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the const and non-const Array pointer and iterator type-aliases.
///
/// @endverbatim

TEST(ArrayTest, pointerTest) {
    using array_inst = ara::core::Array<int, 2>;

    EXPECT_EQ(true, (std::is_same<array_inst::iterator, array_inst::value_type*>::value));

    EXPECT_EQ(true, (std::is_same<array_inst::pointer, array_inst::value_type*>::value));

    EXPECT_EQ(true, (std::is_same<array_inst::const_iterator, array_inst::value_type const*>::value));

    EXPECT_EQ(true, (std::is_same<array_inst::const_pointer, array_inst::value_type const*>::value));
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of Array size_type type-alias.
///
/// @endverbatim

TEST(ArrayTest, sizeTypeTest) {
    EXPECT_EQ(true, (std::is_same<ara::core::Array<int, 2>::size_type, size_t>::value));
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of Array difference_type type-alias.
///
/// @endverbatim

TEST(ArrayTest, diffTypeTest) {
    EXPECT_EQ(true, (std::is_same<ara::core::Array<int, 2>::difference_type, ptrdiff_t>::value));
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of Array value_type type-alias.
///
/// @endverbatim

TEST(ArrayTest, valueTypeTest) {
    EXPECT_EQ(true, (std::is_same<ara::core::Array<int, 2>::value_type, int>::value));
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of Array reverse_iterator type-alias.
/// @endverbatim

TEST(ArrayTest, revIteratorTest) {
    using Arr = ara::core::Array<int, 3>;

    bool revItr = std::is_same<Arr::reverse_iterator, std::reverse_iterator<Arr::iterator>>::value;
    EXPECT_TRUE(revItr);

    bool crevItr = std::is_same<Arr::const_reverse_iterator, std::reverse_iterator<Arr::const_iterator>>::value;
    EXPECT_TRUE(crevItr);
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of Array begin iterator.
/// @endverbatim

TEST(ArrayTest, beginTest) {
    ara::core::Array<int, 3> arr = {1, 2, 3};
    decltype(arr)::iterator i = arr.begin();

    const ara::core::Array<int, 3>& FUN = arr;
    decltype(arr)::const_iterator ci = FUN.begin();

    EXPECT_EQ(1, *i);
    EXPECT_EQ(1, *ci);
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of Array end iterator.
/// @endverbatim

TEST(ArrayTest, endTest) {
    ara::core::Array<int, 3> arr = {1, 2, 3};
    decltype(arr)::iterator l = arr.end();

    const ara::core::Array<int, 3>& FUN = arr;
    decltype(arr)::const_iterator cl = FUN.end();

    EXPECT_EQ(3, *(l - 1));
    EXPECT_EQ(3, *(cl - 1));
    EXPECT_EQ(l, cl);
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of Array rbegin iterator.
/// @endverbatim

TEST(ArrayTest, rbeginTest) {
    ara::core::Array<int, 3> arr = {1, 2, 3};
    decltype(arr)::reverse_iterator i = arr.rbegin();

    const ara::core::Array<int, 3>& FUN = arr;
    decltype(arr)::const_reverse_iterator ci = FUN.rbegin();

    EXPECT_EQ(3, *i);
    EXPECT_EQ(3, *ci);
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of Array rend iterator.
/// @endverbatim

TEST(ArrayTest, rendTest) {
    ara::core::Array<int, 3> arr = {1, 2, 3};
    ara::core::Array<int, 3> exparr = {3, 2, 1};
    decltype(arr)::reverse_iterator i = arr.rbegin();
    decltype(arr)::reverse_iterator l = arr.rend();

    const ara::core::Array<int, 3>& FUN = arr;
    decltype(arr)::const_reverse_iterator ci = FUN.rbegin();
    decltype(arr)::const_reverse_iterator cl = FUN.rend();

    while (i < l) {
        for (auto it = exparr.begin(); it != exparr.end(); it++) {
            EXPECT_EQ(*i, *it);
            ++i;
        }
    }

    while (ci < cl) {
        for (auto it = exparr.begin(); it != exparr.end(); it++) {
            EXPECT_EQ(*ci, *it);
            ++ci;
        }
    }
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of Array cbegin iterator.
/// @endverbatim

TEST(ArrayTest, cbeginTest) {
    ara::core::Array<int, 3> arr = {1, 2, 3};
    decltype(arr)::const_iterator ci = arr.cbegin();
    EXPECT_EQ(1, *ci);
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of Array cend iterator.
/// @endverbatim

TEST(ArrayTest, cendTest) {
    ara::core::Array<int, 3> arr = {1, 2, 3};
    decltype(arr)::const_iterator cl = arr.cend();
    EXPECT_EQ(3, *(cl - 1));
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of Array crbegin iterator.
/// @endverbatim

TEST(ArrayTest, crbeginTest) {
    ara::core::Array<int, 3> arr = {1, 2, 3};
    decltype(arr)::const_reverse_iterator ci = arr.crbegin();
    EXPECT_EQ(3, *ci);
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behaviour of Array crend iterator.
/// @endverbatim

TEST(ArrayTest, crendTest) {
    ara::core::Array<int, 3> arr = {1, 2, 3};
    ara::core::Array<int, 3> exparr = {3, 2, 1};
    decltype(arr)::const_reverse_iterator ci = arr.crbegin();
    decltype(arr)::const_reverse_iterator cl = arr.crend();

    while (ci < cl) {
        for (auto it = exparr.begin(); it != exparr.end(); it++) {
            EXPECT_EQ(*ci, *it);
            ++ci;
        }
    }
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the accessed value through get() is Ith element of Array.
///
/// @endverbatim

TEST(ArrayTest, Get_lvalue_mutable) {
    ara::core::Array<int, 4> array{5, 6, 7, 8};

    int& element1 = ara::core::get<0>(array);
    int& element2 = ara::core::get<1>(array);
    int& element3 = ara::core::get<2>(array);
    int& element4 = ara::core::get<3>(array);

    EXPECT_THAT(element1, Eq(5));
    EXPECT_THAT(element2, Eq(6));
    EXPECT_THAT(element3, Eq(7));
    EXPECT_THAT(element4, Eq(8));
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the accessed value through get() is Ith element of Array.
///
/// @endverbatim

TEST(ArrayTest, Get_rvalue) {
    ara::core::Array<int, 2> array{5, 8};

    int&& element1 = ara::core::get<0>(std::move(array));
    int&& element2 = ara::core::get<1>(std::move(array));

    EXPECT_THAT(element1, Eq(5));
    EXPECT_THAT(element2, Eq(8));
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if the accessed value through get() is Ith element of Array.
///
/// @endverbatim

TEST(ArrayTest, Get_lvalue_const) {
    static constexpr ara::core::Array<int, 4> const array{5, 8};

    int const& element1 = ara::core::get<0>(array);
    int const& element2 = ara::core::get<1>(array);

    EXPECT_THAT(element1, Eq(5));
    EXPECT_THAT(element2, Eq(8));
}

namespace testFixture {
constexpr int exception_code = 17;
struct A {
    A& operator=(const A&) {
        throw exception_code;
    }
};
}  // namespace testFixture

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that the contents of Array instances are not swappable.
///
/// @endverbatim

TEST(ArrayTest, NotSwappable) {
    ara::core::Array<testFixture::A, 1> array1{};
    ara::core::Array<testFixture::A, 1> array2{};
    EXPECT_FALSE(ara::core::internal::adl::is_nothrow_swappable<testFixture::A>::value);
    try {
        array1.swap(array2);  // Throws if element assignment operation throws,
        FAIL();
    } catch (int x) {
        EXPECT_EQ(testFixture::exception_code, x);  // Validate the value thrown by swap()
        SUCCEED();
    }
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that an Array element can be accessed using operator[]
///
/// @endverbatim

TEST(ArrayTest, subscript_operator) {
    ara::core::Array<int, 4> arr{2, 4, 6, 8};
    EXPECT_EQ(4, arr[1]);

    arr[1] = 3;
    EXPECT_EQ(3, arr[1]);

    ara::core::Array<int, 4> const arrc{2, 4, 6, 8};
    EXPECT_EQ(2, arrc[0]);
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that an Array element can be accessed using front()
///
/// @endverbatim

TEST(ArrayTest, access_first) {
    ara::core::Array<int, 4> arr{2, 4, 6, 8};
    EXPECT_EQ(2, arr.front());

    arr.front() = 3;
    EXPECT_EQ(3, arr.front());

    ara::core::Array<int, 4> const arrc{2, 4, 6, 8};
    EXPECT_EQ(2, arrc.front());
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that an Array element can be accessed using back()
///
/// @endverbatim

TEST(ArrayTest, access_last) {
    ara::core::Array<int, 4> arr{2, 4, 6, 8};
    EXPECT_EQ(8, arr.back());

    arr.back() = 7;
    EXPECT_EQ(7, arr.back());

    ara::core::Array<int, 4> const arrc{2, 4, 6, 8};
    EXPECT_EQ(8, arrc.back());
}

/// @addtogroup Array_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that an Array element can be accessed using data()
///
/// @endverbatim

TEST(ArrayTest, access_data_pointer) {
    ara::core::Array<int, 4> arr{2, 4, 6, 8};
    EXPECT_EQ(2, *arr.data());

    arr.front() = 1;
    EXPECT_EQ(1, *arr.data());

    ara::core::Array<int, 4> const arrc{2, 4, 6, 8};
    EXPECT_EQ(2, *arrc.data());
}
