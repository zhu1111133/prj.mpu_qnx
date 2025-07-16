/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

// Unit under Test
#define private public
#define protected public
#include "Profile07_Protector.cpp"
#undef private
#undef protected

#include "Common.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace profile07
{
namespace testing
{
///
/// @defgroup E2E_UT_Profile07_Protector_tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Profile07_Protector_UT
///     :id: TS_UT_E2E_Profile07_Protector
///     :status: accepted
///     :tests: PRS_E2E_00480, PRS_E2E_00481, PRS_E2E_00482, PRS_E2E_00484,
///             PRS_E2E_00485, PRS_E2E_00486, PRS_E2E_00487, PRS_E2E_00489,
///             PRS_E2E_00490, PRS_E2E_00491, PRS_E2E_00492, PRS_E2E_00493,
///             PRS_E2E_00494, PRS_E2E_00658, SWS_CM_90433,  SC_COM_E2E
///
///         **Test Design**
///
///            Testing protector functionality of E2E Profile07.
///
///         .. doxygengroup:: E2E_UT_Profile07_Protector_Test_Cases
///             :project: VRTE
///
/// @endverbatim

class Profile07_Protector_UT : public ::testing::Test
{
public:
    Profile07_Protector_UT()
    {
        profile7Protector = std::make_unique<Protector>(cfgValid);
    }

    std::unique_ptr<Protector> profile7Protector{nullptr};
};

/// @addtogroup E2E_UT_Profile07_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  E2E Protector functions with correct header length
///
/// **Expected Result:**
///
///  E2E Protector functions shall have the size of the header equal to their correct values
///
/// @endverbatim
TEST_F(Profile07_Protector_UT, VerifyProfile7HeaderLen)
{
    // 20 = CRC(8 bytes) + Lenght(4 bytes) + Counter(4 bytes) + DataID(4 bytes)
    EXPECT_TRUE(profile7Protector->getE2EHeaderLength() == 20);
}

/// @addtogroup E2E_UT_Profile07_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  E2E Protector function with valid input is configured ok
///
/// **Expected Result:**
///
///  E2E Protector function's result is the kOk status
///
/// @endverbatim
TEST_F(Profile07_Protector_UT, ProtectValidInput)
{
    uint8_t buffer[26] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'C', 'R', 'C', '-', '6', '4'};
    EXPECT_EQ(profile7Protector->protect(buffer, 26, nullptr, 0), ProtectStatus::kOk);
}

/// @addtogroup E2E_UT_Profile07_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  E2E Protector function with no data
///
/// **Expected Result:**
///
///  E2E Protector function is expected to return the correct error depending on the input of null buffer
///
/// **Tests Requirements:**
///
///  PRS_E2E_00486, PRS_E2E_00487
///
/// @endverbatim
TEST_F(Profile07_Protector_UT, ProtectNullBufferInput)
{
    EXPECT_EQ(profile7Protector->protect(nullptr, 0, nullptr, 0), ProtectStatus::kNullBuffer);
}

/// @addtogroup E2E_UT_Profile07_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  E2E Protector function with incorrect length smaller than MinDataLength and larger than MaxDataLength
///
/// **Expected Result:**
///
///  E2E Protector function is expected to return the correct error depending on the input of incorrect length
///
/// **Tests Requirements:**
///
///  PRS_E2E_00486, PRS_E2E_00487
///
/// @endverbatim
TEST_F(Profile07_Protector_UT, ProtectIncorrectBuffLen)
{
    const uint32_t bufferLenMin = (cfgValid.minDataLength / 8) - 1;
    uint8_t bufferMin[bufferLenMin];
    EXPECT_EQ(profile7Protector->protect(bufferMin, bufferLenMin, nullptr, 0), ProtectStatus::kIncorrectLength);

    const uint32_t bufferLenMax = (cfgValid.maxDataLength / 8) + 1;
    uint8_t bufferMax[8];

    EXPECT_EQ(profile7Protector->protect(bufferMax, bufferLenMax, nullptr, 0), ProtectStatus::kIncorrectLength);
}

/// @addtogroup E2E_UT_Profile07_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  E2E Protector function performs the protect correctly
///
/// **Expected Result:**
///
///  E2E Protector returns the kOk status after performing the protect
///
/// **Tests Requirements:**
///
///  PRS_E2E_00480, PRS_E2E_00482, PRS_E2E_00484, PRS_E2E_00485,
///  PRS_E2E_00486, PRS_E2E_00487, PRS_E2E_00489, PRS_E2E_00490,
///  PRS_E2E_00491, PRS_E2E_00492, PRS_E2E_00493
///
/// @endverbatim
TEST_F(Profile07_Protector_UT, VerifyProfile7Protect)
{
    std::vector<uint8_t> buffer = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 'C',  'R',  'C',  '-',  '6',  '4'};
    std::vector<uint8_t> expected_output = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 26,  0x00,
                                            0x00, 0x00, 0x00, 0x1A, 0x1B, 0x1C, 0x1D, 'C',  'R',  'C',  '-',  '6', '4'};
    constexpr uint32_t CRC_BYTE_SIZE{8U};
    uint64_t crcResult = 0;
    uint32_t bufLength = static_cast<uint32_t>(expected_output.size());

    EXPECT_EQ(profile7Protector->protect(buffer.data(), 26, nullptr, 0), ProtectStatus::kOk);

    // compute CRC mannualy
    {
        crcResult = crc::crc64(&buffer[CRC_BYTE_SIZE], bufLength - CRC_BYTE_SIZE, 0, true);

        expected_output[0] = static_cast<uint8_t>((crcResult >> (8 * 7)) & 0xFF);
        expected_output[1] = static_cast<uint8_t>((crcResult >> (8 * 6)) & 0xFF);
        expected_output[2] = static_cast<uint8_t>((crcResult >> (8 * 5)) & 0xFF);
        expected_output[3] = static_cast<uint8_t>((crcResult >> (8 * 4)) & 0xFF);
        expected_output[4] = static_cast<uint8_t>((crcResult >> (8 * 3)) & 0xFF);
        expected_output[5] = static_cast<uint8_t>((crcResult >> (8 * 2)) & 0xFF);
        expected_output[6] = static_cast<uint8_t>((crcResult >> (8 * 1)) & 0xFF);
        expected_output[7] = static_cast<uint8_t>((crcResult >> (8 * 0)) & 0xFF);
    }

    EXPECT_EQ(buffer, expected_output);
}

/// @addtogroup E2E_UT_Profile07_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  E2E Protector function with Offset and Data which have dummy element for the Offset at the beginning
///
/// **Expected Result:**
///
///  E2E Protector function verifies the input values and returns the kOk status
///
/// **Tests Requirements:**
///
///  PRS_E2E_00492
///
/// @endverbatim
TEST_F(Profile07_Protector_UT, TestSetOffset)
{
    std::vector<uint8_t> buffer          = {'T', 'E', 'S', 'T', 'T', 'E', 'S', 'T', 0, 0, 0, 0, 0,   0,   0,  0,
                                   0,   0,   0,   0,   0,   0,   0,   0,   0, 0, 0, 0, 'T', 'S', 'T'};
    std::vector<uint8_t> expected_output = {'T',  'E',  'S',  'T',  'T',  'E',  'S', 'T', 0xA8, 0x69, 0xC9,
                                            0xF1, 0x12, 0x73, 0xC1, 0xCD, 0,    0,   0,   0x1F, 0,    0,
                                            0,    0,    0x1A, 0x1B, 0x1C, 0x1D, 'T', 'S', 'T'};
    profile7Protector->setOffset(8);

    EXPECT_EQ(profile7Protector->protect(buffer.data(), buffer.size(), nullptr, 0), ProtectStatus::kOk);
    EXPECT_EQ(buffer, expected_output);
}

/// @addtogroup E2E_UT_Profile07_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  E2E Protector unsupported function
///
/// **Expected Result:**
///
///  E2E Protector unsupported function returns the kError status
///
/// @endverbatim
TEST_F(Profile07_Protector_UT, TestUnsupportedFunction)
{
    std::vector<uint8_t> buffer = {0, 0, 0, 0, 0, 0, 0, 0,   0,   0,   0,   0,   0,
                                   0, 0, 0, 0, 0, 0, 0, 'C', 'R', 'C', '-', '6', '4'};
    uint32_t counter{0};
    uint32_t sourceId{0};

    EXPECT_EQ(profile7Protector
                  ->protect(MessageType::kRequest, MessageResult::kOk, counter, buffer.data(), buffer.size()),
              ProtectStatus::kError);
    EXPECT_EQ(profile7Protector
                  ->protect(MessageType::kRequest, MessageResult::kOk, sourceId, counter, buffer.data(), buffer.size()),
              ProtectStatus::kError);
}

/// @addtogroup E2E_UT_Profile07_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  E2E Protector function increment counter correctly
///
/// **Expected Result:**
///
///  E2E Protector function performs the protect correctly and counter is initialized 0 and incremented by 1
///
/// **Tests Requirements:**
///
///  PRS_E2E_00481, PRS_E2E_00494
///
/// @endverbatim
TEST_F(Profile07_Protector_UT, VerifyProfile7ProtectCounterIncrement)
{
    std::vector<uint8_t> buffer = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 'C',  'R',  'C',  '-',  '6',  '4'};
    std::vector<uint8_t> expected_output = {0x62, 0x04, 0x89, 0x95, 0x5C, 0xD9, 0x43, 0x59, 0x00, 0x00, 0x00, 26,  0x00,
                                            0x00, 0x00, 0x00, 0x1A, 0x1B, 0x1C, 0x1D, 'C',  'R',  'C',  '-',  '6', '4'};

    EXPECT_EQ(profile7Protector->mCounter, 0);

    EXPECT_EQ(profile7Protector->protect(buffer.data(), 26, nullptr, 0), ProtectStatus::kOk);
    EXPECT_EQ(profile7Protector->mCounter, 1);

    EXPECT_EQ(buffer, expected_output);
}

/// @addtogroup E2E_UT_Profile07_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  E2E Protector function increment counter correctly max to 0
///
/// **Expected Result:**
///
///  E2E Protector function performs the protect correctly and counter is incremented max to 0
///
/// **Tests Requirements:**
///
///  PRS_E2E_00481, PRS_E2E_00494
///
/// @endverbatim
TEST_F(Profile07_Protector_UT, VerifyProfile7ProtectCounterOverflow)
{
    std::vector<uint8_t> buffer = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 'C',  'R',  'C',  '-',  '6',  '4'};
    std::vector<uint8_t> expected_output = {0xD9, 0xA6, 0xFF, 0xA7, 0xD6, 0x4D, 0xC1, 0xBF, 0x00, 0x00, 0x00, 26,  0xFF,
                                            0xFF, 0xFF, 0xFF, 0x1A, 0x1B, 0x1C, 0x1D, 'C',  'R',  'C',  '-',  '6', '4'};

    profile7Protector->mCounter = 0xFFFFFFFF;

    EXPECT_EQ(profile7Protector->protect(buffer.data(), 26, nullptr, 0), ProtectStatus::kOk);
    EXPECT_EQ(profile7Protector->mCounter, 0);

    EXPECT_EQ(buffer, expected_output);
}

/// @addtogroup E2E_UT_Profile07_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  State variables of Protect class
///
/// **Expected Result:**
///
///  The code compiles, meaning mCounter is present.
///
/// **Tests Requirements:**
///
///  PRS_E2E_00658
///
/// @endverbatim
TEST_F(Profile07_Protector_UT, CheckStateExists)
{
    static_cast<void>(decltype(std::declval<Protector>().mCounter)());
}

} // namespace testing
} // namespace profile07
} // namespace e2e
} // namespace com
