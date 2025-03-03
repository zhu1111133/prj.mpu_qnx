/*!
 * \file
 *
 * \brief      manager of the field load data plugins
 *
 * \details    -
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_SHA1_H_INCLUDED
#define DIA_UCORE_SHA1_H_INCLUDED

// project headers
#include <dia_core.h>


namespace dia {

class SHA1
{
public:
   SHA1()
   {
   }

   static tDiaResult generateHash( std::vector<uint8_t> const& data, std::vector<uint8_t>& u8Hash )
   {
      return generateHash( data.data(), static_cast<uint32_t>( data.size() ), u8Hash );
   }

   static tDiaResult generateHash( uint8_t const* data, uint32_t len, std::vector<uint8_t>& u8Hash );

   tDiaResult init();
   tDiaResult update( uint8_t const* p_data,      // data for sha1 update
                      uint32_t       data_len );  // length of data in bytes

   tDiaResult update( std::vector<uint8_t> const& data )
   {
      return update( data.data(), static_cast<uint32_t>( data.size() ) );
   }

   tDiaResult finish( std::vector<uint8_t>& sha1_hash );


protected:
   void process( uint8_t const* byte_64_block );

   uint32_t m_total_bytes_Hi { 0U }; // high word of 64-bit value for bytes count
   uint32_t m_total_bytes_Lo { 0U }; // low word of 64-bit value for bytes count
   uint32_t m_hashWords[5] {};       // 5 × 32-bit hash words
   uint8_t  m_buffer[64] {};         // 64 byte buffer
};

} // namespace dia

#endif // DIA_UCORE_SHA1_H_INCLUDED
