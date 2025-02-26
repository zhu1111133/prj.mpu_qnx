/*!
 * \file
 *
 * \brief      Mock for ApplicationStateManager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include "dia_MockApplicationStateManager.h"

namespace dia {

namespace ukernel {

DIA_IMPL_SINGLETON( MockApplicationStateManager )

bool MockApplicationStateManager::preventSingletonCreation = false;

bool MockApplicationStateManager::useMockSingleton = false;

ApplicationStateManager* UTgetInstanceOfApplicationStateManager()
{
   DIA_TR_SCOPE();

   if( MockApplicationStateManager::useMockSingleton )
   {
      return ( MockApplicationStateManager::preventSingletonCreation ) ? nullptr : MockApplicationStateManager::getInstance();
   }

   return ApplicationStateManager::getInstance();
}

ApplicationStateManager* UTgetInstanceOfApplicationStateManagerNullptr()
{
   return nullptr;
}

void UTreleaseInstanceOfApplicationStateManager()
{
   DIA_TR_SCOPE();

   if( MockApplicationStateManager::useMockSingleton )
   {
      MockApplicationStateManager::deleteInstance();
   }
   else
   {
      ApplicationStateManager::deleteInstance();
   }
}

} // namespace ukernel

} // namespace dia
