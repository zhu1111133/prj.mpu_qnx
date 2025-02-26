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
 * \copyright (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_BYTE_BUFFER_H_INCLUDED
#define DIA_UCORE_BYTE_BUFFER_H_INCLUDED
// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers
#include <vector>


namespace dia {

namespace ukernel {

class ByteBuffer
{
public:
   ByteBuffer();

   ByteBuffer( const ByteBuffer& f_buffer );

   ByteBuffer( ByteBuffer&& f_buffer )
      : m_data_sp( f_buffer.m_data_sp )
   {
      f_buffer.m_data_sp.reset();
   }

   /// @param f_data stores raw binary data
   /// @param f_length determines the length of the f_data array
   ByteBuffer( uint8_t f_data[], size_t f_length );

   /// @param f_buffer_v is a byte buffer which shall be used to be copied to the internal byte buffer member.
   ByteBuffer( const std::vector<uint8_t>& f_buffer_v );

   /// @param f_string provides the data for the ByteBuffer and contents of the string will be converted into byte array.
   /// @param f_addNullTerminator determines if the null terminator is added to the byte data. Default is false.
   ByteBuffer( const std::string& f_string, bool f_addNullTerminator = false );

   /// @param f_buffer_sp is a shared pointer to a vector of bytes
   ByteBuffer( std::shared_ptr<std::vector<uint8_t>> f_buffer_sp );

   ByteBuffer& operator =( const ByteBuffer& f_buffer );

   virtual ~ByteBuffer();

   /// @brief This function checks if ByteBuffer is empty
   bool empty() const
   {
      return( m_data_sp ? m_data_sp->empty() : true );
   }

   /// @brief This function returns the size of the ByteBuffer. If the shared pointer is null, 0 is returned.
   size_t size() const
   {
      return( m_data_sp ? m_data_sp->size() : 0 );
   }

   /// @brief This function returns shared_ptr to raw data
   std::shared_ptr<const std::vector<uint8_t>> getRawData() const
   {
      return m_data_sp;
   }

   /// @brief This function returns the byte at the specified position if the position is not out of bounds else it returns 0
   uint8_t at( uint32_t const f_pos ) const;

   /// @brief This function assigns new data to ByteBuffer
   tDiaResult assignData( std::shared_ptr<std::vector<uint8_t>> f_data_sp );

protected:
   /// m_data_sp is a shared pointer and provides safe access to the byte buffer
   std::shared_ptr<std::vector<uint8_t>> m_data_sp;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_BYTE_BUFFER_H_INCLUDED
