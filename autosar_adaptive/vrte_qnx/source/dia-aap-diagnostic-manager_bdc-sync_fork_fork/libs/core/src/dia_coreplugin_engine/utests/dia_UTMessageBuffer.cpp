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
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include <limits.h>

#include <dia_MessageBuffer.h>

#include "gtest/gtest.h"
#include "gmock/gmock.h"

using namespace ::testing;

namespace dia {

namespace engine {

class TestMessageBuffer
   : public MessageBuffer
{
public:
   TestMessageBuffer
   (
      const uint8_t                          byteBuffer[],
      const uint32_t                         length,
      const MessageBuffer::tFuncSendResponse pFuncResponseSend = 0,
      const tCookieType                      cookie            = 0
   )
      : MessageBuffer( byteBuffer, length, pFuncResponseSend, cookie )
   {
   }

   TestMessageBuffer
   (
      const std::vector<uint8_t>&            byteBuffer,
      const MessageBuffer::tFuncSendResponse pFuncResponseSend,
      const dia_enProtocol                   protocol,
      const enBufferState                    state,
      const tCookieType                      cookie
   )
      : MessageBuffer( byteBuffer, pFuncResponseSend, protocol, state, cookie )
   {
   }

   TestMessageBuffer
   (
      const uint8_t                          byteBuffer[],
      const uint32_t                         length,
      const MessageBuffer::tFuncSendResponse pFuncResponseSend,
      const dia_enProtocol                   protocol = DIA_EN_PROTOCOL_UDS,
      const enBufferState                    state    = holds_request,
      const tCookieType                      cookie   = 0
   )
      : MessageBuffer( byteBuffer, length, pFuncResponseSend, protocol, state, cookie )
   {
   }

   TestMessageBuffer
   (
      std::shared_ptr<ukernel::Message> f_message_sp,
      const tFuncSendResponse           f_funcSendResponse_p = nullptr
   )
      : MessageBuffer( f_message_sp, f_funcSendResponse_p )
   {
   }

   // Prototypes for Message responses
   void vSetNegResp( uint8_t /* u8NegRespCode */ ) override
   {
   }

   void vSetPosResp() override
   {
   }

   uint8_t u8GetServiceId() const override
   {
      return 0xFFU;
   }

   uint8_t u8GetSubServiceId( bool const /*f_maskOutSprBit*/ ) const override
   {
      return 0xFFU;
   }

   bool isWithSubfunction() const override
   {
      return false;
   }

   uint16_t u16GetDID() const override
   {
      return 0xFFFFU;
   }

   uint16_t u16GetRoutineIdentifier() const override
   {
      return 0xFFFFU;
   }
};

//-----------------------------------------------------------------------------

class dia_UTMessageBuffer
   : public ::testing::Test
{
public:
   static void vNullResponse( MessageBuffer const* const /*f_pMsgBuffer*/ )
   {
   }

   static void vCallbackFunction( MessageBuffer const* const /*f_pMsgBuffer*/ )
   {
      ++m_CallbackFunctionCalls;
   }

   uint32_t getCallbackFunctionCalls()
   {
      return m_CallbackFunctionCalls;
   }

protected:
   void SetUp() override;
   void TearDown() override;

   // uint8_t mNRC;
   std::shared_ptr<TestMessageBuffer> m_TestObject;
   static uint32_t                    m_CallbackFunctionCalls;
};

//-----------------------------------------------------------------------------

uint32_t dia_UTMessageBuffer::m_CallbackFunctionCalls { 0 };

void dia_UTMessageBuffer::SetUp()
{
   //m_TestObject = std::make_shared<TestMessageBuffer()>
   m_CallbackFunctionCalls = 0;
}

//-----------------------------------------------------------------------------

void dia_UTMessageBuffer::TearDown()
{
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_Constructor_ok )
{
   const std::vector<uint8_t>             l_ByteBuffer { 0x00, 0x11, 0x22, 0x33 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const dia_enProtocol                   l_Protocol { DIA_EN_PROTOCOL_UDS };
   const MessageBuffer::enBufferState     l_State { MessageBuffer::holds_request };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_pFuncResponseSend, l_Protocol, l_State, l_Cookie );

   EXPECT_EQ( DIA_SUCCESS, l_TestObject.setDataU8( 0U, 0xFFU ) );
   EXPECT_EQ( 0xFFU, l_TestObject.getDataU8( 0U ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_setIsInternal_with_valid_msgBuffer )
{
   const std::vector<uint8_t>             l_ByteBuffer { 0x00, 0x11, 0x22, 0x33 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const dia_enProtocol                   l_Protocol { DIA_EN_PROTOCOL_UDS };
   const MessageBuffer::enBufferState     l_State { MessageBuffer::holds_request };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_pFuncResponseSend, l_Protocol, l_State, l_Cookie );

   l_TestObject.setIsInternal( true );
   EXPECT_TRUE( l_TestObject.isInternal() );
   l_TestObject.setIsInternal( false );
   EXPECT_FALSE( l_TestObject.isInternal() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_setValidationSuppressed_with_invalid_msgBuffer )
{
   const std::vector<uint8_t>             byteBuffer { 0x00, 0x11, 0x22, 0x33 };
   const MessageBuffer::tFuncSendResponse funcResponseSend_p { nullptr };
   const dia_enProtocol                   protocol { DIA_EN_PROTOCOL_UDS };
   const MessageBuffer::enBufferState     state { MessageBuffer::holds_request };
   const tCookieType                      cookie { 0 };

   TestMessageBuffer testObject( byteBuffer, funcResponseSend_p, protocol, state, cookie );

   testObject.setValidationSuppressed( true );
   EXPECT_TRUE( testObject.isValidationSuppressed() );
   testObject.setValidationSuppressed( false );
   EXPECT_FALSE( testObject.isValidationSuppressed() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_setValidationSuppressed_with_valid_msgBuffer )
{
   std::shared_ptr<std::vector<uint8_t>> buffer_sp { std::make_shared<std::vector<uint8_t>>() };

   ASSERT_NE( nullptr, buffer_sp );
   buffer_sp->resize( 5U );
   std::shared_ptr<ukernel::ByteBuffer> byteBuffer_sp { std::make_shared<ukernel::ByteBuffer>( buffer_sp ) };

   ASSERT_NE( nullptr, byteBuffer_sp );
   std::shared_ptr<ukernel::Message> message_sp { std::make_shared<ukernel::Message>( byteBuffer_sp ) };

   ASSERT_NE( nullptr, message_sp );
   message_sp->setPropertyUInt64( "TesterAddress", 0xFFFFFFFFFFFF1234U );
   TestMessageBuffer testObject( message_sp );

   testObject.setValidationSuppressed( true );
   EXPECT_TRUE( testObject.isValidationSuppressed() );
   testObject.setValidationSuppressed( false );
   EXPECT_FALSE( testObject.isValidationSuppressed() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_Constructor_2_failed )
{
   const std::vector<uint8_t>             l_ByteBuffer;
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const dia_enProtocol                   l_Protocol { DIA_EN_PROTOCOL_UDS };
   const MessageBuffer::enBufferState     l_State { MessageBuffer::holds_request };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_pFuncResponseSend, l_Protocol, l_State, l_Cookie );

   EXPECT_EQ( DIA_FAILED, l_TestObject.setDataU8( 0U, 0xFFU ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_setState_getState )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   l_TestObject.setState( MessageBuffer::holds_request_internal );
   EXPECT_EQ( MessageBuffer::holds_request_internal, l_TestObject.getState() );
   l_TestObject.setState( MessageBuffer::holds_response );
   EXPECT_EQ( MessageBuffer::holds_response, l_TestObject.getState() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_setProtocol_getProtocol )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   l_TestObject.setProtocol( dia_enProtocol::DIA_EN_PROTOCOL_UDS );
   EXPECT_EQ( dia_enProtocol::DIA_EN_PROTOCOL_UDS, l_TestObject.getProtocol() );
   l_TestObject.setProtocol( dia_enProtocol::DIA_EN_PROTOCOL_COUNT );
   EXPECT_EQ( dia_enProtocol::DIA_EN_PROTOCOL_COUNT, l_TestObject.getProtocol() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_setDataU8 )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   EXPECT_EQ( DIA_SUCCESS, l_TestObject.vSetDataU8( 5U, 0x55 ) );

   EXPECT_EQ( 0x55U, l_TestObject.getDataU8( 5U ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_setDataU8_failed )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   EXPECT_EQ( DIA_FAILED, l_TestObject.vSetDataU8( 20U, 0x55 ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_setDataU16 )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   EXPECT_EQ( DIA_SUCCESS, l_TestObject.vSetDataU16( 0U, 0x55AA ) );

   EXPECT_EQ( 0xAAU, l_TestObject.getDataU8( 0U ) );
   EXPECT_EQ( 0x55U, l_TestObject.getDataU8( 1U ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_setDataU16_failed )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   EXPECT_EQ( DIA_FAILED, l_TestObject.vSetDataU16( 19U, 0x55AA ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_setDataU16BigEndian_getDataU8 )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   EXPECT_EQ( DIA_SUCCESS, l_TestObject.setDataU16BigEndian( 0U, 0x55AA ) );

   EXPECT_EQ( 0x55U, l_TestObject.getDataU8( 0U ) );
   EXPECT_EQ( 0xAAU, l_TestObject.getDataU8( 1U ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_setDataU16BigEndian_failed )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   EXPECT_EQ( DIA_FAILED, l_TestObject.setDataU16BigEndian( 19U, 0x55AA ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_setDataU32 )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   EXPECT_EQ( DIA_SUCCESS, l_TestObject.vSetDataU32( 0U, 0x11223344 ) );

   EXPECT_EQ( 0x44U, l_TestObject.getDataU8( 0U ) );
   EXPECT_EQ( 0x33U, l_TestObject.getDataU8( 1U ) );
   EXPECT_EQ( 0x22U, l_TestObject.getDataU8( 2U ) );
   EXPECT_EQ( 0x11U, l_TestObject.getDataU8( 3U ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_setDataU32_failed )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   EXPECT_EQ( DIA_FAILED, l_TestObject.vSetDataU32( 19U, 0x11223344 ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_setDataU32BigEndian )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   EXPECT_EQ( DIA_SUCCESS, l_TestObject.setDataU32BigEndian( 0U, 0x11223344 ) );

   EXPECT_EQ( 0x11U, l_TestObject.getDataU8( 0U ) );
   EXPECT_EQ( 0x22U, l_TestObject.getDataU8( 1U ) );
   EXPECT_EQ( 0x33U, l_TestObject.getDataU8( 2U ) );
   EXPECT_EQ( 0x44U, l_TestObject.getDataU8( 3U ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_setDataU32BigEndian_failed )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   EXPECT_EQ( DIA_FAILED, l_TestObject.setDataU32BigEndian( 19U, 0x11223344 ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_getDataU16BigEndian )
{
   const uint8_t                          l_ByteBuffer[20] { 0x00U, 0x11U, 0x22U, 0x33U, 0x44U, 0x55U, 0x66U, 0x77U, 0x88U, 0x99U, 0x00U, 0x11U, 0x22U, 0x33U, 0x44U, 0x55U, 0x66U, 0x77U, 0x88U, 0x99U };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   EXPECT_EQ( 0x1122, l_TestObject.getDataU16BigEndian( 1 ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_getDataU32BigEndian )
{
   const uint8_t                          l_ByteBuffer[20] { 0x00U, 0x11U, 0x22U, 0x33U, 0x44U, 0x55U, 0x66U, 0x77U, 0x88U, 0x99U, 0x00U, 0x11U, 0x22U, 0x33U, 0x44U, 0x55U, 0x66U, 0x77U, 0x88U, 0x99U };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   EXPECT_EQ( 0x11223344, l_TestObject.getDataU32BigEndian( 1 ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_setDataArray_1 )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   std::vector<uint8_t> l_Array { 0x11U, 0x22U, 0x33U };

   EXPECT_EQ( DIA_SUCCESS, l_TestObject.setDataArray( 1U, 3U, l_Array.begin() ) );

   EXPECT_EQ( 0x00U, l_TestObject.getDataU8( 0U ) );
   EXPECT_EQ( 0x11U, l_TestObject.getDataU8( 1U ) );
   EXPECT_EQ( 0x22U, l_TestObject.getDataU8( 2U ) );
   EXPECT_EQ( 0x33U, l_TestObject.getDataU8( 3U ) );
   EXPECT_EQ( 0x00U, l_TestObject.getDataU8( 4U ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_setDataArray_failed_1 )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   std::vector<uint8_t> l_Array { 0x11U, 0x22U, 0x33U };

   EXPECT_EQ( DIA_FAILED, l_TestObject.setDataArray( 1U, 25U, l_Array.begin() ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_setDataArray_2 )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   std::vector<uint8_t> l_Array { 0x11U, 0x22U, 0x33U };

   EXPECT_EQ( DIA_SUCCESS, l_TestObject.setDataArray( 3U, l_Array.begin() ) );

   EXPECT_EQ( 0x11U, l_TestObject.getDataU8( 0U ) );
   EXPECT_EQ( 0x22U, l_TestObject.getDataU8( 1U ) );
   EXPECT_EQ( 0x33U, l_TestObject.getDataU8( 2U ) );
   EXPECT_EQ( 0x00U, l_TestObject.getDataU8( 3U ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_setDataArray_failed_2 )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   std::vector<uint8_t> l_Array { 0x11U, 0x22U, 0x33U };

   EXPECT_EQ( DIA_FAILED, l_TestObject.setDataArray( 25U, l_Array.begin() ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_setCookie_getCookie )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   l_TestObject.setCookie( 1234 );
   EXPECT_EQ( 1234, l_TestObject.getCookie() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_getFuncSendResponse )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { dia_UTMessageBuffer::vNullResponse };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   EXPECT_EQ( dia_UTMessageBuffer::vNullResponse, l_TestObject.getFuncSendResponse() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_isRequestInternal )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { nullptr };
   const dia_enProtocol                   l_Protocol { DIA_EN_PROTOCOL_UDS };
   const MessageBuffer::enBufferState     l_State { MessageBuffer::holds_request_internal };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Protocol, l_State, l_Cookie );

   EXPECT_TRUE( l_TestObject.isRequestInternal() );

   l_TestObject.setState( MessageBuffer::holds_response );
   EXPECT_FALSE( l_TestObject.isRequestInternal() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_suppressPositiveResponseNotImpl )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { dia_UTMessageBuffer::vNullResponse };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   // calling the method to generate error message that the method is not implemented in base class
   l_TestObject.suppressPosResponse( true );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_needToSuppressPosResponseNotImpl )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { dia_UTMessageBuffer::vNullResponse };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   // calling the method to generate error message that the method is not implemented in base class
   EXPECT_FALSE( l_TestObject.needToSuppressPosResponse() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_needToSuppressResponseNotImpl )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { dia_UTMessageBuffer::vNullResponse };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   // calling the method to generate error message that the method is not implemented in base class
   EXPECT_FALSE( l_TestObject.needToSuppressResponse() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_setCallbackFunction )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { dia_UTMessageBuffer::vNullResponse };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   l_TestObject.setCallbackFunction( vCallbackFunction );
   l_TestObject.vSendResponse();
   EXPECT_EQ( 1, getCallbackFunctionCalls() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_setDataLengthZero )
{
   const uint8_t                          l_ByteBuffer[20] { 0 };
   const uint32_t                         l_Length { 20 };
   const MessageBuffer::tFuncSendResponse l_pFuncResponseSend { dia_UTMessageBuffer::vNullResponse };
   const tCookieType                      l_Cookie { 0 };

   TestMessageBuffer l_TestObject( l_ByteBuffer, l_Length, l_pFuncResponseSend, l_Cookie );

   // Expect error trace
   l_TestObject.vSetDataLength( 0 );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_getTesterAddress )
{
   std::shared_ptr<std::vector<uint8_t>> buffer_sp { std::make_shared<std::vector<uint8_t>>() };

   ASSERT_NE( nullptr, buffer_sp );
   buffer_sp->resize( 5U );
   std::shared_ptr<ukernel::ByteBuffer> byteBuffer_sp { std::make_shared<ukernel::ByteBuffer>( buffer_sp ) };

   ASSERT_NE( nullptr, byteBuffer_sp );
   std::shared_ptr<ukernel::Message> message_sp { std::make_shared<ukernel::Message>( byteBuffer_sp ) };

   ASSERT_NE( nullptr, message_sp );
   message_sp->setPropertyUInt64( "TesterAddress", 0xFFFFFFFFFFFF1234U );
   TestMessageBuffer testObject( message_sp );

   EXPECT_EQ( 0x1234U, testObject.getTesterAddress() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTMessageBuffer, test_getTesterAddress_badCase )
{
   std::shared_ptr<std::vector<uint8_t>> buffer_sp { std::make_shared<std::vector<uint8_t>>() };

   ASSERT_NE( nullptr, buffer_sp );
   buffer_sp->resize( 5U );
   std::shared_ptr<ukernel::ByteBuffer> byteBuffer_sp { std::make_shared<ukernel::ByteBuffer>( buffer_sp ) };

   ASSERT_NE( nullptr, byteBuffer_sp );
   std::shared_ptr<ukernel::Message> message_sp { std::make_shared<ukernel::Message>( byteBuffer_sp ) };

   ASSERT_NE( nullptr, message_sp );
   TestMessageBuffer testObject( message_sp );

   // expect error trace "Cannot get TesterAddress from Message"
   EXPECT_EQ( 0U, testObject.getTesterAddress() );
}

} // namespace engine

} // namespace dia
