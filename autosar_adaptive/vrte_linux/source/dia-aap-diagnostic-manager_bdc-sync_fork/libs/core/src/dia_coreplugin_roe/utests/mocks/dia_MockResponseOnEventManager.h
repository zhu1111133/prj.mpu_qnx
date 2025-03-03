/*!
 * \file       dia_MockResponseOnEventManager.h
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
#ifndef DIA_PLUGIN_ROE_MOCK_ROE_MANAGER_H_INCLUDED
#define DIA_PLUGIN_ROE_MOCK_ROE_MANAGER_H_INCLUDED

#include <dia_ResponseOnEventManager.h>

#include "gmock/gmock.h"  // Brings in Google Mock.

namespace dia {

namespace roe {

class MockResponseOnEventManager
   : public ResponseOnEventManager
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR_NEW( MockResponseOnEventManager );

public:

   static bool preventSingletonCreation;
   static bool useMockSingleton;

   MockResponseOnEventManager( void )
   {
   }

   virtual ~MockResponseOnEventManager()
   {
   }

public:
   MOCK_METHOD( tDiaResult, activate, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, deactivate, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, processRequest, ( ResponseOnEventEventRequest && ), ( ) );

protected:
};

std::shared_ptr<ResponseOnEventManager> UTgetInstanceOfResponseOnEventManager();
void UTreleaseInstanceOfResponseOnEventManager();

} // namespace roe

} // namespace dia

#endif // DIA_PLUGIN_ROE_MOCK_ROE_MANAGER_H_INCLUDED
