#ifndef LIBS_DIA_INTERFACEMANAGER
#define LIBS_DIA_INTERFACEMANAGER

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include <mock_delegatee.h>

namespace dia {

using tDiaResult = uint32_t;

namespace ukernel {

class TesterInterfaceManagerMock
   : public MockDelegatee<TesterInterfaceManagerMock>
{
public:
   static inline const char* GetMockName()
   {
      return "TesterInterfaceManagerMock";
   }

   static TesterInterfaceManagerMock& GetDelegatee()
   {
      return MockDelegatee<TesterInterfaceManagerMock>::GetDelegatee();
   }

   MOCK_METHOD( tDiaResult, unsetInterfaceListener, ( ) );
   MOCK_METHOD( tDiaResult, setInterface, ( ) );
};

template<class _T> tDiaResult unsetInterfaceListener( _T* f_interface )
{
   (void) f_interface;

   return TesterInterfaceManagerMock::GetDelegatee().unsetInterfaceListener();
}

template<class _T> tDiaResult setInterface( _T* f_interface )
{
   (void) f_interface;

   return TesterInterfaceManagerMock::GetDelegatee().setInterface();
}

} // ukernel

} // dia

#endif /* LIBS_DIA_INTERFACEMANAGER */