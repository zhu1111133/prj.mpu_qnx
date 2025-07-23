/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security_UT
 *
 * \copyright  (c) 2013-2021 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>

#include "dia_MockSecurityManager.h"
#include <dia_SecurityManager.h>

namespace dia {

namespace security {

bool
MockSecurityManager::preventSingletonCreation = false;

bool
MockSecurityManager::useMockSingleton = true;

DIA_IMPL_SINGLETON( MockSecurityManager )

SecurityManager* UTgetInstanceOfSecurityManager()
{
   if( MockSecurityManager::useMockSingleton )
   {
      return (MockSecurityManager::preventSingletonCreation) ? 0 : MockSecurityManager::getInstance();
   }

   return SecurityManager::getInstance();
}

void UTreleaseInstanceOfSecurityManager()
{
   if( MockSecurityManager::useMockSingleton )
   {
      MockSecurityManager::deleteInstance();
   }
   else
   {
      SecurityManager::deleteInstance();
   }
}

} // namespace security

} // namespace dia
