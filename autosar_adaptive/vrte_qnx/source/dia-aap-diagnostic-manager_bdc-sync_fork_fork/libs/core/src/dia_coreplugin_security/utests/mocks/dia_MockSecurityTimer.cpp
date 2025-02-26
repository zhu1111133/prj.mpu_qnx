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
 * \copyright  (c) 2016-2021 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_MockSecurityTimer.h"
#include <dia_SecurityTimer.h>

namespace dia {

namespace security {

bool
MockSecurityTimer::preventSingletonCreation = false;

bool
MockSecurityTimer::useMockSingleton = false;

DIA_IMPL_SINGLETON( MockSecurityTimer )

SecurityTimer* UTgetInstanceOfSecurityTimer()
{
   if( MockSecurityTimer::useMockSingleton )
   {
      return (MockSecurityTimer::preventSingletonCreation) ? 0 : MockSecurityTimer::getInstance();
   }

   return SecurityTimer::getInstance();
}

void UTreleaseInstanceOfSecurityTimer()
{
   if( MockSecurityTimer::useMockSingleton )
   {
      MockSecurityTimer::deleteInstance();
   }
   else
   {
      SecurityTimer::deleteInstance();
   }
}

} // namespace security

} // namespace dia
