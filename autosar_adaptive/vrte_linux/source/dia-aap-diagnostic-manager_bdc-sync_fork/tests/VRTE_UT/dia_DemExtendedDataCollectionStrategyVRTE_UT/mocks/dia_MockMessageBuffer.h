/*!
 * \file       dia_Message.h
 *
 * \brief      General purpose message class with the ability to store meta
 *             information for a shared byte buffer resource
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_ENGINE_DIA_MESSAGE_BUFFER_H_INCLUDED
#define DIA_ENGINE_DIA_MESSAGE_BUFFER_H_INCLUDED


#include "gmock/gmock.h"
#include <dia_MessageBuffer.h>

using namespace dia::engine;
using namespace dia;

class MockMessageBuffer : public MessageBuffer
{
public:
   MockMessageBuffer(
      const uint8_t           byteBuffer[],
      const uint32_t          length,
      const tFuncSendResponse pFuncResponseSend = 0,
      const tCookieType       cookie            = tCookieType (nullptr),
      const bool              f_IsInternal      = false,
      const bool              f_IsValidationSuppressed = false 
      )
   : MessageBuffer( byteBuffer, length, pFuncResponseSend, cookie, f_IsInternal, f_IsValidationSuppressed)
   {
      (void)byteBuffer;
      (void)length;
      (void)pFuncResponseSend;
      (void)cookie;
      (void)f_IsInternal;
      (void)f_IsValidationSuppressed;
   }
   ~MockMessageBuffer(){}
   MOCK_METHOD1( setState, void( const MessageBuffer::enBufferState ) );
   MOCK_METHOD0( getState, MessageBuffer::enBufferState( ) );
   MOCK_METHOD1( setProtocol, void( dia_enProtocol const ) );
   MOCK_METHOD0( getProtocol, dia_enProtocol( ) );
   MOCK_METHOD1( vSetNegResp, void( uint8_t const ) );
   MOCK_METHOD0( vSetPosResp, void( ) );
   MOCK_CONST_METHOD0( u8GetServiceId, uint8_t( ) );
   MOCK_CONST_METHOD0( u8GetSubServiceId, uint8_t( ) );
   MOCK_CONST_METHOD0( u16GetDID, uint16_t( ) );
   MOCK_CONST_METHOD0( u16GetRoutineIdentifier, uint16_t( ) );
   MOCK_METHOD1( vSetDataLength, void( uint32_t const ) );
   MOCK_CONST_METHOD0( u32GetDataLength, uint32_t( ) );
   MOCK_METHOD0( u8GetBuffer, uint8_t*( ) );
   MOCK_CONST_METHOD0( u8GetBuffer, uint8_t const*( ) );
   MOCK_CONST_METHOD1( hasDataU8, bool( uint32_t const ) );
   MOCK_METHOD2( setDataU8, tDiaResult( uint32_t const, uint8_t ) );
   MOCK_METHOD2( setDataU16, tDiaResult( uint32_t const, uint16_t const ) );
   MOCK_METHOD2( setDataU32, tDiaResult( uint32_t const, uint32_t const ) );
   MOCK_METHOD2( setDataU16BigEndian, tDiaResult( uint32_t const, uint16_t const ) );
   MOCK_METHOD2( setDataU32BigEndian, tDiaResult( uint32_t const, uint32_t const ) );
   MOCK_METHOD3( setDataArray, tDiaResult( size_t const, size_t const, std::vector<uint8_t>::iterator ) );
   MOCK_METHOD2( setDataArray, tDiaResult( size_t const, std::vector<uint8_t>::iterator ) );
   MOCK_CONST_METHOD1( getDataU8, uint8_t( uint32_t const ) );
   MOCK_CONST_METHOD1( getDataU16BigEndian, uint16_t( uint32_t const ) );
   MOCK_CONST_METHOD1( getDataU32BigEndian, uint32_t( uint32_t const ) );
   MOCK_METHOD2( vSetDataU8, tDiaResult( uint32_t const, uint8_t const ) );
   MOCK_METHOD2( vSetDataU16, tDiaResult( uint32_t const, uint16_t const ) );
   MOCK_METHOD2( vSetDataU32, tDiaResult( uint32_t const, uint32_t const ) );
   MOCK_CONST_METHOD2( u8GetData, uint8_t( uint32_t const, uint8_t const ) );
   MOCK_METHOD1( setCookie, void( tCookieType const ) );
   MOCK_CONST_METHOD0( getCookie, tCookieType( ) );
   MOCK_CONST_METHOD0( getFuncSendResponse, MessageBuffer::tFuncSendResponse( ) );
   MOCK_CONST_METHOD0( isRequestInternal, bool( ) );
   MOCK_METHOD0( vSendResponse, void( ) );
   MOCK_METHOD1( setCallbackFunction, void( MessageBuffer::tFuncSendResponse ) );
   MOCK_CONST_METHOD0( bIsInternalRequest, bool( ) );
   MOCK_METHOD1( suppressPosResponse, void( bool ) );
   MOCK_CONST_METHOD0( needToSuppressPosResponse, bool( ) );
   MOCK_CONST_METHOD0( needToSuppressResponse, bool( ) );
   MOCK_CONST_METHOD0( getMessage, const std::shared_ptr<ukernel::Message>( ) );
   MOCK_CONST_METHOD0( makeShared, std::shared_ptr<std::vector<uint8_t>>( ) );
   MOCK_CONST_METHOD0( isInternal, bool( ) );
   MOCK_CONST_METHOD0( isValidationSuppressed, bool( ) );
};

MockMessageBuffer* mockMessageBufferPtr { nullptr };

namespace dia 
{
namespace engine 
{

MessageBuffer::MessageBuffer(
      const uint8_t           byteBuffer[],
      const uint32_t          length,
      const tFuncSendResponse pFuncResponseSend,
      const tCookieType       cookie,
      const bool              f_IsInternal,
      const bool              f_IsValidationSuppressed 
      )
{
   (void)byteBuffer;
   (void)length;
   (void)pFuncResponseSend;
   (void)cookie;
   (void)f_IsInternal;
   (void)f_IsValidationSuppressed;
}

MessageBuffer::MessageBuffer(
      const uint8_t           byteBuffer[],
      const uint32_t          length,
      const tFuncSendResponse pFuncResponseSend,
      const dia_enProtocol    protocol,
      const enBufferState     state,
      const tCookieType       cookie,
      const bool              f_IsInternal,
      const bool              f_IsValidationSuppressed
      )
{
   (void)byteBuffer;
   (void)length;
   (void)pFuncResponseSend;
   (void)protocol;
   (void)state;
   (void)cookie;
   (void)f_IsInternal;
   (void)f_IsValidationSuppressed;
}

MessageBuffer::MessageBuffer(
      const std::vector<uint8_t>& byteBuffer,
      const tFuncSendResponse     funcResponseSend,
      const dia_enProtocol        protocol,
      const enBufferState         state,
      const tCookieType           cookie,
      const bool                  f_IsInternal,
      const bool                  f_IsValidationSuppressed
      )
{
   (void)byteBuffer;
   (void)funcResponseSend;
   (void)protocol;
   (void)state;
   (void)cookie;
   (void)f_IsInternal;
   (void)f_IsValidationSuppressed;
}

MessageBuffer::MessageBuffer(
      std::shared_ptr<ukernel::Message> f_pMsg,
      const tFuncSendResponse           pFuncResponseSend
      )
{
   (void)f_pMsg;
   (void)pFuncResponseSend;
}

MessageBuffer::~MessageBuffer(){}

void MessageBuffer::vSetDataLength( uint32_t const newLength )
{
   if (!mockMessageBufferPtr)
   {
      std::cerr << "Initialize mockMessageBufferPtr!" << std::endl;
      return;
   }
   mockMessageBufferPtr->vSetDataLength( newLength );
}

uint32_t MessageBuffer::u32GetDataLength() const
{
   if (!mockMessageBufferPtr)
   {
      std::cerr << "Initialize mockMessageBufferPtr!" << std::endl;
      return 0U;
   }
   return mockMessageBufferPtr->u32GetDataLength();
}

uint8_t* MessageBuffer::u8GetBuffer()
{
   if (!mockMessageBufferPtr)
   {
      std::cerr << "Initialize mockMessageBufferPtr!" << std::endl;
      return nullptr;
   }
   return mockMessageBufferPtr->u8GetBuffer();
}

uint8_t const* MessageBuffer::u8GetBuffer() const
{
   if (!mockMessageBufferPtr)
   {
      std::cerr << "Initialize mockMessageBufferPtr!" << std::endl;
      return 0U;
   }
   return mockMessageBufferPtr->u8GetBuffer();
}

bool MessageBuffer::hasDataU8( uint32_t const pos ) const
{
   if (!mockMessageBufferPtr)
   {
      std::cerr << "Initialize mockMessageBufferPtr!" << std::endl;
      return false;
   }
   return mockMessageBufferPtr->hasDataU8( pos );
}

tDiaResult MessageBuffer::setDataU8( uint32_t const pos, uint8_t u8Data )
{
   if (!mockMessageBufferPtr)
   {
      std::cerr << "Initialize mockMessageBufferPtr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockMessageBufferPtr->setDataU8( pos, u8Data );
}

tDiaResult MessageBuffer::setDataU16( uint32_t const pos, uint16_t const u16Data )
{
   if (!mockMessageBufferPtr)
   {
      std::cerr << "Initialize mockMessageBufferPtr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockMessageBufferPtr->setDataU16( pos, u16Data );
}

tDiaResult MessageBuffer::setDataU32( uint32_t const pos, uint32_t const u32Data )
{
   if (!mockMessageBufferPtr)
   {
      std::cerr << "Initialize mockMessageBufferPtr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockMessageBufferPtr->setDataU32( pos, u32Data );
}

tDiaResult MessageBuffer::setDataU16BigEndian( uint32_t const pos, uint16_t const u16Data )
{
   if (!mockMessageBufferPtr)
   {
      std::cerr << "Initialize mockMessageBufferPtr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockMessageBufferPtr->setDataU16BigEndian( pos, u16Data );
}

tDiaResult MessageBuffer::setDataU32BigEndian( uint32_t const pos, uint32_t const u32Data )
{
   if (!mockMessageBufferPtr)
   {
      std::cerr << "Initialize mockMessageBufferPtr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockMessageBufferPtr->setDataU32BigEndian( pos, u32Data );
}

tDiaResult MessageBuffer::setDataArray( size_t const position, size_t const size, std::vector<uint8_t>::iterator data )
{
   if (!mockMessageBufferPtr)
   {
      std::cerr << "Initialize mockMessageBufferPtr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockMessageBufferPtr->setDataArray( position, size, data );
}

tDiaResult MessageBuffer::setDataArray( size_t const size, std::vector<uint8_t>::iterator data )
{
   if (!mockMessageBufferPtr)
   {
      std::cerr << "Initialize mockMessageBufferPtr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockMessageBufferPtr->setDataArray( size, data );
}

uint8_t MessageBuffer::getDataU8( uint32_t const pos ) const
{
   if (!mockMessageBufferPtr)
   {
      std::cerr << "Initialize mockMessageBufferPtr!" << std::endl;
      return 0U;
   }
   return mockMessageBufferPtr->getDataU8( pos );
}

uint16_t MessageBuffer::getDataU16BigEndian( uint32_t const pos ) const
{
   if (!mockMessageBufferPtr)
   {
      std::cerr << "Initialize mockMessageBufferPtr!" << std::endl;
      return 0U;
   }
   return mockMessageBufferPtr->getDataU16BigEndian( pos );
}

uint32_t MessageBuffer::getDataU32BigEndian( uint32_t const pos ) const
{
   if (!mockMessageBufferPtr)
   {
      std::cerr << "Initialize mockMessageBufferPtr!" << std::endl;
      return 0U;
   }
   return mockMessageBufferPtr->getDataU32BigEndian( pos );
}

void MessageBuffer::vSendResponse()
{
   if (!mockMessageBufferPtr)
   {
      std::cerr << "Initialize mockMessageBufferPtr!" << std::endl;
      return;
   }
   mockMessageBufferPtr->vSendResponse();
}

void MessageBuffer::setCallbackFunction( tFuncSendResponse pFuncResponse )
{
   if (!mockMessageBufferPtr)
   {
      std::cerr << "Initialize mockMessageBufferPtr!" << std::endl;
      return;
   }
   mockMessageBufferPtr->setCallbackFunction( pFuncResponse );
}


std::shared_ptr<std::vector<uint8_t>> MessageBuffer::makeShared() const
{
   if (!mockMessageBufferPtr)
   {
      std::cerr << "Initialize mockMessageBufferPtr!" << std::endl;
      return nullptr;
   }
   return mockMessageBufferPtr->makeShared();
}


} // namespace engine

} // namespace dia

#endif /* DIA_ENGINE_DIA_MESSAGE_BUFFER_H_INCLUDED */
