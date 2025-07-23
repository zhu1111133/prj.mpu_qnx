/*!
 * \file       CAraComProxyFactory.h
 *
 * \brief      Mock implementation CAraComProxyFactory Class
 *
 * \details    Provides mocked implementation of CAraComProxyFactory
 *
 * \component  Diagnostics
 *
 * \ingroup    rb-diag
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef MOCKS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CARACOMPROXYFACTORY_H_
#define MOCKS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CARACOMPROXYFACTORY_H_

#include <ara/com/types.h>
#include <com/Types.hpp>
#include <ara/core/future.h>
#include <memory>
#include <mock_delegatee.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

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
   MOCK_METHOD( ara::core::Future<::com::ServiceHandle>, getProxyHandleAsync, ( const ara::com::InstanceIdentifier& f_instanceIdentifier ) );
};

class CAraComProxyFactory
{
public:

   static ::com::ServiceHandle getProxyHandle( const ara::com::InstanceIdentifier& f_instanceIdentifier )
   {
      return CAraComProxyFactoryMock::GetDelegatee().getProxyHandle( f_instanceIdentifier );
   }

   static ara::core::Future<::com::ServiceHandle> getProxyHandleAsync( const ara::com::InstanceIdentifier& f_instanceIdentifier ) noexcept
   {
      return CAraComProxyFactoryMock::GetDelegatee().getProxyHandleAsync( f_instanceIdentifier );
   }
};

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // MOCKS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CARACOMPROXYFACTORY_H_
