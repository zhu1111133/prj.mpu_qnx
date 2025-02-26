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
#include <dia_SecurityLevelConfiguration.h>

namespace dia {

namespace security {

constexpr uint16_t DIA_C_U16_DEFAULT_SECURITY_LEVEL_SEED_SIZE = 64U;
constexpr uint16_t DIA_C_U16_DEFAULT_SECURITY_LEVEL_KEY_SIZE  = 64U;

SecurityLevelConfiguration::SecurityLevelConfiguration( void )
   : mAccessTypeSeed{ 0 },
     mAccessTypeKey{ 0 },
     mSecurityLevelBitmask{ 0 },
     mSecurityLevelBitmaskSCC{ 0 },
     mMaxLoginAttempts{ DIA_C_U16_SECURITY_DEFAULT_VALUE_LOGIN_MAX_ATTEMPTS },
     mLoginLockTime{ DIA_C_U16_SECURITY_DEFAULT_VALUE_LOGIN_LOCK_TIME },
     mSeedSize{ DIA_C_U16_DEFAULT_SECURITY_LEVEL_SEED_SIZE },
     mKeySize{ DIA_C_U16_DEFAULT_SECURITY_LEVEL_KEY_SIZE },
     mSimulationModeEnabled{ false }
{
}

//-----------------------------------------------------------------------------

tDiaResult SecurityLevelConfiguration::getAccessTypes( std::vector<uint16_t>& accessTypesVec ) const
{
   if( mAccessTypeSeed )
   {
      accessTypesVec.push_back( mAccessTypeSeed );
   }

   if( mAccessTypeKey )
   {
      accessTypesVec.push_back( mAccessTypeKey );
   }

   return DIA_SUCCESS;
}

} // namespace security

} // namespace dia
