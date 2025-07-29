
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

///
/// @defgroup SomeipHeaderGen_UT_tests SomeipHeaderGen unit tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SomeipHeaderGen_UT
///     :id: TS_UT_SomeipHeaderGen
///     :status: accepted
///     :tests: SWS_CM_10291, SWS_CM_80025, SWS_CM_10323,
///             PRS_SOMEIP_00925, PRS_SOMEIP_00933, PRS_SOMEIP_00934, PRS_SOMEIP_00521,
///             PRS_SOMEIPSD_00158, PRS_SOMEIPSD_00159
///
///         **Test Design**
///
///            Testing Someip Header works correctly.
///
///         .. doxygengroup:: SomeipHeaderGen_UT_Test_Cases
///             :project: VRTE
///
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
        someipCtx.transportProtocol  = ara::com::TransportLayerProtocolEnum::UDP;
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

/**
 * @brief Test that SomeipHeaderGen::addHeader returns false in case the input buffer is to small
 *
 */
TEST_F(SomeipHeaderGen_UT, InBufferTooSmall)
{
    EXPECT_FALSE(SomeipHeaderGen::addHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE - 1, someipCtx));
}

/**
 * @brief Test that SomeipHeaderGen::checkHeader returns false in case the input buffer is to small
 *
 */
TEST_F(SomeipHeaderGen_UT, Check_InBufferTooSmall)
{
    EXPECT_FALSE(SomeipHeaderGen::checkHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE - 1, someipCtx));
}

/**
 * @brief Test that SomeipHeaderGen::addHeader returns false in case event segment length is smaller than
 * SomeipHeaderGen::TP_HEADER_SIZE
 *
 */
TEST_F(SomeipHeaderGen_UT, EventSegmentLengthTooSmall)
{
    someipCtx.eventSegmentLength = 10;
    EXPECT_FALSE(SomeipHeaderGen::addHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
}

/**
 * @brief Test case with SessionHandling false and no UDP message segmentation. In this case session id should not be
 * handled
 *
 * Req:
 * SWS_CM_10291
 * PRS_SOMEIP_00925
 * PRS_SOMEIP_00932
 *
 * Expected:
 *  - buffer contains someip header
 *  - the session id is 0
 */
TEST_F(SomeipHeaderGen_UT, SessionNotHandledAndNotTP)
{
    EXPECT_TRUE(SomeipHeaderGen::addHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
    verifyHeaderBuffer(0);
    EXPECT_TRUE(SomeipHeaderGen::checkHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
}

/**
 * @brief Test case with SessionHandling false but with UDP message segmentation. In this case session id should be
 * handled
 *
 * Req:
 * SWS_CM_10291
 * SWS_CM_10454
 * PRS_SOMEIP_00730
 * PRS_SOMEIP_00925
 * PRS_SOMEIP_00933
 * PRS_SOMEIP_00934
 *
 * Expected:
 *  - buffer contains someip header
 *  - the session id is 1
 */
TEST_F(SomeipHeaderGen_UT, SessionNotHandledAndTP)
{
    EXPECT_TRUE(SomeipHeaderGen::addHeader(headerBuffer, 1500, someipCtx));
    verifyHeaderBuffer(1);
    EXPECT_TRUE(SomeipHeaderGen::checkHeader(headerBuffer, 1500, someipCtx));
}

/**
 * @brief Test case with SessionHandling true and transport protocol UDP. In this case session id should be handled
 *
 * Req:
 * SWS_CM_10291
 * PRS_SOMEIP_00925
 * PRS_SOMEIP_00933
 * PRS_SOMEIP_00934
 *
 * Expected:
 * - buffer contains someip header
 * - the session id is 2
 */
TEST_F(SomeipHeaderGen_UT, SessionHandledUDP)
{
    someipCtx.sessionHandling = true;
    EXPECT_TRUE(SomeipHeaderGen::addHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
    verifyHeaderBuffer(2);
    EXPECT_TRUE(SomeipHeaderGen::checkHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
}

/**
 * @brief Test case with SessionHandling true and transport protocol TCP. In this case session id should be handled
 *
 * Req:
 * SWS_CM_10291
 * PRS_SOMEIP_00925
 * PRS_SOMEIP_00933
 * PRS_SOMEIP_00934
 *
 * Expected:
 * - buffer contains someip header
 * - the session id is 3
 */
TEST_F(SomeipHeaderGen_UT, SessionHandledTCP)
{
    someipCtx.sessionHandling   = true;
    someipCtx.transportProtocol = ara::com::TransportLayerProtocolEnum::TCP;
    EXPECT_TRUE(SomeipHeaderGen::addHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
    verifyHeaderBuffer(3);
    EXPECT_TRUE(SomeipHeaderGen::checkHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
}

/**
 * @brief Test case with SessionHandling false and transport protocol TCP. In this case session id should not be handled
 *
 * Req:
 * SWS_CM_10291
 * PRS_SOMEIP_00925
 * PRS_SOMEIP_00932
 *
 * Expected:
 * - buffer contains someip header
 * - the session id is 0
 */
TEST_F(SomeipHeaderGen_UT, SessionNotHandledTCP)
{
    someipCtx.transportProtocol = ara::com::TransportLayerProtocolEnum::TCP;
    EXPECT_TRUE(SomeipHeaderGen::addHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
    verifyHeaderBuffer(0);
    EXPECT_TRUE(SomeipHeaderGen::checkHeader(headerBuffer, SomeipHeaderGen::HEADER_SIZE, someipCtx));
}

/// @addtogroup SomeipHeaderGen_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Overflow of the session id counter
///
/// **Test Steps**
///
///  1. Call addHeader() 70000 times and check headerBuffer for correct overflow
///
/// **Expected Result:**
///
///  1. Session ID overflow correctly (skipping 0x0000), thus is 4468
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

/**
 * @brief Test that SomeipHeaderGen::addHeader returns false in case event segment length is smaller than
 * SomeipHeaderGen::TP_HEADER_SIZE
 *
 */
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
