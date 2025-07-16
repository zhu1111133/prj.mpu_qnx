/*!
 * \file
 *
 * \brief      Byte buffer
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_ByteBuffer.h>
#include <dia_utilities.h>
// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

// ------------------------------------------------------------------------------------------------

ByteBuffer::ByteBuffer()
{
}

// ------------------------------------------------------------------------------------------------

ByteBuffer::ByteBuffer( const ByteBuffer& f_buffer )
{
   if( nullptr != f_buffer.m_data_sp )
   {
      m_data_sp = std::make_shared<std::vector<uint8_t>>( *( f_buffer.m_data_sp ) );
   }
}

// ------------------------------------------------------------------------------------------------

ByteBuffer& ByteBuffer::operator =( const ByteBuffer& f_buffer )
{
   if( this != &f_buffer )
   {
      if( nullptr != f_buffer.m_data_sp )
      {
         m_data_sp = std::make_shared<std::vector<uint8_t>>( *( f_buffer.m_data_sp ) );
      }
      else
      {
         m_data_sp = nullptr;
      }
   }

   return *this;
}

// ------------------------------------------------------------------------------------------------

ByteBuffer::ByteBuffer( uint8_t f_data[], size_t f_size )
{
   m_data_sp = std::make_shared<std::vector<uint8_t>>( f_data, f_data + f_size );
}

// ------------------------------------------------------------------------------------------------

ByteBuffer::ByteBuffer( const std::vector<uint8_t>& f_buffer_v )
{
   m_data_sp = std::make_shared<std::vector<uint8_t>>( f_buffer_v );
}

// ------------------------------------------------------------------------------------------------

ByteBuffer::ByteBuffer( const std::string& f_string, bool f_addNullTerminator )
   : ByteBuffer( ukernel::utils::string2vector( f_string, f_addNullTerminator ) )
{
}

// ------------------------------------------------------------------------------------------------

ByteBuffer::ByteBuffer( std::shared_ptr<std::vector<uint8_t>> f_buffer_sp )
{
   m_data_sp = f_buffer_sp;
}

// ------------------------------------------------------------------------------------------------

ByteBuffer::~ByteBuffer()
{
   m_data_sp = nullptr;
}

// ------------------------------------------------------------------------------------------------

uint8_t ByteBuffer::at( uint32_t const f_pos ) const
{
   uint8_t dataByte { 0U };

   if( ( nullptr != m_data_sp ) && ( f_pos < m_data_sp->size() ) )
   {
      dataByte = m_data_sp->at( f_pos );
   }
   else
   {
      DIA_TR_WRN( "ByteBuffer: NO DATA AVAILABLE. RETURNING 0!!" );
   }

   return dataByte;
}

// ------------------------------------------------------------------------------------------------

tDiaResult ByteBuffer::assignData( std::shared_ptr<std::vector<uint8_t>> f_data_sp )
{
   tDiaResult retCode { DIA_FAILED };

   if( nullptr != f_data_sp )
   {
      m_data_sp = f_data_sp;
      retCode   = DIA_SUCCESS;
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
