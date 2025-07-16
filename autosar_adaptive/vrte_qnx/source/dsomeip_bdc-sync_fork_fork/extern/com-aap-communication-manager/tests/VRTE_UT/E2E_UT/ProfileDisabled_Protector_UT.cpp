/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#include "Common.hpp"

// Unit under Test
#include "ProfileDisabled_Protector.cpp"

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace profile_disabled
{
namespace testing
{
/// @defgroup ProfileDisabled_Protector_UT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ProfileDisabled_Protector_UT
///     :id: TS_UT_PROFILEDISABLEDPROTECTOR
///     :status: accepted
///     :tests: SC_COM_E2E
///     :tags: test_interface
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          Protector class.
///
///      **Test Design**
///
///          Create a Protector instance and call the various member functions.
///
///          .. doxygengroup:: ProfileDisabled_Protector_UT_Test_Cases
///              :project: VRTE
/// @endverbatim

class ProfileDisabled_Protector_UT : public ::testing::Test
{
public:
    ProfileDisabled_Protector_UT()
    {
        profileDisabledProtector = std::make_unique<Protector>();
    }

    std::unique_ptr<Protector> profileDisabledProtector{nullptr};
};

/// @addtogroup ProfileDisabled_Protector_UT_Test_Cases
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
TEST_F(ProfileDisabled_Protector_UT, GetHeaderSizeProtector)
{
    EXPECT_EQ(profileDisabledProtector->getE2EHeaderLength(), 0);
}

/// @addtogroup ProfileDisabled_Protector_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check protect() without calling setOffset()**
///
/// **Test Steps**
///
///  1. Call protect().
///
/// **Expected Result**
///
///  1. The call returned kProtectDisabled.
///  2. The call did not modify the passed in buffer.
///
/// @endverbatim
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

/// @addtogroup ProfileDisabled_Protector_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check protect() after calling setOffset()**
///
/// **Test Steps**
///
///  1. Call setOffset().
///  2. Call protect() with message type and message result.
///  3. Call protect() with message type, message result and source id.
///
/// **Expected Result**
///
///  1. The calls returned kProtectDisabled.
///  2. The calls did not modify the passed in buffers.
///
/// @endverbatim
TEST_F(ProfileDisabled_Protector_UT, TestUnsupportedFunction)
{
    // clang-format off
    std::vector<uint8_t> buffer          = {0, 0, 0, 0, 0, 0, 0, 0,   0,   0,   0,   0,   0,
                                            0, 0, 0, 0, 0, 0, 0, 'C', 'R', 'C', '-', '6', '4'};
    std::vector<uint8_t> expected_output = {0, 0, 0, 0, 0, 0, 0, 0,   0,   0,   0,   0,   0,
                                            0, 0, 0, 0, 0, 0, 0, 'C', 'R', 'C', '-', '6', '4'};
    // clang-format on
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
