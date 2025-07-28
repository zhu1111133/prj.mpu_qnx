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
#include "ara/com/e2e/e2e_error_domain.h"

#include "gtest/gtest.h"
#include <array>

using CodeType  = ara::core::ErrorDomain::CodeType;
using ErrorCode = ara::core::ErrorCode;
using E2EErrc   = ara::com::e2e::E2EErrc;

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
}
