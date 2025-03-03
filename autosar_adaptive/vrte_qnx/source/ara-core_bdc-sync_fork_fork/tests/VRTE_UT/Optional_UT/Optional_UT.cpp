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

#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <string>
#include <type_traits>
#include <vector>

#include "ara/core/string_view.h"
#include "ara/core/error_code.h"
#include "ara/core/utility.h"

#include <gtest/gtest.h>
EXCLUDE_COVERAGE_END

#include "ara/core/optional.h"

using namespace ara::core;
using namespace ::testing;

namespace core_optional_ut {
/// @brief Unit/Component/Binary Tests for Optional class
///
/// @page AOptionalUnitComponentBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: AOptional
///     :id: TS_UT_TS_CT_TS_BT_AOPTIONAL
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_AOPTIONAL
///     :tests: SWS_CORE_01033, SWS_AUTOSAR_CORETYPES_EXT_222466, SWS_CORE_01096, SC_ARA_CORE_RETURN_VALUE, SB_CORETYPES, PUB_CORE_OPTIONAL_INTERFACE
///     :tags: test_req_based, test_interface, test_boundary
///
///      **Test Goal:**
///
///          Verify the behaviour of the Optional data-type implementation. All members and methods of the class are tested.
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///         .. doxygenpage:: AOptionalUnitComponentBinaryTestCases
///            :project: ara-core
///
/// @endverbatim
/// @}

class AOptional : public Test {
   public:
    ara::core::Optional<int> p1_instance = 1;
    ara::core::Optional<int> p2_instance = 2;
    ara::core::Optional<int> p3_instance;
    ara::core::Optional<int> p4_instance;
};

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class copy constructability.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional(const Optional&)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, is_copy_constructable)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ============================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ============================================
///     1     Copy construct from a valid Optional         New Optional is created with the same value.
/// ========= ============================================ ============================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, is_copy_constructable) {
    ara::core::Optional<int> a = 1;
    ara::core::Optional<int> b = a;
    ASSERT_EQ(1, *b);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class copy constructability from nullopt.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional(nullopt_t) noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, is_copy_constructable_from_nullopt)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ============================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ============================================
///     1     Copy construct from nullopt Optional         New Optional is created without a value.
/// ========= ============================================ ============================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, is_copy_constructable_from_nullopt) {
    ara::core::Optional<int> a = ara::core::nullopt;
    ara::core::Optional<int> b = a;
    ASSERT_EQ(b.has_value(), false);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class assignment to nullopt.
///
/// *Methods under Test:*
///
/// :cpp:func:`Optional& ara::core::Optional::operator=(nullopt_t)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, is_nullopt_constructable)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ============================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ============================================
///     1     Assign nullopt to an existing Optional       The contained value is destroyed,
///           using the assignment operator.               resulting in an empty Optional.
/// ========= ============================================ ============================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, is_nullopt_constructable) {
    ara::core::Optional<char> p5_instance = ara::core::nullopt;
    ASSERT_EQ(false, p5_instance.has_value());
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class xvalue constructability.
///
/// *Methods under Test:*
///
///    ``ara::core::Optional::Optional(U&& u)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, is_xvalue_constructable)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ================================================
///     1     Create an Optional with an rvalue int        New Optional is created with the provided value.
/// ========= ============================================ ================================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, is_xvalue_constructable) {
    int intVal = 10;
    ara::core::Optional<int> p5_instance{(std::move(intVal))};
    ASSERT_EQ(10, *p5_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class inplace constructability.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional(in_place_t, Args&&... args)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, is_inplace_constructable)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ================================================
///     1     Create an Optional with inplace and args     New Optional is created with the provided value.
/// ========= ============================================ ================================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, is_inplace_constructable) {
    ara::core::Optional<std::string> p5_instance{ara::core::in_place, 3u, 'S'};
    ASSERT_EQ("SSS", *p5_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the inplace constructability of the Optional class with an explicitly specified allocator.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional(in_place_t, std::initializer_list<U> il, Args&&... args)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, is_inplace_constructable_w_alloc)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ =================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ =================================================
///     1     Create an Optional with inplace and args     New Optional is created with the provided value.
///           using allocator
/// ========= ============================================ =================================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, is_inplace_constructable_w_alloc) {
    std::vector<int> v = {7, 8, 9, 10};
    std::allocator<int> alloc;
    ara::core::Optional<std::vector<int>> p5_instance{ara::core::in_place, v, alloc};
    int num = 7;
    for (int x : *p5_instance) {
        ASSERT_EQ(num, x);
        num++;
    }
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the inplace constructability of the Optional class with an initializer list.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional(in_place_t, std::initializer_list<U> il, Args&&... args)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, is_inplace_construcable_w_init_list)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ================================================
///     1     Create an Optional with inplace and args     New Optional is created with the provided value.
///           using initializer list
/// ========= ============================================ ================================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, is_inplace_construcable_w_init_list) {
    ara::core::Optional<std::string> p5_instance{ara::core::in_place, {'s', 't', 'r', 'i', 'n', 'g'}};
    ASSERT_EQ("string", *p5_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class equality operators with nullopt.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(nullopt_t, const Optional<T>& x) noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, nullopt_equal_op_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Compare nullopt with an empty Optional       Returns true.
///     2     Compare nullopt with a non-empty Optional    Returns false.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, nullopt_equal_op_test) {
    bool result = (nullopt == p3_instance);
    bool result1 = (nullopt == p1_instance);
    ASSERT_EQ(true, result);
    ASSERT_EQ(false, result1);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class inequality operators with nullopt.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(nullopt_t, const Optional<T>& x) noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, nullopt_notequal_op_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Compare nullopt with an empty Optional       Returns false.
///     2     Compare nullopt with a non-empty Optional    Returns true.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, nullopt_notequal_op_test) {
    bool result = (nullopt != p3_instance);
    bool result1 = (nullopt != p1_instance);
    ASSERT_EQ(false, result);
    ASSERT_EQ(true, result1);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class less than operator with nullopt.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator<(nullopt_t, const Optional<T>& x) noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, nullopt_less_op_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Compare nullopt with an empty Optional       Returns false.
///     2     Compare nullopt with a non-empty Optional    Returns true.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, nullopt_less_op_test) {
    bool result = (nullopt < p3_instance);
    bool result1 = (nullopt < p1_instance);
    ASSERT_EQ(false, result);
    ASSERT_EQ(true, result1);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class less than or equal to operator with nullopt.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator<=(nullopt_t, const Optional<T>& x) noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, nullopt_lessequal_op_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Compare nullopt with an empty Optional       Returns true.
///     2     Compare a non-empty Optional with nullopt    Returns false.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, nullopt_lessequal_op_test) {
    bool result = (nullopt <= p3_instance);
    bool result1 = (p1_instance <= nullopt);
    ASSERT_EQ(true, result);
    ASSERT_EQ(false, result1);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class greater than operator with nullopt.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator>(const Optional<T>& x, nullopt_t) noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, nullopt_greater_op_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Compare nullopt with an empty Optional       Returns false.
///     2     Compare nullopt with a non-empty Optional    Returns false.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, nullopt_greater_op_test) {
    bool result = (nullopt > p3_instance);
    bool result1 = (nullopt > p1_instance);
    ASSERT_EQ(false, result);
    ASSERT_EQ(false, result1);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class greater than or equal to operator with nullopt.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator>=(const Optional<T>& x, nullopt_t) noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, nullopt_greaterequal_op_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Compare nullopt with an empty Optional       Returns true.
///     2     Compare nullopt with a non-empty Optional    Returns false.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, nullopt_greaterequal_op_test) {
    bool result = (nullopt >= p3_instance);
    bool result1 = (nullopt >= p1_instance);
    ASSERT_EQ(true, result);
    ASSERT_EQ(false, result1);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class equality operator with a value of type T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(const U& v, const Optional<T>& x)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, T_equal_op_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Compare Optional with a value of type T      Returns true.
///     2     Compare Optional with a different value T    Returns false.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, T_equal_op_test) {
    bool result = (1 == p1_instance);
    bool result1 = (1 == p2_instance);
    ASSERT_EQ(true, result);
    ASSERT_EQ(false, result1);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class inequality operator with a value of type T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(const U& v, const Optional<T>& x)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, T_notequal_op_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ================================================== ====================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ====================================
///     1     Compare Optional with a different value of type T  Returns true.
///     2     Compare Optional with the same value of type T     Returns false.
/// ========= ================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, T_notequal_op_test) {
    bool result = (2 != p1_instance);
    bool result1 = (2 != p2_instance);
    ASSERT_EQ(true, result);
    ASSERT_EQ(false, result1);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class greater than operator with a value of type T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator>(const U& v, const Optional<T>& x)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, T_greater_op_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Compare larger value T with an Optional      Returns true.
///     2     Compare smaller value T with an Optional     Returns false.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, T_greater_op_test) {
    bool result = (2 > p1_instance);
    bool result1 = (1 > p2_instance);
    ASSERT_EQ(true, result);
    ASSERT_EQ(false, result1);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class greater than or equal to operator with a value of type T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator>=(const U& v, const Optional<T>& x)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, T_greaterequal_op_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Compare an equal value T with an Optional    Returns true.
///     2     Compare a smaller value T with an Optional   Returns false.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, T_greaterequal_op_test) {
    bool result = (1 >= p1_instance);
    bool result1 = (1 >= p2_instance);
    ASSERT_EQ(true, result);
    ASSERT_EQ(false, result1);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class less than operator with a value of type T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator<(const U& v, const Optional<T>& x)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, T_less_op_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Compare a smaller value T with an Optional   Returns true.
///     2     Compare a larger value T with an Optional    Returns false.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, T_less_op_test) {
    bool result = (0 < p1_instance);
    bool result1 = (3 < p2_instance);
    ASSERT_EQ(true, result);
    ASSERT_EQ(false, result1);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class less than or equal to operator with a value of type T.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator<=(const U& v, const Optional<T>& x)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, T_lessequal_op_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ===================================================== ====================================
/// Test Step Description                                           Expected Result
/// ========= ===================================================== ====================================
///     1     Compare Optional with integral value that is larger   Result is true.
///     2     Compare Optional with integral value that is smaller  Result is false.
/// ========= ===================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, T_lessequal_op_test) {
    bool result = (p1_instance <= 2);
    bool result1 = (p2_instance <= 1);
    ASSERT_EQ(true, result);
    ASSERT_EQ(false, result1);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of copy assignment operations on the Optional class.
///
/// *Methods under Test:*
///
/// :cpp:func:`Optional& ara::core::Optional::operator=(const Optional&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, assign_test1)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ========================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ========================================
///     1     Copy assign from one Optional to another     Value of the target Optional is updated.
/// ========= ============================================ ========================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, assign_test1) {
    p1_instance = p2_instance;
    ASSERT_EQ(2, *p1_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of move assignment operations on the Optional class.
///
/// *Methods under Test:*
///
/// :cpp:func:`Optional& ara::core::Optional::operator=(Optional&&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, assign_test2)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ========================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ========================================
///     1     Move assign from one Optional to another     Value of the target Optional is updated.
/// ========= ============================================ ========================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, assign_test2) {
    p1_instance = std::move(p2_instance);
    ASSERT_EQ(2, *p1_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:**  Verify the behavior of the converting assignment operator of the Optional class.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<class U = T, class = std::enable_if_t\<!std::is_same\<Optional\<T>, std::decay_t\<U>>::value && !(std::is_scalar\<T>::value && std::is_same\<T, std::decay_t\<U>>::value) && std::is_constructible\<T, U>::value && std::is_assignable\<T&, U>::value>> Optional& operator=(U&& other)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, assign_test3)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ =========================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ =========================================
///     1     Assign a value to an empty Optional          Value of the target Optional is updated.
/// ========= ============================================ =========================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, assign_test3) {
    p3_instance = 1;
    ASSERT_EQ(1, *p3_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of copy assignment from another Optional operations on the Optional class.
///
/// *Methods under Test:*
///
/// :cpp:func:`Optional& ara::core::Optional::operator=(const Optional&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, assign_test4)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ====================================================== ============================================
/// Test Step Description                                            Expected Result
/// ========= ====================================================== ============================================
///     1     Assign from an empty Optional to a non-empty Optional  Value of the target Optional is not updated.
/// ========= ====================================================== ============================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, assign_test4) {
    p1_instance = p3_instance;
    ASSERT_EQ(false, p1_instance.has_value());
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of move assignment from another Optional operations on the Optional class.
///
/// *Methods under Test:*
///
/// :cpp:func:`Optional& ara::core::Optional::operator=(Optional&&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, assign_test5)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================================ ============================================
/// Test Step Description                                                  Expected Result
/// ========= ============================================================ ============================================
///     1     Move assign from an empty Optional to a non-empty Optional   Value of the target Optional is not updated.
/// ========= ============================================================ ============================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, assign_test5) {
    p1_instance = std::move(p3_instance);
    ASSERT_EQ(false, p1_instance.has_value());
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior when an Optional is assigned to itself.
///
/// *Methods under Test:*
///
/// :cpp:func:`Optional& ara::core::Optional::operator=(const Optional&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, is_assigned_itself)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ =====================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ =====================================================
///     1     Assign an Optional to itself                 Addresses and values of both Optionals are the same.
/// ========= ============================================ =====================================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, is_assigned_itself) {
    ara::core::Optional<int> o1{1};
    auto&& o2 = o1;
    o1 = o2;
    ASSERT_EQ(std::addressof(o1), std::addressof(o2));
    ASSERT_EQ(o1.has_value(), o2.has_value());
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of swap operations for swapping two Optionals with values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::swap(Optional& other) noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, swap_test1)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Swap two Optionals with valid values         Values of the Optionals are swapped.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, swap_test1) {
    /* p1: valid num, p2: valid num */
    p1_instance.swap(p2_instance);
    ASSERT_EQ(2, *p1_instance);
    ASSERT_EQ(1, *p2_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of swap operations for swapping two empty Optionals.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::swap(Optional& other) noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, swap_test2)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Swap two empty Optionals                     No change in the state of Optionals.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, swap_test2) {
    /* p3: invalid, p4: invalid */
    p3_instance.swap(p4_instance);
    ASSERT_EQ(false, p3_instance.has_value());
    ASSERT_EQ(false, p4_instance.has_value());
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of swap operations for swapping one Optional with a value and another empty Optional.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::swap(Optional& other) noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, swap_test3)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ============================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ============================================
///     1     Swap an Optional with value and              First Optional becomes empty, and the second
///           an empty Optional.                           Optional retains its value.
/// ========= ============================================ ============================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, swap_test3) {
    /* p1: valid, p3: invalid */
    p1_instance.swap(p3_instance);
    ASSERT_EQ(false, p1_instance.has_value());
    ASSERT_EQ(1, *p3_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of swap operations for swapping one empty Optional and another with a value.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::swap(Optional& other) noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, swap_test4)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ =============================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ =============================================
///     1     Swap an empty Optional and                   First Optional becomes empty, and the second
///           another Optional with a value.               Optional retains its value.
/// ========= ============================================ =============================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, swap_test4) {
    /* p3: invalid, p1: valid */
    p3_instance.swap(p1_instance);
    ASSERT_EQ(false, p1_instance.has_value());
    ASSERT_EQ(1, *p3_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of reset operation on the Optional class.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::reset() noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, reset_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ========================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ========================================
///     1     Reset an Optional with a valid value         State of the Optional is reset to empty.
/// ========= ============================================ ========================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, reset_test) {
    p1_instance.reset();
    ASSERT_EQ(false, p1_instance.has_value());
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of dereference operation on the Optional class.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::operator*() &
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, deref_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ===============================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ===============================================
///     1     Dereference an Optional with a valid value   Value of the Optional is returned by reference.
/// ========= ============================================ ===============================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, deref_test) {
    ASSERT_EQ(1, *p1_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of value_or operation on the Optional class.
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
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, value_or_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ =======================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ =======================================
///     1     Call value_or on an Optional with a valid    The value of the Optional is returned.
///           value and provide a default value.           Default value is ignored.
///     2     Call value_or on an empty Optional           The default value is returned.
///           value and provide a default value.           Default value is used.
/// ========= ============================================ =======================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, value_or_test) {
    ASSERT_EQ(1, p1_instance.value_or(-1));
    ASSERT_EQ(-1, p3_instance.value_or(-1));
    ASSERT_EQ(1, std::move(p1_instance).value_or(-1));
    ASSERT_EQ(-1, std::move(p3_instance).value_or(-1));
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of has_value operation on the Optional class.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::has_value() const noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, has_value_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements, Interface & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Check has_value on an Optional with a value. Returns true.
///     2     Check has_value on an empty Optional         Returns false.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, has_value_test) {
    ASSERT_EQ(true, p1_instance.has_value());
    ASSERT_EQ(false, p3_instance.has_value());
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of equality comparison on the Optional class.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(const Optional<T>& x, const Optional<U>& y)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, equal_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Compare two Optionals with values.           Returns true.
///     2     Compare an Optional with a value and         Returns false.
///           another empty Optional.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, equal_test) {
    ara::core::Optional<int> p5 = 1;

    ASSERT_EQ(true, p1_instance == p5);
    ASSERT_EQ(false, p1_instance == p2_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class equality comparison with nullopt.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(const Optional<T>& x, nullopt_t) noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, equal_nullopt_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= =============================================== ====================================
/// Test Step Description                                     Expected Result
/// ========= =============================================== ====================================
///     1     Compare a non-empty Optional with nullopt (==)  Result is false.
///     2     Compare an empty Optional with nullopt (==)     Result is true.
/// ========= =============================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, equal_nullopt_test) {
    ASSERT_EQ(false, p1_instance == nullopt);
    ASSERT_EQ(true, p3_instance == nullopt);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class equality comparison with T values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(const Optional<T>& x, const U& v)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::operator==(const U& v, const Optional<T>& x)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, equal_T_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================================================== ====================================
/// Test Step Description                                                                    Expected Result
/// ========= ============================================================================== ====================================
///     1     Compare a non-empty Optional with the same T value (==)                        Result is true.
///     2     Compare a T value with a non-empty Optional containing a different value (==)  Result is false.
///     3     Compare an empty Optional with a T value (==)                                  Result is false.
///     4     Compare a T value with an empty Optional (==)                                  Result is false.
/// ========= ============================================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, equal_T_test) {
    ASSERT_EQ(true, p1_instance == 1);
    ASSERT_EQ(false, 1 == p2_instance);
    ASSERT_EQ(false, p3_instance == 1);
    ASSERT_EQ(false, 1 == p3_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the inequality comparisons of Optional with other Optional values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(const Optional<T>& x, const Optional<U>& y)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, not_equal_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================================================== ====================================
/// Test Step Description                                                                    Expected Result
/// ========= ============================================================================== ====================================
///     1     Compare two different non-empty Optionals (!=)                                 Result is true.
///     2     Compare two non-empty Optionals with the same value (!=)                       Result is false.
/// ========= ============================================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, not_equal_test) {
    ara::core::Optional<int> p5 = 1;

    ASSERT_EQ(true, p1_instance != p2_instance);
    ASSERT_EQ(false, p1_instance != p5);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the inequality comparisons of Optional with nullopt.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(const Optional<T>& x, nullopt_t) noexcept
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::operator!=(nullopt_t, const Optional<T>& x) noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, not_equal_nullopt_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================================================== ====================================
/// Test Step Description                                                                    Expected Result
/// ========= ============================================================================== ====================================
///     1     Compare a non-empty Optional with nullopt (!=)                                 Result is true.
///     2     Compare nullopt with a non-empty Optional (!=)                                 Result is true.
///     3     Compare an empty Optional with nullopt (!=)                                    Result is false.
///     4     Compare nullopt with an empty Optional (!=)                                    Result is false.
/// ========= ============================================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, not_equal_nullopt_test) {
    ASSERT_EQ(true, p1_instance != nullopt);
    ASSERT_EQ(true, nullopt != p1_instance);
    ASSERT_EQ(false, p3_instance != nullopt);
    ASSERT_EQ(false, nullopt != p3_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the inequality comparisons of Optional with T values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator!=(const Optional<T>& x, const U& v)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::operator!=(const U& v, const Optional<T>& x)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, not_equal_T_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================================================== ====================================
/// Test Step Description                                                                    Expected Result
/// ========= ============================================================================== ====================================
///     1     Compare a non-empty Optional with a different T value (!=)                     Result is true.
///     2     Compare a T value with a non-empty Optional containing a different value (!=)  Result is true.
///     3     Compare an empty Optional with a T value (!=)                                  Result is true.
///     4     Compare a T value with an empty Optional (!=)                                  Result is false.
/// ========= ============================================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, not_equal_T_test) {
    ASSERT_EQ(true, p1_instance != 2);
    ASSERT_EQ(true, 2 != p1_instance);
    ASSERT_EQ(true, p3_instance != 2);
    ASSERT_EQ(true, 2 != p3_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the less-than operator (<) for Optional values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator<(const Optional<T>& x, const Optional<U>& y)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, less_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================================================== ====================================
/// Test Step Description                                                                    Expected Result
/// ========= ============================================================================== ====================================
///     1     Compare a non-empty Optional with another non-empty Optional (<)               Result is true.
///     2     Compare a non-empty Optional with an empty Optional                            Result is false.
///     3     Compare an empty Optional with a non-empty Optional (<)                        Result is true.
/// ========= ============================================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, less_test) {
    ASSERT_EQ(true, p1_instance < p2_instance);
    ASSERT_EQ(false, p1_instance < p3_instance);
    ASSERT_EQ(true, p3_instance < p1_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the less-than operator (<) for Optional values compared with nullopt.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator<(const Optional<T>&, nullopt_t) noexcept
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::operator<(nullopt_t, const Optional<T>& x) noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, less_nullopt_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================================================== ====================================
/// Test Step Description                                                                    Expected Result
/// ========= ============================================================================== ====================================
///     1     Compare a non-empty Optional with nullopt (<)                                  Result is false.
///     2     Compare an empty Optional with nullopt (<)                                     Result is false.
///     3     Compare nullopt with a non-empty Optional (<)                                  Result is true.
///     4     Compare nullopt with an empty Optional (<)                                     Result is false.
/// ========= ============================================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, less_nullopt_test) {
    ASSERT_EQ(false, p1_instance < nullopt);
    ASSERT_EQ(false, p3_instance < nullopt);
    ASSERT_EQ(true, nullopt < p1_instance);
    ASSERT_EQ(false, nullopt < p3_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the less-than operator (<) for Optional values compared with T values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator<(const Optional<T>& x, const U& v)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::operator<(const U& v, const Optional<T>& x)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, less_T_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================================================== ====================================
/// Test Step Description                                                                    Expected Result
/// ========= ============================================================================== ====================================
///     1     Compare a non-empty Optional with a larger T value (<)                         Result is true.
///     2     Compare a smaller T value with a non-empty Optional (<)                        Result is true.
///     3     Compare an empty Optional with a larger T value (<)                            Result is true.
///     4     Compare a T value with an empty Optional (<)                                   Result is false.
/// ========= ============================================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, less_T_test) {
    ASSERT_EQ(true, p1_instance < 2);
    ASSERT_EQ(true, 0 < p1_instance);
    ASSERT_EQ(true, p3_instance < 2);
    ASSERT_EQ(false, 0 < p3_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the less-than or equal operator (<=) for Optional values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator<=(const Optional<T>& x, const Optional<U>& y)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, less_equal_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================================================== ====================================
/// Test Step Description                                                                    Expected Result
/// ========= ============================================================================== ====================================
///     1     Compare a non-empty Optional with another non-empty Optional (<=)              Result is true.
///     2     Compare a non-empty Optional with another non-empty Optional containing the    Result is true.
///           same value (<=)
///     3     Compare a non-empty Optional with another non-empty Optional containing a      Result is false.
///           different value (<=)
///     4     Compare a non-empty Optional with an empty Optional (<=)                       Result is false.
///     5     Compare an empty Optional with a non-empty Optional (<=)                       Result is true.
/// ========= ============================================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, less_equal_test) {
    ara::core::Optional<int> p5 = 1;

    ASSERT_EQ(true, p1_instance <= p2_instance);
    ASSERT_EQ(true, p1_instance <= p5);
    ASSERT_EQ(false, p2_instance <= p5);
    ASSERT_EQ(false, p1_instance <= p4_instance);
    ASSERT_EQ(true, p4_instance <= p1_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the less-than or equal operator (<=) for Optional values compared with nullopt.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator<=(const Optional<T>& x, nullopt_t) noexcept
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::operator<=(nullopt_t, const Optional<T>&) noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, less_equal_nullopt_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================================================== ====================================
/// Test Step Description                                                                    Expected Result
/// ========= ============================================================================== ====================================
///     1     Compare a non-empty Optional with nullopt (<=)                                 Result is false.
///     2     Compare an empty Optional with nullopt (<=)                                    Result is true.
///     3     Compare nullopt with a non-empty Optional (<=)                                 Result is true.
///     4     Compare nullopt with an empty Optional (<=)                                    Result is true.
/// ========= ============================================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, less_equal_nullopt_test) {
    ASSERT_EQ(false, p1_instance <= nullopt);
    ASSERT_EQ(true, p3_instance <= nullopt);
    ASSERT_EQ(true, nullopt <= p1_instance);
    ASSERT_EQ(true, nullopt <= p3_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the less-than or equal operator (<=) for Optional values compared with T values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator<=(const Optional<T>& x, const U& v)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::operator<=(const U& v, const Optional<T>& x)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, less_equal_T_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================================================== ====================================
/// Test Step Description                                                                    Expected Result
/// ========= ============================================================================== ====================================
///     1     Compare a non-empty Optional with a T value (<=)                               Result is true.
///     2     Compare a T value with a non-empty Optional (<=)                               Result is true.
///     3     Compare an empty Optional with a T value (<=)                                  Result is true.
///     4     Compare a T value with an empty Optional (<=)                                  Result is false.
/// ========= ============================================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, less_equal_T_test) {
    ASSERT_EQ(true, p1_instance <= 2);
    ASSERT_EQ(true, 0 <= p1_instance);
    ASSERT_EQ(true, p3_instance <= 2);
    ASSERT_EQ(false, 0 <= p3_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the greater-than operator (>) for Optional values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator>(const Optional<T>& x, const Optional<U>& y)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, greater_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================================================== ====================================
/// Test Step Description                                                                    Expected Result
/// ========= ============================================================================== ====================================
///     1     Compare a non-empty Optional with another non-empty Optional (>)               Result is false.
///     2     Compare a non-empty Optional with an empty Optional (>)                        Result is true.
///     3     Compare a non-empty Optional with another non-empty Optional (>)               Result is false.
/// ========= ============================================================================== ====================================
///
///
/// @endverbatim
/// @}
TEST_F(AOptional, greater_test) {
    ASSERT_EQ(false, p1_instance > p2_instance);
    ASSERT_EQ(true, p1_instance > p3_instance);
    ASSERT_EQ(false, p3_instance > p1_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the greater-than operator (>) for Optional values compared with nullopt.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator>(const Optional<T>& x, nullopt_t) noexcept
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::operator>(nullopt_t, const Optional<T>&) noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, greater_nullopt_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================================================== ====================================
/// Test Step Description                                                                    Expected Result
/// ========= ============================================================================== ====================================
///     1     Compare a non-empty Optional with nullopt (>)                                  Result is true.
///     2     Compare an empty Optional with nullopt (>)                                     Result is false.
///     3     Compare nullopt with a non-empty Optional (>)                                  Result is false.
///     4     Compare nullopt with an empty Optional (>)                                     Result is false.
/// ========= ============================================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, greater_nullopt_test) {
    ASSERT_EQ(true, p1_instance > nullopt);
    ASSERT_EQ(false, p3_instance > nullopt);
    ASSERT_EQ(false, nullopt > p1_instance);
    ASSERT_EQ(false, nullopt > p3_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the greater-than operator (>) for Optional values compared with T values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator>(const Optional<T>& x, const U& v)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::operator>(const U& v, const Optional<T>& x)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, greater_T_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================================================== ====================================
/// Test Step Description                                                                    Expected Result
/// ========= ============================================================================== ====================================
///     1     Compare a non-empty Optional with a T value (>)                                Result is true.
///     2     Compare a T value with a non-empty Optional (>)                                Result is true.
///     3     Compare an empty Optional with a T value (>)                                   Result is false.
///     4     Compare a T value with an empty Optional (>)                                   Result is true.
/// ========= ============================================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, greater_T_test) {
    ASSERT_EQ(true, p1_instance > 0);
    ASSERT_EQ(true, 2 > p1_instance);
    ASSERT_EQ(false, p3_instance > 0);
    ASSERT_EQ(true, 2 > p3_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the greater-than or equal operator (>=) for Optional values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator>=(const Optional<T>& x, const Optional<U>& y)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, greater_equal_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================================================== ====================================
/// Test Step Description                                                                    Expected Result
/// ========= ============================================================================== ====================================
///     1     Compare a non-empty Optional with another non-empty Optional (>=)              Result is false.
///     2     Compare a non-empty Optional with another non-empty Optional (>=)              Result is true.
///     3     Compare a non-empty Optional with another non-empty Optional (>=)              Result is true.
///     4     Compare a non-empty Optional with an empty Optional (>=)                       Result is true.
///     5     Compare an empty Optional with a non-empty Optional (>=)                       Result is false.
/// ========= ============================================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, greater_equal_test) {
    ara::core::Optional<int> p5 = 1;

    ASSERT_EQ(false, p1_instance >= p2_instance);
    ASSERT_EQ(true, p1_instance >= p5);
    ASSERT_EQ(true, p2_instance >= p5);
    ASSERT_EQ(true, p1_instance >= p4_instance);
    ASSERT_EQ(false, p4_instance >= p1_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the greater-than or equal operator (>=) for Optional values compared with nullopt.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator>=(const Optional<T>&, nullopt_t) noexcept
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::operator>=(nullopt_t, const Optional<T>& x) noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, greater_equal_nullopt_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================================================== ====================================
/// Test Step Description                                                                    Expected Result
/// ========= ============================================================================== ====================================
///     1     Compare a non-empty Optional with nullopt (>=)                                 Result is true.
///     2     Compare an empty Optional with nullopt (>=)                                    Result is true.
///     3     Compare nullopt with a non-empty Optional (>=)                                 Result is false.
///     4     Compare nullopt with an empty Optional (>=)                                    Result is true.
/// ========= ============================================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, greater_equal_nullopt_test) {
    ASSERT_EQ(true, p1_instance >= nullopt);
    ASSERT_EQ(true, p3_instance >= nullopt);
    ASSERT_EQ(false, nullopt >= p1_instance);
    ASSERT_EQ(true, nullopt >= p3_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the greater-than or equal operator (>=) for Optional values compared with T values.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator>=(const Optional<T>& x, const U& v)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::operator>=(const U& v, const Optional<T>& x)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, greater_equal_T_test)
///   :project: ara-core
///
/// *Test Strategy:* This is Requirements & Boundary-value test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================================================== ====================================
/// Test Step Description                                                                    Expected Result
/// ========= ============================================================================== ====================================
///     1     Compare a non-empty Optional with a T value (>=)                               Result is true.
///     2     Compare a T value with a non-empty Optional (>=)                               Result is true.
///     3     Compare an empty Optional with a T value (>=)                                  Result is false.
///     4     Compare a T value with an empty Optional (>=)                                  Result is true.
/// ========= ============================================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, greater_equal_T_test) {
    ASSERT_EQ(true, p1_instance >= 0);
    ASSERT_EQ(true, 2 >= p1_instance);
    ASSERT_EQ(false, p3_instance >= 0);
    ASSERT_EQ(true, 2 >= p3_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class swap function for Optional values.
///
/// *Methods under Test:*
///
///    ``ara::core::swap(Optional<T>& lhs, Optional<T>& rhs) noexcept(noexcept(lhs.swap(rhs)))``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, swap_free_test1)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface & Boundary-value based test, for :need:`SWS_CORE_01096` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Swap two valid Optional instances            Values are swapped.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, swap_free_test1) {
    /* p1: valid num, p2: valid num */
    ara::core::swap(p1_instance, p2_instance);

    ASSERT_EQ(2, *p1_instance);
    ASSERT_EQ(1, *p2_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class `swap` function when swapping two Optional instances.
///
/// *Methods under Test:*
///
///    ``ara::core::swap(Optional<T>& lhs, Optional<T>& rhs) noexcept(noexcept(lhs.swap(rhs)))``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, swap_free_test2)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface & Boundary-value based test, for :need:`SWS_CORE_01096` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Swap two invalid Optionals                   Both Optionals remain invalid.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, swap_free_test2) {
    /* p3: invalid, p4: invalid */
    ara::core::swap(p3_instance, p4_instance);

    ASSERT_EQ(false, p3_instance.has_value());
    ASSERT_EQ(false, p4_instance.has_value());
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class `swap` function when swapping a valid and an invalid Optional.
///
/// *Methods under Test:*
///
///    ``ara::core::swap(Optional<T>& lhs, Optional<T>& rhs) = delete``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, swap_free_test3)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface & Boundary-value based test, for :need:`SWS_CORE_01096` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================================
///     1     Swap a valid and an invalid Optional         The valid Optional becomes invalid, and vice versa.
/// ========= ============================================ ====================================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, swap_free_test3) {
    /* p1: valid, p3: invalid */
    ara::core::swap(p1_instance, p3_instance);

    ASSERT_EQ(false, p1_instance.has_value());
    ASSERT_EQ(1, *p3_instance);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class `swap` function when swapping an invalid and a valid Optional.
///
/// *Methods under Test:*
///
///    ``ara::core::swap(Optional<T>& lhs, Optional<T>& rhs) = delete``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, swap_free_test4)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface & Boundary-value based test, for :need:`SWS_CORE_01096` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================================
///     1     Swap an invalid and a valid Optional         The valid Optional becomes invalid, and vice versa.
/// ========= ============================================ ====================================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, swap_free_test4) {
    /* p3: invalid, p1: valid */
    ara::core::swap(p3_instance, p1_instance);

    ASSERT_EQ(1, *p3_instance);
    ASSERT_EQ(false, p1_instance.has_value());
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class arrow operator for Optional values containing a string.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::operator->()
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, arrow_test1)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface & Boundary-value based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ====================================================== ====================================
/// Test Step Description                                            Expected Result
/// ========= ====================================================== ====================================
///     1     Access the size of a string Optional using operator->  The size of the string is 8.
/// ========= ====================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, arrow_test1) {
    ara::core::Optional<std::string> p("ara-core");
    ASSERT_EQ(8, p->size());
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class arrow operator for a const Optional value containing a string.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::operator->() const
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, arrow_test2)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface & Boundary-value based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================================ ====================================
/// Test Step Description                                                  Expected Result
/// ========= ============================================================ ====================================
///     1     Access the size of a const string Optional using operator->  The size of the string is 8.
/// ========= ============================================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, arrow_test2) {
    const ara::core::Optional<std::string> p("ara-core");
    ASSERT_EQ(8, p->size());
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class emplace function for an Optional value containing a string.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::emplace(Args&&... args)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, emplace_test1)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface & Boundary-value based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ========================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ========================================
///     1     Emplace a string Optional                    The Optional contains the string "AAA".
/// ========= ============================================ ========================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, emplace_test1) {
    ara::core::Optional<std::string> p;
    p.emplace(3u, 'A');
    ASSERT_EQ("AAA", *p);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class emplace function for an Optional value containing a vector of integers.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::emplace(Args&&... args)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, emplace_test2)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface & Boundary-value based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ==================================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ==================================================
///     1     Emplace a vector Optional                    The Optional contains a vector with elements [3].
/// ========= ============================================ ==================================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, emplace_test2) {
    ara::core::Optional<std::vector<int>> p;

    std::allocator<int> alloc;
    p.emplace({3}, alloc);

    for (int x : *p) {
        ASSERT_EQ(3, x);
    }
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class emplace function for a const Optional value containing an integer.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::emplace(Args&&... args)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, emplace_const)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface & Boundary-value based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Emplace a const int Optional                 The Optional contains the integer 6.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, emplace_const) {
    ara::core::Optional<const int> p{5};
    p.emplace(6);
    ASSERT_EQ(6, *p);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the `make_optional` function for an Optional containing an integer.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::make_optional(Args&&... args)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, make_optional_test)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface & Boundary-value based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Create an Optional with make_optional        The Optional contains the integer 1.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, make_optional_test) {
    auto p1 = ara::core::make_optional(1);
    ASSERT_EQ(1, *p1);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the in-place constructor for Optional values containing pairs and vectors.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional(in_place_t, Args&&... args)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::Optional::Optional(in_place_t, std::initializer_list<U> il, Args&&... args)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, in_place_constructor_test)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface & Boundary-value based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================================= ================================================
/// Test Step Description                                                   Expected Result
/// ========= ============================================================= ================================================
///     1     Create an Optional with in-place constructor                  The Optional contains an Optional containing a
///           for a pair of POD types (int, float).                         pair with values 1 (int) and 2.5 (float).
///     2     Create an Optional with in-place constructor                  The Optional contains a vector with elements
///           for a container type (vector) with POD type elements (int).   [1, 2, 3, 4, 5].
/// ========= ============================================================= ================================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, in_place_constructor_test) {
    using A = std::pair<int, double>;
    ara::core::Optional<ara::core::Optional<A>> p(in_place, in_place, 1, 2.5);
    ASSERT_EQ(1, (*p)->first);
    ASSERT_EQ(2.5, (*p)->second);

    ara::core::Optional<std::vector<int>> vect(ara::core::in_place, {1, 2, 3, 4, 5});
    ASSERT_EQ(5, vect->size());
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of Optional operations involving `nullopt_t`.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional(nullopt_t) noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, nullopt_t_copy_init)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface & Boundary-value based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Create an Optional with nullopt              The Optional is invalid.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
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

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional assignment operation with ``nullopt_t``.
///
/// *Methods under Test:*
///
/// :cpp:func:`Optional& ara::core::Optional::operator=(nullopt_t)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, nullopt_t_assignment)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface & Boundary-value based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Assign an Optional with nullopt              The Optional is invalid.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, nullopt_t_assignment) {
    static_assert(std::is_trivially_destructible<NonTrivialDtorType>::value == false,
                  "The test type should need a dtor");
    ara::core::Optional<NonTrivialDtorType> a{NonTrivialDtorType{}};
    ASSERT_EQ(a.has_value(), true);
    a = ara::core::nullopt;
    ASSERT_EQ(false, a.has_value());
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the behavior of the Optional `reset` operation with a type having a non-trivial destructor.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::reset() noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, reset_complex_dtor)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface & Boundary-value based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222466`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Reset an Optional with complex destructor    The Optional is invalid.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, reset_complex_dtor) {
    static_assert(std::is_trivially_destructible<NonTrivialDtorType>::value == false,
                  "The test type should need a dtor");
    ara::core::Optional<NonTrivialDtorType> a{NonTrivialDtorType{}};
    ASSERT_EQ(a.has_value(), true);
    a.reset();
    ASSERT_EQ(a.has_value(), false);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of Optional type-trait properties within an unnamed namespace.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional() noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, unnamed_namespace_test1)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface & Boundary-value based test, for :need:`SWS_CORE_01033`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Check conversion of const char* to Optional  It should not be convertible.
///     2     Check if Optional is copy constructible      It should be copy constructible.
///     3     Check if Optional is move constructible      It should be move constructible.
///     4     Check if Optional is an lvalue reference     It should not be.
///     5     Check if Optional is not an rvalue reference It should not be.
///     6     Check if Optional is constructible           It should be constructible.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
TEST_F(AOptional, unnamed_namespace_test1) {
    ASSERT_EQ(false, (std::is_convertible<const char*, ara::core::Optional<int>>::value));
    ASSERT_EQ(true, std::is_copy_constructible<ara::core::Optional<int>>::value);
    ASSERT_EQ(true, std::is_move_constructible<ara::core::Optional<int>>::value);
    ASSERT_EQ(false, std::is_lvalue_reference<ara::core::Optional<int>>::value);
    ASSERT_EQ(true, !std::is_lvalue_reference<ara::core::Optional<int>>::value);
    ASSERT_EQ(true, std::is_constructible<ara::core::Optional<int>>::value);
}

/// @page AOptionalUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of Optional type-trait properties within an unnamed namespace.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::Optional::Optional() noexcept
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_ut::TEST_F(AOptional, unnamed_namespace_test2)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements, Interface & Boundary-value based test, for :need:`SWS_CORE_01033`.
///
/// ========= ============================================ ====================================
/// Test Step Description                                  Expected Result
/// ========= ============================================ ====================================
///     1     Check if the type is not convertible         It should not be convertible.
///     2     Check if the type is not copy constructible  It should not be copy constructible.
///     3     Check if the type is copy constructible      It should be copy constructible.
///     4     Check if the type is not move constructible  It should not be move constructible.
///     5     Check if the type is not an lvalue reference It should not be.
///     6     Check if the type is constructible           It should be constructible.
/// ========= ============================================ ====================================
///
/// @endverbatim
/// @}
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

    ASSERT_EQ(false,
              (std::is_same<ara::core::Optional<int>::value_type,
                            std::enable_if<!std::is_lvalue_reference<ara::core::Optional<int>>::value>::type>::value));

    ASSERT_EQ(true,
              !(std::is_same<ara::core::Optional<int>::value_type,
                             std::enable_if<std::is_constructible<ara::core::Optional<int>>::value>::type>::value));
}

} // namespace core_optional_ut
