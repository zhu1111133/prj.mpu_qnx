//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

// Unit Under Test
#include "DelegateSecOCTypes.hpp"

#include "gtest/gtest.h"

using namespace com::someip;

/// @defgroup DelegateSecOCTypes_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: DelegateSecOCTypes_UT
///     :id: TS_UT_DelegateSecOCTypes
///     :status: accepted
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of helper functions for SecOC.
///
///     **Test Design**
///
///         Call the required functions and check expected behaviour.
///
///     .. doxygengroup:: DelegateSecOCTypes_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim

/// @addtogroup DelegateSecOCTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that translateSecocResult works as expected.**
///
/// **Test Steps**
///  1. Call translateSecocResult with possible SecOcStatusResult.
///
/// **Expected Result**
///  1. SecOcStatusResult are mapped correctly to VerificationStatusResult.
///
/// @endverbatim
TEST(DelegateSecOCTypes_UT, translateSecocResult)
{
    std::vector<SecOcStatusResult> secocResultList{SecOcStatusResult::kSecOcVerificationSuccess,
                                                   SecOcStatusResult::kSecOcVerificationFailure,
                                                   SecOcStatusResult::kSecOcFreshnessFailure,
                                                   SecOcStatusResult::kSecOcAuthenticationBuildFailure,
                                                   SecOcStatusResult::kSecOcNoVerification,
                                                   SecOcStatusResult::kSecOcVerificationFailureOverwritten};

    std::vector<VerificationStatusResult>
        verificationResultList{VerificationStatusResult::kSecOcVerificationSuccess,
                               VerificationStatusResult::kSecOcVerificationFailure,
                               VerificationStatusResult::kSecOcFreshnessFailure,
                               VerificationStatusResult::kSecOcAuthenticationBuildFailure,
                               VerificationStatusResult::kSecOcNoVerification,
                               VerificationStatusResult::kSecOcVerificationFailureOverwritten};

    for (size_t i = 0; i < secocResultList.size(); i++)
    {
        auto verificationResult = translateSecocResult(secocResultList[i]);
        ASSERT_EQ(verificationResult, verificationResultList[i]);
    }

    // default case
    auto verificationResult = translateSecocResult(static_cast<SecOcStatusResult>(228));
    ASSERT_EQ(verificationResult, VerificationStatusResult::kSecOcVerificationFailure);
}

/// @addtogroup DelegateSecOCTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that hasSecOC works as expected.**
///
/// **Test Steps**
///  1. Call hasSecOC with different event configuration.
///
/// **Expected Result**
///  1. hasSecOC returns true only for valid cases.
///
/// @endverbatim
TEST(DelegateSecOCTypes_UT, hasSecOC)
{
    // Default event
    {
        EventDefinition event;
        EXPECT_FALSE(hasSecOC(event));
    }

    // Someip secoc and not signal based
    {
        EventDefinition event;
        event.secOcConfig.secOCState = static_cast<uint8_t>(SecOCState::kSomeipOk);
        EXPECT_TRUE(hasSecOC(event));
    }

    // Someip secoc and signal based
    {
        EventDefinition event;
        event.secOcConfig.secOCState = static_cast<uint8_t>(SecOCState::kSomeipOk);
        event.isSignalBased          = true;
        EXPECT_FALSE(hasSecOC(event));
    }

    // S2S secoc and signal based
    {
        EventDefinition event;
        event.secOcConfig.secOCState = static_cast<uint8_t>(SecOCState::kS2SOk);
        event.isSignalBased          = true;
        EXPECT_TRUE(hasSecOC(event));
    }
}
