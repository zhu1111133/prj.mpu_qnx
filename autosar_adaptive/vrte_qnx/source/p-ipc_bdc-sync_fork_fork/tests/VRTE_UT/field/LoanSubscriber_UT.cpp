//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "pipc/pub_sub/LoanSubscriber.hpp"

// Mockins

// Mocks

// Unit Under Test
#define private public
#define protected public
#include "pipc/field/LoanSubscriber.hpp"
#undef private
#undef protected

#include "gtest/gtest.h"

using namespace pipc;
using namespace ::testing;

namespace test
{
namespace field_ut
{
/// @defgroup LoanSubscriber_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanSubscriber_UT
///     :id: TS_LoanSubscriber_UT
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_interface
///
///     **Test Design**
///
///     Scope of the test is to check that FieldLoanSubscriber is related to LoanSubscriber, performing a state notification in the app layer.
///
///     *Test techniques rationale:*
///            - **equivalence class testing** is not applicable, there are not multiple test cases involved.
///            - **boundary testing method** is not applicable, no specific values limits are used here
///            - **requirement based method** is not applicable, this is a Unit Test
///            - **interface testing** is applicable, different methods on Loan classes are used.
///
///     .. doxygengroup:: LoanSubscriber_UT_Test_Cases
///        :project: PIPC
///
/// @endverbatim
class LoanSubscriber_UT : public ::testing::Test
{
};

/// @addtogroup LoanSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that FieldLoanSubscriber is derived from LoanSubscriber.**
///
/// **Test Steps**
///     #. Check that FieldLoanSubscriber is derived from LoanSubscriber. This will lead to state notification in app layer.
///
/// **Expected Result:**
///     FieldLoanPublisher is a child class of LoanPublisher.
///
/// Test Methods:
///     test_interface
/// @endverbatim
TEST_F(LoanSubscriber_UT, checkType)
{
    // The standalone runtime will lead to a state notification in the app layer
    using FieldLoanSubscriber = field::LoanSubscriber<uint8_t>;
    using LoanSubscriber      = pub_sub::LoanSubscriber<uint8_t>;
    ASSERT_TRUE((std::is_base_of<LoanSubscriber, FieldLoanSubscriber>::value));
}

} // namespace field_ut
} // namespace test
