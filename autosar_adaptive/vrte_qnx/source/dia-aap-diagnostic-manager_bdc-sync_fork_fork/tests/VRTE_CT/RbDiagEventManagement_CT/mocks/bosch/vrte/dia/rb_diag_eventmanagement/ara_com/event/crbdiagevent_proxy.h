//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef RB_DIAG_EVENTMANAGEMENT_ARA_COM_EVENT_CRBDIAGEVENT_PROXY_H_INCLUDED
#define RB_DIAG_EVENTMANAGEMENT_ARA_COM_EVENT_CRBDIAGEVENT_PROXY_H_INCLUDED

#include <stdint.h>
#include <stdio.h>
#include "ara/runtime.h"
#include "ara/com/ProxyField.hpp"
#include "ara/com/types.h"
#include <com/Types.hpp>
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "mock_delegatee.h"
#include <ara/core/exception.h>

class CRbDiagEventProxyErrorDomain
   : public ara::core::ErrorDomain
{
   constexpr static ErrorDomain::IdType kId = 0x8000000000000401;
public:
   constexpr CRbDiagEventProxyErrorDomain() noexcept
      : ErrorDomain( kId )
   {
   }

   const char* Name() const noexcept override
   {
      return "CRbDiagEventProxyErrorDomain";
   }

   const char* Message( ara::core::ErrorDomain::CodeType ) const noexcept override
   {
      return "error";
   }

   void ThrowAsException( const ara::core::ErrorCode& errorCode ) const noexcept( false ) override
   {
      ara::core::ThrowOrTerminate<ara::core::Exception>( errorCode );
   }
};

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace event {

using EventStatusType = uint8_t;

namespace proxy {

namespace fields {

using EventStatus           = ara::com::ProxyField<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::EventStatusType>;
using FaultDetectionCounter = ara::com::ProxyField<int8_t>;

} // namespace fields

class CRbDiagEventProxy
{
public:

   /**
    * @brief The Proxy's HandleType.
    */
   using HandleType = ::com::ServiceHandle;

   CRbDiagEventProxy()
   {
   }

   CRbDiagEventProxy( const HandleType& f_handle )
      : instance( f_handle.GetInstanceId() )
   {
   }

   static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> FindService( ara::com::InstanceIdentifier );

   static ara::core::Result<ara::com::FindServiceHandle> StartFindService( ara::com::FindServiceHandler<CRbDiagEventProxy::HandleType> );

   static void                  StopFindService( ara::com::FindServiceHandle );
   ara::com::InstanceIdentifier instance;

   static fields::EventStatus    EventStatus;
   fields::FaultDetectionCounter FaultDetectionCounter;
};

class CRbDiagEventProxyMock
   : public MockDelegatee<CRbDiagEventProxyMock>
{
public:
   static inline const char* GetMockName()
   {
      return "CRbDiagEventProxyMock";
   }

   static CRbDiagEventProxyMock& GetDelegatee()
   {
      return MockDelegatee<CRbDiagEventProxyMock>::GetDelegatee();
   }

   MOCK_METHOD( ara::core::Result<ara::com::FindServiceHandle>, StartFindService, ( ara::com::FindServiceHandler<CRbDiagEventProxy::HandleType> ) );
   MOCK_METHOD( ara::core::Result<ara::com::ServiceHandleContainer<CRbDiagEventProxy::HandleType>>, FindService, ( ara::com::InstanceIdentifier ) );
   MOCK_METHOD( void, StopFindService, ( ara::com::FindServiceHandle ) );
};

} // namespace proxy

} // namespace event

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch


#endif /* RB_DIAG_EVENTMANAGEMENT_ARA_COM_EVENT_CRBDIAGEVENT_PROXY_H_INCLUDED */
