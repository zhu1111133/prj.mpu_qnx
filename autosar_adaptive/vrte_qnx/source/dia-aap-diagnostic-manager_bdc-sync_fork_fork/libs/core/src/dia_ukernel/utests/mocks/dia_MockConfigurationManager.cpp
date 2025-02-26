/*!
 * \file
 *
 * \brief      Mock for ConfigurationManager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include "dia_MockConfigurationManager.h"

namespace dia {

namespace ukernel {

DIA_IMPL_SINGLETON( MockConfigurationManager )

bool MockConfigurationManager::preventSingletonCreation = false;
bool MockConfigurationManager::useMockSingleton = false;

ConfigurationManager* UTgetInstanceOfConfigurationManager()
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "MockConfigurationManager::preventSingletonCreation = %u", MockConfigurationManager::preventSingletonCreation );
   DIA_TR_INF( "MockConfigurationManager::useMockSingleton = %u", MockConfigurationManager::useMockSingleton );

   if( MockConfigurationManager::preventSingletonCreation )
   {
      return nullptr;
   }

   if( MockConfigurationManager::useMockSingleton )
   {
      return MockConfigurationManager::getInstance();
   }

   return ConfigurationManager::getInstance();
}

void UTreleaseInstanceOfConfigurationManager()
{
   DIA_TR_SCOPE();

   if( MockConfigurationManager::useMockSingleton )
   {
      MockConfigurationManager::deleteInstance();
   }
   else
   {
      ConfigurationManager::deleteInstance();
   }
}

} // namespace ukernel

} // namespace dia
