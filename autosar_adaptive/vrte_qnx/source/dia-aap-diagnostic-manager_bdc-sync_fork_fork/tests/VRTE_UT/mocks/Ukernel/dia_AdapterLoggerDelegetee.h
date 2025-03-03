//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_UKERNEL_DIA_ADAPTERLOGGERDELEGETEE_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_UKERNEL_DIA_ADAPTERLOGGERDELEGETEE_H_INCLUDED

#include "mock_delegatee.h"
#include <gmock/gmock.h>

namespace dia {

namespace ukernel {

class AdapterLoggerMock
   : public MockDelegatee<AdapterLoggerMock>
{
public:
   static inline const char* GetMockName()
   {
      return "AdapterLoggerMock";
   }

   static AdapterLoggerMock& GetDelegatee()
   {
      return MockDelegatee<AdapterLoggerMock>::GetDelegatee();
   }

   MOCK_METHOD( bool, getLogTimestamp, ( ) );
};

} // ukernel

} // dia

#endif // TESTS_VRTE_UT_MOCKS_UKERNEL_DIA_ADAPTERLOGGERDELEGETEE_H_INCLUDED
