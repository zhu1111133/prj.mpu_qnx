/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2013-2021 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "dia_MockEngineUds.h"
#include "dia_MockMessageBufferUDS.h"
#include "dia_MessageBufferUDS.h"
#include "dia_MessageBufferUDSWrapper.h"
#include "dia_defsUds.h"

using namespace testing;

namespace dia {

namespace engine {

using namespace engine::defsUds;

/*!
 * helper structure for storing the result of
 * fake_responseFunction(...) and fake_nullResponseFunction
 */
struct sendResponseBuffer
{
   sendResponseBuffer() = default;

   static const uint16_t maxByteBufferLength = 256;
   uint8_t               byteBuffer[maxByteBufferLength];
   uint16_t              length                = 0;
   tCookieType           cookie                = 0;
   bool                  nullResponseWasCalled = false;
   bool                  callTxConfirmation    = false;
};

/*!
 * UnitTest for class MessageBufferUDS
 */
class UTMessageBufferUDS
   : public ::testing::Test
{
public:
   UTMessageBufferUDS() = default;

   static void fake_responseFunction( engine::MessageBuffer const* const pMsgBuffer );
   static void resetSendResponseBuffer();

   MessageBufferUDS* createMsg( std::vector<uint8_t> const& data, MessageBuffer::tFuncSendResponse sendResponceFn = nullptr )
   {
      delete mpMsg;
      mpMsg = new MessageBufferUDS( data.data(), (uint16_t) data.size(), sendResponceFn );
      EXPECT_NE( nullptr, mpMsg );

      return mpMsg;
   }

   MockMessageBufferUDS* createMockMsg( std::vector<uint8_t> const& data, MessageBuffer::tFuncSendResponse sendResponceFn = nullptr )
   {
      delete mpMockMsg;
      mpMockMsg = nullptr;

      mpMockMsg = new MockMessageBufferUDS( data.data(), (uint16_t) data.size(), sendResponceFn );
      EXPECT_NE( nullptr, mpMockMsg );

      return mpMockMsg;
   }

protected:
   void SetUp() override
   {
      resetSendResponseBuffer();
      mpMsg     = nullptr;
      mpMockMsg = nullptr;
   };
   void TearDown() override
   {
      resetSendResponseBuffer();
      delete mpMsg;
      mpMsg = nullptr;
      delete mpMockMsg;
      mpMockMsg = nullptr;
   };

   static sendResponseBuffer m_sendResponseBuffer;
   MessageBufferUDS*         mpMsg { nullptr };
   MockMessageBufferUDS*     mpMockMsg { nullptr };
};

sendResponseBuffer UTMessageBufferUDS::m_sendResponseBuffer;

/*!
 *
 * Fake response function for sendResponse test
 */
void UTMessageBufferUDS::fake_responseFunction( engine::MessageBuffer const* const pMsgBuffer )
{
   resetSendResponseBuffer(); // init
   bool const needToSuppressResponse = pMsgBuffer->needToSuppressResponse();

   if( !needToSuppressResponse ) // send the response further when the needToSuppress is false
   {
      uint8_t const* byteBuffer = pMsgBuffer->u8GetBuffer();
      uint16_t const length     = static_cast<uint16_t>( pMsgBuffer->u32GetDataLength() );
      tCookieType    cookie     = pMsgBuffer->getCookie();

      if( length < m_sendResponseBuffer.maxByteBufferLength )
      {
         (void) ::memcpy( m_sendResponseBuffer.byteBuffer, byteBuffer, length );
         m_sendResponseBuffer.length = length;
         m_sendResponseBuffer.cookie = cookie;
      }
   }
   else
   {
      m_sendResponseBuffer.nullResponseWasCalled = true;

      if( ( DIA_C_U8_UDS_SID_ECU_RESET + 0x40U ) == m_sendResponseBuffer.byteBuffer[0] )
      {
         m_sendResponseBuffer.callTxConfirmation = true;
      }
   }
}

/*!
 * reset the sendResponseBuffer
 */
void UTMessageBufferUDS::resetSendResponseBuffer()
{
   m_sendResponseBuffer.length                = 0;
   m_sendResponseBuffer.cookie                = 0;
   m_sendResponseBuffer.nullResponseWasCalled = false;
   m_sendResponseBuffer.callTxConfirmation    = false;
}

/*!
 * Test of method vSetNegResponse()
 */
TEST_F( UTMessageBufferUDS, test_NegativeResponse )
{
   const uint8_t serviceId    = DIA_C_U8_UDS_SID_ECU_RESET;  // 0x11
   const uint8_t subServiceId = 0x01U;

   createMsg( std::vector<uint8_t>{ serviceId, subServiceId } );

   EXPECT_FALSE( mpMsg->containsNRC() );

   mpMsg->vSetNegResp( DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED );
   EXPECT_EQ( MessageBufferUDS::holds_response, mpMsg->getState() );
   EXPECT_TRUE( mpMsg->containsNRC() );
}

/*!
 * Test of method vSetPosResp()
 */
TEST_F( UTMessageBufferUDS, test_PositiveResponse )
{
   const uint8_t serviceId       = DIA_C_U8_UDS_SID_ECU_RESET;  // 0x11
   const uint8_t subServiceId    = 0x01U;
   const uint8_t posResponseCode = serviceId + 0x40;

   createMsg( std::vector<uint8_t>{ serviceId, subServiceId } );

   mpMsg->vSetPosResp();
   EXPECT_EQ( MessageBufferUDS::holds_response, mpMsg->getState() );
   EXPECT_EQ( true, mpMsg->hasDataU8( 1 ) );
   EXPECT_EQ( posResponseCode, mpMsg->getDataU8( 0 ) );
   EXPECT_EQ( subServiceId, mpMsg->getDataU8( 1 ) );

   ASSERT_EQ( 1, 1 );
}

/*!
 * Test of method vSetPosResp() when the subfunction ID has the SPR bit enabled
 */
TEST_F( UTMessageBufferUDS, test_PositiveResponse_SPRbitSet )
{
   const uint8_t serviceId          = DIA_C_U8_UDS_SID_ECU_RESET; // 0x11
   const uint8_t subServiceId       = 0x81U;
   const uint8_t posResponseCode    = serviceId + 0x40;
   const uint8_t posResponseSubFunc = subServiceId & 0x7F;

   createMsg( std::vector<uint8_t>{ serviceId, subServiceId } );

   mpMsg->vSetPosResp();
   EXPECT_EQ( MessageBufferUDS::holds_response, mpMsg->getState() );
   EXPECT_EQ( true, mpMsg->hasDataU8( 1 ) );
   EXPECT_EQ( posResponseCode, mpMsg->getDataU8( 0 ) );
   EXPECT_EQ( posResponseSubFunc, mpMsg->getDataU8( 1 ) );

   ASSERT_EQ( 1, 1 );
}

/*!
 * Test of method vSetPosResp() when a service without subfunction is used
 */
TEST_F( UTMessageBufferUDS, test_PositiveResponse_serviceWithoutSubFunc )
{
   const uint8_t serviceId       = DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER; // 0x22
   const uint8_t MSB_did         = 0xF1;                                     //DID: F190
   const uint8_t LSB_did         = 0x90;                                     //DID: F190
   const uint8_t posResponseCode = serviceId + 0x40;

   createMsg( std::vector<uint8_t>{ serviceId, MSB_did, LSB_did } );

   mpMsg->vSetPosResp();
   EXPECT_EQ( MessageBufferUDS::holds_response, mpMsg->getState() );
   EXPECT_EQ( true, mpMsg->hasDataU8( 1 ) );
   EXPECT_EQ( true, mpMsg->hasDataU8( 2 ) );
   EXPECT_EQ( posResponseCode, mpMsg->getDataU8( 0 ) );

   uint8_t returned_MSB = mpMsg->getDataU8( 1 );
   uint8_t returned_LSB = mpMsg->getDataU8( 2 );

   EXPECT_EQ( MSB_did, returned_MSB );
   EXPECT_EQ( LSB_did, returned_LSB );

   ASSERT_EQ( 1, 1 );
}

/*!
 * Test of methods setAddressingMode(...), getAddressingMode() and
 * isFunctionalAddressed()
 */
TEST_F( UTMessageBufferUDS, test_AddressingMode )
{
   const uint8_t serviceId    = DIA_C_U8_UDS_SID_ECU_RESET;  // 0x11
   const uint8_t subServiceId = 0x01U;

   createMsg( std::vector<uint8_t>{ serviceId, subServiceId } );


   mpMsg->setAddressingMode( MessageBufferUDS::AddressingMode::PHYSICAL );
   EXPECT_EQ( MessageBufferUDS::AddressingMode::PHYSICAL, mpMsg->getAddressingMode() );
   EXPECT_FALSE( mpMsg->isFunctionalAddressed() );

   mpMsg->setAddressingMode( MessageBufferUDS::AddressingMode::FUNCTIONAL );
   EXPECT_EQ( MessageBufferUDS::AddressingMode::FUNCTIONAL, mpMsg->getAddressingMode() );
   EXPECT_TRUE( mpMsg->isFunctionalAddressed() );
}

/*!
 * Test of methods suppressPosResponse(...) and needToSuppressPosResponse()
 */
TEST_F( UTMessageBufferUDS, test_suppressPosResponse )
{
   const uint8_t serviceId    = DIA_C_U8_UDS_SID_ECU_RESET;  // 0x11
   const uint8_t subServiceId = 0x01U;


   createMsg( std::vector<uint8_t>{ serviceId, subServiceId } );

   mpMsg->suppressPosResponse( true );
   EXPECT_EQ( true, mpMsg->needToSuppressPosResponse() );
}

/*!
 * Test of method vSendResponse() in case of positive response.
 */
TEST_F( UTMessageBufferUDS, test_sendResponse )
{
   const uint8_t serviceId       = DIA_C_U8_UDS_SID_ECU_RESET; // 0x11
   const uint8_t subServiceId    = 0x01U;
   const uint8_t posResponseCode = serviceId + 0x40;


   createMsg( std::vector<uint8_t>{ serviceId, subServiceId }, &UTMessageBufferUDS::fake_responseFunction );

   mpMsg->vSetPosResp();

   mpMsg->vSendResponse();

   ASSERT_EQ( 2, m_sendResponseBuffer.length );
   EXPECT_EQ( posResponseCode, m_sendResponseBuffer.byteBuffer[0] );
   EXPECT_EQ( subServiceId, m_sendResponseBuffer.byteBuffer[1] );
}

/*!
 * Test suppression of positive response. Pending result is set to false and suppress positive response is set to true
 * Instead a call of DiagSessionUds::vNullResponse(...) is be expected.
 */
TEST_F( UTMessageBufferUDS, test_SuppressPositiveResponse )
{
   const uint8_t serviceId    = DIA_C_U8_UDS_SID_ECU_RESET;    // 0x11
   const uint8_t subServiceId = 0x01U;

   //const uint8_t posResponseCode = serviceId + 0x40U;

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId }, &UTMessageBufferUDS::fake_responseFunction );

   EXPECT_CALL( *mpMockMsg, isResponsePendingNRCSent() ).WillRepeatedly( Return( false ) );
   mpMockMsg->suppressPosResponse( true );
   mpMockMsg->vSetPosResp();
   mpMockMsg->vSendResponse();

   ASSERT_EQ( 0, m_sendResponseBuffer.length );
   EXPECT_TRUE( m_sendResponseBuffer.nullResponseWasCalled );
   EXPECT_TRUE( m_sendResponseBuffer.callTxConfirmation );
}


/*!
 * Test suppression of positive response. Pending result is set to true and suppress positive response is set to true
 * Positive response is sent
 */
TEST_F( UTMessageBufferUDS, test_SuppressPositiveResponse_PR_TRUE_SPR_TRUE )
{
   const uint8_t serviceId       = DIA_C_U8_UDS_SID_ECU_RESET; // 0x11
   const uint8_t subServiceId    = 0x01U;
   const uint8_t posResponseCode = serviceId + 0x40U;


   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId }, &UTMessageBufferUDS::fake_responseFunction );

   EXPECT_CALL( *mpMockMsg, isResponsePendingNRCSent() ).WillRepeatedly( Return( true ) );
   mpMockMsg->suppressPosResponse( true );
   mpMockMsg->vSetPosResp();
   mpMockMsg->vSendResponse();

   ASSERT_EQ( 2, m_sendResponseBuffer.length );
   EXPECT_EQ( posResponseCode, m_sendResponseBuffer.byteBuffer[0] );
   EXPECT_EQ( subServiceId, m_sendResponseBuffer.byteBuffer[1] );
}

/*!
 * Test suppression of positive response. Pending result is set to false and suppress positive response is set to false
 * Positive response is sent
 */
TEST_F( UTMessageBufferUDS, test_SuppressPositiveResponse_PR_FALSE_SPR_FALSE )
{
   const uint8_t serviceId       = DIA_C_U8_UDS_SID_ECU_RESET; // 0x11
   const uint8_t subServiceId    = 0x01U;
   const uint8_t posResponseCode = serviceId + 0x40U;


   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId }, &UTMessageBufferUDS::fake_responseFunction );

   EXPECT_CALL( *mpMockMsg, isResponsePendingNRCSent() ).WillRepeatedly( Return( false ) );
   mpMockMsg->suppressPosResponse( false );
   mpMockMsg->vSetPosResp();
   mpMockMsg->vSendResponse();

   ASSERT_EQ( 2, m_sendResponseBuffer.length );
   EXPECT_EQ( posResponseCode, m_sendResponseBuffer.byteBuffer[0] );
   EXPECT_EQ( subServiceId, m_sendResponseBuffer.byteBuffer[1] );
}

/*!
 * Test suppression of positive response. Pending result is set to true and suppress positive response is set to false
 * Positive response is sent
 */
TEST_F( UTMessageBufferUDS, test_SuppressPositiveResponse_PR_TRUE_SPR_FALSE )
{
   const uint8_t serviceId       = DIA_C_U8_UDS_SID_ECU_RESET; // 0x11
   const uint8_t subServiceId    = 0x01U;
   const uint8_t posResponseCode = serviceId + 0x40U;

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId }, &UTMessageBufferUDS::fake_responseFunction );

   EXPECT_CALL( *mpMockMsg, isResponsePendingNRCSent() ).WillRepeatedly( Return( true ) );
   mpMockMsg->suppressPosResponse( false );
   mpMockMsg->vSetPosResp();
   mpMockMsg->vSendResponse();

   ASSERT_EQ( 2, m_sendResponseBuffer.length );
   EXPECT_EQ( posResponseCode, m_sendResponseBuffer.byteBuffer[0] );
   EXPECT_EQ( subServiceId, m_sendResponseBuffer.byteBuffer[1] );
}


/*!
 * Suppress DIA_E_U8_UDS_NO_PROCESSING_NO_RESPONSE to tester
 * Test of suppression of negative response DIA_E_U8_UDS_NO_PROCESSING_NO_RESPONSE
 * in case of SuppressPosResponse set to false and responsePending set to false
 * NRC: DIA_E_U8_UDS_NO_PROCESSING_NO_RESPONSE is supressed
 */
TEST_F( UTMessageBufferUDS, test_SuppressionOfNegativeResponse_DIA_E_U8_UDS_NO_PROCESSING_NO_RESPONSE_PR_FALSE )
{
   const uint8_t serviceId    = DIA_C_U8_UDS_SID_ECU_RESET;    // 0x11
   const uint8_t subServiceId = 0x01U;


   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId }, &UTMessageBufferUDS::fake_responseFunction );

   EXPECT_CALL( *mpMockMsg, isResponsePendingNRCSent() ).WillRepeatedly( Return( false ) );
   mpMockMsg->vSetNegResp( DIA_E_U8_UDS_NO_PROCESSING_NO_RESPONSE );
   mpMockMsg->vSendResponse();

   EXPECT_TRUE( m_sendResponseBuffer.nullResponseWasCalled );
   EXPECT_EQ( MessageBufferUDS::enConfirmationStatusType::EN_RES_NO_PROCESSING, mpMockMsg->getConfirmationStatusType() );
}

/*!
 * Physical addressing
 * Test of NO suppression of negative response in case of SuppressPosResponse set to true and responsePending set to false
 */
TEST_F( UTMessageBufferUDS, test_NoSuppressionOfNegativeResponse_physical_DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED )
{
   const uint8_t serviceId    = DIA_C_U8_UDS_SID_ECU_RESET;    // 0x11
   const uint8_t subServiceId = 0x01U;

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId }, &UTMessageBufferUDS::fake_responseFunction );

   EXPECT_CALL( *mpMockMsg, isResponsePendingNRCSent() ).WillRepeatedly( Return( false ) );
   mpMockMsg->suppressPosResponse( true );
   mpMockMsg->vSetNegResp( DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED );
   mpMockMsg->vSendResponse();

   EXPECT_FALSE( m_sendResponseBuffer.nullResponseWasCalled );
   ASSERT_EQ( 3, m_sendResponseBuffer.length );
   EXPECT_EQ( DIA_C_U8_UDS_SID_NEGATIVE_RESPONSE, m_sendResponseBuffer.byteBuffer[0] );
   EXPECT_EQ( serviceId, m_sendResponseBuffer.byteBuffer[1] );
   EXPECT_EQ( DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED, m_sendResponseBuffer.byteBuffer[2] );
}

/*!
 * Physical addressing
 * Test of NO suppression of negative response in case of SuppressPosResponse set to true and responsePending set to true
 */
TEST_F( UTMessageBufferUDS, test_NoSuppressionOfNegativeResponse_physical_DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED_PR_TRUE_SPR_TRUE )
{
   const uint8_t serviceId    = DIA_C_U8_UDS_SID_ECU_RESET;    // 0x11
   const uint8_t subServiceId = 0x01U;

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId }, &UTMessageBufferUDS::fake_responseFunction );

   EXPECT_CALL( *mpMockMsg, isResponsePendingNRCSent() ).WillRepeatedly( Return( true ) );
   mpMockMsg->suppressPosResponse( true );
   mpMockMsg->vSetNegResp( DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED );
   mpMockMsg->vSendResponse();

   EXPECT_FALSE( m_sendResponseBuffer.nullResponseWasCalled );
   ASSERT_EQ( 3, m_sendResponseBuffer.length );
   EXPECT_EQ( DIA_C_U8_UDS_SID_NEGATIVE_RESPONSE, m_sendResponseBuffer.byteBuffer[0] );
   EXPECT_EQ( serviceId, m_sendResponseBuffer.byteBuffer[1] );
   EXPECT_EQ( DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED, m_sendResponseBuffer.byteBuffer[2] );
}

/*!
 * Functional addressing
 * Test of suppression of negative response in case of SuppressPosResponse set to true and responsePending set to false
 * NRC: DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED
 */
TEST_F( UTMessageBufferUDS, test_SuppressionOfNegativeResponse_functional_DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED_PR_FALSE_SPR_TRUE )
{
   const uint8_t serviceId    = DIA_C_U8_UDS_SID_ECU_RESET;    // 0x11
   const uint8_t subServiceId = 0x01U;


   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId }, &UTMessageBufferUDS::fake_responseFunction );

   EXPECT_CALL( *mpMockMsg, isResponsePendingNRCSent() ).WillRepeatedly( Return( false ) );
   mpMockMsg->suppressPosResponse( true );
   mpMockMsg->setAddressingMode( MessageBufferUDS::AddressingMode::FUNCTIONAL );
   mpMockMsg->vSetNegResp( DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED );
   mpMockMsg->vSendResponse();

   EXPECT_TRUE( m_sendResponseBuffer.nullResponseWasCalled );
}

/*!
 * Functional addressing
 * Test of suppression of negative response in case of SuppressPosResponse set to true and responsePending set to false
 * NRC: DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED
 */
TEST_F( UTMessageBufferUDS, test_SuppressionOfNegativeResponse_functional_DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED_PR_FALSE_SPR_TRUE )
{
   uint8_t const serviceId { DIA_C_U8_UDS_SID_ECU_RESET };       // 0x11
   uint8_t const subServiceId { 0x01U };


   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId }, &UTMessageBufferUDS::fake_responseFunction );

   EXPECT_CALL( *mpMockMsg, isResponsePendingNRCSent() ).WillRepeatedly( Return( false ) );
   mpMockMsg->suppressPosResponse( true );
   mpMockMsg->setAddressingMode( MessageBufferUDS::AddressingMode::FUNCTIONAL );
   mpMockMsg->vSetNegResp( DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED );
   mpMockMsg->vSendResponse();

   EXPECT_TRUE( m_sendResponseBuffer.nullResponseWasCalled );
}

/*!
 * Functional addressing
 * Test of suppression of negative response in case of SuppressPosResponse set to true and responsePending set to false
 * NRC: DIA_E_U8_UDS_OUT_OF_RANGE
 */
TEST_F( UTMessageBufferUDS, test_SuppressionOfNegativeResponse_functional_DIA_E_U8_UDS_OUT_OF_RANGE_PR_FALSE_SPR_TRUE )
{
   uint8_t const serviceId { DIA_C_U8_UDS_SID_ECU_RESET };       // 0x11
   uint8_t const subServiceId { 0x01U };


   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId }, &UTMessageBufferUDS::fake_responseFunction );

   EXPECT_CALL( *mpMockMsg, isResponsePendingNRCSent() ).WillRepeatedly( Return( false ) );
   mpMockMsg->suppressPosResponse( true );
   mpMockMsg->setAddressingMode( MessageBufferUDS::AddressingMode::FUNCTIONAL );
   mpMockMsg->vSetNegResp( DIA_E_U8_UDS_OUT_OF_RANGE );
   mpMockMsg->vSendResponse();

   EXPECT_TRUE( m_sendResponseBuffer.nullResponseWasCalled );
}

/*!
 * Functional addressing
 * Test of suppression of negative response in case of SuppressPosResponse set to true and responsePending set to false
 * NRC: DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED_IN_ACTIVE_SESSION
 */
TEST_F( UTMessageBufferUDS, test_SuppressionOfNegativeResponse_functional_DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED_IN_ACTIVE_SESSIOND_PR_FALSE_SPR_TRUE )
{
   uint8_t const serviceId { DIA_C_U8_UDS_SID_ECU_RESET };       // 0x11
   uint8_t const subServiceId { 0x01U };


   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId }, &UTMessageBufferUDS::fake_responseFunction );

   EXPECT_CALL( *mpMockMsg, isResponsePendingNRCSent() ).WillRepeatedly( Return( false ) );
   mpMockMsg->suppressPosResponse( true );
   mpMockMsg->setAddressingMode( MessageBufferUDS::AddressingMode::FUNCTIONAL );
   mpMockMsg->vSetNegResp( DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED_IN_ACTIVE_SESSION );
   mpMockMsg->vSendResponse();

   EXPECT_TRUE( m_sendResponseBuffer.nullResponseWasCalled );
}

/*!
 * Functional addressing
 * Test of suppression of negative response in case of SuppressPosResponse set to true and responsePending set to false
 * NRC: DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED_IN_ACTIVE_SESSION
 */
TEST_F( UTMessageBufferUDS, test_SuppressionOfNegativeResponse_functional_DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED_IN_ACTIVE_SESSION_PR_FALSE_SPR_TRUE )
{
   uint8_t const serviceId { DIA_C_U8_UDS_SID_ECU_RESET };       // 0x11
   uint8_t const subServiceId { 0x01U };


   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId }, &UTMessageBufferUDS::fake_responseFunction );

   EXPECT_CALL( *mpMockMsg, isResponsePendingNRCSent() ).WillRepeatedly( Return( false ) );
   mpMockMsg->suppressPosResponse( true );
   mpMockMsg->setAddressingMode( MessageBufferUDS::AddressingMode::FUNCTIONAL );
   mpMockMsg->vSetNegResp( DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED_IN_ACTIVE_SESSION );
   mpMockMsg->vSendResponse();

   EXPECT_TRUE( m_sendResponseBuffer.nullResponseWasCalled );
}

/*!
 * Functional addressing
 * Test of NO suppression of negative response in case of SuppressPosResponse set to true and responsePending set to false
 * NRC: DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT
 */
TEST_F( UTMessageBufferUDS, test_NoSuppressionOfNegativeResponse_functional_DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT_PR_FALSE_SPR_TRUE )
{
   const uint8_t serviceId    = DIA_C_U8_UDS_SID_ECU_RESET;    // 0x11
   const uint8_t subServiceId = 0x01U;

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId }, &UTMessageBufferUDS::fake_responseFunction );

   EXPECT_CALL( *mpMockMsg, isResponsePendingNRCSent() ).WillRepeatedly( Return( false ) );
   mpMockMsg->suppressPosResponse( true );
   mpMockMsg->setAddressingMode( MessageBufferUDS::AddressingMode::FUNCTIONAL );
   mpMockMsg->vSetNegResp( DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
   mpMockMsg->vSendResponse();

   EXPECT_FALSE( m_sendResponseBuffer.nullResponseWasCalled );
   ASSERT_EQ( 3, m_sendResponseBuffer.length );
   EXPECT_EQ( DIA_C_U8_UDS_SID_NEGATIVE_RESPONSE, m_sendResponseBuffer.byteBuffer[0] );
   EXPECT_EQ( serviceId, m_sendResponseBuffer.byteBuffer[1] );
   EXPECT_EQ( DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT, m_sendResponseBuffer.byteBuffer[2] );
}

/*!
 * Functional addressing
 * Test of NO suppression of negative response in case of SuppressPosResponse set to true and responsePending set to true
 * NRC: DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT
 */
TEST_F( UTMessageBufferUDS, test_NoSuppressionOfNegativeResponse_functional_DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT_PR_TRUE_SPR_TRUE )
{
   const uint8_t serviceId    = DIA_C_U8_UDS_SID_ECU_RESET;    // 0x11
   const uint8_t subServiceId = 0x01U;

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId }, &UTMessageBufferUDS::fake_responseFunction );

   EXPECT_CALL( *mpMockMsg, isResponsePendingNRCSent() ).WillRepeatedly( Return( true ) );
   mpMockMsg->suppressPosResponse( true );
   mpMockMsg->setAddressingMode( MessageBufferUDS::AddressingMode::FUNCTIONAL );
   mpMockMsg->vSetNegResp( DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
   mpMockMsg->vSendResponse();

   EXPECT_FALSE( m_sendResponseBuffer.nullResponseWasCalled );
   ASSERT_EQ( 3, m_sendResponseBuffer.length );
   EXPECT_EQ( DIA_C_U8_UDS_SID_NEGATIVE_RESPONSE, m_sendResponseBuffer.byteBuffer[0] );
   EXPECT_EQ( serviceId, m_sendResponseBuffer.byteBuffer[1] );
   EXPECT_EQ( DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT, m_sendResponseBuffer.byteBuffer[2] );
}


/*!
 * Functional addressing
 * Test of NO suppression of negative response in case of SuppressPosResponse set to true and responsePending set to true
 * NRC: DIA_E_U8_UDS_OUT_OF_RANGE
 */
TEST_F( UTMessageBufferUDS, test_NoSuppressionOfNegativeResponse_functional_DIA_E_U8_UDS_OUT_OF_RANGE_PR_TRUE_SPR_TRUE )
{
   const uint8_t serviceId    = DIA_C_U8_UDS_SID_ECU_RESET;    // 0x11
   const uint8_t subServiceId = 0x01U;

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId }, &UTMessageBufferUDS::fake_responseFunction );

   EXPECT_CALL( *mpMockMsg, isResponsePendingNRCSent() ).WillRepeatedly( Return( true ) );
   mpMockMsg->suppressPosResponse( true );
   mpMockMsg->setAddressingMode( MessageBufferUDS::AddressingMode::FUNCTIONAL );
   mpMockMsg->vSetNegResp( DIA_E_U8_UDS_OUT_OF_RANGE );
   mpMockMsg->vSendResponse();

   EXPECT_FALSE( m_sendResponseBuffer.nullResponseWasCalled );
   ASSERT_EQ( 3, m_sendResponseBuffer.length );
   EXPECT_EQ( DIA_C_U8_UDS_SID_NEGATIVE_RESPONSE, m_sendResponseBuffer.byteBuffer[0] );
   EXPECT_EQ( serviceId, m_sendResponseBuffer.byteBuffer[1] );
   EXPECT_EQ( DIA_E_U8_UDS_OUT_OF_RANGE, m_sendResponseBuffer.byteBuffer[2] );
}

/*!
 * Test of method get Service Id Positive Response
 */
TEST_F( UTMessageBufferUDS, test_u8GetServiceId_PosResp )
{
   const uint8_t serviceId { DIA_C_U8_UDS_SID_ECU_RESET };       // 0x11
   const uint8_t subServiceId { 0x01U };
   const uint8_t posResponseCode { serviceId + 0x40 };

   createMsg( std::vector<uint8_t>{ serviceId, subServiceId } );

   mpMsg->vSetPosResp();
   EXPECT_EQ( MessageBufferUDS::holds_response, mpMsg->getState() );
   EXPECT_EQ( posResponseCode, mpMsg->u8GetServiceId() );
   EXPECT_EQ( serviceId, mpMsg->u8GetRequestServiceId() );
}

/*!
 * Test of method get Service Id Negative Response
 */
TEST_F( UTMessageBufferUDS, test_u8GetServiceId_NegResp )
{
   const uint8_t serviceId { DIA_C_U8_UDS_SID_ECU_RESET };     // 0x11
   const uint8_t subServiceId { 0x01U };

   createMsg( std::vector<uint8_t>{ serviceId, subServiceId } );

   mpMsg->vSetNegResp( DIA_E_U8_UDS_GENERAL_REJECT );
   EXPECT_EQ( MessageBufferUDS::holds_response, mpMsg->getState() );
   EXPECT_EQ( DIA_C_U8_UDS_SID_NEGATIVE_RESPONSE, mpMsg->u8GetServiceId() );
   EXPECT_EQ( serviceId, mpMsg->u8GetRequestServiceId() );
}

TEST_F( UTMessageBufferUDS, test_u16GetDID_u16GetRoutineIdentifier )
{
   const uint8_t serviceId { DIA_C_U8_UDS_SID_ECU_RESET };     // 0x11
   const uint8_t subServiceId { 0x01U };

   createMsg( std::vector<uint8_t>{ serviceId, subServiceId } );
   EXPECT_NE( nullptr, mpMsg );
   EXPECT_EQ( 0U, mpMsg->u16GetDID() );
   EXPECT_EQ( 0U, mpMsg->u16GetRoutineIdentifier() );
}

TEST_F( UTMessageBufferUDS, test_MessageBufferUDSWrapper_getTranslation_RQ_OK )
{
   const uint8_t serviceId { DIA_C_U8_UDS_SID_ECU_RESET };     // 0x11
   const uint8_t subServiceId { 0x01U };

   createMsg( std::vector<uint8_t>{ serviceId, subServiceId } );
   MessageBufferUDSWrapper myTestObject( mpMsg );

   EXPECT_EQ( "ER 0x01", myTestObject.getTranslation() );
}

TEST_F( UTMessageBufferUDS, test_MessageBufferUDSWrapper_getTranslation_PR_OK )
{
   const uint8_t serviceId { DIA_C_U8_UDS_SID_ECU_RESET };     // 0x11
   const uint8_t subServiceId { 0x01U };

   createMsg( std::vector<uint8_t>{ serviceId, subServiceId } );
   mpMsg->vSetPosResp();

   MessageBufferUDSWrapper myTestObject( mpMsg );

   EXPECT_EQ( "ERPR 0x01", myTestObject.getTranslation() );
}

TEST_F( UTMessageBufferUDS, test_MessageBufferUDSWrapper_getTranslation_NR_OK )
{
   const uint8_t serviceId { DIA_C_U8_UDS_SID_ECU_RESET };     // 0x11
   const uint8_t subServiceId { 0x01U };

   createMsg( std::vector<uint8_t>{ serviceId, subServiceId } );
   mpMsg->vSetNegResp( DIA_E_U8_UDS_GENERAL_REJECT );

   MessageBufferUDSWrapper myTestObject( mpMsg );

   EXPECT_EQ( "NR_SI ER GR", myTestObject.getTranslation() );
}

TEST_F( UTMessageBufferUDS, test_MessageBufferUDSWrapper_getTranslation_RQ_BadCase )
{
   const uint8_t serviceId { 0x99 };     // N/A
   const uint8_t subServiceId { 0x01U };

   createMsg( std::vector<uint8_t>{ serviceId, subServiceId } );
   MessageBufferUDSWrapper myTestObject( mpMsg );

   EXPECT_EQ( "---", myTestObject.getTranslation() );
}

// TODO: Examine in next sprint why next test fails with SIGSEGV
//Process 1568787 (dia_coreplugin_engine_UT)terminated SIGSEGV code = 1 fltno = 11 ip = 00000000084df39c(/ unittest / binaries / dia_coreplugin_engine_UT@_ZN3dia6engine16MessageBufferUDS25setConfirmationStatusTypeENS1_24enConfirmationStatusTypeE + 0x000000000000003e) mapaddr = 000000000049739c. ref = 0000000000000037
//< span class = "timestamp" > < b>09:55 : 23 < / b > < / span><span style = "display: none">[2021 - 02 - 05T08:55 : 23.213Z]< / span> Memory fault(core dumped)

/// Description:
///    Test functions setConfirmationStatusType and getConfirmationStatusType.
///
/// Expected result:
///    Functions deliver correct results.
TEST_F( UTMessageBufferUDS, DISABLED_test_setConfirmationStatusType )
{
   MessageBufferUDS::enConfirmationStatusType l_ReponseType { MessageBufferUDS::enConfirmationStatusType::EN_RES_POS_OK };

   mpMsg->setConfirmationStatusType( l_ReponseType );
   EXPECT_EQ( l_ReponseType, mpMsg->getConfirmationStatusType() );

   l_ReponseType = MessageBufferUDS::enConfirmationStatusType::EN_RES_POS_OK;
   mpMsg->setConfirmationStatusType( l_ReponseType );
   EXPECT_EQ( l_ReponseType, mpMsg->getConfirmationStatusType() );
}

} // namespace engine

} // namespace dia
