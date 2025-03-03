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
// Unit Under Test
#include "SomeipHeaderGen.cpp"

#include "gtest/gtest.h"

namespace com
{
namespace binding
{
namespace testing
{
using namespace com::binding;

/// @defgroup SomeipHeaderGen_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SomeipHeaderGen_UT
///     :id: TS_SomeipHeaderGen_UT
///     :status: accepted
///     :tests: SWS_CM_EXT_10291_1, SWS_CM_EXT_80025_1, SWS_CM_EXT_10323_1,
///             PRS_SOMEIP_00730, PRS_SOMEIP_00925, PRS_SOMEIP_00932, PRS_SOMEIP_00933, PRS_SOMEIP_00934,
///             PRS_SOMEIP_00521__COM, PRS_SOMEIPSD_00158__COM, PRS_SOMEIPSD_00159__COM
///     :tags: test_req_based
///
///     **Test Scope**
///
///         This unit test case is to verify the functionalities of Someip Header.
///
///     **Test Design**
///
///         Check the various member functions of SomeipHeaderGen.
///
///     .. doxygengroup:: SomeipHeaderGen_UT_Test_Cases
///         :project: VRTE
/// @endverbatim

class SomeipHeaderGen_UT : public ::testing::Test
{
public:
    ~SomeipHeaderGen_UT() = default;

    virtual void SetUp()
    {
        memset(headerBuffer, 0, SomeipHeaderGen::HEADER_SIZE);
        someipCtx.majorVer           = 2;
        someipCtx.sessionHandling    = false;
        someipCtx.transportProtocol  = COMCLIENTFlatBuffer::TransportLayerProtocolEnum::Udp;
        someipCtx.eventSegmentLength = 1392;
    }

    virtual void TearDown()
    {
    }

    void verifyHeaderBuffer(uint16_t expectedSessionId)
    {
        EXPECT_EQ(headerBuffer[SomeipHeaderGen::CLIENT_ID_INDEX_H],
                  static_cast<uint8_t>(SomeipHeaderGen::CLIENT_ID >> 8) & 0xFF);
        EXPECT_EQ(headerBuffer[SomeipHeaderGen::CLIENT_ID_INDEX_L],
                  static_cast<uint8_t>(SomeipHeaderGen::CLIENT_ID & 0xFF));

        EXPECT_EQ(headerBuffer[SomeipHeaderGen::SESSION_ID_INDEX_H],
                  static_cast<uint8_t>(expectedSessionId >> 8) & 0xFF);
        EXPECT_EQ(headerBuffer[SomeipHeaderGen::SESSION_ID_INDEX_L], static_cast<uint8_t>(expectedSessionId & 0xFF));

        uint8_t protocolVersion  = SomeipHeaderGen::PROTOCOL_VERSION;
        uint8_t interfaceVersion = 2; // majorVer
        uint8_t messageType      = SomeipHeaderGen::MESSAGE_TYPE;
        uint8_t returnCode       = SomeipHeaderGen::RETURN_CODE;

        EXPECT_EQ(headerBuffer[SomeipHeaderGen::PROTOCOL_INDEX], protocolVersion);
        EXPECT_EQ(headerBuffer[SomeipHeaderGen::INTERFACE_INDEX], interfaceVersion);
        EXPECT_EQ(headerBuffer[SomeipHeaderGen::MESSAGE_TYPE_INDEX], messageType);
        EXPECT_EQ(headerBuffer[SomeipHeaderGen::RETURN_CODE_INDEX], returnCode);
    }

    uint8_t headerBuffer[SomeipHeaderGen::HEADER_SIZE];
    SomeipEventContext someipCtx;
};

/// @addtogroup SomeipHeaderGen_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test SomeipHeaderGen::addHeader() with too small input buffer**
///
/// **Test Steps**
///  1. Call SomeipHeaderGen::addHeader().
///
/// **Expected Result**
///  SomeipHeaderGen::addHeader() returns false.
///
/// @endverbatim
TEST_F(SomeipHeaderGen_UT, InBufferTooSmall)
{
    EXPECT_FALSE(SomeipHeaderGen::addHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE - 1, someipCtx));
}

/// @addtogroup SomeipHeaderGen_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test SomeipHeaderGen::checkHeader() with too small input buffer**
///
/// **Test Steps**
///  1. Call SomeipHeaderGen::checkHeader().
///
/// **Expected Result**
///  SomeipHeaderGen::checkHeader() returns false.
///
/// @endverbatim
TEST_F(SomeipHeaderGen_UT, Check_InBufferTooSmall)
{
    EXPECT_FALSE(SomeipHeaderGen::checkHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE - 1, someipCtx));
}

/// @addtogroup SomeipHeaderGen_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check for wrong client id in checkHeader()**
///
/// **Test Steps**
///  1. Set the client id value to non-zero.
///  2. Call checkHeader().
///
/// **Expected Result**
///  Returns false from checkHeader().
///
/// @endverbatim
TEST_F(SomeipHeaderGen_UT, Check_WrongClientID)
{
    headerBuffer[SomeipHeaderGen::CLIENT_ID_INDEX_L] = 0xFF;
    EXPECT_FALSE(SomeipHeaderGen::checkHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
}

/// @addtogroup SomeipHeaderGen_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check for wrong session id in checkHeader()**
///
/// **Test Steps**
///  1. Set SessionHandling to true and session id value to 0.
///  2. Call checkHeader().
///
/// **Expected Result**
///  Returns false from checkHeader().
///
/// @endverbatim
TEST_F(SomeipHeaderGen_UT, Check_WrongSessionID)
{
    EXPECT_TRUE(SomeipHeaderGen::addHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
    someipCtx.sessionHandling = true;

    headerBuffer[SomeipHeaderGen::SESSION_ID_INDEX_H] = 0x00;
    headerBuffer[SomeipHeaderGen::SESSION_ID_INDEX_L] = 0x00;

    EXPECT_FALSE(SomeipHeaderGen::checkHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
}

/// @addtogroup SomeipHeaderGen_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test SomeipHeaderGen::addHeader() with event segment length smaller than SomeipHeaderGen::HEADER_SIZE**
///
/// **Test Steps**
///  1. Call SomeipHeaderGen::addHeader().
///
/// **Expected Result**
///  SomeipHeaderGen::addHeader() returns false.
///
/// @endverbatim
TEST_F(SomeipHeaderGen_UT, EventSegmentLengthTooSmall)
{
    someipCtx.eventSegmentLength = 10;
    EXPECT_FALSE(SomeipHeaderGen::addHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
}

/// @addtogroup SomeipHeaderGen_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test case with sessionHandling false and no UDP message segmentation. In this case session id should
/// not be handled**
///
/// **Test Steps**
///  1. Call SomeipHeaderGen::addHeader() with SomeipHeaderGen::HEADER_SIZE as buffer size.
///  2. Verify that expected session id is 0.
///  3. Call SomeipHeaderGen::checkHeader() with the same parameters as in SomeipHeaderGen::addHeader().
///
/// **Expected Result**
///  Buffer contains someip header, the session id is 0.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_10291_1]}
// @ID{[PRS_SOMEIP_00925]}
// @ID{[PRS_SOMEIP_00932]}
TEST_F(SomeipHeaderGen_UT, SessionNotHandledAndNotTP)
{
    EXPECT_TRUE(SomeipHeaderGen::addHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
    verifyHeaderBuffer(0);
    EXPECT_TRUE(SomeipHeaderGen::checkHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
}

/// @addtogroup SomeipHeaderGen_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test case with sessionHandling false but with UDP message segmentation. In this case session id should
/// be handled**
///
/// **Test Steps**
///  1. Call SomeipHeaderGen::addHeader() with 1500 as buffer size.
///  2. Verify that expected session id is 1.
///  3. Call SomeipHeaderGen::checkHeader() with the same parameters as in SomeipHeaderGen::addHeader().
///
/// **Expected Result**
///  Buffer contains someip header, the session id is 1.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_10291_1]}
// @ID{[SWS_CM_EXT_10454]}
// @ID{[PRS_SOMEIP_00730]}
// @ID{[PRS_SOMEIP_00925]}
// @ID{[PRS_SOMEIP_00933]}
// @ID{[PRS_SOMEIP_00934]}
TEST_F(SomeipHeaderGen_UT, SessionNotHandledAndTP)
{
    EXPECT_TRUE(SomeipHeaderGen::addHeader(headerBuffer, 1500, someipCtx));
    verifyHeaderBuffer(1);
    EXPECT_TRUE(SomeipHeaderGen::checkHeader(headerBuffer, 1500, someipCtx));
}

/// @addtogroup SomeipHeaderGen_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test case with sessionHandling true and transport protocol UDP. In this case session id should be handled**
///
/// **Test Steps**
///  1. Set sessionHandling true.
///  2. Call SomeipHeaderGen::addHeader() with SomeipHeaderGen::HEADER_SIZE as buffer size.
///  3. Verify that expected session id is 2.
///  4. Call SomeipHeaderGen::checkHeader() with the same parameters as in SomeipHeaderGen::addHeader().
///
/// **Expected Result**
///  Buffer contains someip header, the session id is 2.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_10291_1]}
// @ID{[PRS_SOMEIP_00925]}
// @ID{[PRS_SOMEIP_00933]}
// @ID{[PRS_SOMEIP_00934]}
TEST_F(SomeipHeaderGen_UT, SessionHandledUDP)
{
    someipCtx.sessionHandling = true;
    EXPECT_TRUE(SomeipHeaderGen::addHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
    verifyHeaderBuffer(2);
    EXPECT_TRUE(SomeipHeaderGen::checkHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
}

/// @addtogroup SomeipHeaderGen_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test case with sessionHandling true and transport protocol TCP. In this case session id should be handled**
///
/// **Test Steps**
///  1. Set sessionHandling true and transportProtocol to TCP.
///  2. Call SomeipHeaderGen::addHeader() with SomeipHeaderGen::HEADER_SIZE as buffer size.
///  3. Verify that expected session id is 3.
///  4. Call SomeipHeaderGen::checkHeader() with the same parameters as in SomeipHeaderGen::addHeader().
///
/// **Expected Result**
///  Buffer contains someip header, the session id is 3.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_10291_1]}
// @ID{[PRS_SOMEIP_00925]}
// @ID{[PRS_SOMEIP_00933]}
// @ID{[PRS_SOMEIP_00934]}
TEST_F(SomeipHeaderGen_UT, SessionHandledTCP)
{
    someipCtx.sessionHandling   = true;
    someipCtx.transportProtocol = COMCLIENTFlatBuffer::TransportLayerProtocolEnum::Tcp;
    EXPECT_TRUE(SomeipHeaderGen::addHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
    verifyHeaderBuffer(3);
    EXPECT_TRUE(SomeipHeaderGen::checkHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
}
/// @addtogroup SomeipHeaderGen_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test case with SessionHandling false and transport protocol TCP. In this case session id should not be
/// handled**
///
/// **Test Steps**
///  1. Set transportProtocol to TCP.
///  2. Call SomeipHeaderGen::addHeader() with SomeipHeaderGen::HEADER_SIZE as buffer size.
///  3. Verify that expected session id is 0.
///  4. Call SomeipHeaderGen::checkHeader() with the same parameters as in SomeipHeaderGen::addHeader().
///
/// **Expected Result**
///  Buffer contains someip header, the session id is 0.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_10291_1]}
// @ID{[PRS_SOMEIP_00925]}
// @ID{[PRS_SOMEIP_00932]}
TEST_F(SomeipHeaderGen_UT, SessionNotHandledTCP)
{
    someipCtx.transportProtocol = COMCLIENTFlatBuffer::TransportLayerProtocolEnum::Tcp;
    EXPECT_TRUE(SomeipHeaderGen::addHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
    verifyHeaderBuffer(0);
    EXPECT_TRUE(SomeipHeaderGen::checkHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
}

/// @addtogroup SomeipHeaderGen_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check overflow of the session id counter**
///
/// **Test Steps**
///  1. Call addHeader() 70000 times and check headerBuffer for correct overflow.
///
/// **Expected Result**
///  Session ID overflow correctly (skipping 0x0000), thus is 4468.
///
/// @endverbatim
TEST_F(SomeipHeaderGen_UT, SessionHandledOverflowOfSessionID)
{
    someipCtx.sessionHandling = true;

    for (uint32_t i = 0; i < 70000; i++)
    {
        (void)SomeipHeaderGen::addHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx);
    }
    EXPECT_TRUE(SomeipHeaderGen::checkHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));

    // Expected Session ID = (Current SessionID(3) + 70000 + 1(SessionID starts from 0x1)) % (Uint16::MAX(65535) + 1)
    verifyHeaderBuffer(4468);
}

/// @addtogroup SomeipHeaderGen_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test that SomeipHeaderGen::addHeader() returns false in case event segment length is smaller than
/// SomeipHeaderGen::HEADER_SIZE**
///
/// **Test Steps**
///  1. Call SomeipHeaderGen::addHeader() with SomeipHeaderGen::HEADER_SIZE as buffer size.
///  2. Verify that expected session id is 0.
///  3. Set eventSegmentLength to a value smaller than SomeipHeaderGen::HEADER_SIZE.
///  4. Call SomeipHeaderGen::checkHeader() with the same parameters.
///
/// **Expected Result**
///  SomeipHeaderGen::checkHeader() returns false, the session id is 0.
///
/// @endverbatim
TEST_F(SomeipHeaderGen_UT, Check_EventSegmentLengthTooSmall)
{
    EXPECT_TRUE(SomeipHeaderGen::addHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
    verifyHeaderBuffer(0);
    someipCtx.eventSegmentLength = 10;
    EXPECT_FALSE(SomeipHeaderGen::checkHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
}

} // namespace testing
} // namespace binding
} // namespace com
