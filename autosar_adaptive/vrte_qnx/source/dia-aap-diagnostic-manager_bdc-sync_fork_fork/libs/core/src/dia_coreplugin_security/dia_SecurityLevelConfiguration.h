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
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_SECURITY_DIA_SERVICE_LEVEL_CONFIGURATION_H_INCLUDED
#define DIA_PLUGIN_SECURITY_DIA_SERVICE_LEVEL_CONFIGURATION_H_INCLUDED

#include <dia_core.h>
#include <dia_security.h>
#include <vector>


namespace dia {

namespace security {

// as default we don't lock
constexpr uint16_t DIA_C_U16_SECURITY_DEFAULT_VALUE_LOGIN_MAX_ATTEMPTS = 0xFFFFU;
constexpr uint16_t DIA_C_U16_SECURITY_DEFAULT_VALUE_LOGIN_LOCK_TIME    = 0x0000U;
constexpr uint16_t DIA_C_U16_SECURITY_DEFAULT_LEVEL_SEED_SIZE          = 64U;
constexpr uint16_t DIA_C_U16_SECURITY_DEFAULT_LEVEL_KEY_SIZE           = 64U;

class SecurityLevelConfiguration
{
   friend class SecurityLevel;

public:
   //! default class constructor
   SecurityLevelConfiguration();

   //! class destructor
   virtual ~SecurityLevelConfiguration()
   {
   }

   //! set/get UDS id used for seed request
   void setAccessTypeSeed( uint16_t f_id )
   {
      mAccessTypeSeed = f_id;
   }

   uint16_t getAccessTypeSeed() const
   {
      return mAccessTypeSeed;
   }

   //! set/get UDS id used for key request
   void setAccessTypeKey( uint16_t f_id )
   {
      mAccessTypeKey = f_id;
   }

   uint16_t getAccessTypeKey() const
   {
      return mAccessTypeKey;
   }

   //! add the access types of the given security level to the access types vector
   virtual tDiaResult getAccessTypes( std::vector<uint16_t>& f_accessTypesVec ) const;

   //! set/get security level bitmask value to be used in security level bitmask on application processor
   void setSecurityLevelBitmask( uint32_t f_securityBitmask )
   {
      mSecurityLevelBitmask = f_securityBitmask;
   }

   uint32_t getSecurityLevelBitmask() const
   {
      return mSecurityLevelBitmask;
   }

   //! set/get security level bitmask value to be used in security level bitmask on SCC processor
   void setSecurityLevelBitmaskSCC( uint32_t f_securityBitmask )
   {
      mSecurityLevelBitmaskSCC = f_securityBitmask;
   }

   uint32_t getSecurityLevelBitmaskSCC( void ) const
   {
      return mSecurityLevelBitmaskSCC;
   }

   //! set/get the maximum number of login attempts before the device is getting locked
   void setMaxNumberOfLogins( uint16_t f_maxAttempts )
   {
      mMaxLoginAttempts = f_maxAttempts;
   }

   uint16_t getMaxNumberOfLogins() const
   {
      return mMaxLoginAttempts;
   }

   //! set/get the time the system is getting locked before the user can retry to login
   void setLoginLockTime( uint16_t f_lockTime )
   {
      mLoginLockTime = f_lockTime;
   }

   uint16_t getLoginLockTime() const
   {
      return mLoginLockTime;
   }

   void setSeedSize( uint16_t f_numOfBytes )
   {
      mSeedSize = f_numOfBytes;
   }

   uint16_t getSeedSize() const
   {
      return mSeedSize;
   }

   void setKeySize( uint16_t f_numOfBytes )
   {
      mKeySize = f_numOfBytes;
   }

   uint16_t getKeySize() const
   {
      return mKeySize;
   }

   void setSimulationMode( bool f_mode )
   {
      mSimulationModeEnabled = f_mode;
   }

   bool getSimulationMode() const
   {
      return mSimulationModeEnabled;
   }

   void setLoginLockTimeOnBoot( uint16_t f_lockTimeOnBoot )
   {
      mLoginLockTimeOnBoot = f_lockTimeOnBoot;
   }

   uint16_t getLoginLockTimeOnBoot() const
   {
      return mLoginLockTimeOnBoot;
   }

protected:
   //! associated UDS DID for seed handling
   uint16_t mAccessTypeSeed { 0U };
   //! associated UDS DID for key handling
   uint16_t mAccessTypeKey { 0U };
   //! security level bitmask value to be used on application processor
   uint32_t mSecurityLevelBitmask { 0U };
   //! security level bitmask value to be used on SCC processor
   uint32_t mSecurityLevelBitmaskSCC { 0U };
   //! maximum number of attempts to access the security level
   uint16_t mMaxLoginAttempts { DIA_C_U16_SECURITY_DEFAULT_VALUE_LOGIN_MAX_ATTEMPTS };
   //! locking time of the security access in case of too many invalid attempts
   uint16_t mLoginLockTime { DIA_C_U16_SECURITY_DEFAULT_VALUE_LOGIN_LOCK_TIME };
   //! size of the seed in bytes
   uint16_t mSeedSize { DIA_C_U16_SECURITY_DEFAULT_LEVEL_SEED_SIZE };
   //! size of the key in bytes
   uint16_t mKeySize { DIA_C_U16_SECURITY_DEFAULT_LEVEL_KEY_SIZE };
   //! enable simulation mode (disabled per default)
   bool mSimulationModeEnabled { false };
   //! locking time of the security access on boot
   uint16_t mLoginLockTimeOnBoot { 0U };
};

} // namespace security

} // namespace dia

#endif // DIA_PLUGIN_SECURITY_DIA_SERVICE_LEVEL_CONFIGURATION_H_INCLUDED
