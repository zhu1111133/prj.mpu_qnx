//! @copyright 2019-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_UKERNEL_DIA_INTERFACEMANAGER_H_
#define TESTS_VRTE_UT_MOCKS_UKERNEL_DIA_INTERFACEMANAGER_H_

#include <dia_types.h>
#include <mock_delegatee.h>

namespace dia {

namespace ukernel {

template<typename _T>
class InterfaceManagerMock
   : public MockDelegatee<InterfaceManagerMock<_T>>
{
public:
   static inline const char* GetMockName()
   {
      return "InterfaceManagerMock";
   }

   static InterfaceManagerMock& GetDelegatee()
   {
      return MockDelegatee<InterfaceManagerMock<_T>>::GetDelegatee();
   }

   MOCK_METHOD( tDiaResult, queryInterface, ( _T * * ) );
   MOCK_METHOD( tDiaResult, setInterface, ( _T* ) );
   MOCK_METHOD( tDiaResult, setInterfaceListener, ( _T* ) );
   MOCK_METHOD( tDiaResult, unsetInterfaceListener, ( _T* ) );
};

template<class _T>
tDiaResult queryInterface( _T** f_interface )
{
   return InterfaceManagerMock<_T>::GetDelegatee().queryInterface( f_interface );
}

template<class _T>
tDiaResult setInterfaceListener( _T* f_interface )
{
   return InterfaceManagerMock<_T>::GetDelegatee().setInterfaceListener( f_interface );
}

template<class _T>
tDiaResult unsetInterfaceListener( _T* f_interface )
{
   return InterfaceManagerMock<_T>::GetDelegatee().unsetInterfaceListener( f_interface );
}

template<class _T>
tDiaResult setInterface( _T* f_interface )
{
   return InterfaceManagerMock<_T>::GetDelegatee().setInterface( f_interface );
}

} // namespace ukernel

} // namespace dia

#endif // include protection
