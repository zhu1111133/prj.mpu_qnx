/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#include <limits.h>
#include "dia_MockDemEventMemoryManager.h"

namespace dia {

namespace dem {

bool MockDemEventMemoryManager::preventSingletonCreation { false };
bool MockDemEventMemoryManager::useMockSingleton { false };

// ----------------------------------------------------------------------------------------------------------------- //

DIA_IMPL_SINGLETON( MockDemEventMemoryManager )

// ----------------------------------------------------------------------------------------------------------------- //

EventMemoryManager* UTgetInstanceOfEventMemoryManagerNullptr()
{
   return nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

EventMemoryManager* UTgetInstanceOfEventMemoryManager()
{
   if( MockDemEventMemoryManager::useMockSingleton )
   {
      return ( MockDemEventMemoryManager::preventSingletonCreation ) ? 0 : MockDemEventMemoryManager::getInstance();
   }

   return EventMemoryManager::getInstance();
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTreleaseInstanceOfEventMemoryManager()
{
   if( MockDemEventMemoryManager::useMockSingleton )
   {
      MockDemEventMemoryManager::deleteInstance();
   }
   else
   {
      EventMemoryManager::deleteInstance();
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace dem

} // namespace dia
