/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#include "Common.hpp"

// Unit under Test
#include "ProfileDisabled_Checker.cpp"

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace profile_disabled
{
namespace testing
{
using e2eResult = ::com::e2e::InternalResult;

/// @defgroup ProfileDisabled_Checker_UT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ProfileDisabled_Checker_UT
///     :id: TS_UT_PROFILEDISABLEDCHECKER
///     :status: accepted
///     :tests: SWS_CM_EXT_90413, SC_COM_E2E
///     :tags: test_interface
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          Checker class.
///
///      **Test Design**
///
///          Create a Checker instance and call the various member functions.
///
///          .. doxygengroup:: ProfileDisabled_Checker_UT_Test_Cases
///              :project: VRTE
/// @endverbatim

class ProfileDisabled_Checker_UT : public ::testing::Test
{
public:
    ProfileDisabled_Checker_UT()
    {
        profileDisabledChecker = std::make_unique<Checker>();
    }

    std::unique_ptr<Checker> profileDisabledChecker{nullptr};
};

/// @addtogroup ProfileDisabled_Checker_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check getE2EHeaderLength()**
///
/// **Test Steps**
///
///  1. Call getE2EHeaderLength().
///
/// **Expected Result**
///
///  1. The call returned 0.
///
/// @endverbatim
TEST_F(ProfileDisabled_Checker_UT, GetHeaderSizeChecker)
{
    EXPECT_EQ(profileDisabledChecker->getE2EHeaderLength(), 0);
}

/// @addtogroup ProfileDisabled_Checker_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check check() without calling setOffset()**
///
/// **Test Steps**
///
///  1. Call check().
///
/// **Expected Result**
///
///  1. The call returned the check status kCheckDisabled and the sm status
///     kStateMDisabled.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_90413]}
TEST_F(ProfileDisabled_Checker_UT, CallCheckerCheckFunction)
{
    uint8_t buffer[26] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'C', 'R', 'C', '-', '6', '4'};
    e2eResult result   = profileDisabledChecker->check(buffer, 26, nullptr, 0);

    EXPECT_EQ(result.checkStatus, ::com::e2e::InternalProfileCheckStatus::kCheckDisabled);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kStateMDisabled);
}

/// @addtogroup ProfileDisabled_Checker_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check check() after calling setOffset()**
///
/// **Test Steps**
///
///  1. Call setOffset().
///  2. Call check() without data and source id.
///  3. Call check() with data and source id.
///
/// **Expected Result**
///
///  1. Both calls returned the check status kCheckDisabled and the sm status
///     kStateMDisabled.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_90413]}
TEST_F(ProfileDisabled_Checker_UT, TestUnsupportedFunction)
{
    // clang-format off
    std::vector<uint8_t> buffer          = {0, 0, 0, 0, 0, 0, 0, 0,   0,   0,   0,   0,   0,
                                            0, 0, 0, 0, 0, 0, 0, 'C', 'R', 'C', '-', '6', '4'};
    std::vector<uint8_t> expected_output = {0, 0, 0, 0, 0, 0, 0, 0,   0,   0,   0,   0,   0,
                                            0, 0, 0, 0, 0, 0, 0, 'C', 'R', 'C', '-', '6', '4'};
    // clang-format on
    uint32_t dataId{0};
    uint32_t counter{0};
    uint32_t sourceId{0};

    profileDisabledChecker->setOffset(8U);

    e2eResult result = profileDisabledChecker->check(MessageType::kRequest,
                                                     MessageResult::kOk,
                                                     counter,
                                                     buffer.data(),
                                                     buffer.size());
    EXPECT_EQ(result.checkStatus, com::e2e::InternalProfileCheckStatus::kCheckDisabled);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kStateMDisabled);

    result = profileDisabledChecker->check(MessageType::kRequest,
                                           MessageResult::kOk,
                                           dataId,
                                           sourceId,
                                           counter,
                                           buffer.data(),
                                           buffer.size());
    EXPECT_EQ(result.checkStatus, com::e2e::InternalProfileCheckStatus::kCheckDisabled);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kStateMDisabled);
}

} // namespace testing
} // namespace profile_disabled
} // namespace e2e
} // namespace com
