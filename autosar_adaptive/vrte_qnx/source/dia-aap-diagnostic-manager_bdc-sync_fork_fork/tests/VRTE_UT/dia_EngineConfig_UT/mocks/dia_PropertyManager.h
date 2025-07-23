//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_ENGINECONFIG_UT_MOCKS_DIA_PROPERTYMANAGER_H_INCLUDED
#define TESTS_VRTE_UT_DIA_ENGINECONFIG_UT_MOCKS_DIA_PROPERTYMANAGER_H_INCLUDED

#include "dia_core.h"
#include "gmock/gmock.h"
#include <mock_delegatee.h>

namespace dia {

namespace props {

class PropertyManager
{
public:
   virtual ~PropertyManager()
   {
   }

   MOCK_METHOD( dia::tDiaResult, setProperty, ( uint32_t gmock_a0, uint16_t gmock_a1 ) );
};

class PropertyManagerMock
   : public MockDelegatee<PropertyManagerMock>
{
public:
   virtual ~PropertyManagerMock()
   {
   }

   static inline const char* GetMockName()
   {
      return "PropertyManagerMock";
   }

   static props::PropertyManagerMock& GetDelegatee()
   {
      return MockDelegatee<props::PropertyManagerMock>::GetDelegatee();
   }

   MOCK_METHOD( props::PropertyManager*, getInstanceOfPropertyManager, ( ) );
};

extern PropertyManager* getInstanceOfPropertyManager();

} // namespace props

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_ENGINECONFIG_UT_MOCKS_DIA_PROPERTYMANAGER_H_INCLUDED
