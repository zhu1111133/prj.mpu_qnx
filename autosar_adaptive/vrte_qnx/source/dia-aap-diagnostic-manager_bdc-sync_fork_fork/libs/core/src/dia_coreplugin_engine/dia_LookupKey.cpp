/*!
 * \file
 *
 * \brief      This file contains the definition of the LookupKey class that is
 *             used to check if a service handler for incoming diagnosis request is
 *             available
 *
 * \details    This file contains the definition of the LookupKey class that is
 *             used to check if a service handler for incoming diagnosis request is
 *             available
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2016 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_LookupKey.h"
#include "dia_MessageBuffer.h"
#include "dia_defsUds.h"

namespace dia {

namespace engine {

using namespace engine::defsUds;

LookupKey::tsKeyFormat
LookupKey::mKeyFormatRep[(uint16_t) DIA_C_U8_UDS_MAX_SID_VALUE + 1U];

//------------------------------------------------------------------------------

LookupKey::tsKeyFormat::tsKeyFormat( void )
   : mSID( 0U ),
     mParaType( eParameterUnknown ),
     mLengthType( eLengthUnknown )
{
}

//------------------------------------------------------------------------------

LookupKey::tsKeyFormat::tsKeyFormat( const uint8_t sid, const eParameterType paraType, const eLengthType lengthType )
   : mSID( sid ),
     mParaType( paraType ),
     mLengthType( lengthType )
{
}

//------------------------------------------------------------------------------

void LookupKey::tsKeyFormat::vClear( void )
{
   mSID        = 0U;
   mParaType   = eParameterUnknown;
   mLengthType = eLengthUnknown;
}

//------------------------------------------------------------------------------

void LookupKey::tsKeyFormat::vSet( const uint8_t sid, const eParameterType paraType, const eLengthType lengthType )
{
   mSID        = sid;
   mParaType   = paraType;
   mLengthType = lengthType;
}

//------------------------------------------------------------------------------

LookupKey::LookupKey( void )
   : mSID( 0U ),
     mParaType( eParameterUnknown ),
     mParameter( 0U ),
     mLengthType( eLengthUnknown ),
     mLength( 0U )
{
}

//------------------------------------------------------------------------------

LookupKey::LookupKey( const uint8_t sid, const uint16_t parameter, const uint16_t srvLen )
   : mSID( sid ),
     mParaType( eParameterWord ),
     mParameter( parameter ),
     mLengthType( eLengthSpecified ),
     mLength( srvLen )
{
   if( parameter == UDS_U16_PARAMETER_NOT_USED )
   {
      mParaType  = eParameterUnknown;
      mParameter = 0U;
   }

   if( srvLen == UDS_U16_LENGTH_NOT_USED )
   {
      mLengthType = eLengthUnknown;
      mLength     = 0U;
   }

   LookupKey::mKeyFormatRep[sid].vSet( mSID, mParaType, mLengthType );
}

//------------------------------------------------------------------------------

LookupKey::LookupKey( const uint8_t sid, const uint8_t parameter, const uint16_t srvLen )
   : mSID( sid ),
     mParaType( eParameterByte ),
     mParameter( parameter ),
     mLengthType( eLengthSpecified ),
     mLength( srvLen )
{
   if( UDS_U8_PARAMETER_NOT_USED == parameter )
   {
      mParaType  = eParameterUnknown;
      mParameter = 0U;
   }

   if( UDS_U16_LENGTH_NOT_USED == srvLen )
   {
      mLengthType = eLengthUnknown;
      mLength     = 0U;
   }

   LookupKey::mKeyFormatRep[sid].vSet( mSID, mParaType, mLengthType );
}

//------------------------------------------------------------------------------


LookupKey::LookupKey( const MessageBuffer& msgBuffer )
   : mSID( 0U ),
     mParaType( eParameterUnknown ),
     mParameter( 0U ),
     mLengthType( eLengthUnknown ),
     mLength( 0U )
{
   DIA_TR_SCOPE();

   // currently we only support the UDS protocol
   if( msgBuffer.getProtocol() == DIA_EN_PROTOCOL_UDS )
   {
      mSID = msgBuffer.getDataU8( DIA_C_U8_UDS_OFFSET_SID );
   }
   else
   {
      DIA_TR_WRN( "Provided Protocol is not supported." );
   }

   if( ( mSID > 0U ) && ( LookupKey::mKeyFormatRep[mSID].mSID != 0U ) )
   {
      // we have a valid entry in the repository
      mParaType = LookupKey::mKeyFormatRep[mSID].mParaType;

      if( mParaType == eParameterByte )
      {
         //vi81hi: if the subfunction is 1 Byte , it is presently assumed to support the SPR bit, hence the mask
         //TODO: In case a service with 1 Byte sunfunc does not support SPR, the below line should be adapted accordingly
         mParameter = static_cast<uint32_t>( msgBuffer.getDataU8( DIA_C_U8_UDS_OFFSET_SUBFUNCTION ) & DIA_C_U8_UDS_SUBID_MASK );
      }
      else if( mParaType == eParameterWord )
      {
         if( DIA_C_U8_UDS_SID_ROUTINE_CONTROL == mSID )
         {
            mParameter = static_cast<uint32_t>( ( ( (uint16_t) msgBuffer.getDataU8( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 1 ) ) << 8U ) | ( (uint16_t) msgBuffer.getDataU8( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 2 ) ) );
         }
         else
         {
            mParameter = static_cast<uint32_t>( static_cast<uint16_t>( msgBuffer.getDataU8( DIA_C_U8_UDS_OFFSET_SUBFUNCTION ) ) << 8U ) | static_cast<uint32_t>( msgBuffer.getDataU8( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 1U ) );
         }
      }
      else
      {
         DIA_TR_WRN( "parameter type unknown or doubleword" );
         // parameter type unknown or doubleword
         mParameter = 0x0000U;
      }

      mLengthType = LookupKey::mKeyFormatRep[mSID].mLengthType;

      if( mLengthType == eLengthSpecified )
      {
         mLength = msgBuffer.u32GetDataLength();
      }
   }
   else
   {
      DIA_TR_WRN( "no valid entry in mKeyFormatRep found for SID(0x%02x)", mSID );
   }
}

//------------------------------------------------------------------------------

LookupKey::LookupKey( const LookupKey& key )
   : mSID( key.mSID ),
     mParaType( key.mParaType ),
     mParameter( key.mParameter ),
     mLengthType( key.mLengthType ),
     mLength( key.mLength )
{
}

//-----------------------------------------------------------------------------

LookupKey& LookupKey::operator =( const LookupKey& key )
{
   if( this != &key )
   {
      mSID        = key.mSID;
      mParaType   = key.mParaType;
      mParameter  = key.mParameter;
      mLengthType = key.mLengthType;
      mLength     = key.mLength;
   }

   return *this;
}

//------------------------------------------------------------------------------

LookupKey::~LookupKey( void )
{
}

//------------------------------------------------------------------------------

bool LookupKey::equal( const LookupKey& key ) const
{
   if( ( mSID == key.mSID ) && ( mParaType == key.mParaType ) &&
       ( mParameter == key.mParameter ) && ( mLengthType == key.mLengthType ) &&
       ( mLength == key.mLength ) )
   {
      return true;
   }

   return false;
}

//------------------------------------------------------------------------------

bool LookupKey::isLess( const LookupKey& key ) const
{
   if( mSID < key.mSID )
   {
      return true;
   }

   if( mSID == key.mSID )
   {
      if( mParaType < key.mParaType )
      {
         return true;
      }

      if( mParaType == key.mParaType )
      {
         if( mParameter < key.mParameter )
         {
            return true;
         }

         if( mParameter == key.mParameter )
         {
            if( mLengthType < key.mLengthType )
            {
               return true;
            }

            if( mLengthType == key.mLengthType )
            {
               if( mLength < key.mLength )
               {
                  return true;
               }
            }
         }
      }
   }

   return false;
}

//------------------------------------------------------------------------------

bool LookupKey::operator ==( const LookupKey& key ) const
{
   return equal( key );
}

//------------------------------------------------------------------------------

bool LookupKey::operator !=( const LookupKey& key ) const
{
   return !( equal( key ) );
}

//------------------------------------------------------------------------------

bool LookupKey::operator <( const LookupKey& key ) const
{
   return isLess( key );
}

//------------------------------------------------------------------------------

bool LookupKey::operator >( const LookupKey& key ) const
{
   return key.isLess( *this );
}

//------------------------------------------------------------------------------

bool LookupKey::operator <=( const LookupKey& key ) const
{
   // we use the oppsite from ">" operator
   return !key.isLess( *this );
}

//------------------------------------------------------------------------------

bool LookupKey::operator >=( const LookupKey& key ) const
{
   // we use the oppsite from "<" operator
   return( !isLess( key ) );
}

} // namespace engine

} // namespace dia
