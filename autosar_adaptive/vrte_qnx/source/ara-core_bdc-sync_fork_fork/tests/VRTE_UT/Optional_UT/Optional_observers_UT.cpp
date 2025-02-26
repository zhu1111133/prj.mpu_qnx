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
#include <type_traits>

#undef USE_ARA_CORE
#define USE_ARA_CORE true

#if USE_ARA_CORE

#include "ara/core/optional.h"
using namespace ara::core;
#define opt_t Optional

#else

#include <optional>
using namespace std;
#define opt_t optional

#endif

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

struct S {
    int i;
};

namespace core_optional_observers_ut {
/// @brief Unit/Component/Binary Tests for Optional class observer functionality
///
/// @page OptionalObserversUnitComponentBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: OptionalObserversTest
///     :id: TS_UT_TS_CT_TS_BT_OPTIONALOBSERVERS
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_OPTIONALOBSERVERS
///     :tests: SWS_CORE_01033, SWS_AUTOSAR_CORETYPES_EXT_222466, SC_ARA_CORE_RETURN_VALUE, SB_CORETYPES, PUB_CORE_OPTIONAL_INTERFACE
///     :tags: test_req_based, test_interface, test_fault_inj
///
///     **Test Goal:**
///
///         Verify the behavior of the Optional class observer functions for different scenarios using both lvalue and rvalue operands.
///
///     .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///     **Test Cases:**
///
///         .. doxygenpage:: OptionalObserversUnitComponentBinaryTestCases
///            :project: ara-core
///
/// @endverbatim
/// @}

/// @page OptionalObserversUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class observer functions with empty Optional.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::operator->() const
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::operator->()
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::operator*() const&
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::operator*() &
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::operator*() &&
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::operator*() const&&
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_observers_ut::TEST(OptionalObserversTest, AccessOperators_EmptyOptional_Aborts)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Fault Injection & Interface based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ================================================= =========================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= =========================================
///     1     Access operator-> and operator* on empty Optional Aborts with uninitialized Optional error.
/// ========= ================================================= =========================================
///
/// @endverbatim
/// @}
TEST(OptionalObserversTest, AccessOperators_EmptyOptional_Aborts) {
    signal(SIGABRT, &abort_handler);

    opt_t<S> o;
    const opt_t<S> o2;

    EXPECT_EXIT(o->i, testing::KilledBySignal(SIGABRT), ".*\\[core-types\\]\\[Optional<T>\\]\\[FATAL\\] operator->\\(\\) called on uninitialized Optional instance*");
    EXPECT_EXIT(*o, testing::KilledBySignal(SIGABRT), ".*\\[core-types\\]\\[Optional<T>\\]\\[FATAL\\] lval operator\\*\\(\\) called on uninitialized Optional instance*");
    EXPECT_EXIT(*std::move(o), testing::KilledBySignal(SIGABRT), ".*\\[core-types\\]\\[Optional<T>\\]\\[FATAL\\] rval operator\\*\\(\\) called on uninitialized Optional instance*");

    EXPECT_EXIT(o2->i, testing::KilledBySignal(SIGABRT), ".*\\[core-types\\]\\[Optional<T>\\]\\[FATAL\\] const operator->\\(\\) called on uninitialized Optional instance*");
    EXPECT_EXIT(*o2, testing::KilledBySignal(SIGABRT), ".*\\[core-types\\]\\[Optional<T>\\]\\[FATAL\\] const lval operator\\*\\(\\) called on uninitialized Optional instance*");
    EXPECT_EXIT(*std::move(o2), testing::KilledBySignal(SIGABRT), ".*\\[core-types\\]\\[Optional<T>\\]\\[FATAL\\] const rval operator\\*\\(\\) called on uninitialized Optional instance*");
}

/// @page OptionalObserversUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class observer functions with a non-empty Optional.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::operator->() const
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::operator->()
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::operator*() const&
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::operator*() &
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::operator*() &&
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::operator*() const&&
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_observers_ut::TEST(OptionalObserversTest, StarOperator_Struct_MembervariablesAreAccessible)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ======================================================================= ====================================
/// Test Step Description                                                             Expected Result
/// ========= ======================================================================= ====================================
///     1     Access member variables of an Optional with value using star operator   Member variables are accessible.
///     2     Access member variables of an Optional with value using arrow operator  Member variables are accessible.
/// ========= ======================================================================= ====================================
///
/// @endverbatim
/// @}
TEST(OptionalObserversTest, StarOperator_Struct_MembervariablesAreAccessible) {
    {
        opt_t<S> o{S{1}};
        ASSERT_EQ(1, (*o).i);

        ASSERT_EQ(1, o->i);
        ASSERT_EQ(o->i, (*o).i);
        ASSERT_EQ(&o->i, &(*o).i);
    }
    {
        const opt_t<S> o{S{1}};
        ASSERT_EQ(1, (*o).i);

        ASSERT_EQ(1, o->i);
        ASSERT_EQ(o->i, (*o).i);
        ASSERT_EQ(&o->i, &(*o).i);
    }
}

/// @page OptionalObserversUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class observer functions after moving from an Optional.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::operator*() &&
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::operator*() const&&
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_observers_ut::TEST(OptionalObserversTest, StarOperator_MovedfromOptional_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= =================================================== ========================================================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ========================================================================
///     1     Access value after moving from Optional with value  Value is accessible, and Optional is in a valid but unspecified state.
/// ========= =================================================== ========================================================================
///
/// @endverbatim
/// @}
TEST(OptionalObserversTest, StarOperator_MovedfromOptional_Success) {
    {
        opt_t<int> o = 1;
        int x = *std::move(o);
        ASSERT_EQ(1, x);
    }
    {
        const opt_t<int> o = 1;
        int x = *std::move(o);
        ASSERT_EQ(1, x);
    }
}

/// @page OptionalObserversUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class observer functions with ``value_or`` method.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::value_or(U&& val) const&
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::value_or(U&& val) &&
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_observers_ut::TEST(OptionalObserversTest, ValueOr_Optional_ValueIfEngagedElseFunctionArgument)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ===========================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ===========================================
///     1     Call `value_or` on Optional with value       Returns the value of the Optional.
///     2     Call `value_or` on an empty Optional         Returns the specified argument.
/// ========= ============================================ ===========================================
///
/// @endverbatim
/// @}
TEST(OptionalObserversTest, ValueOr_Optional_ValueIfEngagedElseFunctionArgument) {
    S other { 2 };
    {
        opt_t<S> o{S{1}};
        ASSERT_EQ(1, o.value_or(other).i);
        ASSERT_EQ(1, std::move(o).value_or(other).i);
    }
    {
        opt_t<S> o;
        ASSERT_EQ(2, o.value_or(other).i);
        ASSERT_EQ(2, std::move(o).value_or(other).i);
    }
}

/// @page OptionalObserversUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class observer functions for boolean conversion.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::has_value() const noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_observers_ut::TEST(OptionalObserversTest, Boolean_Optional_TrueIfInitialized)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ================================================= ====================================
/// Test Step Description                                       Expected Result
/// ========= ================================================= ====================================
///     1     Check boolean conversion on an empty Optional     Returns false.
///     2     Check boolean conversion on Optional with value   Returns true.
/// ========= ================================================= ====================================
///
/// @endverbatim
/// @}
TEST(OptionalObserversTest, Boolean_Optional_TrueIfInitialized) {
    {
        opt_t<int> o = nullopt;
        ASSERT_FALSE(o);
        ASSERT_FALSE(o.has_value());
    }
    {
        opt_t<int> o { 1};
        ASSERT_TRUE(o);
        ASSERT_TRUE(o.has_value());
    }
}

} // namespace core_optional_observers_ut
