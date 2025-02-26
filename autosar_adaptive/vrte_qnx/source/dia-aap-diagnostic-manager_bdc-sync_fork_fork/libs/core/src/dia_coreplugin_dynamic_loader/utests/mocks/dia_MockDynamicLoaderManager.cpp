/*!
 * \file
 *
 * \brief      Mock for Dynamic Loader Manager Class
 *
 * \details    Mock for Dynamic Loader Manager Class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dynamic_loader_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_MockDynamicLoaderManager.h"
#include <dia_DynamicLoaderManager.h>
#include <limits.h>

namespace dia {

namespace dynamic_loader {

bool MockDynamicLoaderManager::preventSingletonCreation { false };
bool MockDynamicLoaderManager::useMockSingleton { true };

DIA_IMPL_SINGLETON( MockDynamicLoaderManager )

//-----------------------------------------------------------------------------
dynamic_loader::DynamicLoaderManager* UTgetInstanceOfDynamicLoaderManager()
{
   if( MockDynamicLoaderManager::useMockSingleton )
   {
      return ( MockDynamicLoaderManager::preventSingletonCreation ) ? nullptr : MockDynamicLoaderManager::getInstance();
   }

   return dynamic_loader::DynamicLoaderManager::getInstance();
}

//-----------------------------------------------------------------------------

void UTreleaseInstanceOfDynamicLoaderManager()
{
   if( MockDynamicLoaderManager::useMockSingleton )
   {
      MockDynamicLoaderManager::deleteInstance();
   }
   else
   {
      dynamic_loader::DynamicLoaderManager::deleteInstance();
   }
}

/*
 * Initialize all function pointers for mocked classes of engine here
 */
void initializeMocks_DynamicLoader()
{
   // initialize mock of EngineManager
   setDynamicLoaderManagerFunctionPointers
   (
      UTgetInstanceOfDynamicLoaderManager,
      UTreleaseInstanceOfDynamicLoaderManager
   );
}

} // namespace dynamic_loader

} // namespace dia
