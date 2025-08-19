//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

// Unit Under Test
#define noreturn
#include "Stubs/error_code.h"
#include "ara/com/e2e/e2e_error_domain.h"
#undef noreturn

#include "gtest/gtest.h"
#include <array>

using CodeType  = ara::core::ErrorDomain::CodeType;
using ErrorCode = ara::core::ErrorCode;
using E2EErrc   = ara::com::e2e::E2EErrc;

/// @defgroup e2e_error_domain_tests ara_com UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: E2EErrorDomain_UT
///     :id: TS_UT_E2EErrorDomain
///     :status: accepted
///     :tests: SWS_CM_EXT_99026
///     :tags: test_req_based, test_equi_class, test_boundary
///
///     **Test Scope**
///
///         Testing of e2e error domain.
///
///     **Test Design**
///
///         Check the creation of a new E2EErrorDomain instance and call the various member functions.
///
///         .. doxygengroup:: E2E_Error_Domain_Test_Cases
///             :project: VRTE
///
/// @endverbatim

/// @addtogroup E2E_Error_Domain_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that the behaviors of API functions are as expected**
///
/// **Test Steps**
///  1. Call Message().
///  2. Call Name().
///  3. Call ThrowAsException().
///  4. Call ThrowAsException() with kOk.
///
/// **Expected Result**
///  1. The return value of Message() is the correct English text related to ErrorCode.
///  2. The return value of Name() is a string associated with E2EErrorDomain.
///  3. The exception with E2EException occurs after calling ThrowAsException().
///  4. The exception does not occur after calling ThrowAsException().
///
/// @endverbatim
// @ID{[SWS_CM_EXT_99026]}
TEST(E2EErrorDomain, CoverageReport)
{
    ara::com::e2e::E2EErrorDomain eed;

    const std::size_t N = 6;

    // Message
    std::array<E2EErrc, N> errCodeList{
        E2EErrc::kOk,
        E2EErrc::kRepeated,
        E2EErrc::kWrongSequence,
        E2EErrc::kError,
        E2EErrc::kNotAvailable,
        E2EErrc::kNoNewData,
    };
    std::array<std::string, N> errMsg{
        "No Error.",
        "Data has a repated counter.",
        "Counter jump changed more than the allowed delta.",
        "Error not related to counters occurred.",
        "No value has been received yet.",
        "No new data is available.",
    };

    for (size_t i = 0; i < errCodeList.size(); i++)
    {
        std::string err = eed.Message(static_cast<CodeType>(errCodeList[i]));
        ASSERT_EQ(err, errMsg[i]);
    }
    // default case: "Unknow error."
    std::string err_unknow = eed.Message(static_cast<CodeType>(39u));
    ASSERT_EQ(err_unknow, "Unknown error.");

    // Name
    EXPECT_EQ(eed.Name(), "E2E");

    // ThrowAsException
    EXPECT_THROW(eed.ThrowAsException(E2EErrc::kNoNewData), ara::com::e2e::E2EException);

    // Fake only to increase coverage to 100%
    EXPECT_NO_THROW(eed.ThrowAsException(E2EErrc::kOk));
}
