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
#ifndef DIA_UCORE_VERSION_H_INCLUDED
#define DIA_UCORE_VERSION_H_INCLUDED
// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

class Version
{
public:
   Version( uint32_t major, uint32_t minor, uint32_t patch );

   Version( const Version& version ) = default;

   Version& operator =( const Version& version );

   ~Version() = default;

   //! overloaded equal operator
   bool operator ==( const Version& version ) const;

   //! overloaded not equal operator
   bool operator !=( const Version& version ) const;

   //! overloaded less than operator
   bool operator <( const Version& version ) const;

   //! overloaded greater than operator
   bool operator >( const Version& version ) const;

   //! overloaded less equal operator
   bool operator <=( const Version& version ) const;

   //! overloaded greater equal operator
   bool operator >=( const Version& version ) const;

   uint32_t getMajor() const
   {
      return mMajor;
   }

   uint32_t getMinor() const
   {
      return mMinor;
   }

   uint32_t getPatch() const
   {
      return mPatch;
   }

private:
   uint32_t mMajor;
   uint32_t mMinor;
   uint32_t mPatch;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_VERSION_H_INCLUDED
