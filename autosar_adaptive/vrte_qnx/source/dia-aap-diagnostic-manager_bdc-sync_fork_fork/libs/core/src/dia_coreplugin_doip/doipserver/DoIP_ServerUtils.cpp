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
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <string.h> // memcpy

#include "DoIP_ServerCfg.h"
#include "DoIP_ServerUtils.h"
#include <dia_Logger.h>

namespace dia {

namespace doip {

/**
 * Copies data from a source to a destination while converting the endianess.
 *
 * This function is designed to handle data of lengths 1, 2, or 4 bytes. It assumes that the source data is in big-endian format.
 * If the length is 1, it simply copies the byte from the source to the destination.
 * If the length is 2, it performs a big-endian to little-endian conversion for a 16-bit integer.
 * If the length is 4, it performs a big-endian to little-endian conversion for a 32-bit integer.
 *
 * Example:
 * In a big-endian system, the most significant byte (MSB) is stored at the lowest memory address.
 * So, the hexadecimal value 0x1234 would be stored as:
 * Memory Address: 0x00 0x01
 * Value:          0x12 0x34
 *
 * In a little-endian system, the least significant byte (LSB) is stored at the lowest memory address.
 * So, the hexadecimal value 0x1234 would be stored as:
 * Memory Address: 0x00 0x01
 * Value:          0x34 0x12
 *
 * @param destination - A void pointer to the destination where the data will be copied.
 * @param source - A const void pointer to the source of the data.
 * @param length - A uint32_t representing the length of the data to be copied.
 */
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
