/*!
 * \file
 *
 * \brief      Mock for Engine Manager Class
 *
 * \details    Mock for Engine Manager Class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2014-2019 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>

#include "dia_MockEngineManager.h"
#include "dia_EngineManager.h"

namespace dia {

namespace engine {

bool
MockEngineManager::preventSingletonCreation = false;

bool
MockEngineManager::useMockSingleton = true;

DIA_IMPL_SINGLETON( MockEngineManager )

//-----------------------------------------------------------------------------
EngineManager* UTgetInstanceOfEngineManager()
{
   if( MockEngineManager::useMockSingleton )
   {
      return (MockEngineManager::preventSingletonCreation) ? 0 : MockEngineManager::getInstance();
   }

   return EngineManager::getInstance();
}

//-----------------------------------------------------------------------------

void UTreleaseInstanceOfEngineManager()
{
   if( MockEngineManager::useMockSingleton )
   {
      MockEngineManager::deleteInstance();
   }
   else
   {
      EngineManager::deleteInstance();
   }
}

} // namespace engine

} // namespace dia
