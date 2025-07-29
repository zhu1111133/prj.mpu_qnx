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
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <string>
#include <type_traits>

#include <ara/core/string.h>
EXCLUDE_COVERAGE_END

#include "core/utility.h"

/// @page UnitComponentBinaryGenericTestSpec
/// @{
/// @verbatim embed:rst:leading-slashes
///
///    Test Environment & Preparation
///    """"""""""""""""""""""""""""""
///
///        A clean test-image using the base BSP package of supported variants (QNX, Linux & their target architectures)
///        is used, onto which all tests that are expected to be executed and their respective dependencies (in this case,
///        the GoogleTest libraries) are copied. For source-code instrumentation in order to generate code coverage reports,
///        the CTC++ tooling library is also deployed on the test image.
///
///    Test Execution
///    """"""""""""""
///
///        Once the test image is prepared, it is booted up on the respective target platform. The pytatoo framework
///        offers a set of utilities that are used to remotely execute the tests on the target from the host, which
///        is followed by transferring the generated test-result files to the host via an ssh session. CTC++ provides
///        utilities that help collect the instrumented source-code object files and parse/render them into a HTML
///        report. The code-coverage report together with the test-result files are generated into the HTML product
///        documentation as evidence/proof of testing.
///
///    Expected Result
///    """""""""""""""
///
///        All the individual test-cases defined below must pass successfully, without reporting any errors.
///
/// @endverbatim
/// @}

using ::testing::_;
using namespace ara::log::internal;

/// @brief Unit/Component/Binary Tests of Utility Header functions
///
/// @defgroup UtilityUnitComponentBinaryTests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Utility_F/0
///    :id: TS_UT_TS_CT_TS_BT_UTILITY
///    :status: accepted
///    :satisfied_by: UT_CT_BT_TESTFILE_UTILITY
///    :tests: SC_LOG_CORE, SB_LOG-FRAMEWORK-CORE
///    :tags: test_interface, test_equi_class, no_test_req_based, no_test_boundary, no_test_fault_inj
///
///    Test Design
///    """""""""""
///
///    - Verify the behaviour of the utility header ``ara::log::internal::to_string()`` function overloads for different data-types.
///    - The tested types are: ``int``, ``long``, ``long long``, ``unsigned``, ``unsigned long``, ``unsigned long long``,
///      ``float``, ``double`` and ``long double`` (equivalence class partitions).
///    - For ease of testing, the GoogleTest Framework's ``TYPED_TEST`` macro is used.
///
///    .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///       :project: dev-aap-ara-log
///
///    Justification for unused test strategies
///    """"""""""""""""""""""""""""""""""""""""
///
///    1. There are no specific faults that can be injected into these functions due to their simplistic nature of implementation,
///       hence fault-injection technique is not employed here.
///    2. The underlying ``std::to_string()`` API is a standard library function, and already tested for boundary values of supported types.
///    3. The functions defined inside the internal utility header are an implementation detail, and have no dedicated requirements.
///       Hence, requirements-based testing is excluded from this test.
///
/// @endverbatim

namespace log_utility_ut {

using TestTypes =
    ::testing::Types<int, long, long long, unsigned, unsigned long, unsigned long long, float, double, long double>;

template <typename T>
class Utility_F : public ::testing::Test {};

TYPED_TEST_CASE(Utility_F, TestTypes);

/// @addtogroup Utility_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behaviour of the ``to_string()`` function.
///
/// ========= ================================================== ==================================================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ==================================================
/// 1         Call to_string with a value of type T.              The result is identical to std::to_string.
/// ========= ================================================== ==================================================
///
/// @endverbatim
TYPED_TEST(Utility_F, ToString_Identical_ToStdToString) {
    TypeParam value = 42;

    std::string tmp = std::to_string(value);
    StringType expected(tmp.c_str());

    auto result = to_string(value);

    ASSERT_EQ(expected, result);
}

} // namespace log_utility_ut

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);
    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().initialize(
        static_cast<std::size_t>(bosch::vrte::log::MP_CAP));

    auto x = RUN_ALL_TESTS();

    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().deinitialize();
    return x;
}
