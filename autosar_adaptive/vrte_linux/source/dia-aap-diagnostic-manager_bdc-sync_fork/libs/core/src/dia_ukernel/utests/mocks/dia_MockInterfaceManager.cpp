/*!
 * \file
 *
 * \brief      Mock for InterfaceManager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_MockInterfaceManager.h"

namespace dia {

namespace ukernel {

DIA_IMPL_SINGLETON( MockInterfaceManager )

bool MockInterfaceManager::preventSingletonCreation { false };
bool MockInterfaceManager::useMockSingleton { false };

InterfaceManager* UTgetInstanceOfInterfaceManager()
{
   DIA_TR_SCOPE();

   if( MockInterfaceManager::useMockSingleton )
   {
      return ( MockInterfaceManager::preventSingletonCreation ) ? nullptr : MockInterfaceManager::getInstance();
   }

   return InterfaceManager::getInstance();
}

void UTreleaseInstanceOfInterfaceManager()
{
   DIA_TR_SCOPE();

   if( MockInterfaceManager::useMockSingleton )
   {
      MockInterfaceManager::deleteInstance();
   }
   else
   {
      InterfaceManager::deleteInstance();
   }
}

} // namespace ukernel

} // namespace dia
