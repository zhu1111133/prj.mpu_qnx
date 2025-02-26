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
#define private public
#define protected public
#include "Profile04m_Protector.cpp"
#undef protected
#undef private

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace profile04m
{
namespace testing
{
/// @defgroup E2E_UT_Profile04m_Protector_Tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Profile04m_Protector_UT
///     :id: TS_UT_E2E_Profile04m_Protector
///     :status: accepted
///     :tests: PRS_E2E_00741, PRS_E2E_00742, PRS_E2E_00744, PRS_E2E_00745,
///             PRS_E2E_00753, PRS_E2E_00756, PRS_E2E_00757, PRS_E2E_EXT_00758_00001,
///             PRS_E2E_EXT_00759_00001, PRS_E2E_00760, PRS_E2E_00761, PRS_E2E_00762,
///             PRS_E2E_00763, PRS_E2E_00764, PRS_E2E_EXT_00765_00001, PRS_E2E_EXT_00766_00001,
///             PRS_E2E_EXT_00767_00001, PRS_E2E_EXT_00828_00001, PRS_E2E_EXT_00829_00001,
///             SWS_CM_EXT_90486_1, SWS_CM_EXT_90486_2, SC_COM_E2E
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Testing protector functionality of E2E Profile04m.
///
///     **Test Design**
///
///         Check the protector function of E2E Profile04m.
///
///         .. doxygengroup:: E2E_UT_Profile04m_Protector_Test_Cases
///             :project: VRTE
///
/// @endverbatim

class Profile04m_Protector_UT : public ::testing::Test
{
public:
    Profile04m_Protector_UT()
    {
        protector       = std::make_unique<Protector>(cfgValid);
        protectorServer = std::make_unique<Protector>(cfgValidServer);
    }

    std::unique_ptr<Protector> protector{nullptr};
    std::unique_ptr<Protector> protectorServer{nullptr};
};

/// @addtogroup E2E_UT_Profile04m_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function with correct header length**
///
/// **Test Steps**
///  1. Create a profile04m protector.
///  2. Call getE2EHeaderLength().
///
/// **Expected Result**
///  E2E Protector function shall have the size of the header equal to its correct value.
///
/// @endverbatim
TEST_F(Profile04m_Protector_UT, CorrectHeaderLength)
{
    const std::size_t expectedHeaderLength = 128 / 8;
    std::size_t protectorHeaderLength      = protector->getE2EHeaderLength();
    EXPECT_EQ(protectorHeaderLength, expectedHeaderLength);
}

/// @addtogroup E2E_UT_Profile04m_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function for client side with correct error status**
///
/// **Test Steps**
///  1. Create a profile04m protector.
///  2. Call protect() for client side with invalid input(null data).
///  3. Call protect() for client side with invalid input(wrong message type).
///  4. Call protect() for client side with invalid input(wrong message result).
///  5. Call protect() for client side with invalid input(length > maxDataLength).
///  6. Call protect() for client side with invalid input(length < minDataLength).
///
/// **Expected Result**
///  E2E Protector function is expected to return the correct error depending on the input.
///
/// @endverbatim
// @ID{[PRS_E2E_00756]}
// @ID{[PRS_E2E_00757]}
// @ID{[PRS_E2E_EXT_00759_00001]}
TEST_F(Profile04m_Protector_UT, ProtectVerifyInputsClient)
{
    std::vector<uint8_t> buf{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '1', '2', '3'};
    uint32_t counter{0};

    EXPECT_EQ(protector->protect(MessageType::kRequest, MessageResult::kOk, counter, nullptr, 0),
              ProtectStatus::kNullBuffer);

    EXPECT_EQ(protector->protect(static_cast<MessageType>(2), MessageResult::kOk, counter, buf.data(), buf.size()),
              ProtectStatus::kIncorrectMessageType);

    EXPECT_EQ(protector->protect(MessageType::kRequest, static_cast<MessageResult>(2), counter, buf.data(), buf.size()),
              ProtectStatus::kIncorrectMessageResult);

    EXPECT_EQ(protector->protect(MessageType::kRequest,
                                 MessageResult::kOk,
                                 counter,
                                 buf.data(),
                                 ((cfgValid.maxDataLength / 8) + 1)),
              ProtectStatus::kIncorrectLength);

    EXPECT_EQ(protector->protect(MessageType::kRequest,
                                 MessageResult::kOk,
                                 counter,
                                 buf.data(),
                                 ((cfgValid.minDataLength / 8) - 1)),
              ProtectStatus::kIncorrectLength);
}

/// @addtogroup E2E_UT_Profile04m_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function for server side with correct error status**
///
/// **Test Steps**
///  1. Create a profile04m protector.
///  2. Call protect() for server side with invalid input(null data).
///  3. Call protect() for server side with invalid input(wrong message type).
///  4. Call protect() for server side with invalid input(wrong message result).
///  5. Call protect() for server side with invalid input(wrong source id).
///  6. Call protect() for server side with invalid input(wrong counter).
///  7. Call protect() for server side with invalid input(length > maxDataLength).
///  8. Call protect() for server side with invalid input(length < minDataLength).
///
/// **Expected Result**
///  E2E Protector function is expected to return the correct error depending on the input.
///
/// @endverbatim
// @ID{[PRS_E2E_00756]}
// @ID{[PRS_E2E_00757]}
// @ID{[PRS_E2E_EXT_00759_00001]}
TEST_F(Profile04m_Protector_UT, ProtectVerifyInputsServer)
{
    std::vector<uint8_t> buf{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '4', '5', '6'};
    uint32_t counter{0x1};
    uint32_t sourceId{0x09876543};

    EXPECT_EQ(protector->protect(MessageType::kResponse, MessageResult::kOk, sourceId, counter, nullptr, 0),
              ProtectStatus::kNullBuffer);

    EXPECT_EQ(protector
                  ->protect(static_cast<MessageType>(2), MessageResult::kOk, sourceId, counter, buf.data(), buf.size()),
              ProtectStatus::kIncorrectMessageType);

    EXPECT_EQ(protector->protect(MessageType::kResponse,
                                 static_cast<MessageResult>(2),
                                 sourceId,
                                 counter,
                                 buf.data(),
                                 buf.size()),
              ProtectStatus::kIncorrectMessageResult);

    // source Id is 28bits
    EXPECT_EQ(protector->protect(MessageType::kResponse, MessageResult::kOk, 0x10000000, counter, buf.data(), buf.size()),
              ProtectStatus::kIncorrectSourceId);

    // counter is 16bits
    EXPECT_EQ(protector->protect(MessageType::kResponse, MessageResult::kOk, sourceId, 0x10000, buf.data(), buf.size()),
              ProtectStatus::kIncorrectCounter);

    EXPECT_EQ(protector->protect(MessageType::kResponse,
                                 MessageResult::kOk,
                                 sourceId,
                                 counter,
                                 buf.data(),
                                 ((cfgValid.maxDataLength / 8) + 1)),
              ProtectStatus::kIncorrectLength);

    EXPECT_EQ(protector->protect(MessageType::kResponse,
                                 MessageResult::kOk,
                                 sourceId,
                                 counter,
                                 buf.data(),
                                 ((cfgValid.minDataLength / 8) - 1)),
              ProtectStatus::kIncorrectLength);
}

/// @addtogroup E2E_UT_Profile04m_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector functions with max length of data**
///
/// **Test Steps**
///  1. Create a profile04m protector with client side configuration.
///  2. Call protect() for client side with max length of data.
///  3. Create a profile04m protector with server side configuration.
///  4. Call protect() for server side with max length of data.
///
/// **Expected Result**
///  E2E Protector functions verify the input data and returns the kOk status.
///
/// @endverbatim
// @ID{[PRS_E2E_00742]}
// @ID{[PRS_E2E_00744]}
// @ID{[PRS_E2E_00745]}
// @ID{[PRS_E2E_00753]}
// @ID{[PRS_E2E_00756]}
// @ID{[PRS_E2E_00757]}
// @ID{[PRS_E2E_EXT_00759_00001]}
// @ID{[PRS_E2E_00760]}
// @ID{[PRS_E2E_00761]}
// @ID{[PRS_E2E_00762]}
// @ID{[PRS_E2E_00763]}
// @ID{[PRS_E2E_00764]}
// @ID{[PRS_E2E_EXT_00765_00001]}
// @ID{[PRS_E2E_EXT_00766_00001]}
TEST_F(Profile04m_Protector_UT, ProtectMaxDataLength)
{
    // Client
    {
        std::vector<uint8_t> buf{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '1', '2', '3'};
        buf.resize((32768 / 8), '4');

        uint32_t counter{1};
        EXPECT_EQ(protector->protect(MessageType::kRequest, MessageResult::kOk, counter, buf.data(), buf.size()),
                  ProtectStatus::kOk);
        EXPECT_EQ(counter, 0);

        std::vector<uint8_t> expected_output
            = {0x10, 0, 0, 0, 0x12, 0x34, 0x56, 0x78, 0x94, 0x22, 0x6e, 0x88, 0x09, 0x87, 0x65, 0x43, '1', '2', '3'};
        expected_output.resize((32768 / 8), '4');
        for (size_t i = 0; i < expected_output.size(); i++)
        {
            EXPECT_EQ(buf[i], expected_output[i]);
        }
    }

    // Server
    {
        std::vector<uint8_t> buf{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '4', '5', '6'};
        buf.resize((32768 / 8), '7');

        uint32_t sourceId_req{0x09876543};
        uint32_t counter_req{0};
        EXPECT_EQ(protectorServer->protect(MessageType::kResponse,
                                           MessageResult::kOk,
                                           sourceId_req,
                                           counter_req,
                                           buf.data(),
                                           buf.size()),
                  ProtectStatus::kOk);

        std::vector<uint8_t> expected_output = {
            0x10, 0x00, 0x00, 0x00, 0x12, 0x34, 0x56, 0x78, 0xf9, 0x67, 0xbb, 0xd5, 0x49, 0x87, 0x65, 0x43, '4', '5', '6'};
        expected_output.resize((32768 / 8), '7');
        for (size_t i = 0; i < expected_output.size(); i++)
        {
            EXPECT_EQ(buf[i], expected_output[i]);
        }
    }
}

/// @addtogroup E2E_UT_Profile04m_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector functions with min length of data**
///
/// **Test Steps**
///  1. Create a profile04m protector with client side configuration.
///  2. Call protect() for client side with min length of data.
///  3. Create a profile04m protector with server side configuration.
///  4. Call protect() for server side with min length of data.
///
/// **Expected Result**
///  E2E Protector functions verify the input data and returns the kOk status.
///
/// @endverbatim
// @ID{[PRS_E2E_00742]}
// @ID{[PRS_E2E_00744]}
// @ID{[PRS_E2E_00745]}
// @ID{[PRS_E2E_00753]}
// @ID{[PRS_E2E_00756]}
// @ID{[PRS_E2E_00757]}
// @ID{[PRS_E2E_EXT_00759_00001]}
// @ID{[PRS_E2E_00760]}
// @ID{[PRS_E2E_00761]}
// @ID{[PRS_E2E_00762]}
// @ID{[PRS_E2E_00763]}
// @ID{[PRS_E2E_00764]}
// @ID{[PRS_E2E_EXT_00765_00001]}
// @ID{[PRS_E2E_EXT_00766_00001]}
TEST_F(Profile04m_Protector_UT, ProtectMinDataLength)
{
    // Client
    {
        std::vector<uint8_t> buf((128 / 8));

        uint32_t counter{1};
        EXPECT_EQ(protector->protect(MessageType::kRequest, MessageResult::kOk, counter, buf.data(), buf.size()),
                  ProtectStatus::kOk);
        EXPECT_EQ(counter, 0);

        std::vector<uint8_t> expected_output
            = {0x00, 0x10, 0x00, 0x00, 0x12, 0x34, 0x56, 0x78, 0x27, 0x4f, 0x2a, 0xb3, 0x09, 0x87, 0x65, 0x43};
        for (size_t i = 0; i < expected_output.size(); i++)
        {
            EXPECT_EQ(buf[i], expected_output[i]);
        }
    }

    // Server
    {
        std::vector<uint8_t> buf{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '4', '5', '6'};
        buf.resize((128 / 8));
        ;

        uint32_t sourceId_req{0x09876543};
        uint32_t counter_req{0};
        EXPECT_EQ(protectorServer->protect(MessageType::kResponse,
                                           MessageResult::kOk,
                                           sourceId_req,
                                           counter_req,
                                           buf.data(),
                                           buf.size()),
                  ProtectStatus::kOk);

        std::vector<uint8_t> expected_output
            = {0x00, 0x10, 0x00, 0x00, 0x12, 0x34, 0x56, 0x78, 0x04, 0x44, 0x48, 0x16, 0x49, 0x87, 0x65, 0x43};
        expected_output.resize((128 / 8));
        for (size_t i = 0; i < buf.size(); i++)
        {
            EXPECT_EQ(buf[i], expected_output[i]);
        }
    }
}

/// @addtogroup E2E_UT_Profile04m_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protect verify counter overflow**
///
/// **Test Steps**
///  1. Create a profile04m protector.
///  2. Call protect() for client side <N> times.<N> is greater than the maximum counter value.
///
/// **Expected Result**
///  After <N> E2E Protect's, the counter should have correct value taking into account the overflow.
///
/// @endverbatim
// @ID{[PRS_E2E_00741]}
// @ID{[PRS_E2E_00742]}
// @ID{[PRS_E2E_00744]}
// @ID{[PRS_E2E_00745]}
// @ID{[PRS_E2E_00753]}
// @ID{[PRS_E2E_00756]}
// @ID{[PRS_E2E_00757]}
// @ID{[PRS_E2E_EXT_00759_00001]}
// @ID{[PRS_E2E_00760]}
// @ID{[PRS_E2E_00761]}
// @ID{[PRS_E2E_00762]}
// @ID{[PRS_E2E_00763]}
// @ID{[PRS_E2E_00764]}
// @ID{[PRS_E2E_EXT_00765_00001]}
// @ID{[PRS_E2E_EXT_00766_00001]}
// @ID{[PRS_E2E_EXT_00767_00001]}
TEST_F(Profile04m_Protector_UT, ProtectVerifyCounterOverflow)
{
    uint32_t counter{0};

    for (uint32_t i = 0; i <= 0xFFFF; i++)
    {
        std::vector<uint8_t> buf2{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '1', '2', '3'};
        EXPECT_EQ(protector->protect(MessageType::kRequest, MessageResult::kOk, counter, buf2.data(), buf2.size()),
                  ProtectStatus::kOk);
        EXPECT_EQ(counter, i);
    }

    // When the counter reaches the maximum value (0xFFFF), then it shall restart with 0.
    std::vector<uint8_t> buf{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '1', '2', '3'};
    EXPECT_EQ(protector->protect(MessageType::kRequest, MessageResult::kOk, counter, buf.data(), buf.size()),
              ProtectStatus::kOk);
    EXPECT_EQ(counter, 0);

    std::vector<uint8_t> expected_output
        = {0, 0x13, 0, 0, 0x12, 0x34, 0x56, 0x78, 0x7E, 0xB3, 0xA8, 0x34, 0x09, 0x87, 0x65, 0x43, '1', '2', '3'};
    for (size_t i = 0; i < expected_output.size(); i++)
    {
        EXPECT_EQ(buf[i], expected_output[i]);
    }
}

/// @addtogroup E2E_UT_Profile04m_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function for client side with e2e header**
///
/// **Test Steps**
///  1. Create a profile04m protector.
///  2. Call protect() for client side.
///
/// **Expected Result**
///  E2E Protector function shall return the correct value of the header.
///
/// @endverbatim
// @ID{[PRS_E2E_00742]}
// @ID{[PRS_E2E_00744]}
// @ID{[PRS_E2E_00745]}
// @ID{[PRS_E2E_00753]}
// @ID{[PRS_E2E_00756]}
// @ID{[PRS_E2E_00757]}
// @ID{[PRS_E2E_EXT_00759_00001]}
// @ID{[PRS_E2E_00760]}
// @ID{[PRS_E2E_00761]}
// @ID{[PRS_E2E_00762]}
// @ID{[PRS_E2E_00763]}
// @ID{[PRS_E2E_00764]}
// @ID{[PRS_E2E_EXT_00765_00001]}
// @ID{[PRS_E2E_EXT_00766_00001]}
// @ID{[PRS_E2E_EXT_00828_00001]}
TEST_F(Profile04m_Protector_UT, ProtectVerifyHeaderClient)
{
    std::vector<uint8_t> buf{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '1', '2', '3'};
    uint32_t counter{0};

    EXPECT_EQ(protector->protect(MessageType::kRequest, MessageResult::kOk, counter, buf.data(), buf.size()),
              ProtectStatus::kOk);
    EXPECT_EQ(counter, 0);

    std::vector<uint8_t> expected_output
        = {0, 0x13, 0, 0, 0x12, 0x34, 0x56, 0x78, 0x7E, 0xB3, 0xA8, 0x34, 0x09, 0x87, 0x65, 0x43, '1', '2', '3'};
    for (size_t i = 0; i < expected_output.size(); i++)
    {
        EXPECT_EQ(buf[i], expected_output[i]);
    }
}

/// @addtogroup E2E_UT_Profile04m_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function for server side with e2e header**
///
/// **Test Steps**
///  1. Create a profile04m protector.
///  2. Call protect() for server side.
///
/// **Expected Result**
///  E2E Protector function shall return the correct value of the header.
///
/// @endverbatim
// @ID{[PRS_E2E_00742]}
// @ID{[PRS_E2E_00744]}
// @ID{[PRS_E2E_00745]}
// @ID{[PRS_E2E_00753]}
// @ID{[PRS_E2E_00756]}
// @ID{[PRS_E2E_00757]}
// @ID{[PRS_E2E_EXT_00759_00001]}
// @ID{[PRS_E2E_00760]}
// @ID{[PRS_E2E_00761]}
// @ID{[PRS_E2E_00762]}
// @ID{[PRS_E2E_00763]}
// @ID{[PRS_E2E_00764]}
// @ID{[PRS_E2E_EXT_00765_00001]}
// @ID{[PRS_E2E_EXT_00766_00001]}
// @ID{[PRS_E2E_EXT_00828_00001]}
TEST_F(Profile04m_Protector_UT, ProtectVerifyHeaderServer)
{
    std::vector<uint8_t> buf{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '4', '5', '6'};
    uint32_t counter{0xABCD};
    uint32_t sourceId{0x09876543};

    EXPECT_EQ(protector
                  ->protect(MessageType::kResponse, MessageResult::kError, sourceId, counter, buf.data(), buf.size()),
              ProtectStatus::kOk);

    std::vector<uint8_t> expected_output
        = {0, 0x13, 0xAB, 0xCD, 0x12, 0x34, 0x56, 0x78, 0x17, 0x20, 0x48, 0x67, 0x59, 0x87, 0x65, 0x43, '4', '5', '6'};
    for (size_t i = 0; i < expected_output.size(); i++)
    {
        EXPECT_EQ(buf[i], expected_output[i]);
    }
}

/// @addtogroup E2E_UT_Profile04m_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector functions perform the protect with offset correctly**
///
/// **Test Steps**
///  1. Create a profile04m protector with client side configuration.
///  2. Call setOffset().
///  3. Call protect() for client side.
///  4. Create a profile04m protector with server side configuration.
///  5. Call setOffset().
///  6. Call protect() for server side.
///
/// **Expected Result**
///  E2E Protect returns the kOk status after performing the protect with offset.
///  E2E Protect returns the correct value of the header.
///
/// @endverbatim
// @ID{[PRS_E2E_00742]}
// @ID{[PRS_E2E_00744]}
// @ID{[PRS_E2E_00745]}
// @ID{[PRS_E2E_00753]}
// @ID{[PRS_E2E_00756]}
// @ID{[PRS_E2E_00757]}
// @ID{[PRS_E2E_EXT_00758_00001]}
// @ID{[PRS_E2E_EXT_00759_00001]}
// @ID{[PRS_E2E_00760]}
// @ID{[PRS_E2E_00761]}
// @ID{[PRS_E2E_00762]}
// @ID{[PRS_E2E_00763]}
// @ID{[PRS_E2E_00764]}
// @ID{[PRS_E2E_EXT_00765_00001]}
// @ID{[PRS_E2E_EXT_00766_00001]}
TEST_F(Profile04m_Protector_UT, ProtectSetOffset)
{
    // Client
    {
        protector->setOffset(2);
        std::vector<uint8_t> buf{'1', '2', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '1', '2', '3'};

        uint32_t counter{1};
        EXPECT_EQ(protector->protect(MessageType::kRequest, MessageResult::kOk, counter, buf.data(), buf.size()),
                  ProtectStatus::kOk);
        EXPECT_EQ(counter, 0);

        std::vector<uint8_t> expected_output = {'1',  '2',  0x00, 0x15, 0x00, 0x00, 0x12, 0x34, 0x56, 0x78, 0x74,
                                                0xfb, 0xa8, 0xb5, 0x09, 0x87, 0x65, 0x43, '1',  '2',  '3'};
        for (size_t i = 0; i < expected_output.size(); i++)
        {
            EXPECT_EQ(buf[i], expected_output[i]);
        }
    }

    // Server
    {
        protectorServer->setOffset(2);
        std::vector<uint8_t> buf{'1', '2', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '4', '5', '6'};

        uint32_t sourceId_req{0x09876543};
        uint32_t counter_req{0};
        EXPECT_EQ(protectorServer->protect(MessageType::kResponse,
                                           MessageResult::kOk,
                                           sourceId_req,
                                           counter_req,
                                           buf.data(),
                                           buf.size()),
                  ProtectStatus::kOk);

        std::vector<uint8_t> expected_output = {'1',  '2',  0x00, 0x15, 0x00, 0x00, 0x12, 0x34, 0x56, 0x78, 0xc6,
                                                0xc7, 0xd5, 0xf1, 0x49, 0x87, 0x65, 0x43, '4',  '5',  '6'};
        for (size_t i = 0; i < expected_output.size(); i++)
        {
            EXPECT_EQ(buf[i], expected_output[i]);
        }
    }
}

/// @addtogroup E2E_UT_Profile04m_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Protector function for event communication**
///
/// **Test Steps**
///  1. Create a profile04m protector.
///  2. Call protect() for event communication.
///
/// **Expected Result**
///  E2E Protector returns kError.
///
/// @endverbatim
TEST_F(Profile04m_Protector_UT, TestUnsupportedFunction)
{
    std::vector<uint8_t> buffer{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '1', '2', '3'};

    EXPECT_EQ(protector->protect(buffer.data(), buffer.size(), nullptr, 0), ProtectStatus::kError);
}

/// @addtogroup E2E_UT_Profile04m_Protector_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: State variables of Protect class**
///
/// **Test Steps**
///  1. Check for a member mCounter, which represents the Counter state.
///
/// **Expected Result**
///  The code compiles, meaning mCounter is present.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00829_00001]}
TEST_F(Profile04m_Protector_UT, State)
{
    static_cast<void>(decltype(std::declval<Protector>().mCounter)());
}

} // namespace testing
} // namespace profile04m
} // namespace e2e
} // namespace com
