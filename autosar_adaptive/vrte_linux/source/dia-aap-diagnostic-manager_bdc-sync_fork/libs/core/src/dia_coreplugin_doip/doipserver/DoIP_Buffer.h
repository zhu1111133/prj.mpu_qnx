/*!
 * \file
 *
 * \brief      Helper classes for managing uint8_t arrays for
 *             buffering DoIP messages.
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2023 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DOIP_DOIP_BUFFER_H_INCLUDED
#define DIA_PLUGIN_DOIP_DOIP_BUFFER_H_INCLUDED

// project headers
#include "DoIP_ServerUtils.h"

// 3rd library headers
#include <dia_core_types.h>
#include <dia_error.h>
#include <dia_Logger.h>

// C++ standard library headers
#include <cstring>

namespace dia {

namespace doip {

// \todo check if ByteBuffer is useful
class DoIpBuffer
{
public:
   DoIpBuffer()
   {
   }

   virtual ~DoIpBuffer()
   {
      cleanup();
   }

   inline void init( uint32_t const f_size )
   {
      cleanup();
      m_buffer_p   = new uint8_t[f_size];
      m_bufferSize = f_size;
   }

   inline tDiaResult copyIntoBuffer( const uint8_t* f_data_p, uint32_t const f_len, uint32_t const f_startIndex ) const
   {
      if( nullptr == f_data_p )
      {
         DIA_TR_ERR( "f_data_p is nullptr" );

         return DIA_FAILED;
      }

      if( nullptr == m_buffer_p )
      {
         DIA_TR_ERR( "m_buffer_p is nullptr" );

         return DIA_FAILED;
      }

      if( ( f_startIndex + f_len ) <= m_bufferSize )
      {
         (void) memcpy( m_buffer_p + f_startIndex, f_data_p, static_cast<size_t>( f_len ) );

         return DIA_SUCCESS;
      }

      DIA_TR_ERR( "data len (%u) does not fit in buffer size (%u)", f_len, m_bufferSize );

      return DIA_FAILED;
   }

   tDiaResult copyFromBuffer( uint32_t const f_destinationStartIndex, DoIpBuffer const& f_sourceBuffer, size_t const f_lenBytesToCopy )
   {
      tDiaResult retVal { DIA_SUCCESS };

      if( nullptr == m_buffer_p )
      {
         DIA_TR_ERR( "m_buffer_p is nullptr" );

         return DIA_FAILED;
      }

      if( nullptr == f_sourceBuffer.m_buffer_p )
      {
         DIA_TR_ERR( "f_sourceBuffer.m_buffer_p is nullptr" );

         return DIA_FAILED;
      }

      size_t lenBytesToCopy { f_lenBytesToCopy };

      if( ( f_destinationStartIndex + lenBytesToCopy ) > m_bufferSize )
      {
         if( m_bufferSize >= f_destinationStartIndex )
         {
            // if not all bytes can be copied then copy only as many bytes as possible, nevertheless return false
            lenBytesToCopy = m_bufferSize - f_destinationStartIndex;
            DIA_TR_ERR( "source buffer does not fit into destination buffer, reducing number of to be copied bytes from %u to %u",
                        f_lenBytesToCopy, lenBytesToCopy );
            retVal = DIA_FAILED;
         }
         else
         {
            DIA_TR_ERR( "source buffer does not fit into destination buffer, unable to copy." );

            return DIA_FAILED;
         }
      }

      uint8_t* destination_p { m_buffer_p + f_destinationStartIndex };

      (void) memcpy( destination_p, f_sourceBuffer.m_buffer_p, lenBytesToCopy );

      return retVal;
   }

   inline const uint8_t* get() const
   {
      return m_buffer_p;
   }

   // use it with care !!!!
   inline uint8_t* getWritable() const
   {
      return m_buffer_p;
   }

   inline uint8_t get( uint32_t const f_index ) const
   {
      if( ( nullptr != m_buffer_p ) && ( f_index < m_bufferSize ) )
      {
         return m_buffer_p[f_index];
      }
      DIA_TR_FAT( "out of bounds access to buffer" );

      return 0xFFU;
   }

   inline void set( uint32_t const f_index, uint8_t const f_value )
   {
      if( ( nullptr != m_buffer_p ) && ( f_index < m_bufferSize ) )
      {
         m_buffer_p[f_index] = f_value;
      }
      else
      {
         DIA_TR_FAT( "out of bounds access to buffer" );
      }
   }

   uint16_t getU16FromIndex( uint16_t const f_index ) const
   {
      uint16_t returnValue { 0xFFFFU };

      if( ( nullptr != m_buffer_p ) && ( ( f_index + 1U ) < m_bufferSize ) )
      {
         (void) memcpy( &returnValue, ( m_buffer_p + f_index ), 2U );
      }
      else
      {
         DIA_TR_FAT( "out of bounds access to buffer" );
      }

      return returnValue;
   }

   inline uint16_t getU16( uint32_t const f_index ) const
   {
      if( ( nullptr != m_buffer_p ) && ( ( f_index + 1U ) < m_bufferSize ) )
      {
         return DoIP_ServerUtils::getU16( &m_buffer_p[f_index] );
      }
      DIA_TR_FAT( "out of bounds access to buffer" );

      return 0xFFFFU;
   }

   inline void setU16( uint32_t const f_index, uint16_t const f_value )
   {
      if( ( nullptr != m_buffer_p ) && ( ( f_index + 1U ) < m_bufferSize ) )
      {
         DoIP_ServerUtils::setU16( &m_buffer_p[f_index], f_value );
      }
      else
      {
         DIA_TR_FAT( "out of bounds access to buffer" );
      }
   }

   inline uint32_t getU32( uint32_t const f_index ) const
   {
      if( ( nullptr != m_buffer_p ) && ( ( f_index + 3U ) < m_bufferSize ) )
      {
         return DoIP_ServerUtils::getU32( &m_buffer_p[f_index] );
      }
      DIA_TR_FAT( "out of bounds access to buffer" );

      return 0xFFFFFFFFU;
   }

   inline void setU32( uint32_t const f_index, uint32_t const f_value ) const
   {
      if( ( nullptr != m_buffer_p ) && ( ( f_index + 3U ) < m_bufferSize ) )
      {
         return DoIP_ServerUtils::setU32( &m_buffer_p[f_index], f_value );
      }
      DIA_TR_FAT( "out of bounds access to buffer" );
   }

   uint32_t getMaxSize() const
   {
      return m_bufferSize;
   }

private:
   // Hint makes a flat copy of the pointers. Currently not in use.
   DoIpBuffer& operator=( DoIpBuffer const& ) = default;
   DoIpBuffer& operator=( DoIpBuffer&& )      = default;

   inline void cleanup()
   {
      if( nullptr != m_buffer_p )
      {
         delete[]m_buffer_p;
         m_buffer_p = nullptr;
      }
      m_bufferSize = 0U;
   }

protected:

   DoIpBuffer( DoIpBuffer const& ) = default;

   DoIpBuffer( DoIpBuffer&& ) = default;

private:
   uint8_t* m_buffer_p { nullptr };
   uint32_t m_bufferSize { 0U };
};

class TransmitBuffer
   : public DoIpBuffer
{
public:
   void prepareTxMessage( uint8_t const f_payloadData[], size_t const f_payloadLength, uint16_t const f_targetAddress, uint16_t const f_testerAddress );
};

class ReceiveBuffer
   : public DoIpBuffer
{
public:
   inline uint8_t getProtocolVersion() const
   {
      return get( m_idx_protocolVersion );
   }

   inline uint8_t getInverseProtocolVersion() const
   {
      return get( m_idx_protocolVersionInv );
   }

   inline uint16_t getType() const
   {
      return getU16( m_idx_payloadType );
   }

   inline uint32_t getLength() const
   {
      return getU32( m_idx_payloadLength );
   }

   inline void setReceiveBufferUsed( uint32_t const f_value )
   {
      m_recvBufferUsed = f_value;
   }

   inline uint32_t getReceiveBufferUsed() const
   {
      return m_recvBufferUsed;
   }

private:
   const uint32_t m_idx_protocolVersion { 0U };
   const uint32_t m_idx_protocolVersionInv { 1U };
   const uint32_t m_idx_payloadType { 2U };
   const uint32_t m_idx_payloadLength { 4U };

   uint32_t m_recvBufferUsed { 0U };              //!< number of bytes in m_recvBuffer_p
};

class AckBuffer
   : public DoIpBuffer
{
public:
   inline void setResponseCode8( uint8_t const f_value )
   {
      set( m_idx_responseCode8, f_value );
   }

   inline uint8_t getResponseCode8() const
   {
      return get( m_idx_responseCode8 );
   }

   // \todo check why the response code is copied once at position 8 and another time at position 12
   inline void setResponseCode12( uint8_t const f_value )
   {
      set( m_idx_responseCode12, f_value );
   }

   inline uint8_t getResponseCode12() const
   {
      return get( m_idx_responseCode12 );
   }

   inline void setTargetAddress( uint16_t const f_value )
   {
      setU16( m_idx_targetAddress, f_value );
   }

   inline void setSourceAddress( uint16_t const f_value )
   {
      setU16( m_idx_sourceAddress, f_value );
   }

   inline void setPayload( DoIpBuffer const& f_sourceBuffer, size_t const f_lenBytesToCopy )
   {
      copyFromBuffer( m_idx_payload, f_sourceBuffer, f_lenBytesToCopy );
   }

private:
   const uint32_t m_idx_sourceAddress { DOIP_MSG_POS_CONTENT + 2U };
   const uint32_t m_idx_targetAddress { DOIP_MSG_POS_CONTENT };
   const uint32_t m_idx_payload { DOIP_MSG_POS_CONTENT + 5U };
   const uint32_t m_idx_responseCode8 { DOIP_MSG_POS_CONTENT };
   const uint32_t m_idx_responseCode12 { DOIP_MSG_POS_CONTENT + 4U };
};

class PayloadBuffer
   : public DoIpBuffer
{
public:


   inline void setCounter( uint32_t const f_value )
   {
      m_counter = f_value;
   }

   inline uint32_t getCounter() const
   {
      return m_counter;
   }

   inline virtual void setLength( uint32_t const f_value )
   {
      m_length = f_value;
   }

   inline uint32_t getLength() const
   {
      return m_length;
   }

   inline void setType( uint16_t const f_value )
   {
      m_type = f_value;
   }

   inline uint16_t getType() const
   {
      return m_type;
   }

   inline uint16_t getSourceAddress() const
   {
      return getU16( m_idx_sourceAddress );
   }

   inline uint16_t getTargetAddress() const
   {
      return getU16( m_idx_targetAddress );
   }

private:
   const uint32_t m_idx_sourceAddress { 0U };
   const uint32_t m_idx_targetAddress { 2U };

   uint32_t m_counter { 0U };       //!< number of payload bytes in m_buffer_p
   uint32_t m_length { 0U };
   uint16_t m_type { 0U };
};

} // namespace doip

} // namespace dia

#endif // DIA_PLUGIN_DOIP_DOIP_BUFFER_H_INCLUDED
