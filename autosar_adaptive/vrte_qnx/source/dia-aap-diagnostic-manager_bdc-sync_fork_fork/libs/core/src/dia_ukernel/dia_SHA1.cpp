/*!
 * \file
 *
 * \brief      sha1 implementation
 *
 * \details    -
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_SHA1.h"

// 3rd library headers

// C++ standard library headers


#define M_U32_TO_BUF( s, d, i )   {                             \
      ( d )[( i )]      = static_cast<uint8_t>( ( s ) >> 24U ); \
      ( d )[( i ) + 1U] = static_cast<uint8_t>( ( s ) >> 16U ); \
      ( d )[( i ) + 2U] = static_cast<uint8_t>( ( s ) >> 8U );  \
      ( d )[( i ) + 3U] = static_cast<uint8_t>( ( s ) );        \
}

#define M_BUF_TO_U32( d, s, i )   {                                     \
      ( d ) = ( static_cast<uint8_t const*>( s )[( i )] << 24U ) |      \
              ( static_cast<uint8_t const*>( s )[( i ) + 1U] << 16U ) | \
              ( static_cast<uint8_t const*>( s )[( i ) + 2U] << 8U ) |  \
              ( static_cast<uint8_t const*>( s )[( i ) + 3U] );         \
}

#define M_ROTL( x, n )            ( ( ( x ) << ( n ) ) | ( ( ( x ) & 0xFFFFFFFFU ) >> ( 32U - ( n ) ) ) )

namespace dia {

// FIPS-180-1 padding sequence
static uint8_t sha1_padding[64] = {
   static_cast<uint8_t>( 0x80U ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ),
   static_cast<uint8_t>( 0 ),     static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ),
   static_cast<uint8_t>( 0 ),     static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ),
   static_cast<uint8_t>( 0 ),     static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ),
   static_cast<uint8_t>( 0 ),     static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ),
   static_cast<uint8_t>( 0 ),     static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ),
   static_cast<uint8_t>( 0 ),     static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ),
   static_cast<uint8_t>( 0 ),     static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 ), static_cast<uint8_t>( 0 )
};

//-----------------------------------------------------------------------------
// SHA1_Init()
//-----------------------------------------------------------------------------

tDiaResult SHA1::init()
{
   // byte length = 0
   m_total_bytes_Lo = 0U;
   m_total_bytes_Hi = 0U;

   // FIPS 180-1 init values
   m_hashWords[0] = 0x67452301U;
   m_hashWords[1] = 0xEFCDAB89U;
   m_hashWords[2] = 0x98BADCFEU;
   m_hashWords[3] = 0x10325476U;
   m_hashWords[4] = 0xC3D2E1F0U;

   // successful
   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------
// SHA1_Update()
//-----------------------------------------------------------------------------

tDiaResult SHA1::update(
   uint8_t const* p_data,                            // data for sha1 update
   uint32_t       data_len                           // length of data in bytes
   )
{
   uint32_t left_bytes { 0U };
   uint32_t fill_bytes { 0U };

   if( 0U == data_len )
   {
      return DIA_FAILED;
   }

   // chunk_length = n * 64 byte + left_bytes
   left_bytes = m_total_bytes_Lo & 0x3FU;

   // fill_bytes bytes remain to 64 byte block
   fill_bytes = 64U - left_bytes;

   // total = total + chunk_length
   m_total_bytes_Lo += data_len;

   // mask 32 bit
   m_total_bytes_Lo &= 0xFFFFFFFFU;

   if( m_total_bytes_Lo < data_len )
   {
      m_total_bytes_Hi++;
   }

   // if we have something in the m_buffer (left_bytes > 0) and
   // the chunk has enougth data to fill_bytes a 64 byte block (chunk_length >= fill_bytes)
   if( ( left_bytes > 0U ) && ( data_len >= fill_bytes ) )
   {
      // fill_bytes m_buffer with data from new chunk
      for( uint32_t i = 0U; i < fill_bytes; i++ )
      {
         m_buffer[left_bytes + i] = p_data[i];
      }

      // process 64 byte m_buffer block
      process( m_buffer );

      data_len  -= fill_bytes;
      p_data    += fill_bytes;
      left_bytes = 0U;
   }

   // process all remaining 64 byte chunks
   while( data_len >= 64U )
   {
      process( p_data );
      data_len -= 64U;
      p_data   += 64U;
   }

   // if final chunk_length between 1..63 byte
   if( data_len > 0U )
   {
      // append remainder to 64 byte into m_buffer resp. fill_bytes the empty m_buffer
      for( uint32_t i = 0U; i < data_len; i++ )
      {
         m_buffer[left_bytes + i] = p_data[i];
      }
   }

   // successfull
   return DIA_SUCCESS;
} // SHA1_Update()

//-----------------------------------------------------------------------------
// SHA1_Finish()
//-----------------------------------------------------------------------------

tDiaResult SHA1::finish(
   std::vector<uint8_t>& sha1_hash                        // Buffer to carry hash value
   )
{
   uint8_t msglen[8] { 0U };

   // build msglen array[8 × 8-bit] from total[2 × 32-bit] = n × 64 byte
   uint32_t const high { ( m_total_bytes_Lo >> 29U ) | ( m_total_bytes_Hi << 3U ) };
   uint32_t const low { m_total_bytes_Lo << 3U };

   M_U32_TO_BUF( high, msglen, 0U );
   M_U32_TO_BUF( low, msglen, 4U );

   // total = n × 64 bytes + last
   uint32_t const last { m_total_bytes_Lo& 0x3FU };

   // number of padding zeros
   uint32_t const padn { ( last < 56U ) ? ( 56U - last ) : ( 120U - last ) };

   // update SHA-1 context with remaining m_buffer and padding to 64 bytes with bit sequence (1,0,...,0)
   // With the input values it is not possible that update returns an error. Therefore this case cannot be covered by a unit test.
   // As a result the return value will be ignored here.
   (void) update( sha1_padding, padn );

   // update SHA-1 context with total length
   auto ret = update( msglen, 8U );

   // assign final hash words
   sha1_hash.clear();

   for( uint32_t const hashWord : m_hashWords )
   {
      auto byte1 = static_cast<uint8_t>( ( hashWord >> 24U ) & 0xffU );
      sha1_hash.push_back( byte1 );
      auto byte2 = static_cast<uint8_t>( ( hashWord >> 16U ) & 0xffU );
      sha1_hash.push_back( byte2 );
      auto byte3 = static_cast<uint8_t>( ( hashWord >> 8U ) & 0xffU );
      sha1_hash.push_back( byte3 );
      auto byte4 = static_cast<uint8_t>( hashWord & 0xffU );
      sha1_hash.push_back( byte4 );
      DIA_TR_INF( "SHA1: Hash value=0x%02x%02x%02x%02x", byte1, byte2, byte3, byte4 );
   }

   // successful
   return ret;
}

//-----------------------------------------------------------------------------
// SHA1_process()
//-----------------------------------------------------------------------------

void SHA1::process( uint8_t const* byte_64_block )
{
   uint32_t temp { 0U };
   uint32_t W[16] = { 0U };

   uint32_t A { 0U };
   uint32_t B { 0U };
   uint32_t C { 0U };
   uint32_t D { 0U };
   uint32_t E { 0U };

   // concatenate 64 bytes to 16 × 32-bit words
   M_BUF_TO_U32( W[0U], byte_64_block, 0U );
   M_BUF_TO_U32( W[1U], byte_64_block, 4U );
   M_BUF_TO_U32( W[2U], byte_64_block, 8U );
   M_BUF_TO_U32( W[3U], byte_64_block, 12U );
   M_BUF_TO_U32( W[4U], byte_64_block, 16U );
   M_BUF_TO_U32( W[5U], byte_64_block, 20U );
   M_BUF_TO_U32( W[6U], byte_64_block, 24U );
   M_BUF_TO_U32( W[7U], byte_64_block, 28U );
   M_BUF_TO_U32( W[8U], byte_64_block, 32U );
   M_BUF_TO_U32( W[9U], byte_64_block, 36U );
   M_BUF_TO_U32( W[10U], byte_64_block, 40U );
   M_BUF_TO_U32( W[11U], byte_64_block, 44U );
   M_BUF_TO_U32( W[12U], byte_64_block, 48U );
   M_BUF_TO_U32( W[13U], byte_64_block, 52U );
   M_BUF_TO_U32( W[14U], byte_64_block, 56U );
   M_BUF_TO_U32( W[15U], byte_64_block, 60U );

   // extends 16 × 32-bit words to 80 × 32-bit words
#define EXTENDED_W( t )          (                           \
      temp = W[( t - 3U ) & 0x0FU] ^ W[( t - 8U ) & 0x0FU] ^ \
             W[( t - 14U ) & 0x0FU] ^ W[t & 0x0FU],          \
      ( W[t & 0x0FU] = M_ROTL( temp, 1 ) )                   \
      )

   // main formula
#define P( a, b, c, d, e, Wi )   {                  \
      e += M_ROTL( a, 5U ) + F( b, c, d ) + K + Wi; \
      b  = M_ROTL( b, 30U );                        \
}

   // init A..E
   A = m_hashWords[0];
   B = m_hashWords[1];
   C = m_hashWords[2];
   D = m_hashWords[3];
   E = m_hashWords[4];

   // round I (0..19)
#define F( x, y, z )   ( z ^ ( x & ( y ^ z ) ) )
#define K   0x5A827999

   P( A, B, C, D, E, W[0U] );
   P( E, A, B, C, D, W[1U] );
   P( D, E, A, B, C, W[2U] );
   P( C, D, E, A, B, W[3U] );
   P( B, C, D, E, A, W[4U] );
   P( A, B, C, D, E, W[5U] );
   P( E, A, B, C, D, W[6U] );
   P( D, E, A, B, C, W[7U] );
   P( C, D, E, A, B, W[8U] );
   P( B, C, D, E, A, W[9U] );
   P( A, B, C, D, E, W[10U] );
   P( E, A, B, C, D, W[11U] );
   P( D, E, A, B, C, W[12U] );
   P( C, D, E, A, B, W[13U] );
   P( B, C, D, E, A, W[14U] );
   P( A, B, C, D, E, W[15U] );
   P( E, A, B, C, D, EXTENDED_W( 16U ) );
   P( D, E, A, B, C, EXTENDED_W( 17U ) );
   P( C, D, E, A, B, EXTENDED_W( 18U ) );
   P( B, C, D, E, A, EXTENDED_W( 19U ) );

#undef K
#undef F

   // round II (20..39)
#define F( x, y, z )   ( x ^ y ^ z )
#define K   0x6ED9EBA1

   P( A, B, C, D, E, EXTENDED_W( 20U ) );
   P( E, A, B, C, D, EXTENDED_W( 21U ) );
   P( D, E, A, B, C, EXTENDED_W( 22U ) );
   P( C, D, E, A, B, EXTENDED_W( 23U ) );
   P( B, C, D, E, A, EXTENDED_W( 24U ) );
   P( A, B, C, D, E, EXTENDED_W( 25U ) );
   P( E, A, B, C, D, EXTENDED_W( 26U ) );
   P( D, E, A, B, C, EXTENDED_W( 27U ) );
   P( C, D, E, A, B, EXTENDED_W( 28U ) );
   P( B, C, D, E, A, EXTENDED_W( 29U ) );
   P( A, B, C, D, E, EXTENDED_W( 30U ) );
   P( E, A, B, C, D, EXTENDED_W( 31U ) );
   P( D, E, A, B, C, EXTENDED_W( 32U ) );
   P( C, D, E, A, B, EXTENDED_W( 33U ) );
   P( B, C, D, E, A, EXTENDED_W( 34U ) );
   P( A, B, C, D, E, EXTENDED_W( 35U ) );
   P( E, A, B, C, D, EXTENDED_W( 36U ) );
   P( D, E, A, B, C, EXTENDED_W( 37U ) );
   P( C, D, E, A, B, EXTENDED_W( 38U ) );
   P( B, C, D, E, A, EXTENDED_W( 39U ) );

#undef K
#undef F

   // round III (40..59)
#define F( x, y, z )   ( ( x & y ) | ( z & ( x | y ) ) )
#define K   0x8F1BBCDC

   P( A, B, C, D, E, EXTENDED_W( 40U ) );
   P( E, A, B, C, D, EXTENDED_W( 41U ) );
   P( D, E, A, B, C, EXTENDED_W( 42U ) );
   P( C, D, E, A, B, EXTENDED_W( 43U ) );
   P( B, C, D, E, A, EXTENDED_W( 44U ) );
   P( A, B, C, D, E, EXTENDED_W( 45U ) );
   P( E, A, B, C, D, EXTENDED_W( 46U ) );
   P( D, E, A, B, C, EXTENDED_W( 47U ) );
   P( C, D, E, A, B, EXTENDED_W( 48U ) );
   P( B, C, D, E, A, EXTENDED_W( 49U ) );
   P( A, B, C, D, E, EXTENDED_W( 50U ) );
   P( E, A, B, C, D, EXTENDED_W( 51U ) );
   P( D, E, A, B, C, EXTENDED_W( 52U ) );
   P( C, D, E, A, B, EXTENDED_W( 53U ) );
   P( B, C, D, E, A, EXTENDED_W( 54U ) );
   P( A, B, C, D, E, EXTENDED_W( 55U ) );
   P( E, A, B, C, D, EXTENDED_W( 56U ) );
   P( D, E, A, B, C, EXTENDED_W( 57U ) );
   P( C, D, E, A, B, EXTENDED_W( 58U ) );
   P( B, C, D, E, A, EXTENDED_W( 59U ) );

#undef K
#undef F

   // round IV (60..79)
#define F( x, y, z )   ( x ^ y ^ z )
#define K   0xCA62C1D6

   P( A, B, C, D, E, EXTENDED_W( 60U ) );
   P( E, A, B, C, D, EXTENDED_W( 61U ) );
   P( D, E, A, B, C, EXTENDED_W( 62U ) );
   P( C, D, E, A, B, EXTENDED_W( 63U ) );
   P( B, C, D, E, A, EXTENDED_W( 64U ) );
   P( A, B, C, D, E, EXTENDED_W( 65U ) );
   P( E, A, B, C, D, EXTENDED_W( 66U ) );
   P( D, E, A, B, C, EXTENDED_W( 67U ) );
   P( C, D, E, A, B, EXTENDED_W( 68U ) );
   P( B, C, D, E, A, EXTENDED_W( 69U ) );
   P( A, B, C, D, E, EXTENDED_W( 70U ) );
   P( E, A, B, C, D, EXTENDED_W( 71U ) );
   P( D, E, A, B, C, EXTENDED_W( 72U ) );
   P( C, D, E, A, B, EXTENDED_W( 73U ) );
   P( B, C, D, E, A, EXTENDED_W( 74U ) );
   P( A, B, C, D, E, EXTENDED_W( 75U ) );
   P( E, A, B, C, D, EXTENDED_W( 76U ) );
   P( D, E, A, B, C, EXTENDED_W( 77U ) );
   P( C, D, E, A, B, EXTENDED_W( 78U ) );
   P( B, C, D, E, A, EXTENDED_W( 79U ) );

#undef K
#undef F

   // assign m_hashWords
   m_hashWords[0] += A;
   m_hashWords[1] += B;
   m_hashWords[2] += C;
   m_hashWords[3] += D;
   m_hashWords[4] += E;
} // sha1_process()

tDiaResult SHA1::generateHash( uint8_t const* data, uint32_t len, std::vector<uint8_t>& u8Hash )
{
   DIA_TR_SCOPE();
   SHA1 sha1;

   size_t inputDataSize = len;

   DIA_TR_INF( "SHA1:generateHash data.size=%u", inputDataSize );

   if( inputDataSize >= 2 )
   {
      DIA_TR_INF( "data begin: data[0]=0x%02X data[1]=0x%02X", data[0], data[1] );
      DIA_TR_INF( "data end:   data[%u]=0x%02X data[%u]=0x%02X", inputDataSize - 1, data[inputDataSize - 1], inputDataSize - 2, data[inputDataSize - 2] );
   }

   (void) sha1.init();

   // Load content for hashing
   auto err = sha1.update( data, static_cast<uint32_t>( inputDataSize ) );

   if( DIA_SUCCESS != err )
   {
      DIA_TR_ERR( "SHA1: update failed" );

      return err;
   }

   // get hash
   (void) sha1.finish( u8Hash );

   return DIA_SUCCESS;
}

} //namespace dia
