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

#include "pipc/pub_sub/LoanPublisher.hpp"

// Mockins

// Mocks

// Unit Under Test
#define private public
#define protected public
#include "pipc/field/LoanPublisher.hpp"
#undef private
#undef protected

#include "gtest/gtest.h"

using namespace pipc;
using namespace ::testing;

namespace test
{
namespace field_ut
{
/// @defgroup LoanPublisher_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanPublisher_UT
///     :id: TS_LoanPublisher_UT
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_interface
///
///     **Test Design**
///
///         This test is about checking the main polymorphic relationship between FieldLoanPublisher and LoanPublisher.
///         Namely, this short test is asserting the fact that the FieldLoanPublisher and LoanPublisher classes are
///         related one to each other (LoanPublisher being the parent class in this case).
///
///     *Test techniques rationale:*
///            - **equivalence class testing** is not applicable, there are not multiple test cases involved.
///            - **boundary testing method** is not applicable, no specific values limits are used here
///            - **requirement based method** is not applicable, this is a Unit Test
///            - **interface testing** is applicable, the polymorphic relationship between the 2 classes is asserted. However, in this case, no member functions are directly tested, see extended rational.
///
///     *Extended test techniques rational*
///            - **interface testing** applies since the standard function is used to check the relationship between the 2 classes, namely std::is_base_of<LoanPublisher, FieldLoanPublisher>::value
///
///     .. doxygengroup:: LoanPublisher_UT_Test_Cases
///        :project: PIPC
///
/// @endverbatim
class LoanPublisher_UT : public ::testing::Test
{
};

/// @addtogroup LoanPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that LoanPublisher is the parent class of FieldLoanPublisher.**
///
/// **Test Steps**
///     #. Check that FieldLoanPublisher is derived from LoanPublisher. This will lead to state notification in app layer.
///
/// **Expected Result:**
///     FieldLoanPublisher is a child class of LoanPublisher.
///
/// Test Methods:
///     test_interface
/// @endverbatim
TEST_F(LoanPublisher_UT, checkType)
{
    // The standalone runtime will lead to a state notification in the app layer
    using FieldLoanPublisher = field::LoanPublisher<uint8_t, 1, 1>;
    using LoanPublisher      = pub_sub::LoanPublisher<uint8_t, 1, 1, field::LoanPublisherPtmpLayer<1>>;
    ASSERT_TRUE((std::is_base_of<LoanPublisher, FieldLoanPublisher>::value));
}

} // namespace field_ut
} // namespace test
