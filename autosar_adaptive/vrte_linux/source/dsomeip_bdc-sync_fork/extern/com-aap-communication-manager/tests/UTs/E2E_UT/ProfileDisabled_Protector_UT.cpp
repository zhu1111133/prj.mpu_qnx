/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

// Unit under Test
#include "ProfileDisabled_Protector.cpp"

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

class ProfileDisabled_Protector_UT : public ::testing::Test
{
public:
    ProfileDisabled_Protector_UT()
    {
        profileDisabledProtector = std::make_unique<Protector>();
    }
	
    std::unique_ptr<Protector> profileDisabledProtector{nullptr};
};

TEST_F(ProfileDisabled_Protector_UT, GetHeaderSizeProtector)
{
    EXPECT_EQ(profileDisabledProtector->getE2EHeaderLength(), 0);
}

TEST_F(ProfileDisabled_Protector_UT, CallProtectorProtectFunction)
{
    uint8_t buffer[26] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'C', 'R', 'C', '-', '6', '4'};
    uint8_t expected_output[26] = {0, 0, 0, 0, 0, 0, 0, 0,   0,   0,   0,   0,   0,
                                   0, 0, 0, 0, 0, 0, 0, 'C', 'R', 'C', '-', '6', '4'};
    // Buffer should not change
    ProtectStatus protectStatus = profileDisabledProtector->protect(buffer, 26, nullptr, 0);

    EXPECT_EQ(protectStatus, ProtectStatus::kProtectDisabled);

    for (uint8_t i = 0; i < 26; i++)
    {
        EXPECT_EQ(buffer[i], expected_output[i]);
    }
}

TEST_F(ProfileDisabled_Protector_UT, TestUnsupportedFunction)
{
    std::vector<uint8_t> buffer          = {0, 0, 0, 0, 0, 0, 0, 0,   0,   0,   0,   0,   0,
                                            0, 0, 0, 0, 0, 0, 0, 'C', 'R', 'C', '-', '6', '4'};
    std::vector<uint8_t> expected_output = {0, 0, 0, 0, 0, 0, 0, 0,   0,   0,   0,   0,   0,
                                            0, 0, 0, 0, 0, 0, 0, 'C', 'R', 'C', '-', '6', '4'};
    uint32_t counter{0};
    uint32_t sourceId{0};

    profileDisabledProtector->setOffset(8U);

    EXPECT_EQ(profileDisabledProtector
                  ->protect(MessageType::kRequest, MessageResult::kOk, counter, buffer.data(), buffer.size()),
              ProtectStatus::kProtectDisabled);
    for (unsigned int i = 0; i < expected_output.size(); i++)
    {
        EXPECT_EQ(buffer[i], expected_output[i]);
    }

    EXPECT_EQ(profileDisabledProtector
                  ->protect(MessageType::kRequest, MessageResult::kOk, sourceId, counter, buffer.data(), buffer.size()),
              ProtectStatus::kProtectDisabled);
    for (unsigned int i = 0; i < expected_output.size(); i++)
    {
        EXPECT_EQ(buffer[i], expected_output[i]);
    }
}

} // namespace testing
} // namespace profile_disabled
} // namespace e2e
} // namespace com
