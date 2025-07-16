/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_StringComposer.h>

// 3rd library headers

// C++ standard library headers
#include <cstdlib>
#include <cstdarg>
#include <cstring>



namespace dia {

namespace ukernel {

DIA_IMPL_SINGLETON( StringComposer )

t_StringComposerFunctionPointer g_getInstanceOfStringComposerFP { StringComposer::getInstance };
t_voidFP g_releaseInstanceOfStringComposerFP { StringComposer::deleteInstance };

void dia_setStringComposerFunctionPointers
(
   t_StringComposerFunctionPointer getInstanceOfStringComposer,
   t_voidFP                        releaseInstanceOfStringComposer
)
{
   g_getInstanceOfStringComposerFP     = getInstanceOfStringComposer;
   g_releaseInstanceOfStringComposerFP = releaseInstanceOfStringComposer;
}

StringComposer* getInstanceOfStringComposer()
{
   return g_getInstanceOfStringComposerFP();
}

void releaseInstanceOfStringComposer()
{
   g_releaseInstanceOfStringComposerFP();
}

// ------------------------------------------------------------------------------------------------

const char* StringComposer::composeStringV( const char* f_format_p, va_list f_argumentList )
{
   char strBuffer[mDIA_C_STRING_COMPOSER_MAX_STRING_SIZE];
   auto numOfChars = vsnprintf( strBuffer, mDIA_C_STRING_COMPOSER_MAX_STRING_SIZE, f_format_p, f_argumentList );

   if( ( numOfChars < 0 ) || ( numOfChars >= mDIA_C_STRING_COMPOSER_MAX_STRING_SIZE ) )
   {
      return nullptr;
   }
   strBuffer[numOfChars] = '\0';

   return trimString( strBuffer, static_cast<uint16_t>( numOfChars ) );
}

// ------------------------------------------------------------------------------------------------

std::string StringComposer::composeStlStringV( const char* f_format_p, va_list f_argumentList )
{
   char strBuffer[mDIA_C_STRING_COMPOSER_MAX_STRING_SIZE];
   auto numOfChars = vsnprintf( strBuffer, mDIA_C_STRING_COMPOSER_MAX_STRING_SIZE, f_format_p, f_argumentList );

   if( ( numOfChars < 0 ) || ( numOfChars >= mDIA_C_STRING_COMPOSER_MAX_STRING_SIZE ) )
   {
      return std::string();
   }
   strBuffer[numOfChars] = '\0';

   return std::string( strBuffer );
}

// ------------------------------------------------------------------------------------------------

char* StringComposer::trimString( const char* f_strBuffer, uint16_t f_strLength ) const
{
   char* pStr { new char[f_strLength + 1U] };

   ::memcpy( pStr, f_strBuffer, f_strLength );

   pStr[f_strLength] = '\0';

   return pStr;
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
