/*!
 * \file
 *
 * \brief      Mock for AdapterManager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_MockAdapterManager.h"

namespace dia {

namespace ukernel {

DIA_IMPL_SINGLETON( MockAdapterManager )

bool MockAdapterManager::preventSingletonCreation = false;

bool MockAdapterManager::useMockSingleton = false;

AdapterManager* UTgetInstanceOfAdapterManager()
{
   DIA_TR_SCOPE();

   if( MockAdapterManager::preventSingletonCreation )
   {
      return nullptr;
   }

   if( MockAdapterManager::useMockSingleton )
   {
      return MockAdapterManager::getInstance();
   }

   return AdapterManager::getInstance();
}

void UTreleaseInstanceOfAdapterManager()
{
   DIA_TR_SCOPE();

   if( MockAdapterManager::useMockSingleton )
   {
      MockAdapterManager::deleteInstance();
   }
   else
   {
      AdapterManager::deleteInstance();
   }
}

} // namespace ukernel

} // namespace dia
