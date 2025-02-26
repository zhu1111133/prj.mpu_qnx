/*!
 * \file
 *
 * \brief      unit-tests for Utils
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include "dia_utUtils.h"
#include <cstring>

namespace dia {

namespace doip {

uint64_t ut::getUxx( uint8_t const* data, uint8_t numBytes )
{
   uint64_t res;

   if( !data || ( numBytes > 8 ) || numBytes == 0 )
   {
      return 0;
   }
   res = *data;

   for( uint8_t i = 0; i < ( numBytes - 1 ); ++i )
   {
      data++;
      res <<= 8;
      res  |= *data;
   }

   return res;
}

void ut::setUxx( uint64_t val, uint8_t numBytes, uint8_t* data )
{
   if( !data || ( numBytes > 8 ) || numBytes == 0 )
   {
      return;
   }

   memset( data, 0, numBytes );

   for( int i = numBytes - 1; i >= 0; --i )
   {
      *data = ( ( val >> ( i * 8 ) ) & 0xFF );
      data++;
   }
}

void ut::addUxx( uint64_t val, uint8_t numBytes, std::vector<uint8_t>& data )
{
   if( ( numBytes > 8 ) || numBytes == 0 )
   {
      return;
   }

   for( int i = numBytes - 1; i >= 0; --i )
   {
      uint8_t curVal = ( ( val >> ( i * 8 ) ) & 0xFF );
      data.push_back( curVal );
   }
}

static void printBuffLine( uint32_t i, char const* wantBuf, char const* gotBuf )
{
   bool hasDiff = strcmp( wantBuf, gotBuf );

   if( hasDiff )
   {
      printf( "%04u (0x%04x) DIFF:\n", i, i );
      printf( "want: %s\n", wantBuf );
      printf( "got : %s\n", gotBuf );
   }
   else
   {
      printf( "%04u (0x%04x):\n", i, i );
      printf( "ok  : %s\n", wantBuf );
   }
}

bool ut::checkBuff( char const* comment, uint32_t wantLen, uint32_t gotLen, uint8_t* want, uint8_t* got )
{
   printf( "checkBuff %s START wantLen=%u gotLen=%u\n", comment, wantLen, gotLen );
   bool res = ( wantLen == gotLen );

   EXPECT_EQ( wantLen, gotLen );
   char wantBuf[50];

   wantBuf[0] = 0;
   char gotBuf[50];

   gotBuf[0] = 0;
   uint32_t maxLen       = std::max( wantLen, gotLen );
   uint32_t i            = 0;
   bool     bytesMissing = false;

   for(; i < maxLen; ++i )
   {
      bytesMissing = true;

      if( wantLen > i )
      {
         sprintf( wantBuf + strlen( wantBuf ), " %02x", want[i] );
      }

      if( gotLen > i )
      {
         sprintf( gotBuf + strlen( gotBuf ), " %02x", got[i] );
      }

      if( res )
      {
         if( want[i] != got[i] )
         {
            res = false;
            EXPECT_EQ( want[i], got[i] );
         }
      }

      if( i && !( i % 8 ) )
      {
         sprintf( wantBuf + strlen( wantBuf ), " " );
         sprintf( gotBuf + strlen( gotBuf ), " " );
      }

      if( i && !( i % 16 ) )
      {
         bytesMissing = false;
         printBuffLine( i - 16, wantBuf, gotBuf );
         wantBuf[0] = 0;
         gotBuf[0]  = 0;
      }
   }

   if( bytesMissing )
   {
      printBuffLine( ( i / 16 ) * 16, wantBuf, gotBuf );
   }

   return res;
}

} // namespace doip

} // namespace dia
