/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

// Unit under Test
#include "Profile06_Protector.cpp"

#include "Common.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace profile06
{
namespace testing
{

///
/// @defgroup E2E_UT_Profile06_Protector_tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Profile06_Protector_UT
///     :id: TS_UT_E2E_Profile06_Protector
///     :status: accepted
///     :tests: PRS_E2E_00417, PRS_E2E_00419, PRS_E2E_00421, PRS_E2E_00423,
///             PRS_E2E_00424, PRS_E2E_00425, PRS_E2E_00426, PRS_E2E_00427,
///             PRS_E2E_00428, PRS_E2E_00470, PRS_E2E_00655, SWS_CM_90433, 
///             SC_COM_E2E
///
///         **Test Design**
///
///            Testing protector functionality of E2E Profile06.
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
/// **Test Case:**
///
///  E2E Protector function with correct header length
///
/// **Expected Result:**
///
///  E2E Protector function shall have the size of the header equal to its correct value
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
/// **Test Case:**
///
///  E2E Protector function with correct error status
///
/// **Expected Result:**
///
///  E2E Protector function is expected to return the correct error depending on the input
///
/// ** Tests Requirements:**
///
///  PRS_E2E_00423, PRS_E2E_00424
///
/// @endverbatim
TEST_F(Profile06_Protector_UT, ProtectVerifyInputs)
{
    EXPECT_EQ(protector->protect(nullptr, 0, nullptr, 0), ProtectStatus::kNullBuffer);

    std::uint8_t buf[10];
    EXPECT_EQ(protector->protect(buf, 0, nullptr, 0), ProtectStatus::kIncorrectLength);
}

/// @addtogroup E2E_UT_Profile06_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  E2E Protector function with valid input is configured 'ok'
///
/// **Expected Result:**
///
///  E2E Protector function's result is 'ok'
///
/// ** Tests Requirements:**
///
///  PRS_E2E_00419, PRS_E2E_00421, PRS_E2E_00423, PRS_E2E_00424, 
///  PRS_E2E_00425, PRS_E2E_00426, PRS_E2E_00427, PRS_E2E_00428, 
///  PRS_E2E_00655
///
/// @endverbatim
TEST_F(Profile06_Protector_UT, ProtectValidInput)
{
    std::vector<uint8_t> buf{0x00, 0x00, 0x00, 0x00, 0x00, 'd', 'u', 'm', 'm', 'y'};
    std::vector<uint8_t> expected_output =
                            {0x77, 0x4D, 0x00, 0x0A, 0x00, 'd', 'u', 'm', 'm', 'y'};
    EXPECT_EQ(protector->protect(buf.data(), buf.size(), nullptr, 0), ProtectStatus::kOk);

    for (unsigned int i = 0; i < expected_output.size(); i++)
    {
        EXPECT_EQ(buf[i], expected_output[i]);
    }
}

/// @addtogroup E2E_UT_Profile06_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  E2E Protector function counter behaviour
///
/// **Expected Result:**
///
///  E2E Protector function's counter is increasing every time a valid buffer is sent.
///  When the counter reaches the maximum value (0xFF), then it shall restart with 0 for the next send request.
///
/// ** Tests Requirements:**
///
///  PRS_E2E_00417, PRS_E2E_00423, PRS_E2E_00424, PRS_E2E_00429
///  PRS_E2E_00655
///
/// @endverbatim
TEST_F(Profile06_Protector_UT, ProtectCounterOverflow)
{
    std::vector<uint8_t> buf{0x00, 0x00, 0x00, 0x00, 0x00, 'd', 'u', 'm', 'm', 'y'};
    uint16_t expectedCounter = 0U;

    for(int j = 0; j < 0xFF + 4; ++j)
    {
        EXPECT_EQ(protector->protect(buf.data(), buf.size(), nullptr, 0), ProtectStatus::kOk);
        EXPECT_EQ(buf[4], expectedCounter);
        
        expectedCounter++;
        if(expectedCounter > 0xFFU)
            expectedCounter = 0U;
    }
}

/// @addtogroup E2E_UT_Profile06_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  E2E Protector function performs the protect with offset correctly
///
/// **Expected Result:**
///
///  E2E Protect returns the kok status after performing the protect with offset
///
/// ** Tests Requirements:**
///
///  PRS_E2E_00419, PRS_E2E_00421, PRS_E2E_00423, PRS_E2E_00424,
///  PRS_E2E_00425, PRS_E2E_00426, PRS_E2E_00427, PRS_E2E_00428,
///  PRS_E2E_00470, PRS_E2E_00655
///
/// @endverbatim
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
/// **Test Case:**
///
///  E2E Protector function for method communication
///
/// **Expected Result:**
///
///  E2E Protector returns kError
///
/// @endverbatim
TEST_F(Profile06_Protector_UT, TestUnsupportedFunction)
{
    std::vector<uint8_t> buffer{0x00, 0x00, 0x00, 0x00, 0x00, 'd', 'u', 'm', 'm', 'y'};
    uint32_t counter{0};
    uint32_t sourceId{0};

    EXPECT_EQ(protector->protect(MessageType::kRequest, MessageResult::kOk, counter, buffer.data(), buffer.size()),
              ProtectStatus::kError);
    EXPECT_EQ(protector->protect(MessageType::kRequest, MessageResult::kOk, sourceId, counter, buffer.data(), buffer.size()),
              ProtectStatus::kError);
}

} // namespace testing
} // namespace profile06
} // namespace e2e
} // namespace com
