/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security
 *
 * \copyright  (c) 2015-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef __INCLUDED_DIA_SECURITY_LEVEL_CONFIGURATION__
#define __INCLUDED_DIA_SECURITY_LEVEL_CONFIGURATION__

#include <dia_core.h>
#include <dia_security.h>
#include <vector>

namespace dia {

namespace security {

// as default we don't lock
constexpr uint16_t DIA_C_U16_SECURITY_DEFAULT_VALUE_LOGIN_MAX_ATTEMPTS = 0xFFFFU;
constexpr uint16_t DIA_C_U16_SECURITY_DEFAULT_VALUE_LOGIN_LOCK_TIME    = 0x0000U;

class SecurityLevelConfiguration
{
   friend class SecurityLevel;

public:
   //! default class constructor
   SecurityLevelConfiguration( void );

   //! class destructor
   virtual ~SecurityLevelConfiguration()
   {
   }

   //! set/get UDS id used for seed request
   void setAccessTypeSeed( uint16_t id )
   {
      mAccessTypeSeed = id;
   }

   uint16_t getAccessTypeSeed( void ) const
   {
      return mAccessTypeSeed;
   }

   //! set/get UDS id used for key request
   void setAccessTypeKey( uint16_t id )
   {
      mAccessTypeKey = id;
   }

   uint16_t getAccessTypeKey( void ) const
   {
      return mAccessTypeKey;
   }

   //! add the access types of the given security level to the access types vector
   virtual tDiaResult getAccessTypes( std::vector<uint16_t>& accessTypesVec ) const;

   //! set/get security level bitmask value to be used in security level bitmask on application processor
   void setSecurityLevelBitmask( uint32_t securityBitmask )
   {
      mSecurityLevelBitmask = securityBitmask;
   }

   uint32_t getSecurityLevelBitmask( void ) const
   {
      return mSecurityLevelBitmask;
   }

   //! set/get security level bitmask value to be used in security level bitmask on SCC processor
   void setSecurityLevelBitmaskSCC( uint32_t securityBitmask )
   {
      mSecurityLevelBitmaskSCC = securityBitmask;
   }

   uint32_t getSecurityLevelBitmaskSCC( void ) const
   {
      return mSecurityLevelBitmaskSCC;
   }

   //! set/get the maximum number of login attempts before the device is getting locked
   void setMaxNumberOfLogins( uint16_t maxAttempts )
   {
      mMaxLoginAttempts = maxAttempts;
   }

   uint16_t getMaxNumberOfLogins( void ) const
   {
      return mMaxLoginAttempts;
   }

   //! set/get the time the system is getting locked before the user can retry to login
   void setLoginLockTime( uint16_t lockTime )
   {
      mLoginLockTime = lockTime;
   }

   uint16_t getLoginLockTime( void ) const
   {
      return mLoginLockTime;
   }

   void setSeedSize( uint16_t numOfBytes )
   {
      mSeedSize = numOfBytes;
   }

   uint16_t getSeedSize( void ) const
   {
      return mSeedSize;
   }

   void setKeySize( uint16_t numOfBytes )
   {
      mKeySize = numOfBytes;
   }

   uint16_t getKeySize( void ) const
   {
      return mKeySize;
   }

   void setSimulationMode( bool mode )
   {
      mSimulationModeEnabled = mode;
   }

   bool getSimulationMode( void ) const
   {
      return mSimulationModeEnabled;
   }

protected:
   //! associated UDS DID for seed handling
   uint16_t mAccessTypeSeed;
   //! associated UDS DID for key handling
   uint16_t mAccessTypeKey;
   //! security level bitmask value to be used on application processor
   uint32_t mSecurityLevelBitmask;
   //! security level bitmask value to be used on SCC processor
   uint32_t mSecurityLevelBitmaskSCC;
   //! maximum number of attempts to access the security level
   uint16_t mMaxLoginAttempts;
   //! locking time of the security access in case of too many invalid attempts
   uint16_t mLoginLockTime;
   //! size of the seed in bytes
   uint16_t mSeedSize;
   //! size of the key in bytes
   uint16_t mKeySize;
   //! enable simulation mode (disabled per default)
   bool mSimulationModeEnabled;
};

} // namespace security

} // namespace dia

#endif /* __INCLUDED_DIA_SECURITY_LEVEL_CONFIGURATION__ */
