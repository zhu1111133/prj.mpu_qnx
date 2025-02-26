/*!
 * \file
 *
 * \brief      MOCK for class ara::engine::MessageBufferUDS
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mock
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_core.h>
#include <dia_MessageBuffer.h>
#include <dia_Message.h>

namespace dia {

namespace engine {

//! class constructor
MessageBuffer::MessageBuffer(
   const uint8_t /*f_byteBuffer*/[],
   const uint32_t /*f_length*/,
   const tFuncSendResponse /*f_funcSendResponse_p*/,
   const tCookieType /*f_cookie*/,
   const bool /*f_isInternal*/,
   const bool              /*f_IsValidationSuppressed*/
   )
{
}

//! class constructor
MessageBuffer::MessageBuffer(
   const uint8_t /*f_byteBuffer*/[],
   const uint32_t /*f_length*/,
   const tFuncSendResponse /*f_funcSendResponse_p*/,
   const dia_enProtocol /*f_protocol*/,
   const enBufferState /*f_state*/,
   const tCookieType /*f_cookie*/,
   const bool /*f_isInternal*/,
   const bool              /*f_IsValidationSuppressed*/
   )
{
}

MessageBuffer::MessageBuffer(
   const std::vector<uint8_t>& /*f_byteBuffer*/,
   const tFuncSendResponse /*f_funcSendResponse_p*/,
   const dia_enProtocol /*f_protocol*/,
   const enBufferState /*f_state*/,
   const tCookieType /*f_cookie*/,
   const bool /*f_isInternal*/,
   const bool                  /*f_IsValidationSuppressed*/
   )
{
}

//! class constructor
MessageBuffer::MessageBuffer(
   std::shared_ptr<ukernel::Message> /*f_msg_p*/,
   const tFuncSendResponse           /*f_funcSendResponse_p*/
   )
{
}

MessageBuffer::~MessageBuffer() noexcept
{
}

uint32_t MessageBuffer::u32GetDataLength() const
{
   return m_bufferSize;
}

void MessageBuffer::vSetDataLength( uint32_t const /*f_NewLength*/ )
{
}

bool MessageBuffer::hasDataU8( uint32_t const pos ) const
{
   return pos < m_bufferSize;
}

uint8_t* MessageBuffer::u8GetBuffer()
{
   return m_buffer_p;
}

uint8_t const* MessageBuffer::u8GetBuffer() const
{
   return m_buffer_p;
}

tDiaResult MessageBuffer::setDataU8( uint32_t const /*f_Pos*/, uint8_t /*f_Data*/ )
{
   return DIA_SUCCESS;
}

tDiaResult MessageBuffer::setDataU16( uint32_t const /*f_Pos*/, uint16_t const /*f_Data*/ )
{
   return DIA_SUCCESS;
}

tDiaResult MessageBuffer::setDataU32( uint32_t const /*f_Pos*/, uint32_t const /*f_Data*/ )
{
   return DIA_SUCCESS;
}

uint8_t MessageBuffer::getDataU8( unsigned int ) const
{
   return 0U;
}

tDiaResult MessageBuffer::setDataU16BigEndian( uint32_t const /*f_Pos*/, uint16_t const /*f_Data*/ )
{
   return DIA_SUCCESS;
}

tDiaResult MessageBuffer::setDataU32BigEndian( uint32_t const /*f_Pos*/, uint32_t const /*f_Data*/ )
{
   return DIA_SUCCESS;
}

tDiaResult MessageBuffer::setDataArray( size_t const /*f_Pos*/, size_t const /*f_Size*/, std::vector<uint8_t>::iterator /*f_Data*/ )
{
   return DIA_SUCCESS;
}

tDiaResult MessageBuffer::setDataArray( size_t const /*f_Size*/, std::vector<uint8_t>::iterator /*f_Data*/ )
{
   return DIA_SUCCESS;
}

uint16_t MessageBuffer::getDataU16BigEndian( uint32_t const /*f_Pos*/ ) const
{
   return 1U;
}

uint32_t MessageBuffer::getDataU32BigEndian( uint32_t const /*f_Pos*/ ) const
{
   return 1U;
}

void MessageBuffer::vSendResponse()
{
}

void MessageBuffer::setCallbackFunction( tFuncSendResponse /*f_pFuncResponse*/ )
{
}

} // namespace engine

} // namespace dia
