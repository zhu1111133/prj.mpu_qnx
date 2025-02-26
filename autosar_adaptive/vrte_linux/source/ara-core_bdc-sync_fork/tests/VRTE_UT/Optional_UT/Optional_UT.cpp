/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2022. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 *its contents to others without explicit authorization is prohibited. Offenders will be held liable
 *for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 *model or design.
 *
 **********************************************************************************************************************
 */

#include "ara/core/internal/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <string>
#include <type_traits>
#include <vector>

#include "ara/core/string_view.h"
#include "ara/core/error_code.h"
#include "ara/core/core_error_domain.h"
#include "ara/core/exception.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>
EXCLUDE_COVERAGE_END


#include "ara/core/optional_error.h"
#include "ara/core/utility.h"

#define constexpr
#include "ara/core/optional.h"
#undef constexpr

using namespace ara::core;
using namespace ::testing;

/// @brief Unit Test of class Optional
///
/// @defgroup Optional_Unit_Test Optional Unit Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: AOptional
///     :id: TS_UNIT_OPTIONAL
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_OPTIONAL
///     :tests: SC_ARA_CORE_Optional, SWS_CORE_01033, SWS_CORE_01096
///
///     **Test Scope**
///
///     | Verify the behaviour of Optional class. This tests all elements and methods of the class.
///
///     **Test Design**
///
///     | Googletest Framework is used.
///
///     **Expected Test Result**
///
///     | All test-cases must pass successfully, without reporting any errors.
///
///     .. doxygengroup:: Optional_UT_Test_Cases
///         :project: ara-core
/// @endverbatim

class AOptional : public Test {
   public:
    ara::core::Optional<int> p1_instance = 1;
    ara::core::Optional<int> p2_instance = 2;
    ara::core::Optional<int> p3_instance;
    ara::core::Optional<int> p4_instance;
};

class AOptionalErrorDomain : public Test {
   public:
    ara::core::OptionalErrorDomain OptionalErrorDomain_instance;
};

TEST_F(AOptional, is_copy_constructable) {
    ara::core::Optional<int> a = 1;
    ara::core::Optional<int> b = a;
    ASSERT_EQ(1, *b);
}

TEST_F(AOptional, is_copy_constructable_from_nullopt) {
    ara::core::Optional<int> a = ara::core::nullopt;
    ara::core::Optional<int> b = a;
    ASSERT_EQ(b.has_value(), false);
}

TEST_F(AOptional, is_nullopt_constructable) {
    ara::core::Optional<char> p5_instance = ara::core::nullopt;
    ASSERT_EQ(false, p5_instance.has_value());
}

TEST_F(AOptional, is_xvalue_constructable) {
    int intVal = 10;
    ara::core::Optional<int> p5_instance{(std::move(intVal))};
    ASSERT_EQ(10, *p5_instance);
}

TEST_F(AOptional, is_inplace_construcable) {
    ara::core::Optional<std::string> p5_instance{ara::core::in_place, 3u, 'S'};
    ASSERT_EQ("SSS", *p5_instance);
}

TEST_F(AOptional, is_inplace_construcable_w_alloc) {
    std::vector<int> v = {7, 8, 9, 10};
    std::allocator<int> alloc;
    ara::core::Optional<std::vector<int>> p5_instance{ara::core::in_place, v, alloc};
    int num = 7;
    for (int x : *p5_instance) {
        ASSERT_EQ(num, x);
        num++;
    }
}

TEST_F(AOptional, is_inplace_construcable_w_init_list) {
    ara::core::Optional<std::string> p5_instance{ara::core::in_place, {'s', 't', 'r', 'i', 'n', 'g'}};
    ASSERT_EQ("string", *p5_instance);
}

TEST_F(AOptional, nullopt_equal_op_test) {
    bool result = (nullopt == p3_instance);
    bool result1 = (nullopt == p1_instance);
    ASSERT_EQ(true, result);
    ASSERT_EQ(false, result1);
}

TEST_F(AOptional, nullopt_notequal_op_test) {
    bool result = (nullopt != p3_instance);
    bool result1 = (nullopt != p1_instance);
    ASSERT_EQ(false, result);
    ASSERT_EQ(true, result1);
}

TEST_F(AOptional, nullopt_less_op_test) {
    bool result = (nullopt < p3_instance);
    bool result1 = (nullopt < p1_instance);
    ASSERT_EQ(false, result);
    ASSERT_EQ(true, result1);
}

TEST_F(AOptional, nullopt_lessequal_op_test) {
    bool result = (nullopt <= p3_instance);
    bool result1 = (p1_instance <= nullopt);
    ASSERT_EQ(true, result);
    ASSERT_EQ(false, result1);
}

TEST_F(AOptional, nullopt_greater_op_test) {
    bool result = (nullopt > p3_instance);
    bool result1 = (nullopt > p1_instance);
    ASSERT_EQ(false, result);
    ASSERT_EQ(false, result1);
}

TEST_F(AOptional, nullopt_greaterequal_op_test) {
    bool result = (nullopt >= p3_instance);
    bool result1 = (nullopt >= p1_instance);
    ASSERT_EQ(true, result);
    ASSERT_EQ(false, result1);
}

TEST_F(AOptional, T_equal_op_test) {
    bool result = (1 == p1_instance);
    bool result1 = (1 == p2_instance);
    ASSERT_EQ(true, result);
    ASSERT_EQ(false, result1);
}

TEST_F(AOptional, T_notequal_op_test) {
    bool result = (2 != p1_instance);
    bool result1 = (2 != p2_instance);
    ASSERT_EQ(true, result);
    ASSERT_EQ(false, result1);
}

TEST_F(AOptional, T_greater_op_test) {
    bool result = (2 > p1_instance);
    bool result1 = (1 > p2_instance);
    ASSERT_EQ(true, result);
    ASSERT_EQ(false, result1);
}

TEST_F(AOptional, T_greaterequal_op_test) {
    bool result = (1 >= p1_instance);
    bool result1 = (1 >= p2_instance);
    ASSERT_EQ(true, result);
    ASSERT_EQ(false, result1);
}

TEST_F(AOptional, T_less_op_test) {
    bool result = (0 < p1_instance);
    bool result1 = (3 < p2_instance);
    ASSERT_EQ(true, result);
    ASSERT_EQ(false, result1);
}

TEST_F(AOptional, T_lessequal_op_test) {
    bool result = (p1_instance <= 2);
    bool result1 = (p2_instance <= 1);
    ASSERT_EQ(true, result);
    ASSERT_EQ(false, result1);
}

TEST_F(AOptional, assign_test1) {
    p1_instance = p2_instance;
    ASSERT_EQ(2, *p1_instance);
}

TEST_F(AOptional, assign_test2) {
    p1_instance = std::move(p2_instance);
    ASSERT_EQ(2, *p1_instance);
}

TEST_F(AOptional, assign_test3) {
    p3_instance = 1;
    ASSERT_EQ(1, *p3_instance);
}

TEST_F(AOptional, assign_test4) {
    p1_instance = p3_instance;
    ASSERT_EQ(false, p1_instance.has_value());
}

TEST_F(AOptional, assign_test5) {
    p1_instance = std::move(p3_instance);
    ASSERT_EQ(false, p1_instance.has_value());
}

TEST_F(AOptional, is_assigned_itself) {
    ara::core::Optional<int> o1{1};
    auto&& o2 = o1;
    o1 = o2;
    ASSERT_EQ(std::addressof(o1), std::addressof(o2));
    ASSERT_EQ(o1.has_value(), o2.has_value());
}

TEST_F(AOptional, swap_test1) {
    /* p1: valid num, p2: valid num */
    p1_instance.swap(p2_instance);
    ASSERT_EQ(2, *p1_instance);
    ASSERT_EQ(1, *p2_instance);
}

TEST_F(AOptional, swap_test2) {
    /* p3: invalid, p4: invalid */
    p3_instance.swap(p4_instance);
    ASSERT_EQ(false, p3_instance.has_value());
    ASSERT_EQ(false, p4_instance.has_value());
}

TEST_F(AOptional, swap_test3) {
    /* p1: valid, p3: invalid */
    p1_instance.swap(p3_instance);
    ASSERT_EQ(false, p1_instance.has_value());
    ASSERT_EQ(1, *p3_instance);
}

TEST_F(AOptional, swap_test4) {
    /* p3: invalid, p1: valid */
    p3_instance.swap(p1_instance);
    ASSERT_EQ(false, p1_instance.has_value());
    ASSERT_EQ(1, *p3_instance);
}

TEST_F(AOptional, reset_test) {
    p1_instance.reset();
    ASSERT_EQ(false, p1_instance.has_value());
}

TEST_F(AOptional, deref_test) {
    ASSERT_EQ(1, *p1_instance);
}

TEST_F(AOptional, value_or_test) {
    ASSERT_EQ(1, p1_instance.value_or(-1));
    ASSERT_EQ(-1, p3_instance.value_or(-1));
    ASSERT_EQ(1, std::move(p1_instance).value_or(-1));
    ASSERT_EQ(-1, std::move(p3_instance).value_or(-1));
}

TEST_F(AOptional, has_value_test) {
    ASSERT_EQ(true, p1_instance.has_value());
    ASSERT_EQ(false, p3_instance.has_value());
}

TEST_F(AOptional, equal_test) {
    ara::core::Optional<int> p5 = 1;

    ASSERT_EQ(true, p1_instance == p5);
    ASSERT_EQ(false, p1_instance == p2_instance);
}

TEST_F(AOptional, equal_nullopt_test) {
    ASSERT_EQ(false, p1_instance == nullopt);
    ASSERT_EQ(true, p3_instance == nullopt);
}

TEST_F(AOptional, equal_T_test) {
    ASSERT_EQ(true, p1_instance == 1);
    ASSERT_EQ(false, 1 == p2_instance);
    ASSERT_EQ(false, p3_instance == 1);
    ASSERT_EQ(false, 1 == p3_instance);
}

TEST_F(AOptional, not_equal_test) {
    ara::core::Optional<int> p5 = 1;

    ASSERT_EQ(true, p1_instance != p2_instance);
    ASSERT_EQ(false, p1_instance != p5);
}

TEST_F(AOptional, not_equal_nullopt_test) {
    ASSERT_EQ(true, p1_instance != nullopt);
    ASSERT_EQ(true, nullopt != p1_instance);
    ASSERT_EQ(false, p3_instance != nullopt);
    ASSERT_EQ(false, nullopt != p3_instance);
}

TEST_F(AOptional, not_equal_T_test) {
    ASSERT_EQ(true, p1_instance != 2);
    ASSERT_EQ(true, 2 != p1_instance);
    ASSERT_EQ(true, p3_instance != 2);
    ASSERT_EQ(true, 2 != p3_instance);
}

TEST_F(AOptional, less_test) {
    ASSERT_EQ(true, p1_instance < p2_instance);
    ASSERT_EQ(false, p1_instance < p3_instance);
    ASSERT_EQ(true, p3_instance < p1_instance);
}

TEST_F(AOptional, less_nullopt_test) {
    ASSERT_EQ(false, p1_instance < nullopt);
    ASSERT_EQ(false, p3_instance < nullopt);
    ASSERT_EQ(true, nullopt < p1_instance);
    ASSERT_EQ(false, nullopt < p3_instance);
}

TEST_F(AOptional, less_T_test) {
    ASSERT_EQ(true, p1_instance < 2);
    ASSERT_EQ(true, 0 < p1_instance);
    ASSERT_EQ(true, p3_instance < 2);
    ASSERT_EQ(false, 0 < p3_instance);
}

TEST_F(AOptional, less_equal_test) {
    ara::core::Optional<int> p5 = 1;

    ASSERT_EQ(true, p1_instance <= p2_instance);
    ASSERT_EQ(true, p1_instance <= p5);
    ASSERT_EQ(false, p2_instance <= p5);
    ASSERT_EQ(false, p1_instance <= p4_instance);
    ASSERT_EQ(true, p4_instance <= p1_instance);
}

TEST_F(AOptional, less_equal_nullopt_test) {
    ASSERT_EQ(false, p1_instance <= nullopt);
    ASSERT_EQ(true, p3_instance <= nullopt);
    ASSERT_EQ(true, nullopt <= p1_instance);
    ASSERT_EQ(true, nullopt <= p3_instance);
}

TEST_F(AOptional, less_equal_T_test) {
    ASSERT_EQ(true, p1_instance <= 2);
    ASSERT_EQ(true, 0 <= p1_instance);
    ASSERT_EQ(true, p3_instance <= 2);
    ASSERT_EQ(false, 0 <= p3_instance);
}

TEST_F(AOptional, greater_test) {
    ASSERT_EQ(false, p1_instance > p2_instance);
    ASSERT_EQ(true, p1_instance > p3_instance);
    ASSERT_EQ(false, p3_instance > p1_instance);
}

TEST_F(AOptional, greater_nullopt_test) {
    ASSERT_EQ(true, p1_instance > nullopt);
    ASSERT_EQ(false, p3_instance > nullopt);
    ASSERT_EQ(false, nullopt > p1_instance);
    ASSERT_EQ(false, nullopt > p3_instance);
}

TEST_F(AOptional, greater_T_test) {
    ASSERT_EQ(true, p1_instance > 0);
    ASSERT_EQ(true, 2 > p1_instance);
    ASSERT_EQ(false, p3_instance > 0);
    ASSERT_EQ(true, 2 > p3_instance);
}

TEST_F(AOptional, greater_equal_test) {
    ara::core::Optional<int> p5 = 1;

    ASSERT_EQ(false, p1_instance >= p2_instance);
    ASSERT_EQ(true, p1_instance >= p5);
    ASSERT_EQ(true, p2_instance >= p5);
    ASSERT_EQ(true, p1_instance >= p4_instance);
    ASSERT_EQ(false, p4_instance >= p1_instance);
}

TEST_F(AOptional, greater_equal_nullopt_test) {
    ASSERT_EQ(true, p1_instance >= nullopt);
    ASSERT_EQ(true, p3_instance >= nullopt);
    ASSERT_EQ(false, nullopt >= p1_instance);
    ASSERT_EQ(true, nullopt >= p3_instance);
}

TEST_F(AOptional, greater_equal_T_test) {
    ASSERT_EQ(true, p1_instance >= 0);
    ASSERT_EQ(true, 2 >= p1_instance);
    ASSERT_EQ(false, p3_instance >= 0);
    ASSERT_EQ(true, 2 >= p3_instance);
}

/// @addtogroup Optional_Unit_test
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: swap_free_test1
///      :id: OPTIONAL_AOPTIONAL_SWAP_FREE_TEST
///
///      **Expected Result:**
///
///      Map Swap overload tested
///
/// @endverbatim

/// @traceid{SWS_CORE_01096}
TEST_F(AOptional, swap_free_test1) {
    /* p1: valid num, p2: valid num */
    ara::core::swap(p1_instance, p2_instance);

    ASSERT_EQ(2, *p1_instance);
    ASSERT_EQ(1, *p2_instance);
}

/// @traceid{SWS_CORE_01096}
TEST_F(AOptional, swaip_free_test2) {
    /* p3: invalid, p4: invalid */
    ara::core::swap(p3_instance, p4_instance);

    ASSERT_EQ(false, p3_instance.has_value());
    ASSERT_EQ(false, p4_instance.has_value());
}

/// @traceid{SWS_CORE_01096}
TEST_F(AOptional, swap_free_test3) {
    /* p1: valid, p3: invalid */
    ara::core::swap(p1_instance, p3_instance);

    ASSERT_EQ(false, p1_instance.has_value());
    ASSERT_EQ(1, *p3_instance);
}

/// @traceid{SWS_CORE_01096}
TEST_F(AOptional, swap_free_test4) {
    /* p3: invalid, p1: valid */
    ara::core::swap(p3_instance, p1_instance);

    ASSERT_EQ(1, *p3_instance);
    ASSERT_EQ(false, p1_instance.has_value());
}

TEST_F(AOptional, arrow_test1) {
    ara::core::Optional<std::string> p("ara-core");
    ASSERT_EQ(8, p->size());
}

TEST_F(AOptional, arrow_test2) {
    const ara::core::Optional<std::string> p("ara-core");
    ASSERT_EQ(8, p->size());
}

TEST_F(AOptional, emplace_test1) {
    ara::core::Optional<std::string> p;
    p.emplace(3u, 'A');
    ASSERT_EQ("AAA", *p);
}

TEST_F(AOptional, emplace_test2) {
    ara::core::Optional<std::vector<int>> p;

    std::allocator<int> alloc;
    p.emplace({3}, alloc);

    for (int x : *p) {
        ASSERT_EQ(3, x);
    }
}

TEST_F(AOptional, emplace_const) {
    ara::core::Optional<const int> p{5};
    p.emplace(6);
    ASSERT_EQ(6, *p);
}

TEST_F(AOptional, make_optional_test) {
    auto p1 = ara::core::make_optional(1);
    ASSERT_EQ(1, *p1);

    auto p2 = ara::core::make_optional<int&>(2);
    ASSERT_EQ(2, *p2);
}

TEST_F(AOptional, in_place_constructor_test) {
    using A = std::pair<int, double>;
    ara::core::Optional<ara::core::Optional<A>> p(in_place, in_place, 1, 2.5);
    ASSERT_EQ(1, (*p)->first);
    ASSERT_EQ(2.5, (*p)->second);

    ara::core::Optional<std::vector<int>> vect(ara::core::in_place, {1, 2, 3, 4, 5});
    ASSERT_EQ(5, vect->size());
}

TEST_F(AOptional, nullopt_t_copy_init) {
    ara::core::Optional<int> a = ara::core::nullopt;
    ASSERT_EQ(false, a.has_value());

    ASSERT_EQ(false, (std::is_same<ara::core::Optional<int>::value_type, ara::core::nullopt_t>::value));
}

struct NonTrivialDtorType {
    ~NonTrivialDtorType() {
        static int i = 0;
        i++;
    }
};
TEST_F(AOptional, nullopt_t_assignment) {
    static_assert(std::is_trivially_destructible<NonTrivialDtorType>::value == false,
                  "The test type should need a dtor");
    ara::core::Optional<NonTrivialDtorType> a{NonTrivialDtorType{}};
    ASSERT_EQ(a.has_value(), true);
    a = ara::core::nullopt;
    ASSERT_EQ(false, a.has_value());
}

TEST_F(AOptional, reset_complex_dtor) {
    static_assert(std::is_trivially_destructible<NonTrivialDtorType>::value == false,
                  "The test type should need a dtor");
    ara::core::Optional<NonTrivialDtorType> a{NonTrivialDtorType{}};
    ASSERT_EQ(a.has_value(), true);
    a.reset();
    ASSERT_EQ(a.has_value(), false);
}

TEST_F(AOptional, is_optional_test) {
    ASSERT_EQ(true, ara::core::is_optional<ara::core::Optional<int>>::value);
}

TEST_F(AOptional, unnamed_namespace_test1) {
    ASSERT_EQ(false, (std::is_convertible<const char*, ara::core::Optional<int>>::value));
    ASSERT_EQ(true, std::is_copy_constructible<ara::core::Optional<int>>::value);
    ASSERT_EQ(true, std::is_move_constructible<ara::core::Optional<int>>::value);
    ASSERT_EQ(false, !is_optional<ara::core::Optional<int>>::value);
    ASSERT_EQ(false, std::is_lvalue_reference<ara::core::Optional<int>>::value);
    ASSERT_EQ(true, !std::is_lvalue_reference<ara::core::Optional<int>>::value);
    ASSERT_EQ(true, std::is_constructible<ara::core::Optional<int>>::value);
}

TEST_F(AOptional, unnamed_namespace_test2) {
    ASSERT_EQ(false,
              (std::is_same<
                  ara::core::Optional<int>::value_type,
                  std::enable_if<!std::is_convertible<const char*, ara::core::Optional<int>>::value>::type>::value));

    ASSERT_EQ(
        true,
        !(std::is_same<ara::core::Optional<int>::value_type,
                       std::enable_if<std::is_copy_constructible<ara::core::Optional<int>>::value>::type>::value));

    ASSERT_EQ(false,
              (std::is_same<ara::core::Optional<int>::value_type,
                            std::enable_if<std::is_move_constructible<ara::core::Optional<int>>::value>::type>::value));

    ASSERT_EQ(true, !(std::is_same<ara::core::Optional<int>::value_type,
                                   std::enable_if<is_optional<ara::core::Optional<int>>::value>::type>::value));

    ASSERT_EQ(false,
              (std::is_same<ara::core::Optional<int>::value_type,
                            std::enable_if<!std::is_lvalue_reference<ara::core::Optional<int>>::value>::type>::value));

    ASSERT_EQ(true,
              !(std::is_same<ara::core::Optional<int>::value_type,
                             std::enable_if<std::is_constructible<ara::core::Optional<int>>::value>::type>::value));
}

TEST_F(AOptional, hash_test) {
    ara::core::Optional<std::string> p1("ara-core");
    ara::core::Optional<std::string> p2("ara-core");
    ara::core::Optional<std::string> p3("ara-core-test");
    ara::core::Optional<std::string> p4;

    hash<ara::core::Optional<std::string>> str_hash_test;

    ASSERT_EQ(str_hash_test(p1), str_hash_test(p2));
    ASSERT_NE(str_hash_test(p1), str_hash_test(p3));
    ASSERT_EQ(0, str_hash_test(p4));
}

/* optional_error.h */
TEST_F(AOptionalErrorDomain, name_test) {
    ASSERT_STREQ("Optional", OptionalErrorDomain_instance.Name());
}

TEST_F(AOptionalErrorDomain, message_test) {
    ASSERT_STREQ("Accessing an optional object that does not contain a value", OptionalErrorDomain_instance.Message(1));
    ASSERT_STREQ("Unknown error", OptionalErrorDomain_instance.Message(2));
}

TEST_F(AOptionalErrorDomain, throwasexception_test) {
    ara::core::ErrorCode const error_code(ara::core::CoreErrc::kInvalidArgument);
    EXPECT_THROW(OptionalErrorDomain_instance.ThrowAsException(error_code), ara::core::OptionalException);
}

TEST(OptionalErrorDomain_Test, GetOptionalDomain_test) {
    ASSERT_STREQ("Optional", ara::core::GetOptionalDomain().Name());
}

TEST(OptionalErrorDomain_Test, MakeErrorCode_test) {
    ara::core::ErrorCode const error_code = MakeErrorCode(optional_errc::bad_access, 245, "");
    ASSERT_EQ("Accessing an optional object that does not contain a value", error_code.Message());
}
