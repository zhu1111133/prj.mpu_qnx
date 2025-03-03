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
#include "dia_MockDemPersistenceManager.h"
#include <dia_DemPersistenceManager.h>

namespace dia {

namespace dem {

bool
MockDemPersistenceManager::preventSingletonCreation = false;

bool
MockDemPersistenceManager::useMockSingleton = false;

DIA_IMPL_SINGLETON( MockDemPersistenceManager )

tDiaResult MockDemPersistenceManager::savePersistently( /*IPersistentObject* pObject,*/ bool /*forceMode*/ )
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS; //save(pObject,forceMode);
}

PersistenceManager* UTgetInstanceOfPersistenceManager( void )
{
   if( MockDemPersistenceManager::useMockSingleton )
   {
      return (MockDemPersistenceManager::preventSingletonCreation) ? 0 : MockDemPersistenceManager::getInstance();
   }

   return PersistenceManager::getInstance();
}

void UTreleaseInstanceOfPersistenceManager( void )
{
   if( MockDemPersistenceManager::useMockSingleton )
   {
      MockDemPersistenceManager::deleteInstance();
   }
   else
   {
      PersistenceManager::deleteInstance();
   }
}

}

}
