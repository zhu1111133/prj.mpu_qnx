/*!
 * \file
 *
 * \brief      Mock for Context Manager Class
 *
 * \details    Mock for Context Manager Class
 *
 * \component  Diagnostics
 *
 * \ingroup    mocks
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include <limits.h>

#include "dia_MockContextManager.h"
#include "dia_ContextManager.h"

namespace dia {

namespace ukernel {

bool MockContextManager::preventSingletonCreation = false;

bool MockContextManager::useMockSingleton = false;

DIA_IMPL_SINGLETON( MockContextManager )

//-----------------------------------------------------------------------------
ContextManager* UTgetInstanceOfContextManager()
{
   if( MockContextManager::preventSingletonCreation )
   {
      return nullptr;
   }

   if( MockContextManager::useMockSingleton )
   {
      return MockContextManager::getInstance();
   }

   return ContextManager::getInstance();
}

//-----------------------------------------------------------------------------

void UTreleaseInstanceOfContextManager()
{
   if( MockContextManager::useMockSingleton )
   {
      MockContextManager::deleteInstance();
   }
   else
   {
      ContextManager::deleteInstance();
   }
}

} // namespace ukernel

} // namespace dia
