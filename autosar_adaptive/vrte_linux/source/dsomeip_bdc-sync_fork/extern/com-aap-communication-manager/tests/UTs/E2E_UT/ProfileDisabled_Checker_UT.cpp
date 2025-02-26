/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

// Unit under Test
#include "ProfileDisabled_Checker.cpp"

#include "Common.hpp"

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

class ProfileDisabled_Checker_UT : public ::testing::Test
{
public:
    ProfileDisabled_Checker_UT()
    {
        profileDisabledChecker = std::make_unique<Checker>();
    }
	
    std::unique_ptr<Checker> profileDisabledChecker{nullptr};
};

TEST_F(ProfileDisabled_Checker_UT, GetHeaderSizeChecker)
{
    EXPECT_EQ(profileDisabledChecker->getE2EHeaderLength(), 0);
}

TEST_F(ProfileDisabled_Checker_UT, CallCheckerCheckFunction)
{
    uint8_t buffer[26] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'C', 'R', 'C', '-', '6', '4'};
    e2eResult result   = profileDisabledChecker->check(buffer, 26, nullptr, 0);

    EXPECT_EQ(result.checkStatus, ::com::e2e::InternalProfileCheckStatus::kCheckDisabled);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kStateMDisabled);
}

TEST_F(ProfileDisabled_Checker_UT, TestUnsupportedFunction)
{
    std::vector<uint8_t> buffer          = {0, 0, 0, 0, 0, 0, 0, 0,   0,   0,   0,   0,   0,
                                            0, 0, 0, 0, 0, 0, 0, 'C', 'R', 'C', '-', '6', '4'};
    std::vector<uint8_t> expected_output = {0, 0, 0, 0, 0, 0, 0, 0,   0,   0,   0,   0,   0,
                                            0, 0, 0, 0, 0, 0, 0, 'C', 'R', 'C', '-', '6', '4'};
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
