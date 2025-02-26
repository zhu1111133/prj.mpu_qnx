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

#include "Common.hpp"

// Unit under Test
#include "Profile06_Protector.cpp"

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace profile06
{
namespace testing
{
/// @defgroup E2E_UT_Profile06_Protector_Tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Profile06_Protector_UT
///     :id: TS_UT_E2E_Profile06_Protector
///     :status: accepted
///     :tests: PRS_E2E_EXT_00323_00001, PRS_E2E_00417, PRS_E2E_00419, PRS_E2E_00421, PRS_E2E_00423,
///             PRS_E2E_00424, PRS_E2E_EXT_00425_00001, PRS_E2E_00426, PRS_E2E_00427,
///             PRS_E2E_EXT_00428_00001, PRS_E2E_00470, PRS_E2E_EXT_00655_00001,
///             PRS_E2E_EXT_00429_00001, SC_COM_E2E
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Testing protector functionality of E2E Profile06.
///
///     **Test Design**
///
///         Check the protector function of E2E Profile06.
///
///         .. doxygengroup:: E2E_UT_Profile06_Protector_Test_Cases
///             :project: VRTE
///
/// @endverbatim

class Profile06_Protector_UT : public ::testing::Test
{
public:
    Profile06_Protector_UT()
    {
        protector = std::make_unique<Protector>(cfgValid);
    }

    std::unique_ptr<Protector> protector{nullptr};
};

/// @addtogroup E2E_UT_Profile06_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function with correct header length**
///
/// **Test Steps**
///  1. Call getE2EHeaderLength.
///
/// **Expected Result**
///  E2E Protector function shall have the size of the header equal to its correct value.
///
/// @endverbatim
TEST_F(Profile06_Protector_UT, CorrectHeaderLength)
{
    const std::size_t expectedHeaderLength = 5;
    std::size_t protectorHeaderLength      = protector->getE2EHeaderLength();
    EXPECT_EQ(protectorHeaderLength, expectedHeaderLength);
}

/// @addtogroup E2E_UT_Profile06_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function with correct error status**
///
/// **Test Steps**
///  1. Call protect.
///
/// **Expected Result**
///  E2E Protector function is expected to return the correct error depending on the input.
///
/// @endverbatim
// @ID{[PRS_E2E_00423]}
// @ID{[PRS_E2E_00424]}
TEST_F(Profile06_Protector_UT, ProtectVerifyInputs)
{
    EXPECT_EQ(protector->protect(nullptr, 0, nullptr, 0), ProtectStatus::kNullBuffer);

    std::uint8_t buf[10];
    EXPECT_EQ(protector->protect(buf, 0, nullptr, 0), ProtectStatus::kIncorrectLength);
}

/// @addtogroup E2E_UT_Profile06_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:  E2E Protector function with valid input**
///
/// **Test Steps**
///  1. Call protect.
///
/// **Expected Result**
///  E2E Protector function's result is 'ok'.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00323_00001]}
// @ID{[PRS_E2E_00419]}
// @ID{[PRS_E2E_00421]}
// @ID{[PRS_E2E_00423]}
// @ID{[PRS_E2E_00424]}
// @ID{[PRS_E2E_EXT_00425_00001]}
// @ID{[PRS_E2E_00426]}
// @ID{[PRS_E2E_00427]}
// @ID{[PRS_E2E_EXT_00428_00001]}
// @ID{[PRS_E2E_EXT_00655_00001]}
TEST_F(Profile06_Protector_UT, ProtectValidInput)
{
    std::vector<uint8_t> buf{0x00, 0x00, 0x00, 0x00, 0x00, 'd', 'u', 'm', 'm', 'y'};
    std::vector<uint8_t> expected_output = {0x77, 0x4D, 0x00, 0x0A, 0x00, 'd', 'u', 'm', 'm', 'y'};
    EXPECT_EQ(protector->protect(buf.data(), buf.size(), nullptr, 0), ProtectStatus::kOk);

    for (unsigned int i = 0; i < expected_output.size(); i++)
    {
        EXPECT_EQ(buf[i], expected_output[i]);
    }
}

/// @addtogroup E2E_UT_Profile06_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function counter behaviour**
///
/// **Test Steps**
///  1. Call protect.
///
/// **Expected Result**
///  E2E Protector function's counter is increasing every time a valid buffer is sent.
///  When the counter reaches the maximum value (0xFF), then it shall restart with 0 for the next send request.
///
/// @endverbatim
// @ID{[PRS_E2E_00417]}
// @ID{[PRS_E2E_00423]}
// @ID{[PRS_E2E_00424]}
// @ID{[PRS_E2E_EXT_00429_00001]}
// @ID{[PRS_E2E_EXT_00655_00001]}
TEST_F(Profile06_Protector_UT, ProtectCounterOverflow)
{
    std::vector<uint8_t> buf{0x00, 0x00, 0x00, 0x00, 0x00, 'd', 'u', 'm', 'm', 'y'};
    uint16_t expectedCounter = 0U;

    for (int j = 0; j < 0xFF + 4; ++j)
    {
        EXPECT_EQ(protector->protect(buf.data(), buf.size(), nullptr, 0), ProtectStatus::kOk);
        EXPECT_EQ(buf[4], expectedCounter);

        expectedCounter++;
        if (expectedCounter > 0xFFU)
            expectedCounter = 0U;
    }
}

/// @addtogroup E2E_UT_Profile06_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function with offset**
///
/// **Test Steps**
///  1. Set offset.
///  2. Call protect.
///
/// **Expected Result**
///  E2E Protect returns the kok status.
///
/// @endverbatim
// @ID{[PRS_E2E_00419]}
// @ID{[PRS_E2E_00421]}
// @ID{[PRS_E2E_00423]}
// @ID{[PRS_E2E_00424]}
// @ID{[PRS_E2E_EXT_00425_00001]}
// @ID{[PRS_E2E_00426]}
// @ID{[PRS_E2E_00427]}
// @ID{[PRS_E2E_EXT_00428_00001]}
// @ID{[PRS_E2E_00470]}
// @ID{[PRS_E2E_EXT_00655_00001]}
TEST_F(Profile06_Protector_UT, TestSetOffset)
{
    std::vector<uint8_t> buf{'T', 'E', 'S', 'T', 'T', 'E', 'S', 'T', 0, 0, 0, 0, 0, 'd', 'u', 'm', 'm', 'y'};
    std::vector<uint8_t> expected_output
        = {'T', 'E', 'S', 'T', 'T', 'E', 'S', 'T', 0x66, 0xFA, 0, 18, 0, 'd', 'u', 'm', 'm', 'y'};
    protector->setOffset(8);

    EXPECT_EQ(protector->protect(buf.data(), buf.size(), nullptr, 0), ProtectStatus::kOk);
    for (unsigned int i = 0; i < expected_output.size(); i++)
    {
        EXPECT_EQ(buf[i], expected_output[i]);
    }
}

/// @addtogroup E2E_UT_Profile06_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function for method communication**
///
/// **Test Steps**
///  1. Call protect.
///
/// **Expected Result**
///  E2E Protector returns kError.
///
/// @endverbatim
TEST_F(Profile06_Protector_UT, TestUnsupportedFunction)
{
    std::vector<uint8_t> buffer{0x00, 0x00, 0x00, 0x00, 0x00, 'd', 'u', 'm', 'm', 'y'};
    uint32_t counter{0};
    uint32_t sourceId{0};

    EXPECT_EQ(protector->protect(MessageType::kRequest, MessageResult::kOk, counter, buffer.data(), buffer.size()),
              ProtectStatus::kError);
    EXPECT_EQ(protector
                  ->protect(MessageType::kRequest, MessageResult::kOk, sourceId, counter, buffer.data(), buffer.size()),
              ProtectStatus::kError);
}

} // namespace testing
} // namespace profile06
} // namespace e2e
} // namespace com
