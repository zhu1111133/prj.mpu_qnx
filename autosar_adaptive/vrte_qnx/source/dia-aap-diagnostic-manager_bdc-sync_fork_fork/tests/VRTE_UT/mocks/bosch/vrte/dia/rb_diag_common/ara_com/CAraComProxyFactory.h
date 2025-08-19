//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_COMMON_ARA_COM_CARACOMPROXYFACTORY_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_COMMON_ARA_COM_CARACOMPROXYFACTORY_H_INCLUDED

#include <ara/com/types.h>
#include <com/Types.hpp>
#include <ara/core/future.h>
#include <ara/core/vector.h>
#include <ara/core/instance_specifier.h>
#include <memory>
#include <mock_delegatee.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_common {

namespace ara_com {

class CAraComProxyFactoryMock
   : public MockDelegatee<CAraComProxyFactoryMock>
{
public:
   static inline const char* GetMockName()
   {
      return "CAraComProxyFactoryMock";
   }

   static CAraComProxyFactoryMock& GetDelegatee()
   {
      return MockDelegatee<CAraComProxyFactoryMock>::GetDelegatee();
   }

   MOCK_METHOD( ::com::ServiceHandle, getProxyHandle, ( const ara::com::InstanceIdentifier& f_instanceIdentifier ) );
   MOCK_METHOD( ara::core::Vector<::com::ServiceHandle>, getProxyHandles, ( const ara::core::InstanceSpecifier& f_instanceSpecifier ) );

   MOCK_METHOD( ::com::ServiceHandle, getSingleProxyHandle, ( const ara::core::InstanceSpecifier& f_instanceSpecifier ) );
};

class CAraComProxyFactory
{
public:

   static ::com::ServiceHandle getProxyHandle( const ara::com::InstanceIdentifier& f_instanceIdentifier )
   {
      return CAraComProxyFactoryMock::GetDelegatee().getProxyHandle( f_instanceIdentifier );
   }

   static ara::core::Vector<::com::ServiceHandle> getProxyHandles( const ara::core::InstanceSpecifier& f_instanceSpecifier )
   {
      return CAraComProxyFactoryMock::GetDelegatee().getProxyHandles( f_instanceSpecifier );
   }

   static ::com::ServiceHandle getSingleProxyHandle( const ara::core::InstanceSpecifier& f_instanceSpecifier )
   {
      return CAraComProxyFactoryMock::GetDelegatee().getSingleProxyHandle( f_instanceSpecifier );
   }
};

} // namespace ara_com

} // namespace rb_diag_common

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // TESTS_VRTE_UT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_COMMON_ARA_COM_CARACOMPROXYFACTORY_H_INCLUDED
