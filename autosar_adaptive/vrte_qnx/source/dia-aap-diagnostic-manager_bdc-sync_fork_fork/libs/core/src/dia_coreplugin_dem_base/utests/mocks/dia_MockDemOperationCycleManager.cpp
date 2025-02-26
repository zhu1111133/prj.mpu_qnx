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
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_MockDemOperationCycleManager.h>

// 3rd library headers


// C++ standard library headers


namespace dia {

namespace dem {

DIA_IMPL_SINGLETON( MockDemOperationCycleManager )

bool MockDemOperationCycleManager::preventSingletonCreation = false;

bool MockDemOperationCycleManager::useMockSingleton = false;

// ------------------------------------------------------------------------------------------------

DemOperationCycleManager* UTgetInstanceOfDemOperationCycleManager()
{
   DIA_TR_SCOPE();

   if( MockDemOperationCycleManager::preventSingletonCreation )
   {
      DIA_TR_INF( "MockDemOperationCycleManager == nullptr" );
      return nullptr;
   }

   if( MockDemOperationCycleManager::useMockSingleton )
   {
      DIA_TR_INF( "MockDemOperationCycleManager::getInstance" );
      return MockDemOperationCycleManager::getInstance();
   }

   return DemOperationCycleManager::getInstance();
}

// ------------------------------------------------------------------------------------------------

void UTreleaseInstanceOfDemOperationCycleManager()
{
   DIA_TR_SCOPE();

   if( MockDemOperationCycleManager::useMockSingleton )
   {
      MockDemOperationCycleManager::deleteInstance();
   }
   else
   {
      DemOperationCycleManager::deleteInstance();
   }
}

// ------------------------------------------------------------------------------------------------

} // namespace dem

} // namespace dia
