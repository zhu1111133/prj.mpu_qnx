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
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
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

   ByteBuffer( ByteBuffer&& f_buffer );

   ByteBuffer( uint8_t f_data[], size_t f_length );

   ByteBuffer( const std::vector<uint8_t>& f_buffer_v );

   ByteBuffer( std::shared_ptr<std::vector<uint8_t>> f_buffer_sp );

   ByteBuffer& operator =( const ByteBuffer& f_buffer );

   virtual ~ByteBuffer();

   bool empty() const
   {
      return( m_data_sp ? m_data_sp->empty() : true );
   }

   size_t size() const
   {
      return( m_data_sp ? m_data_sp->size() : 0 );
   }

   std::shared_ptr<const std::vector<uint8_t>> getRawData() const
   {
      return m_data_sp;
   }

   uint8_t at( uint32_t const f_pos ) const;

   tDiaResult assignData( std::shared_ptr<std::vector<uint8_t>> f_data_sp );

protected:
   std::shared_ptr<std::vector<uint8_t>> m_data_sp;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_BYTE_BUFFER_H_INCLUDED
