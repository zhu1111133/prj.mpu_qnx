//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
/// @copyright (c) 2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================================
//
/// @file      SecOC_CT.cpp
/// @brief     This component test case is to verify the components related to SecOC.
//==============================================================================================

#include "ara/com/secoc/impl_type_verificationstatusresult.h"

#include "gtest/gtest.h"
#include <type_traits>

namespace com
{
namespace templates
{
namespace testing
{
using namespace ara::com::secoc;

/// @brief SecOC Component Test
///
/// @page CT_SecOC
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SecOC_CT
///     :id: TS_CT_SecOC
///     :status: accepted
///     :tests: SWS_CM_EXT_11284, SC_COM_SECOC
///     :tags: test_equi_class, test_req_based, test_interface, test_boundary
///
///      Test scope:
///      """""""""""
///
///         This component test is focusing on verifying that the components related to the SecOC operation
///         are complaint to the specifications.
///
///      Test design:
///      """"""""""""
///
///         Testing that the VerificationStatusResult structure is compliant to the specification.
///
///     .. doxygenpage:: CT_SecOC_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class SecOC_CT : public ::testing::Test
{
};

// clang-format off
/// @page CT_SecOC_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== =============================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== =============================================================================================
///     1     Check that the VerificationStatusResult underlying type.                                             The data structure VerificationStatusResult underlying type is uint8_t.
///
///     2     Check that the VerificationStatusResult is compliant to the specification.                           The data structure VerificationStatusResult is an enum.
///
///     3     Check the VerificationStatusResult contents                                                          VerificationStatusResult contains all verification status as per the specification.
///
///     4     Check the VerificationStatusResult structure for out of boundary                                     VerificationStatusResult structure tested upper limit out of boundary.
/// ========= ================================================================================================== =============================================================================================
///
///      Test Steps
///      """"""""""
///
///     1. Check that the VerificationStatusResult is an enum
///     2. Verify that VerificationStatusResult contains all verification status.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_11284]}
/// @}
// clang-format on
TEST(SecOC_CT, TestVerificationStatusResult)
{
    // Verify that the unterlying type of VerificationStatusResult is uint8_t
    ASSERT_TRUE((std::is_same<std::underlying_type<VerificationStatusResult>::type, uint8_t>::value));

    // Verify that the VerificationStatusResult is a data structure
    ASSERT_TRUE(std::is_enum<VerificationStatusResult>::value);

    // Verify that the data structure contains all verification status
    uint8_t counter = 0U;
    for (uint8_t i = 0U; i <= static_cast<uint8_t>(VerificationStatusResult::kSecOcVerificationFailureOverwritten) + 1U;
         ++i)
    {
        VerificationStatusResult result = static_cast<VerificationStatusResult>(i);
        switch (result)
        {
        case VerificationStatusResult::kSecOcVerificationSuccess:
            ASSERT_EQ(i, 0U);
            break;
        case VerificationStatusResult::kSecOcVerificationFailure:
            ASSERT_EQ(i, 1U);
            break;
        case VerificationStatusResult::kSecOcFreshnessFailure:
            ASSERT_EQ(i, 2U);
            break;
        case VerificationStatusResult::kSecOcAuthenticationBuildFailure:
            ASSERT_EQ(i, 3U);
            break;
        case VerificationStatusResult::kSecOcNoVerification:
            ASSERT_EQ(i, 4U);
            break;
        case VerificationStatusResult::kSecOcVerificationFailureOverwritten:
            ASSERT_EQ(i, 5U);
            break;
        default:
            counter++;
        }
    }

    // Verify exactly 1 value is out of boundary (upper limit)
    ASSERT_EQ(counter, 1U);
}

} // namespace testing
} // namespace templates
} // namespace com
