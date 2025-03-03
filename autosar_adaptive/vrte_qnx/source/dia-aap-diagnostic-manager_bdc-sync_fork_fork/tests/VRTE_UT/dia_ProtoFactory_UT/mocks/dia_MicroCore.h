//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_MICROCORE_H_INCLUDED
#define TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_MICROCORE_H_INCLUDED

#include "gmock/gmock.h"

#include <dia_types.h>
#include <dia_EventHandler.h>
#include <dia_Factory.h>

namespace dia {

namespace ukernel {

class MicroCore
{
public:
   static MicroCore* getInstance()
   {
      if( mpInstance == nullptr )
      {
         mpInstance = new MicroCore();
      }

      return mpInstance;
   }

   static void deleteInstance()
   {
      if( mpInstance != nullptr )
      {
         delete mpInstance;
         mpInstance = nullptr;
      }
   }

   static void setExternalEventHandler( EventHandler* )
   {
   }

   tDiaResult postEvent( std::shared_ptr<Event>& )
   {
      return dia::DIA_SUCCESS;
   }

   static MicroCore* mpInstance;

   MOCK_METHOD( Factory*, getFactory, ( ), ( const ) );
   MOCK_METHOD( Factory&, getFactoryRef, ( ), ( const ) );
};

MicroCore* getInstanceOfMicroCore();
void releaseInstanceOfMicroCore();

} // namespace ukernel

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_MICROCORE_H_INCLUDED
