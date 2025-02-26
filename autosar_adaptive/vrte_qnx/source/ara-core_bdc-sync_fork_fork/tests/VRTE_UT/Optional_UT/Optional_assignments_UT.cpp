//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "gtest/gtest.h"

#undef USE_ARA_CORE
#define USE_ARA_CORE true

#if USE_ARA_CORE

#include "ara/core/optional.h"
using namespace ara::core;
#define opt_t Optional

#else

#include <optional>
#define opt_t std::optional
#define nullopt std::nullopt
#define in_place std::in_place

#endif

#include <vector>
#include <tuple>

struct TriviallyMoveAssignable {
    TriviallyMoveAssignable(int j) : i(j) {
    }
    TriviallyMoveAssignable(TriviallyMoveAssignable&&) = default;
    TriviallyMoveAssignable(const TriviallyMoveAssignable& other) : i(other.i) {
    }
    TriviallyMoveAssignable& operator=(const TriviallyMoveAssignable& other) {
        i = other.i;
        return *this;
    }
    TriviallyMoveAssignable& operator=(TriviallyMoveAssignable&&) = default;
    int i;
};

static_assert(std::is_trivially_move_assignable<TriviallyMoveAssignable>::value, "");
static_assert(not std::is_trivially_copy_assignable<TriviallyMoveAssignable>::value, "");

struct TriviallyCopyAssignable {
    TriviallyCopyAssignable(int j) : i(j) {
    }
    TriviallyCopyAssignable(TriviallyCopyAssignable&& other) : i(other.i) {
    }
    TriviallyCopyAssignable(const TriviallyCopyAssignable&) = default;
    TriviallyCopyAssignable& operator=(const TriviallyCopyAssignable&) = default;
    TriviallyCopyAssignable& operator=(TriviallyCopyAssignable&& other) {
        i = other.i;
        return *this;
    }
    int i;
};

static_assert(std::is_trivially_copy_assignable<TriviallyCopyAssignable>::value, "");
static_assert(not std::is_trivially_move_assignable<TriviallyCopyAssignable>::value, "");

namespace core_optional_assignments_ut {
/// @brief Unit/Component/Binary Tests for Optional class assignment functionality
///
/// @page OptionalAssignmentsUnitComponentBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: OptionalAssignmentsTest
///     :id: TS_UT_TS_CT_TS_BT_OPTIONALASSIGNMENTS
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_OPTIONALASSIGNMENTS
///     :tests: SWS_CORE_01033, SWS_AUTOSAR_CORETYPES_EXT_222466, SC_ARA_CORE_RETURN_VALUE, SB_CORETYPES, PUB_CORE_OPTIONAL_INTERFACE
///     :tags: test_req_based, test_interface
///
///     **Test Goal:**
///
///         Verify the behavior of the Optional class assignment functions for different scenarios.
///
///     .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///     **Test Cases:**
///
///         .. doxygenpage:: OptionalAssignmentsUnitComponentBinaryTestCases
///            :project: ara-core
///
/// @endverbatim
/// @}

/// @page OptionalAssignmentsUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of the Optional class copy assignment functions with trivially movable and copyable types.
///
/// *Methods under Test:*
///
/// :cpp:func:`Optional& ara::core::Optional::operator=(const Optional&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_assignments_ut::TEST(OptionalAssignmentsTest, CopyAssignment_TriviallyMoveConstNotTriviallyCopyConst_AllPathsCovered)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ =========================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ =========================================
///     1     Copy assign to an empty Optional             No change in the target Optional.
///     2     Copy assign to a non-empty Optional          No change in the target Optional.
///     3     Copy assign from an empty Optional           No change in the target Optional.
///     4     Copy assign from a non-empty Optional        Value of the target Optional is updated.
///     5     Copy assign from a non-empty Optional to     No change in the target Optional.
///           an empty Optional
/// ========= ============================================ =========================================
///
/// @endverbatim
/// @}
TEST(OptionalAssignmentsTest, CopyAssignment_TriviallyMoveConstNotTriviallyCopyConst_AllPathsCovered) {
    using O = opt_t<TriviallyMoveAssignable>;

    {
        O o1;
        O o2;

        ASSERT_FALSE(o2);
        o2 = o1;
        ASSERT_FALSE(o2);
    }
    {
        O o1;
        O o2(TriviallyMoveAssignable(2));

        ASSERT_TRUE(o2);
        o2 = o1;
        ASSERT_FALSE(o2);
    }
    {
        O o1;
        O o2(TriviallyMoveAssignable(2));

        ASSERT_FALSE(o1);
        o1 = o2;
        ASSERT_TRUE(o1);
        ASSERT_EQ(o1->i, 2);
    }
    {
        O o1;
        O o2(TriviallyMoveAssignable(2));

        ASSERT_TRUE(o2);
        o2 = o1;
        ASSERT_FALSE(o2);
    }
    {
        O o1(TriviallyMoveAssignable(7));
        O o2(TriviallyMoveAssignable(2));

        ASSERT_TRUE(o1);
        o1 = o2;
        ASSERT_TRUE(o1);
        ASSERT_EQ(o1->i, 2);
    }
}

/// @page OptionalAssignmentsUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of the Optional class move assignment functions with trivially movable and copyable types.
///
/// *Methods under Test:*
///
/// :cpp:func:`Optional& ara::core::Optional::operator=(Optional&&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_assignments_ut::TEST(OptionalAssignmentsTest, MoveAssignment_TriviallyMoveConstNotTriviallyCopyConst_AllPathsCovered)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ========================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ========================================
///     1     Move assign to an empty Optional             No change in the target Optional.
///     2     Move assign to a non-empty Optional          No change in the target Optional.
///     3     Move assign from an empty Optional           No change in the target Optional.
///     4     Move assign from a non-empty Optional        Value of the target Optional is updated.
///     5     Move assign from a non-empty Optional to     No change in the target Optional.
///           an empty Optional
/// ========= ============================================ ========================================
///
/// @endverbatim
/// @}
TEST(OptionalAssignmentsTest, MoveAssignment_TriviallyMoveConstNotTriviallyCopyConst_AllPathsCovered) {
    using O = opt_t<TriviallyMoveAssignable>;

    {
        O o1;
        O o2;

        ASSERT_FALSE(o2);
        o2 = std::move(o1);
        ASSERT_FALSE(o2);
    }
    {
        O o1;
        O o2(TriviallyMoveAssignable(2));

        ASSERT_TRUE(o2);
        o2 = std::move(o1);
        ASSERT_FALSE(o2);
    }
    {
        O o1;
        O o2(TriviallyMoveAssignable(2));

        ASSERT_FALSE(o1);
        o1 = std::move(o2);
        ASSERT_TRUE(o1);
        ASSERT_EQ(o1->i, 2);
    }
    {
        O o1;
        O o2(TriviallyMoveAssignable(2));

        ASSERT_TRUE(o2);
        o2 = std::move(o1);
        ASSERT_FALSE(o2);
    }
    {
        O o1(TriviallyMoveAssignable(7));
        O o2(TriviallyMoveAssignable(2));

        ASSERT_TRUE(o1);
        o1 = std::move(o2);
        ASSERT_TRUE(o1);
        ASSERT_EQ(o1->i, 2);
    }
}

/// @page OptionalAssignmentsUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of the Optional class copy assignment functions with trivially copyable and not trivially movable types.
///
/// *Methods under Test:*
///
/// :cpp:func:`Optional& ara::core::Optional::operator=(const Optional&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_assignments_ut::TEST(OptionalAssignmentsTest, CopyAssignment_TriviallyCopyConstNotTriviallyMoveConst_AllPathsCovered)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ========================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ========================================
///     1     Copy assign to an empty Optional             No change in the target Optional.
///     2     Copy assign to a non-empty Optional          No change in the target Optional.
///     3     Copy assign from an empty Optional           No change in the target Optional.
///     4     Copy assign from a non-empty Optional        Value of the target Optional is updated.
///     5     Copy assign from a non-empty Optional to     No change in the target Optional.
///           an empty Optional
/// ========= ============================================ ========================================
///
/// @endverbatim
/// @}
TEST(OptionalAssignmentsTest, CopyAssignment_TriviallyCopyConstNotTriviallyMoveConst_AllPathsCovered) {
    using O = opt_t<TriviallyCopyAssignable>;

    {
        O o1;
        O o2;

        ASSERT_FALSE(o2);
        o2 = o1;
        ASSERT_FALSE(o2);
    }
    {
        O o1;
        O o2(TriviallyCopyAssignable(2));

        ASSERT_TRUE(o2);
        o2 = o1;
        ASSERT_FALSE(o2);
    }
    {
        O o1;
        O o2(TriviallyCopyAssignable(2));

        ASSERT_FALSE(o1);
        o1 = o2;
        ASSERT_TRUE(o1);
        ASSERT_EQ(o1->i, 2);
    }
    {
        O o1;
        O o2(TriviallyCopyAssignable(2));

        ASSERT_TRUE(o2);
        o2 = o1;
        ASSERT_FALSE(o2);
    }
    {
        O o1(TriviallyCopyAssignable(7));
        O o2(TriviallyCopyAssignable(2));

        ASSERT_TRUE(o1);
        o1 = o2;
        ASSERT_TRUE(o1);
        ASSERT_EQ(o1->i, 2);
    }
}

/// @page OptionalAssignmentsUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of the Optional class move assignment functions with trivially copyable and not trivially movable types.
///
/// *Methods under Test:*
///
/// :cpp:func:`Optional& ara::core::Optional::operator=(Optional&&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_assignments_ut::TEST(OptionalAssignmentsTest, MoveAssignment_TriviallyCopyConstNotTriviallyMoveConst_AllPathsCovered)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ========================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ========================================
///     1     Move assign to an empty Optional             No change in the target Optional.
///     2     Move assign to a non-empty Optional          No change in the target Optional.
///     3     Move assign from an empty Optional           No change in the target Optional.
///     4     Move assign from a non-empty Optional        Value of the target Optional is updated.
///     5     Move assign from a non-empty Optional to     No change in the target Optional.
///           an empty Optional
/// ========= ============================================ ========================================
///
/// @endverbatim
/// @}
TEST(OptionalAssignmentsTest, MoveAssignment_TriviallyCopyConstNotTriviallyMoveConst_AllPathsCovered) {
    using O = opt_t<TriviallyCopyAssignable>;

    {
        O o1;
        O o2;

        ASSERT_FALSE(o2);
        o2 = std::move(o1);
        ASSERT_FALSE(o2);
    }
    {
        O o1;
        O o2(TriviallyCopyAssignable(2));

        ASSERT_TRUE(o2);
        o2 = std::move(o1);
        ASSERT_FALSE(o2);
    }
    {
        O o1;
        O o2(TriviallyCopyAssignable(2));

        ASSERT_FALSE(o1);
        o1 = std::move(o2);
        ASSERT_TRUE(o1);
        ASSERT_EQ(o1->i, 2);
    }
    {
        O o1;
        O o2(TriviallyCopyAssignable(2));

        ASSERT_TRUE(o2);
        o2 = std::move(o1);
        ASSERT_FALSE(o2);
    }
    {
        O o1(TriviallyCopyAssignable(7));
        O o2(TriviallyCopyAssignable(2));

        ASSERT_TRUE(o1);
        o1 = std::move(o2);
        ASSERT_TRUE(o1);
        ASSERT_EQ(o1->i, 2);
    }
}

/// @page OptionalAssignmentsUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of the Optional class reset function with trivially destructible and non-trivially destructible types.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::reset() noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_assignments_ut::TEST(OptionalAssignmentsTest, Reset_Optional_IsEmpty)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================== ====================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== ====================================
///     1     Reset an empty Optional with trivially         No change in the target Optional.
///           destructible type
///     2     Reset a non-empty Optional with trivially      The target Optional becomes empty.
///           destructible type
///     3     Reset an empty Optional with non-trivially     No change in the target Optional.
///           destructible type
///     4     Reset a non-empty Optional with non-trivially  The target Optional becomes empty.
///           destructible type
/// ========= ============================================== ====================================
///
/// @endverbatim
/// @}
TEST(OptionalAssignmentsTest, Reset_Optional_IsEmpty) {
    // T is not trivially destructible
    struct T {
        ~T() {}
    };

    using O = opt_t<int>;
    using OT = opt_t<T>;

    ASSERT_TRUE(noexcept(std::declval<O>().reset()));
    ASSERT_TRUE(noexcept(std::declval<OT>().reset()));

    // Test reset using a type which is trivially destructible
    {
        O o{1};
        ASSERT_TRUE(o);
        o.reset();
        ASSERT_FALSE(o);
    }
    {
        O o;
        ASSERT_FALSE(o);
        o.reset();
        ASSERT_FALSE(o);
    }
    // Test reset using a type which is NOT trivially destructible
    {
        OT o{T{}};
        ASSERT_TRUE(o);
        o.reset();
        ASSERT_FALSE(o);
    }
    {
        OT o;
        ASSERT_FALSE(o);
        o.reset();
        ASSERT_FALSE(o);
    }
}

struct assign_tester {
    enum class type {
        none,
        copy,
        copy_assign,
        move,
        moved_from,
        move_assign,
    };
    assign_tester() = default;
    assign_tester(type _t) : t(_t) {}
    assign_tester(assign_tester const&) : t(type::copy) {}
    assign_tester& operator=(assign_tester const&) {
        t = type::copy_assign;
        return *this;
    }
    assign_tester(assign_tester&& other) : t(type::move) {
        other.t = type::moved_from;
    }
    assign_tester& operator=(assign_tester&& other) {
        t = type::move_assign;
        other.t = type::moved_from;
        return *this;
    }

    type t = type::none;
};

/// @page OptionalAssignmentsUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of the Optional class assignment functions with a custom ``assign_tester`` type.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<class U = T, class = std::enable_if_t\<!std::is_same\<Optional\<T>, std::decay_t\<U>>::value && !(std::is_scalar\<T>::value && std::is_same\<T, std::decay_t\<U>>::value) && std::is_constructible\<T, U>::value && std::is_assignable\<T&, U>::value>> Optional& operator=(U&& other)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_assignments_ut::TEST(OptionalAssignmentsTest, Assignment_FromOptional_CorrectConstructorOfTIsUsed)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ===================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ===================================================
///     1     Copy assign from empty Optional to empty     No change in the target Optional.
///           Optional
///     2     Move assign from empty Optional to empty     No change in the target Optional.
///           Optional
///     3     Copy assign from non-empty Optional to       No change in the target Optional.
///           empty Optional
///     4     Copy assign from non-empty Optional to       Both source and target Optionals become empty.
///           non-empty Optional
///     5     Move assign from non-empty Optional to       Both source and target Optionals become empty.
///           empty Optional
///     6     Move assign from non-empty Optional to       Both source and target Optionals become empty.
///           non-empty Optional
///     7     Copy assign from non-empty Optional to       Both source and target Optionals become non-empty.
///           non-empty Optional
///     8     Copy assign from non-empty Optional to       Both source and target Optionals become non-empty.
///           empty Optional
///     9     Move assign from non-empty Optional to       Both source and target Optionals become non-empty.
///           non-empty Optional
///    10     Move assign from non-empty Optional to       Both source and target Optionals become non-empty.
///           empty Optional
/// ========= ============================================ ===================================================
///
/// @endverbatim
/// @}
TEST(OptionalAssignmentsTest, Assignment_FromOptional_CorrectConstructorOfTIsUsed) {
    using OT = opt_t<assign_tester>;
    using T = assign_tester::type;
    {
        OT o;
        OT p(assign_tester{});
        p = o;
        ASSERT_FALSE(o);
        ASSERT_FALSE(p);
    }
    {
        OT o;
        OT p(assign_tester{});
        p = std::move(o);
        ASSERT_FALSE(o);
        ASSERT_FALSE(p);
    }
    {
        OT o(assign_tester{});
        OT p;
        p = o;
        ASSERT_TRUE(o);
        ASSERT_TRUE(p);
        ASSERT_EQ(p->t, T::copy);
    }
    {
        OT o(assign_tester{});
        OT p(o);
        ASSERT_TRUE(o);
        ASSERT_TRUE(p);
        ASSERT_EQ(p->t, T::copy);
    }
    {
        OT o(assign_tester{});
        OT p;
        p = std::move(o);
        ASSERT_TRUE(o);
        ASSERT_EQ(o->t, T::moved_from);
        ASSERT_TRUE(p);
        ASSERT_EQ(p->t, T::move);
    }
    {
        OT o(assign_tester{});
        OT p{std::move(o)};
        ASSERT_TRUE(o);
        ASSERT_EQ(o->t, T::moved_from);
        ASSERT_TRUE(p);
        ASSERT_EQ(p->t, T::move);
    }

    // With initialized p
    {
        OT o(assign_tester{});
        OT p(assign_tester{});
        p = o;
        ASSERT_TRUE(o);
        ASSERT_TRUE(p);
        ASSERT_EQ(p->t, T::copy_assign);
    }
    {
        OT o(assign_tester{});
        OT p(assign_tester{});
        p = std::move(o);
        ASSERT_TRUE(o);
        ASSERT_EQ(o->t, T::moved_from);
        ASSERT_TRUE(p);
        ASSERT_EQ(p->t, T::move_assign);
    }
}

/// @page OptionalAssignmentsUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of the Optional class assignment functions with a custom assign_tester type and primitive types.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<class U = T, class = std::enable_if_t\<!std::is_same\<Optional\<T>, std::decay_t\<U>>::value && !(std::is_scalar\<T>::value && std::is_same\<T, std::decay_t\<U>>::value) && std::is_constructible\<T, U>::value && std::is_assignable\<T&, U>::value>> Optional& operator=(U&& other)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_assignments_ut::TEST(OptionalAssignmentsTest, Assignment_FromType_CorrectConstructorOfTIsUsed)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================== =============================================================
/// Test Step Description                                    Expected Result
/// ========= ============================================== =============================================================
///     1     Copy assign from primitive type to empty       The target Optional becomes non-empty with the copied value.
///           Optional
///     2     Copy assign from primitive type to non-empty   The target Optional becomes non-empty with the copied value.
///           Optional
///     3     Move assign from primitive type to empty       The target Optional becomes non-empty with the moved value.
///           Optional
///     4     Move assign from primitive type to non-empty   The target Optional becomes non-empty with the moved value.
///           Optional
///     5     Copy assign from empty Optional to empty       No change in the target Optional.
///           Optional
///     6     Copy assign from primitive type to empty       The target Optional becomes non-empty with the copied value.
///           Optional
///     7     Copy assign from primitive type to non-empty   The target Optional becomes non-empty with the copied value.
///           Optional
///     8     Move assign from empty Optional to empty       No change in the target Optional.
///           Optional
///     9     Move assign from primitive type to empty       The target Optional becomes non-empty with the moved value.
///           Optional
///    10     Move assign from primitive type to non-empty   The target Optional becomes non-empty with the moved value.
///           Optional
/// ========= ============================================== =============================================================
///
/// @endverbatim
/// @}
TEST(OptionalAssignmentsTest, Assignment_FromType_CorrectConstructorOfTIsUsed) {
    using OT = opt_t<assign_tester>;
    using T = assign_tester::type;
    {
        assign_tester o;
        OT p;
        p = o;
        ASSERT_TRUE(p);
        ASSERT_EQ(p->t, T::copy);
    }
    {
        assign_tester o;
        OT p(o);
        ASSERT_TRUE(p);
        ASSERT_EQ(p->t, T::copy);
    }
    {
        assign_tester o;
        OT p;
        p = std::move(o);
        ASSERT_EQ(o.t, T::moved_from);
        ASSERT_TRUE(p);
        ASSERT_EQ(p->t, T::move);
    }
    {
        assign_tester o;
        OT p{std::move(o)};
        ASSERT_EQ(o.t, T::moved_from);
        ASSERT_TRUE(p);
        ASSERT_EQ(p->t, T::move);
    }

    // With initialized p
    {
        assign_tester o;
        OT p(assign_tester{});
        p = o;
        ASSERT_TRUE(p);
        ASSERT_EQ(p->t, T::copy_assign);
    }
    {
        assign_tester o;
        OT p(assign_tester{});
        p = std::move(o);
        ASSERT_EQ(o.t, T::moved_from);
        ASSERT_TRUE(p);
        ASSERT_EQ(p->t, T::move_assign);
    }
}

/// @page OptionalAssignmentsUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of the Optional class assignment functions from nullopt with primitive and custom types.
///
/// *Methods under Test:*
///
/// :cpp:func:`Optional& ara::core::Optional::operator=(nullopt_t)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_assignments_ut::TEST(OptionalAssignmentsTest, Assignment_FromNullopt_OptionalIsUninitialized)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ===============================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ===============================================================
///     1     Copy assign from nullopt to non-empty        The target Optional becomes empty.
///           Optional
///     2     Copy assign from nullopt to empty Optional   No change in the target Optional.
///     3     Copy assign from primitive type to empty     The target Optional becomes non-empty with the copied value.
///           Optional
///     4     Copy assign from primitive type to non-empty The target Optional becomes non-empty with the copied value.
///           Optional
///     5     Move assign from nullopt to non-empty        The target Optional becomes empty.
///           Optional
///     6     Move assign from nullopt to empty Optional   No change in the target Optional.
///     7     Move assign from primitive type to empty     The target Optional becomes non-empty with the moved value.
///           Optional
///     8     Move assign from primitive type to non-empty The target Optional becomes non-empty with the moved value.
///           Optional
/// ========= ============================================ ===============================================================
///
/// @endverbatim
/// @}
TEST(OptionalAssignmentsTest, Assignment_FromNullopt_OptionalIsUninitialized) {
    {
        opt_t<int> o(1);
        ASSERT_TRUE(o);
        o = nullopt;
        ASSERT_FALSE(o);
    }
    {
        opt_t<int> o;
        ASSERT_FALSE(o);
        o = nullopt;
        ASSERT_FALSE(o);
    }
}

/// @page OptionalAssignmentsUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of the Optional class assignment functions with integer values.
///
/// *Methods under Test:*
///
/// :cpp:func:`Optional& ara::core::Optional::operator=(const Optional&)`
///
/// :cpp:func:`Optional& ara::core::Optional::operator=(Optional&&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_assignments_ut::TEST(OptionalAssignmentsTest, Assignment_FromOptionalInt_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ======================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ======================================================
///     1     Copy assign from non-empty Optional to       Both source and target Optionals have the same value.
///           non-empty Optional
///     2     Move assign from non-empty Optional to       Both source and target Optionals have the same value.
///           non-empty Optional
/// ========= ============================================ ======================================================
///
/// @endverbatim
/// @}
TEST(OptionalAssignmentsTest, Assignment_FromOptionalInt_Success) {
    using O = opt_t<int>;

    {
        O o1{1};
        O o2;
        o2 = o1;
        ASSERT_EQ(o1, o2);
    }
    {
        O o1{1};
        O o2;
        O o3;
        o2 = o1;
        o3 = std::move(o1);
        ASSERT_EQ(o1, o3);
    }
}

/// @page OptionalAssignmentsUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of the Optional class copy assignment functions with user-defined struct types.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<class U = T, class = std::enable_if_t\<!std::is_same\<Optional\<T>, std::decay_t\<U>>::value && !(std::is_scalar\<T>::value && std::is_same\<T, std::decay_t\<U>>::value) && std::is_constructible\<T, U>::value && std::is_assignable\<T&, U>::value>> Optional& operator=(U&& other)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_assignments_ut::TEST(OptionalAssignmentsTest, Assignment_FromStruct_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ========================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ========================================
///     1     Copy assign to an empty Optional             No change in the target Optional.
///     2     Copy assign to a non-empty Optional          Value of the target Optional is updated.
///     3     Copy assign from an empty Optional           No change in the target Optional.
///     4     Copy assign from a non-empty Optional        Value of the target Optional is updated.
///     5     Copy assign from a non-empty Optional to     Value of the target Optional is updated.
///           an empty Optional
/// ========= ============================================ ========================================
///
/// @endverbatim
/// @}
TEST(OptionalAssignmentsTest, Assignment_FromStruct_Success) {
    struct Foo {
        Foo(int x) : _x(x) {
        }
        int _x;
    };
    {
        Foo f(1);
        Foo f2(2);
        opt_t<Foo> o1;
        ASSERT_FALSE(o1);
        o1 = f;
        ASSERT_TRUE(o1);
        ASSERT_EQ(1, o1->_x);

        opt_t<Foo> o2 = f;
        ASSERT_TRUE(o2);
        ASSERT_EQ(1, o2->_x);
        o2 = f2;
        ASSERT_TRUE(o2);
        ASSERT_EQ(2, o2->_x);
    }
    {
        Foo f(1);
        Foo f2(2);
        opt_t<Foo> o1;
        ASSERT_FALSE(o1);
        o1 = std::move(f);
        ASSERT_TRUE(o1);
        ASSERT_EQ(1, o1->_x);

        opt_t<Foo> o2 = f;
        ASSERT_TRUE(o2);
        ASSERT_EQ(1, o2->_x);
        o2 = std::move(f2);
        ASSERT_TRUE(o2);
        ASSERT_EQ(2, o2->_x);
    }
}

/// @page OptionalAssignmentsUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of the Optional class copy assignment functions with conversion from double to int.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<class U, class = std::enable_if_t\<std::is_constructible\<T, const U&>::value && std::is_assignable\<T&, const U&>::value && !internal::ConstructibleFrom\<T, Optional\<U>>::value && !internal::AssignableFrom\<T, Optional\<U>>::value>> Optional& operator=(const Optional\<U>& other)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_assignments_ut::TEST(OptionalAssignmentsTest, CopyAssignment_DoubleToInt_SuccessWithWarning)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ================================================= ============================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= ============================================
///     1     Copy assign from double to int,                   The target Optional is updated with values,
///           both source and target containing values,         and a warning is issued.
///     2     Copy assign from double to int,                   The target Optional is updated with values,
///           source with value and target empty,               and a warning is issued.
///     3     Copy assign from double to int with warning,      The target Optional is not updated,
///           source empty and target with value.               and a warning is issued.
/// ========= ================================================= ============================================
///
/// @endverbatim
/// @}
TEST(OptionalAssignmentsTest, CopyAssignment_DoubleToInt_SuccessWithWarning) {
    // These lines will emit a conversion warning when we use our own header.
    // Using the system <optional> header, no warning is emitted, but only
    // because warnings for system headers are suppressed by default.
    {
        opt_t<int> o(1);
        opt_t<double> o2(3.0);
        o = o2;
        ASSERT_TRUE(o);
        ASSERT_EQ(3.0, *o);
    }
    {
        opt_t<int> o;
        opt_t<double> o2(3.0);
        o = o2;
        ASSERT_TRUE(o);
        ASSERT_EQ(3.0, *o);
    }
    {
        opt_t<int> o(1);
        opt_t<double> o2;
        o = o2;
        ASSERT_FALSE(o);
    }
}

/// @page OptionalAssignmentsUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of the Optional class move assignment functions with conversion from double to int.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<class U, class = std::enable_if_t\<std::is_constructible\<T, const U&>::value && std::is_assignable\<T&, const U&>::value && !internal::ConstructibleFrom\<T, Optional\<U>>::value && !internal::AssignableFrom\<T, Optional\<U>>::value>> Optional& operator=(Optional\<U>&& other)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_assignments_ut::TEST(OptionalAssignmentsTest, MoveAssignment_DoubleToInt_SuccessWithWarning)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ================================================= ============================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= ============================================
///     1     Move assign from double to int,                   The target Optional is updated with values,
///           both source and target containing values,         and a warning is issued.
///     2     Move assign from double to int,                   The target Optional is updated with values,
///           source with value and target empty,               and a warning is issued.
///     3     Move assign from double to int with warning,      The target Optional is not updated,
///           source empty and target with value.               and a warning is issued.
/// ========= ================================================= ============================================
///
/// @endverbatim
/// @}
TEST(OptionalAssignmentsTest, MoveAssignment_DoubleToInt_SuccessWithWarning) {
    // These lines will emit a conversion warning when we use our own header.
    // Using the system <optional> header, no warning is emitted, but only
    // because warnings for system headers are suppressed by default.
    {
        opt_t<int> o(1);
        opt_t<double> o2(3.0);
        o = std::move(o2);
        ASSERT_TRUE(o);
        ASSERT_EQ(3.0, *o);
    }
    {
        opt_t<int> o;
        opt_t<double> o2(3.0);
        o = std::move(o2);
        ASSERT_TRUE(o);
        ASSERT_EQ(3.0, *o);
    }
    {
        opt_t<int> o(1);
        opt_t<double> o2;
        o = std::move(o2);
        ASSERT_FALSE(o);
    }
}

struct il_args_struct {
    std::vector<int> v;
    std::tuple<int, int> t;
    template <class... Args>
    il_args_struct(std::initializer_list<int> il, Args&&... args) : v(il), t(std::forward<Args>(args)...) {
    }
};

/// @page OptionalAssignmentsUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Verify the behavior of the Optional class emplace function with integer types.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::emplace(Args&&... args)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::emplace(std::initializer_list<U> il, Args&&... args)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_assignments_ut::TEST(OptionalAssignmentsTest, Emplace_Int_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ========================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ========================================
///     1     Emplace in an empty Optional with default    Value of the target Optional is updated.
///     2     Emplace in a non-empty Optional with value   Value of the target Optional is updated.
///     3     Emplace in an empty Optional with argument   Value of the target Optional is updated.
///     4     Emplace in a non-empty Optional with value   Value of the target Optional is updated.
///     5     Emplace in an empty Optional with argument   Value of the target Optional is updated.
/// ========= ============================================ ========================================
///
/// @endverbatim
/// @}
TEST(OptionalAssignmentsTest, Emplace_Int_Success) {
    using O = opt_t<int>;
    {
        O o;
        o.emplace();
        ASSERT_TRUE(o);
        ASSERT_EQ(0, *o);
    }
    {
        O o {in_place, 1};
        o.emplace();
        ASSERT_TRUE(o);
        ASSERT_EQ(0, *o);
    }
    {
        O o;
        o.emplace(1);
        ASSERT_TRUE(o);
        ASSERT_EQ(1, *o);
    }
    {
        O o {in_place, 1};
        o.emplace(2);
        ASSERT_TRUE(o);
        ASSERT_EQ(2, *o);
    }
    {
        opt_t<il_args_struct> o;
        o.emplace({1, 2}, 3, 4);

        ASSERT_TRUE(o);
        ASSERT_EQ((o->v)[0], 1);
        ASSERT_EQ((o->v)[1], 2);
        ASSERT_EQ(std::get<0>(o->t), 3);
        ASSERT_EQ(std::get<1>(o->t), 4);
    }
    {
        opt_t<il_args_struct> o;
        o.emplace({1});
        ASSERT_EQ((o->v)[0], 1);
        ASSERT_EQ(std::get<0>(o->t), 0);
        ASSERT_EQ(std::get<1>(o->t), 0);
    }
}

}  // namespace core_optional_assignments_ut
