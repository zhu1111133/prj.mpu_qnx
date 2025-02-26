/*!
 * \file
 *
 * \brief      Utilities for DoIPServerBase
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */
#include <string.h> // memcpy

#include "DoIP_ServerCfg.h"
#include "DoIP_ServerUtils.h"
#include <dia_Logger.h>

namespace dia {

namespace doip {

void DoIP_ServerUtils::vMemCopyWithEndianessConversion( void* destination, const void* source, uint32_t length )
{
   uint16_t       tmp16;
   uint32_t       tmp32;
   const uint8_t* src = (const uint8_t*) source;

   if( 1 == length )
   {
      *(uint8_t*) destination = src[0];
   }
   else if( 2 == length )
   {
      tmp16 = (uint16_t) ( src[0] << 8U );
      tmp16 = (uint16_t) ( tmp16 | src[1] );
      memcpy( destination, &tmp16, 2 );
   }
   else if( 4 == length )
   {
      tmp32  = (uint32_t) src[0] << 24;
      tmp32 |= (uint32_t) src[1] << 16;
      tmp32 |= (uint32_t) src[2] << 8;
      tmp32 |= (uint32_t) src[3];
      memcpy( destination, &tmp32, 4 );
   }
}

} // namespace doip

} // namespace dia
