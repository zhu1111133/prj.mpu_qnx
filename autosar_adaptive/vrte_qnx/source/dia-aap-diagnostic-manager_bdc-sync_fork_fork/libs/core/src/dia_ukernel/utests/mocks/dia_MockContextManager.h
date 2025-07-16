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

#ifndef DIA_MOCKCONTEXTMANAGER_H_
#define DIA_MOCKCONTEXTMANAGER_H_

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_ContextManager.h>

namespace dia {

namespace ukernel {

class MockContextManager
   : public ContextManager
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockContextManager );

public:
   static bool preventSingletonCreation;
   static bool useMockSingleton;

public:
   MockContextManager( void )
   {
   }

   virtual ~MockContextManager()
   {
   }

   MOCK_METHOD( tDiaResult, getErrorStatus, ( ), ( override, const ) );
   MOCK_METHOD0( install, tDiaResult() );
   MOCK_METHOD0( activate, tDiaResult() );
   MOCK_METHOD0( deactivate, tDiaResult() );
   MOCK_METHOD0( deinstall, tDiaResult() );
};

ContextManager* UTgetInstanceOfContextManager();
void UTreleaseInstanceOfContextManager();

} // namespace ukernel

} // namespace dia
#endif /* DIA_MOCKCONTEXTMANAGER_H_ */
