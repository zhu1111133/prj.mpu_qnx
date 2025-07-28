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
#ifndef DOIP_SERVER_UTILS_H_
#define DOIP_SERVER_UTILS_H_

#include "DoIP_ServerCfg.h"

namespace dia {

namespace doip {

class DoIP_ServerUtils
{
public:
   //! Copies data from a source to a destination while converting the endianess.
   static void vMemCopyWithEndianessConversion( void* destination, const void* source, uint32_t length );

   static uint32_t getU32( void const* src )
   {
      uint32_t res;

      vMemCopyWithEndianessConversion( &res, src, 4U );

      return res;
   }

   static uint16_t getU16( void const* src )
   {
      uint16_t res;

      vMemCopyWithEndianessConversion( &res, src, 2U );

      return res;
   }

   static uint8_t getU8( void const* src )
   {
      uint8_t res;

      vMemCopyWithEndianessConversion( &res, src, 1U );

      return res;
   }

   static void setU32( void* dst, uint32_t src )
   {
      vMemCopyWithEndianessConversion( dst, &src, 4U );
   }

   static void setU16( void* dst, uint16_t src )
   {
      vMemCopyWithEndianessConversion( dst, &src, 2U );
   }

   static void setU8( void* dst, uint8_t src )
   {
      vMemCopyWithEndianessConversion( dst, &src, 1U );
   }

   static void copyU32( void* dst, void const* src )
   {
      vMemCopyWithEndianessConversion( dst, src, 4U );
   }

   static void copyU16( void* dst, void const* src )
   {
      vMemCopyWithEndianessConversion( dst, src, 2U );
   }

   static void copyU8( void* dst, void const* src )
   {
      vMemCopyWithEndianessConversion( dst, src, 1U );
   }
};

} // namespace doip

} // namespace dia

#endif /* DOIP_UTILS_H_ */
