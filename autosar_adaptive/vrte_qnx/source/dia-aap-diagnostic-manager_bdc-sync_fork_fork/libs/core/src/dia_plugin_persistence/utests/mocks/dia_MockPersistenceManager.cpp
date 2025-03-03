/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_plugin_persistence_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_MockPersistenceManager.h"
#include <dia_PersistenceManager.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace persistence {

bool
MockPersistenceManager::preventSingletonCreation = false;

bool
MockPersistenceManager::useMockSingleton = false;

DIA_IMPL_SINGLETON( MockPersistenceManager )

tDiaResult MockPersistenceManager::savePersistently( /*IPersistentObject* pObject,*/ bool /*forceMode*/ )
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS; //save(pObject,forceMode);
}

PersistenceManager* UTgetInstanceOfPersistenceManager( void )
{
   if( MockPersistenceManager::useMockSingleton )
   {
      return (MockPersistenceManager::preventSingletonCreation) ? 0 : MockPersistenceManager::getInstance();
   }

   return PersistenceManager::getInstance();
}

void UTreleaseInstanceOfPersistenceManager( void )
{
   if( MockPersistenceManager::useMockSingleton )
   {
      MockPersistenceManager::deleteInstance();
   }
   else
   {
      PersistenceManager::deleteInstance();
   }
}

} // namespace persistence

} // namespace dia
