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
 * \copyright  (c) 2015-2021 Robert Bosch GmbH. All rights reserved.
 */
#include <cstdlib>
#include <cstdarg>
#include <cstring>

#include <dia_StringComposer.h>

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

//-----------------------------------------------------------------------------

const char* StringComposer::composeStringV( const char* f_pFormat, va_list f_ArgumentList )
{
   char strBuffer[mDIA_C_STRING_COMPOSER_MAX_STRING_SIZE];
   auto numOfChars = vsnprintf( strBuffer, mDIA_C_STRING_COMPOSER_MAX_STRING_SIZE, f_pFormat, f_ArgumentList );

   if( ( numOfChars < 0 ) || ( numOfChars >= mDIA_C_STRING_COMPOSER_MAX_STRING_SIZE ) )
   {
      return nullptr;
   }
   strBuffer[numOfChars] = '\0';

   return trimString( strBuffer, static_cast<uint16_t>( numOfChars ) );
}

//-----------------------------------------------------------------------------

std::string StringComposer::composeStlStringV( const char* f_pFormat, va_list f_ArgumentList )
{
   char strBuffer[mDIA_C_STRING_COMPOSER_MAX_STRING_SIZE];
   auto numOfChars = vsnprintf( strBuffer, mDIA_C_STRING_COMPOSER_MAX_STRING_SIZE, f_pFormat, f_ArgumentList );

   if( ( numOfChars < 0 ) || ( numOfChars >= mDIA_C_STRING_COMPOSER_MAX_STRING_SIZE ) )
   {
      return std::string();
   }
   strBuffer[numOfChars] = '\0';

   return std::string( strBuffer );
}

//-----------------------------------------------------------------------------

char* StringComposer::trimString( const char* strBuffer, uint16_t strLength ) const
{
   char* pStr { new char[strLength + 1U] };

   if( nullptr != pStr )
   {
      ::memcpy( pStr, strBuffer, strLength );
      pStr[strLength] = '\0';
   }

   return pStr;
}

} // namespace ukernel

} // namespace dia
