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
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_Version.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

//-----------------------------------------------------------------------------

Version::Version( uint32_t major, uint32_t minor, uint32_t patch )
   : mMajor( major ),
     mMinor( minor ),
     mPatch( patch )
{
}

//-----------------------------------------------------------------------------

Version& Version::operator =( const Version& obj )
{
   if( this != &obj )
   {
      mMajor = obj.mMajor;
      mMinor = obj.mMinor;
      mPatch = obj.mPatch;
   }

   return *this;
}

//------------------------------------------------------------------------------

bool Version::operator ==( const Version& obj ) const
{
   return( ( mMajor == obj.mMajor ) && ( mMinor == obj.mMinor ) && ( mPatch == obj.mPatch ) );
}

//------------------------------------------------------------------------------

bool Version::operator !=( const Version& obj ) const
{
   return !( ( mMajor == obj.mMajor ) && ( mMinor == obj.mMinor ) && ( mPatch == obj.mPatch ) );
}

//------------------------------------------------------------------------------

bool Version::operator <( const Version& obj ) const
{
   if( ( mMajor < obj.mMajor ) )
   {
      return true;
   }

   if( ( mMajor == obj.mMajor ) && ( mMinor < obj.mMinor ) )
   {
      return true;
   }

   if( ( mMajor == obj.mMajor ) && ( mMinor == obj.mMinor ) && ( mPatch < obj.mPatch ) )
   {
      return true;
   }

   return false;
}

//------------------------------------------------------------------------------

bool Version::operator >( const Version& obj ) const
{
   if( ( mMajor > obj.mMajor ) )
   {
      return true;
   }

   if( ( mMajor == obj.mMajor ) && ( mMinor > obj.mMinor ) )
   {
      return true;
   }

   if( ( mMajor == obj.mMajor ) && ( mMinor == obj.mMinor ) && ( mPatch > obj.mPatch ) )
   {
      return true;
   }

   return false;
}

//------------------------------------------------------------------------------

bool Version::operator <=( const Version& obj ) const
{
   if( mMajor > obj.mMajor )
   {
      return false;
   }

   if( mMinor > obj.mMinor )
   {
      return false;
   }

   if( mPatch > obj.mPatch )
   {
      return false;
   }

   return true;
}

//------------------------------------------------------------------------------

bool Version::operator >=( const Version& obj ) const
{
   if( mMajor < obj.mMajor )
   {
      return false;
   }

   if( mMinor < obj.mMinor )
   {
      return false;
   }

   if( mPatch < obj.mPatch )
   {
      return false;
   }

   return true;
}

} // namespace ukernel

} // namespace dia
