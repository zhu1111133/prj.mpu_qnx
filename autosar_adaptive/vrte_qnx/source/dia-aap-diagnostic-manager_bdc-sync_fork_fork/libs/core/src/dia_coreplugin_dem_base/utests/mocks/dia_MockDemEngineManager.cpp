/*!
 * \file
 *
 * \brief      Mock for DemEngine Manager Class
 *
 * \details    Mock for DemEngine Manager Class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>

#include "dia_MockDemEngineManager.h"
#include "dia_DemEngineManager.h"

namespace dia {

namespace dem {

bool
MockDemEngineManager::preventSingletonCreation = false;

bool
MockDemEngineManager::useMockSingleton = true;

DIA_IMPL_SINGLETON( MockDemEngineManager )

//-----------------------------------------------------------------------------
DemEngineManager* UTgetInstanceOfDemEngineManager()
{
   if( MockDemEngineManager::useMockSingleton )
   {
      return (MockDemEngineManager::preventSingletonCreation) ? 0 : MockDemEngineManager::getInstance();
   }

   return DemEngineManager::getInstance();
}

//-----------------------------------------------------------------------------

void UTreleaseInstanceOfDemEngineManager()
{
   if( MockDemEngineManager::useMockSingleton )
   {
      MockDemEngineManager::deleteInstance();
   }
   else
   {
      DemEngineManager::deleteInstance();
   }
}

} // namespace dem

} // namespace dia
