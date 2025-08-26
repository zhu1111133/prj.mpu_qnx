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
#include <string>

#undef USE_ARA_CORE
#define USE_ARA_CORE true

#if USE_ARA_CORE

#include "ara/core/optional.h"
using namespace ara::core;
#define opt_t Optional

#else

#include <optional>
using namespace std;
#define opt_t std::optional

#endif

namespace core_optional_relops_ut {
/// @brief Unit/Component/Binary Tests for Optional class relational operators functionality
///
/// @page OptionalRelOpsUnitComponentBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: OptionalRelOpsTest
///     :id: TS_UT_TS_CT_TS_BT_OPTIONALRELOPS
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_OPTIONALRELOPS
///     :tests: SWS_CORE_01033, SWS_AUTOSAR_CORETYPES_EXT_222470, SC_ARA_CORE_RETURN_VALUE, SB_CORETYPES, PUB_CORE_OPTIONAL_INTERFACE
///     :tags: test_req_based, test_interface
///
///     **Test Goal:**
///
///         Verify the behavior of the Optional class relational operators for different scenarios.
///
///     .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///        :project: ara-core
///
///     **Test Cases:**
///
///         .. doxygenpage:: OptionalRelOpsUnitComponentBinaryTestCases
///            :project: ara-core
///
/// @endverbatim
/// @}

using O = opt_t<int>;

/// @page OptionalRelOpsUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class relational operators with other Optionals.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(const Optional<T>& x, const Optional<U>& y)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::operator!=(const Optional<T>& x, const Optional<U>& y)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_relops_ut::TEST(OptionalRelOpsTest, Equality_OptionalWithOptional_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222470`.
///
/// ========= ========================================================== ====================================
/// Test Step Description                                                Expected Result
/// ========= ========================================================== ====================================
///     1     Compare two empty Optionals for equality.                  Both Optionals are equal.
///     2     Compare one non-empty Optional with empty.                 Optionals are not equal.
///     3     Compare two non-empty Optionals.                           Optionals are not equal.
///     4     Compare two non-empty Optionals containing the same value. Optionals are equal.
/// ========= ========================================================== ====================================
///
/// @endverbatim
/// @}
TEST(OptionalRelOpsTest, Equality_OptionalWithOptional_Success) {
    {
        O o1, o2;
        ASSERT_TRUE(o1 == o2);
        ASSERT_FALSE(o1 != o2);
    }
    {
        O o1 {1};
        O o2;
        ASSERT_FALSE(o1 == o2);
        ASSERT_TRUE(o1 != o2);

        ASSERT_FALSE(o2 == o1);
        ASSERT_TRUE(o2 != o1);
    }
    {
        O o1 {1};
        O o2 {2};
        ASSERT_FALSE(o1 == o2);
        ASSERT_TRUE(o1 != o2);

        ASSERT_FALSE(o2 == o1);
        ASSERT_TRUE(o2 != o1);
    }
    {
        O o1 {1};
        O o2 {1};
        ASSERT_TRUE(o1 == o2);
        ASSERT_FALSE(o1 != o2);
    }
}

/// @page OptionalRelOpsUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class relational operators with int.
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
/// .. doxygenfunction:: core_optional_relops_ut::TEST(OptionalRelOpsTest, Equality_OptionalWithInt_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222470`.
///
/// ========= ============================================================================ ====================================
/// Test Step Description                                                                  Expected Result
/// ========= ============================================================================ ====================================
///     1     Compare empty Optional with int.                                             Values are not equal.
///     2     Compare non-empty Optional with int that is different from contained value.  Values are not equal.
///     3     Compare non-empty Optional with int that is the same as contained value.     Values are equal.
/// ========= ============================================================================ ====================================
///
/// @endverbatim
/// @}
TEST(OptionalRelOpsTest, Equality_OptionalWithInt_Success) {
    int test_integer = 1;
    {
        O o;
        ASSERT_FALSE(o == test_integer);
        ASSERT_TRUE(o != test_integer);
        ASSERT_FALSE(test_integer == o);
        ASSERT_TRUE(test_integer != o);
    }
    {
        O o {3};
        ASSERT_FALSE(o == test_integer);
        ASSERT_TRUE(o != test_integer);

        ASSERT_FALSE(test_integer == o);
        ASSERT_TRUE(test_integer != o);
    }
    {
        O o {1};
        ASSERT_TRUE(o == test_integer);
        ASSERT_FALSE(o != test_integer);

        ASSERT_TRUE(test_integer == o);
        ASSERT_FALSE(test_integer != o);
    }
}

/// @page OptionalRelOpsUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class relational operators with nullopt.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator==(const Optional<T>& x, nullopt_t) noexcept
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::operator==(nullopt_t, const Optional<T>& x) noexcept
///    :project: ara-core
///    :outline:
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
/// .. doxygenfunction:: core_optional_relops_ut::TEST(OptionalRelOpsTest, Equality_OptionalWithNullOpt_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222470`.
///
/// ========= =========================================== ====================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ====================================
///     1     Compare empty Optional with nullopt.        Optionals are equal.
///     2     Compare non-empty Optional with nullopt.    Optionals are not equal.
/// ========= =========================================== ====================================
///
/// @endverbatim
/// @}
TEST(OptionalRelOpsTest, Equality_OptionalWithNullOpt_Success) {
    {
        O o;
        ASSERT_TRUE(o == nullopt);
        ASSERT_TRUE(nullopt == o);
        ASSERT_FALSE(o != nullopt);
        ASSERT_FALSE(nullopt != o);
    }
    {
        O o { in_place};
        ASSERT_FALSE(o == nullopt);
        ASSERT_FALSE(nullopt == o);
        ASSERT_TRUE(o != nullopt);
        ASSERT_TRUE(nullopt != o);
    }
}

/// @page OptionalRelOpsUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class relational operators with other Optionals.
///
/// *Methods under Test:*
///
/// .. doxygenfunction:: ara::core::operator<(const Optional<T>& x, const Optional<U>& y)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::operator>(const Optional<T>& x, const Optional<U>& y)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::operator<=(const Optional<T>& x, const Optional<U>& y)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::operator>=(const Optional<T>& x, const Optional<U>& y)
///    :project: ara-core
///    :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_optional_relops_ut::TEST(OptionalRelOpsTest, SmallerGreater_OptionalWithOptional_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222470`.
///
/// ========= ============================================================== =====================================================
/// Test Step Description                                                    Expected Result
/// ========= ============================================================== =====================================================
///     1     Compare two empty Optionals for less than or equal to and      Optionals are not greater than each other.
///           greater than or equal to.                                      Optionals are not less than each other.
///     2     Compare non-empty Optional with empty Optional for             Non-empty Optional is greater than empty Optional.
///           less than, greater than, less than or equal to, and greater    Empty Optional is less than non-empty Optional.
///           than or equal to.
///     3     Compare two non-empty Optionals containing different values    First Optional is less than the second.
///           for less than, greater than, less than or equal to, and        Second Optional is greater than the first.
///           greater than or equal to.
///     4     Compare two non-empty Optionals containing the same value      Optionals are equal.
///           for less than, greater than, less than or equal to, and
///           greater than or equal to.
/// ========= ============================================================== =====================================================
///
/// @endverbatim
/// @}
TEST(OptionalRelOpsTest, SmallerGreater_OptionalWithOptional_Success) {
    {
        O o1, o2;
        ASSERT_FALSE(o1 > o2);
        ASSERT_FALSE(o2 > o1);

        ASSERT_TRUE(o1 <= o2);
        ASSERT_TRUE(o2 <= o1);
    }
    {
        O o1 {1};
        O o2;
        ASSERT_TRUE(o2 < o1);
        ASSERT_TRUE(o1 > o2);
        ASSERT_FALSE(o2 > o1);
        ASSERT_FALSE(o1 < o2);

        ASSERT_TRUE(o2 <= o1);
        ASSERT_FALSE(o2 >= o1);
    }
    {
        O o1 {1};
        O o2 {3};
        ASSERT_TRUE(o1 < o2);
        ASSERT_TRUE(o2 > o1);
        ASSERT_FALSE(o1 > o2);
        ASSERT_FALSE(o2 < o1);

        ASSERT_TRUE(o1 <= o2);
        ASSERT_FALSE(o1 >= o2);
    }
    {
        O o1 {1};
        O o2 {1};
        ASSERT_FALSE(o1 < o2);
        ASSERT_FALSE(o2 > o1);
        ASSERT_FALSE(o1 > o2);
        ASSERT_FALSE(o2 < o1);

        ASSERT_TRUE(o1 <= o2);
        ASSERT_TRUE(o1 >= o2);
    }
}

/// @page OptionalRelOpsUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class relational operators with int.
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
/// .. doxygenfunction:: ara::core::operator<=(const Optional<T>& x, const U& v)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::operator<=(const U& v, const Optional<T>& x)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::operator>(const Optional<T>& x, const U& v)
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::operator>(const U& v, const Optional<T>& x)
///    :project: ara-core
///    :outline:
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
/// .. doxygenfunction:: core_optional_relops_ut::TEST(OptionalRelOpsTest, SmallerGreater_OptionalWithInt_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222470`.
///
/// ========= =========================================== =======================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== =======================================
///     1     Compare empty Optional with int for         Value in Optional is not equal to int.
///           less than, greater than, less than or
///           equal to, and greater than or equal to.
///     2     Compare non-empty Optional with int for     Value in Optional is not equal to int.
///           less than, greater than, less than or
///           equal to, and greater than or equal to.
///     3     Compare non-empty equal Optional with int   Value in Optional is equal to int.
///           for less than, greater than, less than or
///           equal to, and greater than or equal to.
/// ========= =========================================== =======================================
///
/// @endverbatim
/// @}
TEST(OptionalRelOpsTest, SmallerGreater_OptionalWithInt_Success) {
    int test_integer = 1;
    {
        O o1;
        ASSERT_FALSE(o1 > test_integer);
        ASSERT_FALSE(test_integer < o1);
        ASSERT_TRUE(test_integer > o1);
        ASSERT_TRUE(o1 < test_integer);

        ASSERT_TRUE(o1 <= test_integer);
        ASSERT_TRUE(test_integer >= o1);
        ASSERT_FALSE(test_integer <= o1);
        ASSERT_FALSE(o1 >= test_integer);
    }
    {
        O o1 {3};
        ASSERT_TRUE(o1 > test_integer);
        ASSERT_TRUE(test_integer < o1);
        ASSERT_FALSE(o1 < test_integer);
        ASSERT_FALSE(test_integer > o1);

        ASSERT_TRUE(o1 >= test_integer);
        ASSERT_TRUE(test_integer <= o1);
        ASSERT_FALSE(o1 <= test_integer);
        ASSERT_FALSE(test_integer >= o1);
    }
    {
        O o1 {1};
        ASSERT_FALSE(o1 < test_integer);
        ASSERT_FALSE(test_integer > o1);
        ASSERT_FALSE(o1 > test_integer);
        ASSERT_FALSE(test_integer < o1);

        ASSERT_TRUE(o1 <= test_integer);
        ASSERT_TRUE(test_integer >= o1);
        ASSERT_TRUE(o1 >= test_integer);
        ASSERT_TRUE(test_integer <= o1);
    }
}

/// @page OptionalRelOpsUnitComponentBinaryTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Cases:** Verify the behavior of the Optional class relational operators with nullopt.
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
/// .. doxygenfunction:: ara::core::operator<=(const Optional<T>& x, nullopt_t) noexcept
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::operator<=(nullopt_t, const Optional<T>&) noexcept
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::operator>(const Optional<T>& x, nullopt_t) noexcept
///    :project: ara-core
///    :outline:
///
/// .. doxygenfunction:: ara::core::operator>(nullopt_t, const Optional<T>&) noexcept
///    :project: ara-core
///    :outline:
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
/// .. doxygenfunction:: core_optional_relops_ut::TEST(OptionalRelOpsTest, SmallerGreater_OptionalWithNullopt_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements & Interface-based test, for :need:`SWS_AUTOSAR_CORETYPES_EXT_222470`.
///
/// ========= =========================================== ============================================
/// Test Step Description                                 Expected Result
/// ========= =========================================== ============================================
///     1     Compare empty Optional with nullopt for     Both Optional and nullopt are equal.
///           less than, greater than, less than or equal
///           to, and greater than or equal to.
///     2     Compare non-empty Optional with nullopt     Non-empty Optional is greater than nullopt.
///           for less than, greater than, less than or
///           equal to, and greater than or equal to.
/// ========= =========================================== ============================================
///
/// @endverbatim
/// @}
TEST(OptionalRelOpsTest, SmallerGreater_OptionalWithNullopt_Success) {
    {
        O o;
        ASSERT_FALSE(o < nullopt);
        ASSERT_FALSE(nullopt < o);
        ASSERT_FALSE(o > nullopt);
        ASSERT_FALSE(nullopt > o);

        ASSERT_TRUE(o <= nullopt);
        ASSERT_TRUE(nullopt <= o);
        ASSERT_TRUE(o >= nullopt);
        ASSERT_TRUE(nullopt >= o);
    }
    {
        O o { in_place};
        ASSERT_FALSE(o < nullopt);
        ASSERT_TRUE(nullopt < o);
        ASSERT_TRUE(o > nullopt);
        ASSERT_FALSE(nullopt > o);

        ASSERT_FALSE(o <= nullopt);
        ASSERT_TRUE(nullopt <= o);
        ASSERT_TRUE(o >= nullopt);
        ASSERT_FALSE(nullopt >= o);
    }
}

} // namespace core_optional_relops_ut
