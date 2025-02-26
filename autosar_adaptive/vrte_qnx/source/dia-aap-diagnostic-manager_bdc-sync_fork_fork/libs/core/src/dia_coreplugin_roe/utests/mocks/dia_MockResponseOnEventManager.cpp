/*!
 * \file       dia_MockResponseOnEventManager.cpp
 *
 * \brief      Mock for ResponseOnEventManager
 *
 * \details    Mock for ResponseOnEventManager
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_MockResponseOnEventManager.h"

namespace dia {

namespace roe {

bool MockResponseOnEventManager::preventSingletonCreation = false;
bool MockResponseOnEventManager::useMockSingleton         = true;

//-----------------------------------------------------------------------------

DIA_IMPL_SINGLETON_NEW( MockResponseOnEventManager )

//-----------------------------------------------------------------------------

std::shared_ptr<ResponseOnEventManager> UTgetInstanceOfResponseOnEventManager()
{
   if( MockResponseOnEventManager::useMockSingleton )
   {
      return (MockResponseOnEventManager::preventSingletonCreation) ? 0 : MockResponseOnEventManager::getInstance();
   }

   return ResponseOnEventManager::getInstance();
}

//-----------------------------------------------------------------------------

void UTreleaseInstanceOfResponseOnEventManager()
{
   if( MockResponseOnEventManager::useMockSingleton )
   {
      MockResponseOnEventManager::deleteInstance();
   }
   else
   {
      ResponseOnEventManager::deleteInstance();
   }
}

//-----------------------------------------------------------------------------

} // namespace roe

} // namespace dia
