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
#include "Profile04m_Checker.cpp"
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
using E2ECheckStatus = ::com::e2e::InternalProfileCheckStatus;
using e2eResult      = ::com::e2e::InternalResult;

/// @defgroup E2E_UT_Profile04m_Checker_Tests E2E UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Profile04m_Checker_UT
///     :id: TS_UT_E2E_Profile04m_Checker
///     :status: accepted
///     :tests: PRS_E2E_00322, PRS_E2E_00740, PRS_E2E_00744, PRS_E2E_EXT_00758_00003, PRS_E2E_EXT_00765_00003,
///             PRS_E2E_00772, PRS_E2E_00773, PRS_E2E_00774, PRS_E2E_00775, PRS_E2E_00776,
///             PRS_E2E_00777, PRS_E2E_00778, PRS_E2E_00779, PRS_E2E_00780,
///             PRS_E2E_EXT_00781_00001, PRS_E2E_EXT_00828_00001, PRS_E2E_00830,
///             PRS_E2E_00832, PRS_E2E_00837, PRS_E2E_EXT_00840_00001, PRS_E2E_00848, PRS_E2E_00849,
///             SWS_CM_EXT_90461, SWS_CM_EXT_90489_1, SC_COM_E2E
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Testing checker functionality of E2E Profile04m.
///
///     **Test Design**
///
///         Check the checker function of E2E Profile04m.
///
///         .. doxygengroup:: E2E_UT_Profile04m_Checker_Test_Cases
///             :project: VRTE
///
/// @endverbatim

class Profile04m_Checker_UT : public ::testing::Test
{
public:
    Profile04m_Checker_UT()
    {
        checker       = std::make_unique<Checker>(cfgValid);
        checkerServer = std::make_unique<Checker>(cfgValidServer);
    }

    std::unique_ptr<Checker> checker{nullptr};
    std::unique_ptr<Checker> checkerServer{nullptr};
};

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function with correct header length**
///
/// **Test Steps**
///  1. Create a profile04m checker.
///  2. Call getE2EHeaderLength().
///
/// **Expected Result**
///  E2E Check function shall have the size of the header equal to its correct value.
///
/// @endverbatim
TEST_F(Profile04m_Checker_UT, CorrectHeaderLength)
{
    const std::size_t expectedHeaderLength = 128 / 8;
    std::size_t checkerHeaderLength        = checker->getE2EHeaderLength();
    EXPECT_EQ(checkerHeaderLength, expectedHeaderLength);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function for client side with incorrect e2e-protection header values**
///
/// **Test Steps**
///  1. Create a profile04m checker.
///  2. Call check() for client side with invalid input(null data).
///  3. Call check() for client side with invalid input(wrong counter).
///  4. Call check() for client side with invalid input(wrong message type).
///  5. Call check() for client side with invalid input(wrong message result).
///  6. Call check() for client side with invalid input(length > maxDataLength).
///  7. Call check() for client side with invalid input(length < minDataLength).
///
/// **Expected Result**
///  E2E Check function verifies the input values in the header and returns the kError status.
///
/// @endverbatim
// @ID{[PRS_E2E_00322]}
// @ID{[PRS_E2E_00772]}
// @ID{[PRS_E2E_00773]}
TEST_F(Profile04m_Checker_UT, CheckVerifyInputsClient)
{
    std::vector<uint8_t> buf
        = {0, 0x13, 0, 0, 0x12, 0x34, 0x56, 0x78, 0x7E, 0xB3, 0xA8, 0x34, 0x09, 0x87, 0x65, 0x43, '1', '2', '3'};
    uint32_t counter{0};

    e2eResult result = checker->check(MessageType::kResponse, MessageResult::kOk, counter, nullptr, 19);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);

    result = checker->check(MessageType::kResponse, MessageResult::kOk, 0x10000, buf.data(), buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);

    result = checker->check(static_cast<MessageType>(2), MessageResult::kOk, counter, buf.data(), buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);

    result = checker->check(MessageType::kResponse, static_cast<MessageResult>(2), counter, buf.data(), buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);

    result = checker->check(MessageType::kResponse,
                            MessageResult::kOk,
                            counter,
                            buf.data(),
                            ((cfgValid.minDataLength / 8) - 1));
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);

    result = checker->check(MessageType::kResponse,
                            MessageResult::kOk,
                            counter,
                            buf.data(),
                            ((cfgValid.maxDataLength / 8) + 1));
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function for server side with incorrect e2e-protection header values**
///
/// **Test Steps**
///  1. Create a profile04m checker.
///  2. Call check() for server side with invalid input(null data and length != 0).
///  3. Call check() for server side with invalid input(wrong message type).
///  4. Call check() for server side with invalid input(wrong message result).
///  5. Call check() for server side with invalid input(length > maxDataLength).
///  6. Call check() for server side with invalid input(length < minDataLength).
///
/// **Expected Result**
///  E2E Check function verifies the input values in the header and returns the kError status.
///
/// @endverbatim
// @ID{[PRS_E2E_00837]}
// @ID{[PRS_E2E_00848]}
// @ID{[SWS_CM_EXT_90461]}
TEST_F(Profile04m_Checker_UT, CheckVerifyInputsServer)
{
    std::vector<uint8_t> buf
        = {0, 0x13, 0, 0x01, 0x12, 0x34, 0x56, 0x78, 0x1D, 0x99, 0x56, 0x6F, 0x49, 0x87, 0x65, 0x43, '4', '5', '6'};
    uint32_t dataId{0};
    uint32_t counter{0};
    uint32_t sourceId{0};

    e2eResult result = checker->check(MessageType::kRequest, MessageResult::kOk, dataId, sourceId, counter, nullptr, 19);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);
    EXPECT_EQ(dataId, 0x12345678);

    result = checker->check(static_cast<MessageType>(2),
                            MessageResult::kOk,
                            dataId,
                            sourceId,
                            counter,
                            buf.data(),
                            buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);
    EXPECT_EQ(dataId, 0x12345678);

    result = checker->check(MessageType::kRequest,
                            static_cast<MessageResult>(2),
                            dataId,
                            sourceId,
                            counter,
                            buf.data(),
                            buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);
    EXPECT_EQ(dataId, 0x12345678);

    result = checker->check(MessageType::kRequest,
                            MessageResult::kOk,
                            dataId,
                            sourceId,
                            counter,
                            buf.data(),
                            ((cfgValid.minDataLength / 8) - 1));
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);
    EXPECT_EQ(dataId, 0x12345678);

    result = checker->check(MessageType::kRequest,
                            MessageResult::kOk,
                            dataId,
                            sourceId,
                            counter,
                            buf.data(),
                            ((cfgValid.maxDataLength / 8) + 1));
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);
    EXPECT_EQ(dataId, 0x12345678);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check functions with max length of data**
///
/// **Test Steps**
///  1. Create a profile04m checker with server side configuration.
///  2. Call check() for server side with max length of data.
///  3. Create a profile04m checker with client side configuration.
///  4. Call check() for client side with max length of data.
///
/// **Expected Result**
///  E2E Check functions returns the kOk status.
///
/// @endverbatim
// @ID{[PRS_E2E_00322]}
// @ID{[PRS_E2E_00740]}
// @ID{[PRS_E2E_00744]}
// @ID{[PRS_E2E_EXT_00765_00003]}
// @ID{[PRS_E2E_00772]}
// @ID{[PRS_E2E_00773]}
// @ID{[PRS_E2E_00774]}
// @ID{[PRS_E2E_00775]}
// @ID{[PRS_E2E_00776]}
// @ID{[PRS_E2E_00777]}
// @ID{[PRS_E2E_00778]}
// @ID{[PRS_E2E_00779]}
// @ID{[PRS_E2E_00780]}
// @ID{[PRS_E2E_EXT_00781_00001]}
// @ID{[PRS_E2E_00832]}
// @ID{[PRS_E2E_00837]}
// @ID{[PRS_E2E_EXT_00840_00001]}
// @ID{[PRS_E2E_00848]}
// @ID{[PRS_E2E_00849]}
TEST_F(Profile04m_Checker_UT, CheckMaxDataLength)
{
    // Server
    {
        std::vector<uint8_t> buf
            = {0x10, 0, 0, 0, 0x12, 0x34, 0x56, 0x78, 0x94, 0x22, 0x6e, 0x88, 0x09, 0x87, 0x65, 0x43, '1', '2', '3'};
        buf.resize((32768 / 8), '4');

        uint32_t dataId{0};
        uint32_t sourceId_req{0};
        uint32_t counter_req{1};
        e2eResult result = checkerServer->check(MessageType::kRequest,
                                                MessageResult::kOk,
                                                dataId,
                                                sourceId_req,
                                                counter_req,
                                                buf.data(),
                                                buf.size());
        EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
        EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInit);
        EXPECT_EQ(dataId, 0x12345678);
        EXPECT_EQ(sourceId_req, 0x09876543);
        EXPECT_EQ(counter_req, 0);
    }

    // Client
    {
        std::vector<uint8_t> buf = {
            0x10, 0x00, 0x00, 0x00, 0x12, 0x34, 0x56, 0x78, 0xf9, 0x67, 0xbb, 0xd5, 0x49, 0x87, 0x65, 0x43, '4', '5', '6'};
        buf.resize((32768 / 8), '7');

        uint32_t counter{0};
        e2eResult result = checker->check(MessageType::kResponse, MessageResult::kOk, counter, buf.data(), buf.size());
        EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
        EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInit);
    }
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check functions with min length of data**
///
/// **Test Steps**
///  1. Create a profile04m checker with server side configuration.
///  2. Call check() for server side with min length of data.
///  3. Create a profile04m checker with client side configuration.
///  4. Call check() for client side with min length of data.
///
/// **Expected Result**
///  E2E Check functions returns the kOk status.
///
/// @endverbatim
// @ID{[PRS_E2E_00740]}
// @ID{[PRS_E2E_00744]}
// @ID{[PRS_E2E_EXT_00765_00003]}
// @ID{[PRS_E2E_00772]}
// @ID{[PRS_E2E_00773]}
// @ID{[PRS_E2E_00774]}
// @ID{[PRS_E2E_00775]}
// @ID{[PRS_E2E_00776]}
// @ID{[PRS_E2E_00777]}
// @ID{[PRS_E2E_00778]}
// @ID{[PRS_E2E_00779]}
// @ID{[PRS_E2E_00780]}
// @ID{[PRS_E2E_EXT_00781_00001]}
// @ID{[PRS_E2E_00832]}
// @ID{[PRS_E2E_00837]}
// @ID{[PRS_E2E_EXT_00840_00001]}
// @ID{[PRS_E2E_00848]}
// @ID{[PRS_E2E_00849]}
TEST_F(Profile04m_Checker_UT, CheckMinDataLength)
{
    // Server
    {
        std::vector<uint8_t> buf
            = {0x00, 0x10, 0x00, 0x00, 0x12, 0x34, 0x56, 0x78, 0x27, 0x4f, 0x2a, 0xb3, 0x09, 0x87, 0x65, 0x43};

        uint32_t dataId{0};
        uint32_t sourceId_req{0};
        uint32_t counter_req{1};
        e2eResult result = checkerServer->check(MessageType::kRequest,
                                                MessageResult::kOk,
                                                dataId,
                                                sourceId_req,
                                                counter_req,
                                                buf.data(),
                                                buf.size());
        EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
        EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInit);
        EXPECT_EQ(dataId, 0x12345678);
        EXPECT_EQ(sourceId_req, 0x09876543);
        EXPECT_EQ(counter_req, 0);
    }

    // Client
    {
        std::vector<uint8_t> buf
            = {0x00, 0x10, 0x00, 0x00, 0x12, 0x34, 0x56, 0x78, 0x04, 0x44, 0x48, 0x16, 0x49, 0x87, 0x65, 0x43};

        uint32_t counter{0};
        e2eResult result = checker->check(MessageType::kResponse, MessageResult::kOk, counter, buf.data(), buf.size());
        EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
        EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInit);
    }
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function for client side in case a null data with length 0 is given**
///
/// **Test Steps**
///  1. Create a profile04m checker.
///  2. Call check() for client side with null data and length 0.
///
/// **Expected Result**
///  E2E Check return kNoNewData status.
///
/// @endverbatim
// @ID{[PRS_E2E_00773]}
// @ID{[PRS_E2E_EXT_00781_00001]}
TEST_F(Profile04m_Checker_UT, CheckkNoNewDataClient)
{
    e2eResult result = checker->check(MessageType::kResponse, MessageResult::kOk, 0, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kNoNewData);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function for server side in case a null data with length 0 is given**
///
/// **Test Steps**
///  1. Create a profile04m checker.
///  2. Call check() for server side with null data and length 0.
///
/// **Expected Result**
///  E2E Check return kNoNewData status.
///
/// @endverbatim
// @ID{[PRS_E2E_00837]}
// @ID{[PRS_E2E_EXT_00840_00001]}
TEST_F(Profile04m_Checker_UT, CheckkNoNewDataServer)
{
    uint32_t dataId{0};
    uint32_t counter{0};
    uint32_t sourceId{0};

    e2eResult result = checker->check(MessageType::kRequest, MessageResult::kOk, dataId, sourceId, counter, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kNoNewData);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);
    EXPECT_EQ(dataId, 0x12345678);
    EXPECT_EQ(counter, 0);
    EXPECT_EQ(sourceId, 0);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function for client side in case a null data with length 0 is given and data was received
/// before**
///
/// **Test Steps**
///  1. Create a profile04m checker.
///  2. Call check() for client side.
///  3. Call check() for client side with null data and length 0.
///
/// **Expected Result**
///  E2E Check returns kNoNewData status.
///
/// @endverbatim
// @ID{[PRS_E2E_00773]}
// @ID{[PRS_E2E_EXT_00781_00001]}
TEST_F(Profile04m_Checker_UT, CheckNoNewDataClient)
{
    std::vector<uint8_t> buf
        = {0, 0x13, 0, 0x01, 0x12, 0x34, 0x56, 0x78, 0x1D, 0x99, 0x56, 0x6F, 0x49, 0x87, 0x65, 0x43, '4', '5', '6'};

    e2eResult result = checker->check(MessageType::kResponse, MessageResult::kOk, 1, buf.data(), buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInit);

    result = checker->check(MessageType::kResponse, MessageResult::kOk, 0, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kNoNewData);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInit);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function for server side in case a null data with length 0 is given and data was received
/// before**
///
/// **Test Steps**
///  1. Create a profile04m checker.
///  2. Call check() for server side.
///  3. Call check() for server side with null data and length 0.
///
/// **Expected Result**
///  E2E Check returns kNoNewData status.
///
/// @endverbatim
// @ID{[PRS_E2E_00837]}
// @ID{[PRS_E2E_EXT_00840_00001]}
TEST_F(Profile04m_Checker_UT, CheckNoNewDataServer)
{
    uint32_t dataId{0};
    uint32_t counter{0};
    uint32_t sourceId{0};
    std::vector<uint8_t> buf
        = {0, 0x13, 0, 0x1, 0x12, 0x34, 0x56, 0x78, 0xAF, 0xA5, 0x2B, 0x2B, 0x09, 0x87, 0x65, 0x43, '1', '2', '3'};

    e2eResult result
        = checker->check(MessageType::kRequest, MessageResult::kOk, dataId, sourceId, counter, buf.data(), buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInit);
    EXPECT_EQ(dataId, 0x12345678);
    EXPECT_EQ(counter, 1);
    EXPECT_EQ(sourceId, 0x09876543);

    result = checker->check(MessageType::kRequest, MessageResult::kOk, dataId, sourceId, counter, nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kNoNewData);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInit);
    EXPECT_EQ(dataId, 0x12345678);
    EXPECT_EQ(counter, 0);
    EXPECT_EQ(sourceId, 0);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function for client side with wrong CRC provided**
///
/// **Test Steps**
///  1. Create a profile04m checker.
///  2. Call check() for client side with wrong CRC.
///
/// **Expected Result**
///  E2E Check returns kError status.
///
/// @endverbatim
// @ID{[PRS_E2E_00774]}
// @ID{[PRS_E2E_EXT_00765_00003]}
// @ID{[PRS_E2E_00780]}
// @ID{[PRS_E2E_EXT_00781_00001]}
TEST_F(Profile04m_Checker_UT, CheckWrongCrcClient)
{
    std::vector<uint8_t> buf
        = {0, 0x13, 0, 0x01, 0x12, 0x34, 0x56, 0x78, 0x00, 0x99, 0x56, 0x6F, 0x49, 0x87, 0x65, 0x43, '4', '5', '6'};

    e2eResult result = checker->check(MessageType::kResponse, MessageResult::kOk, 1, buf.data(), buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function for server side with wrong CRC provided**
///
/// **Test Steps**
///  1. Create a profile04m checker.
///  2. Call check() for server side with wrong CRC.
///
/// **Expected Result**
///  E2E Check returns kError status after performing the check with the wrong CRC of data.
///
/// @endverbatim
// @ID{[PRS_E2E_00774]}
// @ID{[PRS_E2E_EXT_00765_00003]}
// @ID{[PRS_E2E_00780]}
// @ID{[PRS_E2E_00837]}
// @ID{[PRS_E2E_EXT_00840_00001]}
TEST_F(Profile04m_Checker_UT, CheckWrongCrcServer)
{
    uint32_t dataId{0};
    uint32_t counter{0};
    uint32_t sourceId{0};
    std::vector<uint8_t> buf
        = {0, 0x13, 0, 0x1, 0x12, 0x34, 0x56, 0x78, 0x00, 0xA5, 0x2B, 0x2B, 0x09, 0x87, 0x65, 0x43, '1', '2', '3'};

    e2eResult result
        = checker->check(MessageType::kRequest, MessageResult::kOk, dataId, sourceId, counter, buf.data(), buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);
    EXPECT_EQ(dataId, 0x12345678);
    EXPECT_EQ(counter, 1);
    EXPECT_EQ(sourceId, 0x09876543);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function for client side with wrong buffer length provided**
///
/// **Test Steps**
///  1. Create a profile04m checker.
///  2. Call check() for client side with wrong buffer length.
///
/// **Expected Result**
///  E2E Check returns kError status after performing the check with the wrong length of the data.
///
/// @endverbatim
// @ID{[PRS_E2E_00774]}
// @ID{[PRS_E2E_EXT_00781_00001]}
TEST_F(Profile04m_Checker_UT, CheckWrongLengthClient)
{
    std::vector<uint8_t> buf
        = {0, 0x14, 0, 0x01, 0x12, 0x34, 0x56, 0x78, 0x1D, 0x99, 0x56, 0x6F, 0x49, 0x87, 0x65, 0x43, '4', '5', '6'};

    e2eResult result = checker->check(MessageType::kResponse, MessageResult::kOk, 1, buf.data(), buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function for server side with wrong buffer length provided**
///
/// **Test Steps**
///  1. Create a profile04m checker.
///  2. Call check() for server side with wrong buffer length.
///
/// **Expected Result**
///  E2E Check returns kError status after performing the check with the wrong length of the data.
///
/// @endverbatim
// @ID{[PRS_E2E_00774]}
// @ID{[PRS_E2E_00837]}
// @ID{[PRS_E2E_EXT_00840_00001]}
TEST_F(Profile04m_Checker_UT, CheckWrongLengthServer)
{
    uint32_t dataId{0};
    uint32_t counter{0};
    uint32_t sourceId{0};
    std::vector<uint8_t> buf
        = {0, 0x14, 0, 0x1, 0x12, 0x34, 0x56, 0x78, 0xAF, 0xA5, 0x2B, 0x2B, 0x09, 0x87, 0x65, 0x43, '1', '2', '3'};

    e2eResult result
        = checker->check(MessageType::kRequest, MessageResult::kOk, dataId, sourceId, counter, buf.data(), buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);
    EXPECT_EQ(dataId, 0x12345678);
    EXPECT_EQ(counter, 1);
    EXPECT_EQ(sourceId, 0x09876543);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function for client side with wrong message type provided**
///
/// **Test Steps**
///  1. Create a profile04m checker.
///  2. Call check() for client side with wrong message type.
///
/// **Expected Result**
///  E2E Check returns kError status.
///
/// @endverbatim
// @ID{[PRS_E2E_00778]}
// @ID{[PRS_E2E_EXT_00781_00001]}
TEST_F(Profile04m_Checker_UT, CheckWrongMessageTypeClient)
{
    std::vector<uint8_t> buf
        = {0, 0x13, 0, 0x01, 0x12, 0x34, 0x56, 0x78, 0x1D, 0x99, 0x56, 0x6F, 0x49, 0x87, 0x65, 0x43, '4', '5', '6'};

    e2eResult result = checker->check(MessageType::kRequest, MessageResult::kOk, 1, buf.data(), buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function for server side with wrong message type provided**
///
/// **Test Steps**
///  1. Create a profile04m checker.
///  2. Call check() for server side with wrong message type.
///
/// **Expected Result**
///  E2E Check returns kError status.
///
/// @endverbatim
// @ID{[PRS_E2E_00778]}
// @ID{[PRS_E2E_00837]}
// @ID{[PRS_E2E_EXT_00840_00001]}
TEST_F(Profile04m_Checker_UT, CheckWrongMessageTypeServer)
{
    uint32_t dataId{0};
    uint32_t counter{0};
    uint32_t sourceId{0};
    std::vector<uint8_t> buf
        = {0, 0x13, 0, 0x1, 0x12, 0x34, 0x56, 0x78, 0xAF, 0xA5, 0x2B, 0x2B, 0x09, 0x87, 0x65, 0x43, '1', '2', '3'};

    e2eResult result
        = checker->check(MessageType::kResponse, MessageResult::kOk, dataId, sourceId, counter, buf.data(), buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);
    EXPECT_EQ(dataId, 0x12345678);
    EXPECT_EQ(counter, 1);
    EXPECT_EQ(sourceId, 0x09876543);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function for client side with wrong message result provided**
///
/// **Test Steps**
///  1. Create a profile04m checker.
///  2. Call check() for client side with wrong message result.
///
/// **Expected Result**
///  E2E Check returns kError status.
///
/// @endverbatim
// @ID{[PRS_E2E_00779]}
// @ID{[PRS_E2E_EXT_00781_00001]}
TEST_F(Profile04m_Checker_UT, CheckWrongMessageResultClient)
{
    std::vector<uint8_t> buf
        = {0, 0x13, 0, 0x01, 0x12, 0x34, 0x56, 0x78, 0x1D, 0x99, 0x56, 0x6F, 0x49, 0x87, 0x65, 0x43, '4', '5', '6'};

    e2eResult result = checker->check(MessageType::kResponse, MessageResult::kError, 1, buf.data(), buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function for server side with wrong message result provided**
///
/// **Test Steps**
///  1. Create a profile04m checker.
///  2. Call check() for server side with wrong message result.
///
/// **Expected Result**
///  E2E Check returns kError status.
///
/// @endverbatim
// @ID{[PRS_E2E_00779]}
// @ID{[PRS_E2E_00837]}
// @ID{[PRS_E2E_EXT_00840_00001]}
TEST_F(Profile04m_Checker_UT, CheckWrongMessageResultServer)
{
    uint32_t dataId{0};
    uint32_t counter{0};
    uint32_t sourceId{0};
    std::vector<uint8_t> buf
        = {0, 0x13, 0, 0x1, 0x12, 0x34, 0x56, 0x78, 0xAF, 0xA5, 0x2B, 0x2B, 0x09, 0x87, 0x65, 0x43, '1', '2', '3'};

    e2eResult result = checker->check(MessageType::kRequest,
                                      MessageResult::kError,
                                      dataId,
                                      sourceId,
                                      counter,
                                      buf.data(),
                                      buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);
    EXPECT_EQ(dataId, 0x12345678);
    EXPECT_EQ(counter, 1);
    EXPECT_EQ(sourceId, 0x09876543);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function for client side with wrong data ID provided**
///
/// **Test Steps**
///  1. Create a profile04m checker
///  2. Call check() for client side with wrong data ID
///
/// **Expected Result**
///  E2E Check returns kError status.
///
/// @endverbatim
// @ID{[PRS_E2E_EXT_00781_00001]}
TEST_F(Profile04m_Checker_UT, CheckWrongDataIdClient)
{
    std::vector<uint8_t> buf
        = {0, 0x13, 0, 0x01, 0x12, 0x34, 0x56, 0x79, 0x1D, 0x99, 0x56, 0x6F, 0x49, 0x87, 0x65, 0x43, '4', '5', '6'};

    e2eResult result = checker->check(MessageType::kResponse, MessageResult::kOk, 1, buf.data(), buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function for server side with wrong data ID provided**
///
/// **Test Steps**
///  1. Create a profile04m checker.
///  2. Call check() for server side with wrong data ID.
///
/// **Expected Result**
///  E2E Check returns kError status.
///
/// @endverbatim
// @ID{[PRS_E2E_00837]}
// @ID{[PRS_E2E_EXT_00840_00001]}
TEST_F(Profile04m_Checker_UT, CheckWrongDataIdServer)
{
    uint32_t dataId{0};
    uint32_t counter{0};
    uint32_t sourceId{0};
    std::vector<uint8_t> buf
        = {0, 0x13, 0, 0x1, 0x12, 0x34, 0x56, 0x79, 0xAF, 0xA5, 0x2B, 0x2B, 0x09, 0x87, 0x65, 0x43, '1', '2', '3'};

    e2eResult result
        = checker->check(MessageType::kRequest, MessageResult::kOk, dataId, sourceId, counter, buf.data(), buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);
    EXPECT_EQ(dataId, 0x12345678);
    EXPECT_EQ(counter, 1);
    EXPECT_EQ(sourceId, 0x09876543);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function for client side with wrong source ID provided**
///
/// **Test Steps**
///  1. Create a profile04m checker.
///  2. Call check() for client side with wrong source ID.
///
/// **Expected Result**
///  E2E Check returns kError status.
///
/// @endverbatim
// @ID{[PRS_E2E_00775]}
// @ID{[PRS_E2E_00777]}
// @ID{[PRS_E2E_EXT_00781_00001]}
TEST_F(Profile04m_Checker_UT, CheckWrongSourceIdClient)
{
    std::vector<uint8_t> buf
        = {0, 0x13, 0, 0x01, 0x12, 0x34, 0x56, 0x78, 0x3C, 0xF2, 0x5A, 0xF0, 0x49, 0x87, 0x65, 0x42, '4', '5', '6'};

    e2eResult result = checker->check(MessageType::kResponse, MessageResult::kOk, 1, buf.data(), buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function for client side with wrong data sequence provided**
///
/// **Test Steps**
///  1. Create a profile04m checker.
///  2. Call check() for client side with wrong counter.
///  3. Call check() for client side.
///  4. Call check() for client side with wrong counter.
///
/// **Expected Result**
///  E2E Check returns kWrongSequence status after performing the check with the wrong sequence of data due to counter
///  jump changed more than the allowed delta(1 fixed).
///
/// @endverbatim
// @ID{[PRS_E2E_00775]}
// @ID{[PRS_E2E_EXT_00781_00001]}
TEST_F(Profile04m_Checker_UT, CheckWrongSequenceClient)
{
    std::vector<uint8_t> buf
        = {0, 0x13, 0xFF, 0xFF, 0x12, 0x34, 0x56, 0x78, 0x69, 0x7A, 0x7D, 0x5A, 0x49, 0x87, 0x65, 0x43, '4', '5', '6'};

    e2eResult result = checker->check(MessageType::kResponse, MessageResult::kOk, 0xFFFE, buf.data(), buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kWrongSequence);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);

    result = checker->check(MessageType::kResponse, MessageResult::kOk, 0xFFFF, buf.data(), buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInit);

    result = checker->check(MessageType::kResponse, MessageResult::kOk, 1, buf.data(), buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kWrongSequence);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInit);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function for client side repeated counter provided**
///
/// **Test Steps**
///  1. Create a profile04m checker.
///  2. Call check() for client side with repeated counter.
///
/// **Expected Result**
///  E2E Check returns kRepeated status after performing the check with repeated counter.
///
/// @endverbatim
// @ID{[PRS_E2E_00775]}
// @ID{[PRS_E2E_EXT_00781_00001]}
TEST_F(Profile04m_Checker_UT, CheckRepeatedClient)
{
    std::vector<uint8_t> buf
        = {0, 0x13, 0xFF, 0xFF, 0x12, 0x34, 0x56, 0x78, 0x69, 0x7A, 0x7D, 0x5A, 0x49, 0x87, 0x65, 0x43, '4', '5', '6'};

    e2eResult result = checker->check(MessageType::kResponse, MessageResult::kOk, 0, buf.data(), buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kRepeated);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kNoData);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function for client side performs the check**
///
/// **Test Steps**
///  1. Create a profile04m checker.
///  2. Call check() for client side.
///
/// **Expected Result**
///  E2E Check returns the kOk status.
///
/// @endverbatim
// @ID{[PRS_E2E_00740]}
// @ID{[PRS_E2E_00744]}
// @ID{[PRS_E2E_EXT_00765_00003]}
// @ID{[PRS_E2E_00772]}
// @ID{[PRS_E2E_00773]}
// @ID{[PRS_E2E_00774]}
// @ID{[PRS_E2E_00775]}
// @ID{[PRS_E2E_00776]}
// @ID{[PRS_E2E_00777]}
// @ID{[PRS_E2E_00778]}
// @ID{[PRS_E2E_00779]}
// @ID{[PRS_E2E_00780]}
// @ID{[PRS_E2E_EXT_00781_00001]}
// @ID{[PRS_E2E_EXT_00828_00001]}
// @ID{[PRS_E2E_00832]}
TEST_F(Profile04m_Checker_UT, CheckOkClient)
{
    std::vector<uint8_t> buf
        = {0, 0x13, 0xFF, 0xFF, 0x12, 0x34, 0x56, 0x78, 0x69, 0x7A, 0x7D, 0x5A, 0x49, 0x87, 0x65, 0x43, '4', '5', '6'};

    e2eResult result = checker->check(MessageType::kResponse, MessageResult::kOk, 0xFFFF, buf.data(), buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInit);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function for server side performs the check**
///
/// **Test Steps**
///  1. Create a profile04m checker.
///  2. Call check() for server side.
///
/// **Expected Result**
///  E2E Check returns the kOk status.
///
/// @endverbatim
// @ID{[PRS_E2E_00740]}
// @ID{[PRS_E2E_00744]}
// @ID{[PRS_E2E_EXT_00765_00003]}
// @ID{[PRS_E2E_00774]}
// @ID{[PRS_E2E_00775]}
// @ID{[PRS_E2E_00776]}
// @ID{[PRS_E2E_00777]}
// @ID{[PRS_E2E_00778]}
// @ID{[PRS_E2E_00779]}
// @ID{[PRS_E2E_00780]}
// @ID{[PRS_E2E_EXT_00828_00001]}
// @ID{[PRS_E2E_EXT_00840_00001]}
// @ID{[PRS_E2E_00832]}
// @ID{[PRS_E2E_00837]}
// @ID{[PRS_E2E_00848]}
// @ID{[PRS_E2E_00849]}
// @ID{[SWS_CM_EXT_90489_1]}
TEST_F(Profile04m_Checker_UT, CheckOkServer)
{
    uint32_t dataId{0};
    uint32_t counter{0};
    uint32_t sourceId{0};
    std::vector<uint8_t> buf
        = {0, 0x13, 0, 0x1, 0x12, 0x34, 0x56, 0x78, 0xAF, 0xA5, 0x2B, 0x2B, 0x09, 0x87, 0x65, 0x43, '1', '2', '3'};

    e2eResult result
        = checker->check(MessageType::kRequest, MessageResult::kOk, dataId, sourceId, counter, buf.data(), buf.size());
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInit);
    EXPECT_EQ(dataId, 0x12345678);
    EXPECT_EQ(counter, 1);
    EXPECT_EQ(sourceId, 0x09876543);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function performs the check with offset**
///
/// **Test Steps**
///  1. Create a profile04m checker with server side configuration.
///  2. Call setOffset().
///  3. Call check() for server side.
///  4. Create a profile04m checker with client side configuration.
///  5. Call setOffset().
///  6. Call check() for client side.
///
/// **Expected Result**
///  E2E Check return the kOk status.
///
/// @endverbatim
// @ID{[PRS_E2E_00740]}
// @ID{[PRS_E2E_00744]}
// @ID{[PRS_E2E_EXT_00758_00003]}
// @ID{[PRS_E2E_EXT_00765_00003]}
// @ID{[PRS_E2E_00772]}
// @ID{[PRS_E2E_00773]}
// @ID{[PRS_E2E_00774]}
// @ID{[PRS_E2E_00775]}
// @ID{[PRS_E2E_00776]}
// @ID{[PRS_E2E_00777]}
// @ID{[PRS_E2E_00778]}
// @ID{[PRS_E2E_00779]}
// @ID{[PRS_E2E_00780]}
// @ID{[PRS_E2E_EXT_00781_00001]}
// @ID{[PRS_E2E_00832]}
// @ID{[PRS_E2E_00837]}
// @ID{[PRS_E2E_EXT_00840_00001]}
// @ID{[PRS_E2E_00848]}
// @ID{[PRS_E2E_00849]}
TEST_F(Profile04m_Checker_UT, CheckSetOffset)
{
    // Server
    {
        checkerServer->setOffset(2);
        std::vector<uint8_t> buf = {'1',  '2',  0x00, 0x15, 0x00, 0x00, 0x12, 0x34, 0x56, 0x78, 0x74,
                                    0xfb, 0xa8, 0xb5, 0x09, 0x87, 0x65, 0x43, '1',  '2',  '3'};

        uint32_t dataId{0};
        uint32_t sourceId_req{1};
        uint32_t counter_req{1};
        e2eResult result = checkerServer->check(MessageType::kRequest,
                                                MessageResult::kOk,
                                                dataId,
                                                sourceId_req,
                                                counter_req,
                                                buf.data(),
                                                buf.size());
        EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
        EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInit);
        EXPECT_EQ(dataId, 0x12345678);
        EXPECT_EQ(sourceId_req, 0x09876543);
        EXPECT_EQ(counter_req, 0);
    }

    // Client
    {
        checker->setOffset(2);
        std::vector<uint8_t> buf = {'1',  '2',  0x00, 0x15, 0x00, 0x00, 0x12, 0x34, 0x56, 0x78, 0xc6,
                                    0xc7, 0xd5, 0xf1, 0x49, 0x87, 0x65, 0x43, '4',  '5',  '6'};

        uint32_t counter{0};
        e2eResult result = checker->check(MessageType::kResponse, MessageResult::kOk, counter, buf.data(), buf.size());
        EXPECT_EQ(result.checkStatus, E2ECheckStatus::kOk);
        EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInit);
    }
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E Check function for event communication**
///
/// **Test Steps**
///  1. Create a profile04m checker.
///  2. Call check() for event communication.
///
/// **Expected Result**
///  E2E Check returns kError status.
///
/// @endverbatim
TEST_F(Profile04m_Checker_UT, TestUnsupportedFunction)
{
    std::vector<uint8_t> buffer{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '1', '2', '3'};

    e2eResult result = checker->check(buffer.data(), buffer.size(), nullptr, 0);
    EXPECT_EQ(result.checkStatus, E2ECheckStatus::kError);
    EXPECT_EQ(result.smStatus, ara::com::e2e::SMState::kInvalid);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: E2E check function returns status of type InternalProfileCheckStatus**
///
/// **Test Steps**
///  1. Use decltype and declval to check the type of the profile04m::Checker::check().checkStatus.
///
/// **Expected Result**
///  The profile04m::Checker::check().checkStatus type is InternalProfileCheckStatus.
///
/// @endverbatim
TEST_F(Profile04m_Checker_UT, CheckCheckerStatusReturnType)
{
    EXPECT_TRUE(
        (std::is_same<decltype(std::declval<com::e2e::profile04m::Checker>().check(nullptr, 0, nullptr, 0).checkStatus),
                      InternalProfileCheckStatus>::value));
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: InternalProfileCheckStatus has values mentioned in the requirement PRS_E2E_00832**
///
/// **Test Steps**
///  1. Use static_cast<void> for all InternalProfileCheckStatus values mentioned in the requirement.
///
/// **Expected Result**
///  Code compiles as we are static casting existing enum values.
///
/// @endverbatim
TEST_F(Profile04m_Checker_UT, CheckInternalProfileCheckStatusEnumValuesExist)
{
    static_cast<void>(InternalProfileCheckStatus::kOk);
    static_cast<void>(InternalProfileCheckStatus::kRepeated);
    static_cast<void>(InternalProfileCheckStatus::kWrongSequence);
    static_cast<void>(InternalProfileCheckStatus::kError);
    static_cast<void>(InternalProfileCheckStatus::kNoNewData);
}

/// @addtogroup E2E_UT_Profile04m_Checker_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: State variables of Checker class**
///
/// **Test Steps**
///  1. Check for a member mCounter, which represents the Counter state.
///  2. Check for a member m_smStatus, which represents the State state.
///
/// **Expected Result**
///  The code compiles, meaning mCounter & m_smStatus are present.
///
/// @endverbatim
// @ID{[PRS_E2E_00830]}
TEST_F(Profile04m_Checker_UT, State)
{
    static_cast<void>(decltype(std::declval<Checker>().mCounter)());
    static_cast<void>(decltype(std::declval<Checker>().m_smStatus)());
}

} // namespace testing
} // namespace profile04m
} // namespace e2e
} // namespace com
