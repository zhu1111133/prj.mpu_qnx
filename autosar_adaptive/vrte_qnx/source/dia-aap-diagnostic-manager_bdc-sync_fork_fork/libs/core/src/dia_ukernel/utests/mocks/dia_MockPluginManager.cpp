/*!
 * \file
 *
 * \brief      Mock for PluginManager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_MockPluginManager.h"

namespace dia {

namespace ukernel {

DIA_IMPL_SINGLETON( MockPluginManager )

bool MockPluginManager::preventSingletonCreation = false;

bool MockPluginManager::useMockSingleton = false;

PluginManager* UTgetInstanceOfPluginManager()
{
   if( MockPluginManager::useMockSingleton )
   {
      return ( MockPluginManager::preventSingletonCreation ) ? nullptr : MockPluginManager::getInstance();
   }

   return PluginManager::getInstance();
}

void UTreleaseInstanceOfPluginManager()
{
   DIA_TR_SCOPE();

   if( MockPluginManager::useMockSingleton )
   {
      MockPluginManager::deleteInstance();
   }
   else
   {
      PluginManager::deleteInstance();
   }
}

} // namespace ukernel

} // namespace dia
