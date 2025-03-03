/*!
 * \file
 *
 * \brief      Mock for EcuReset Manager Class
 *
 * \details    Mock for EcuReset Manager Class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_MockEcuResetManager.h"
#include <dia_EcuResetManager.h>
#include <limits.h>

namespace dia {

namespace ecureset {

bool MockEcuResetManager::preventSingletonCreation = false;
bool MockEcuResetManager::useMockSingleton         = true;

DIA_IMPL_SINGLETON( MockEcuResetManager )

//-----------------------------------------------------------------------------
ecureset::EcuResetManager* UTgetInstanceOfEcuResetManager()
{
   if( MockEcuResetManager::useMockSingleton )
   {
      return (MockEcuResetManager::preventSingletonCreation) ? 0 : MockEcuResetManager::getInstance();
   }

   return ecureset::EcuResetManager::getInstance();
}

//-----------------------------------------------------------------------------

void UTreleaseInstanceOfEcuResetManager()
{
   if( MockEcuResetManager::useMockSingleton )
   {
      MockEcuResetManager::deleteInstance();
   }
   else
   {
      ecureset::EcuResetManager::deleteInstance();
   }
}

} // namespace ecureset

} // namespace dia
