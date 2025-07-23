/*
 * dia_SecurityLevelConfiguration.h
 *
 * \copyright  (c) 2015-2023 Robert Bosch Car Multimedia
 */

#ifndef TESTS_VRTE_UT_INCLUDED_DIA_SECURITY_LEVEL_CONFIGURATION__
#define TESTS_VRTE_UT_INCLUDED_DIA_SECURITY_LEVEL_CONFIGURATION__

#include <dia_core.h>
#include <dia_security.h>
#include <vector>

namespace dia {

namespace security {

// as default we don't lock
constexpr uint16_t DIA_C_U16_SECURITY_DEFAULT_VALUE_LOGIN_MAX_ATTEMPTS      = 0xFFFFU;
constexpr uint16_t DIA_C_U16_SECURITY_DEFAULT_VALUE_LOGIN_LOCK_TIME         = 0x0000U;
constexpr uint16_t DIA_C_U16_SECURITY_DEFAULT_VALUE_LOGIN_LOCK_TIME_ON_BOOT = 0x0000U;

class SecurityLevelConfiguration
{
public:
   //! default class constructor
   SecurityLevelConfiguration( void )
   {
   }

   //! class destructor
   virtual ~SecurityLevelConfiguration()
   {
   }
};

} // namespace security

} // namespace dia

#endif /* __INCLUDED_DIA_SECURITY_LEVEL_CONFIGURATION__ */
