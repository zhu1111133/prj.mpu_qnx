/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2019 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_core.h"
#include "dia_MessageBuffer.h"
#include "dia_utilities.h"
#include <string.h>
#include <sstream>

#include <dia_HashCalculator.h>

namespace dia {

namespace engine {

MessageBuffer::MessageBuffer(
   uint8_t const           f_byteBuffer[],
   uint32_t const          f_length,
   tFuncSendResponse const f_funcSendResponse_p,
   tCookieType const       f_cookie,
   const bool              f_isInternal,
   const bool              f_isValidationSuppressed
   )
   : ukernel::Object(),
     m_bufferSize( 0U ),
     m_state( holds_request ),
     m_protocol( DIA_EN_PROTOCOL_UNKNOWN ),
     m_cookie( f_cookie ),
     m_funcSendResponse_p( f_funcSendResponse_p ),
     m_currentPosition( 0U ),
     m_isInternal( f_isInternal ),
     m_isValidationSuppressed( f_isValidationSuppressed )
{
   DIA_TR_SCOPE();

   // First check that we actually have some data in the buffer to deal with
   if( f_length > 0U )
   {
      // Take a local copy of the message buffer size
      m_bufferSize = f_length;

      DIA_TR_INF( "Allocate m_buffer_p with %u bytes", m_bufferSize );
      m_buffer_p = new uint8_t[m_bufferSize];

      // Check that the pointer to the storage we have been given is not NULL
      if( nullptr != m_buffer_p )
      {
         // Copy th data supplied to the given storage space
         (void) ::memcpy( m_buffer_p, f_byteBuffer, static_cast<size_t>( m_bufferSize ) );
      }
      else  // out of memory !
      {
         DIA_TR_ERR( "MessageBuffer: UNABLE TO ALLOCATE MEMORY FOR THE MESSAGE BUFFER" );
      }
   }
}

void MessageBuffer::setCallbackFunction( tFuncSendResponse pFuncResponse )
{
   m_funcSendResponse_p = pFuncResponse;
}

//-----------------------------------------------------------------------------

MessageBuffer::MessageBuffer(
   uint8_t const           f_byteBuffer[],
   uint32_t const          f_length,
   tFuncSendResponse const f_funcSendResponse_p,
   dia_enProtocol const    f_protocol,
   enBufferState const     f_state,
   tCookieType const       f_cookie,
   const bool              f_isInternal,
   const bool              f_isValidationSuppressed
   )
   : ukernel::Object(),
     m_bufferSize( 0U ),
     m_state( f_state ),
     m_protocol( f_protocol ),
     m_cookie( f_cookie ),
     m_funcSendResponse_p( f_funcSendResponse_p ),
     m_currentPosition( 0U ),
     m_isInternal( f_isInternal ),
     m_isValidationSuppressed( f_isValidationSuppressed )
{
   DIA_TR_SCOPE();

   // First check that we actually have some data in the buffer to deal with
   if( f_length > 0U )
   {
      // Take a local copy of the message buffer size
      m_bufferSize = f_length;

      DIA_TR_INF( "Allocate m_buffer_p with %u bytes", m_bufferSize );

      m_buffer_p = new uint8_t[m_bufferSize];

      // Check that the pointer to the storage we have been given is not NULL
      if( nullptr != m_buffer_p )
      {
         // Copy the data supplied to the given storage space
         (void) ::memcpy( m_buffer_p, f_byteBuffer, static_cast<size_t>( m_bufferSize ) );

         // Set the message buffer state
         m_state = f_state;
      }
      else  // out of memory !
      {
         DIA_TR_ERR( "MessageBuffer: UNABLE TO ALLOCATE MEMORY FOR THE MESSAGE BUFFER" );
      }
   }
}

//-----------------------------------------------------------------------------

MessageBuffer::MessageBuffer(
   std::vector<uint8_t> const& f_byteBuffer,
   tFuncSendResponse const     f_funcSendResponse_p,
   dia_enProtocol const        f_protocol,
   enBufferState const         f_state,
   tCookieType const           f_cookie,
   const bool                  f_isInternal,
   const bool                  f_isValidationSuppressed
   )
   : ukernel::Object(),
     m_bufferSize( 0U ),
     m_state( f_state ),
     m_protocol( f_protocol ),
     m_cookie( f_cookie ),
     m_funcSendResponse_p( f_funcSendResponse_p ),
     m_currentPosition( 0U ),
     m_isInternal( f_isInternal ),
     m_isValidationSuppressed( f_isValidationSuppressed )
{
   DIA_TR_SCOPE();

   // First check that we actually have some data in the buffer to deal with
   if( !f_byteBuffer.empty() )
   {
      // Take a local copy of the message buffer size
      m_bufferSize = static_cast<decltype( m_bufferSize )>( f_byteBuffer.size() );
      // request some storage from OSAL
      DIA_TR_INF( "Allocate m_buffer_p with %u bytes", m_bufferSize );
      m_buffer_p = new uint8_t[m_bufferSize];

      // Check that the pointer to the storage we have been given is not NULL
      if( nullptr != m_buffer_p )
      {
         (void) ::memcpy( m_buffer_p, &f_byteBuffer[0U], static_cast<size_t>( m_bufferSize ) );

         // Set the message buffer state
         m_state = f_state;
      }
      else  // out of memory !
      {
         DIA_TR_ERR( "MessageBuffer: UNABLE TO ALLOCATE MEMORY FOR THE MESSAGE BUFFER" );
      }
   }
}

MessageBuffer::MessageBuffer(
   std::shared_ptr<ukernel::Message> f_message_sp,
   const tFuncSendResponse           f_funcSendResponse_p
   )
   : ukernel::Object(),
     m_bufferSize( 0U ),
     m_state( holds_request ),
     m_protocol( DIA_EN_PROTOCOL_UDS ),
     m_message_sp( f_message_sp ),
     m_funcSendResponse_p( f_funcSendResponse_p ),
     m_currentPosition( 0U ),
     m_isInternal( ( nullptr != m_message_sp ) ? m_message_sp->isInternal() : false ),
     m_isValidationSuppressed( ( nullptr != m_message_sp ) ? m_message_sp->isValidationSuppressed() : false )
{
   DIA_TR_SCOPE();

   if( nullptr != m_message_sp )
   {
      if( ukernel::getHashCodeFromString( std::basic_string<char>( "UDS" ) ) != m_message_sp->getProtocolUID() )
      {
         DIA_TR_ERR( "MessageBuffer: Detected wrong protocol information" );
      }

      m_cookie = m_message_sp->getCookie();
      bool isInternalRequest { false };
      (void) m_message_sp->getPropertyBool( std::basic_string<char>( "internal_request" ), isInternalRequest );

      if( isInternalRequest )
      {
         m_state = holds_request_internal;
      }

      // First check that we actually have some data in the buffer to deal with
      auto pData = m_message_sp->getData();

      if( ( nullptr != pData ) && !pData->empty() )
      {
         // Take a local copy of the message buffer size
         m_bufferSize = static_cast<decltype( m_bufferSize )>( pData->size() );
         // request some storage from OSAL
         m_buffer_p = new uint8_t[m_bufferSize];

         // Check that the pointer to the storage we have been given is not NULL
         if( nullptr != m_buffer_p )
         {
            (void) std::copy( pData->cbegin(), pData->cend(), m_buffer_p );
         }
         else  // out of memory !
         {
            DIA_TR_ERR( "MessageBuffer: unable to allocate memory for message buffer" );
         }
      }
   }
}

//-----------------------------------------------------------------------------

MessageBuffer::~MessageBuffer()
{
   m_cbConfirmationRep.clear();
   delete []m_buffer_p;
   m_buffer_p = nullptr;
   m_cookie   = 0;
}

//-----------------------------------------------------------------------------

bool MessageBuffer::hasDataU8( uint32_t const pos ) const
{
   return pos < m_bufferSize;
}

//-----------------------------------------------------------------------------

tDiaResult MessageBuffer::setDataU8( uint32_t const pos, uint8_t const data )
{
   if( ( nullptr == m_buffer_p ) || ( pos >= m_bufferSize ) )
   {
      return DIA_FAILED;
   }

   m_currentPosition               = pos;
   m_buffer_p[m_currentPosition++] = data;

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult MessageBuffer::setDataU16( uint32_t const pos, uint16_t const data )
{
   if( ( nullptr == m_buffer_p ) || ( pos >= ( m_bufferSize - 1U ) ) )
   {
      return DIA_FAILED;
   }

   m_currentPosition = pos;
   // Copy 16 bits of data to the position required
   (void) ::memcpy( ( m_buffer_p + m_currentPosition ), &data, sizeof( uint16_t ) );
   m_currentPosition = static_cast<uint32_t>( m_currentPosition + sizeof( uint16_t ) );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult MessageBuffer::setDataU32( uint32_t const pos, uint32_t const data )
{
   if( ( nullptr == m_buffer_p ) || ( pos >= ( m_bufferSize - 1U ) ) )
   {
      return DIA_FAILED;
   }

   m_currentPosition = pos;
   // Copy 32 bits of data to the position required
   (void) ::memcpy( ( m_buffer_p + m_currentPosition ), &data, sizeof( uint32_t ) );
   m_currentPosition = static_cast<uint32_t>( m_currentPosition + sizeof( uint32_t ) );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult MessageBuffer::setDataU16BigEndian( uint32_t const pos, uint16_t const data )
{
   if( ( nullptr == m_buffer_p ) || ( pos >= ( m_bufferSize - 1U ) ) )
   {
      return DIA_FAILED;
   }

   // Set 16 bit in Big Endian format
   m_buffer_p[pos]      = static_cast<uint8_t>( ( data >> 8U ) & 0xFFU );
   m_buffer_p[pos + 1U] = static_cast<uint8_t>( data & 0xFFU );

   m_currentPosition = static_cast<uint32_t>( pos + 2U );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult MessageBuffer::setDataU32BigEndian( uint32_t const pos, uint32_t const data )
{
   if( ( nullptr == m_buffer_p ) || ( pos >= ( m_bufferSize - 1U ) ) )
   {
      return DIA_FAILED;
   }

   // Set 16 bit in Big Endian format
   m_buffer_p[pos]      = static_cast<uint8_t>( ( data >> 24U ) & 0xFFU );
   m_buffer_p[pos + 1U] = static_cast<uint8_t>( ( data >> 16U ) & 0xFFU );
   m_buffer_p[pos + 2U] = static_cast<uint8_t>( ( data >> 8U ) & 0xFFU );
   m_buffer_p[pos + 3U] = static_cast<uint8_t>( data & 0xFFU );

   m_currentPosition = static_cast<uint32_t>( pos + 4U );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult MessageBuffer::setDataArray( size_t const position, size_t const size, std::vector<uint8_t>::iterator data )
{
   if( ( nullptr == m_buffer_p ) || ( position + size > m_bufferSize ) )
   {
      return DIA_FAILED;
   }
   m_currentPosition = static_cast<uint32_t>( position );
   this->setDataArray( size, data );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult MessageBuffer::setDataArray( size_t const size, std::vector<uint8_t>::iterator data )
{
   if( ( nullptr == m_buffer_p ) || ( m_currentPosition + size > m_bufferSize ) )
   {
      return DIA_FAILED;
   }
   (void) std::copy( data, data + size, ( m_buffer_p + m_currentPosition ) );
   m_currentPosition = static_cast<uint32_t>( m_currentPosition + size );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

uint8_t MessageBuffer::getDataU8( uint32_t const pos ) const
{
   // range check
   DIA_ASSERT( pos < m_bufferSize );

   return ( nullptr != m_buffer_p ) ? m_buffer_p[pos] : 0U;
}

uint16_t MessageBuffer::getDataU16BigEndian( uint32_t const pos ) const
{
   // range check
   DIA_ASSERT( pos + 1U < m_bufferSize );

   DIA_ASSERT( m_buffer_p );

   return static_cast<uint16_t>(
      ( m_buffer_p[pos] << 8U ) |
      ( m_buffer_p[pos + 1U] ) );
}

uint32_t MessageBuffer::getDataU32BigEndian( uint32_t const pos ) const
{
   // range check
   DIA_ASSERT( pos + 3U < m_bufferSize );

   DIA_ASSERT( m_buffer_p );

   return ( m_buffer_p[pos] << 24U ) |
          ( m_buffer_p[pos + 1U] << 16U ) |
          ( m_buffer_p[pos + 2U] << 8U ) |
          ( m_buffer_p[pos + 3U] );
}

//-----------------------------------------------------------------------------

uint8_t* MessageBuffer::u8GetBuffer() //const
{
   return m_buffer_p;
}

uint8_t const* MessageBuffer::u8GetBuffer() const
{
   return m_buffer_p;
}

//-----------------------------------------------------------------------------

uint32_t MessageBuffer::u32GetDataLength() const
{
   return m_bufferSize;
}

//-----------------------------------------------------------------------------

void MessageBuffer::vSetDataLength( uint32_t const newLength )
{
   if( ( 0U == newLength ) || ( nullptr == m_buffer_p ) )
   {
      //we have to avoid calls like new uint8_t [0], because behavior is not defined by C++ standard.
      DIA_TR_ERR( "##### MessageBuffer::vSetDataLength ##### ERROR newLength is 0 or m_buffer_p points to nullptr." );

      return;
   }

   // Now try to create a new buffer of this size
   uint8_t* pNewBuffer = new uint8_t[newLength];

   // Check that the pointer returned from the OSAL requesd is not Zero
   if( nullptr != pNewBuffer )
   {
      // Calculate the data size to copy
      const uint32_t numberOfBytes = ( newLength < m_bufferSize ) ? newLength : m_bufferSize;

      DIA_TR_INF( "MessageBuffer::vSetDataLength numberOfBytes=%u", numberOfBytes );

      // missing the first byte of the message
      (void) ::memcpy( pNewBuffer, m_buffer_p, static_cast<size_t>( numberOfBytes ) );

      // Delete the old buffer
      delete []m_buffer_p;

      // Set the Msg buffer pointer to the pointer to the new buffer
      m_buffer_p = pNewBuffer;
      (void) pNewBuffer; // intentionally unused

      // Set pNewBuffer to nullptr because the memory reponsibility was taken over by m_buffer_p
      pNewBuffer = nullptr;

      // Set the new buffer size
      m_bufferSize = newLength;
   }
}

//-----------------------------------------------------------------------------

void MessageBuffer::vSendResponse()
{
   DIA_TR_SCOPE();

   if( nullptr != m_funcSendResponse_p )
   {
      std::string sStr = ukernel::utils::bin2str( m_buffer_p, static_cast<size_t>( m_bufferSize ), ' ', ukernel::utils::defaultMaxNumberOfBytesToBeTraced );
      DIA_TR_MIN( "Response bytes: %s", sStr );
      m_funcSendResponse_p( this );
   }
}

std::shared_ptr<std::vector<uint8_t>> MessageBuffer::makeShared() const
{
   std::shared_ptr<std::vector<uint8_t>> pVec { nullptr };

   if( nullptr != m_buffer_p )
   {
      pVec = std::make_shared<std::vector<uint8_t>>( m_buffer_p, m_buffer_p + m_bufferSize * sizeof( uint8_t ) );
   }
   else
   {
      pVec = std::make_shared<std::vector<uint8_t>>();
   }

   return pVec;
}

uint16_t MessageBuffer::getTesterAddress() const
{
   uint16_t returnValue { 0U };

   if( nullptr != m_message_sp )
   {
      uint64_t testerAddress { 0U };

      if( DIA_SUCCESS != m_message_sp->getPropertyUInt64( std::basic_string<char>( "TesterAddress" ), testerAddress ) )
      {
         DIA_TR_WRN( "Cannot get TesterAddress from Message" );
      }
      else
      {
         // testerAddress has only 16 bit
         returnValue = static_cast<uint16_t>( testerAddress & 0xFFFFU );
      }
   }

   return returnValue;
}

} // namespace engine

} // namespace dia
