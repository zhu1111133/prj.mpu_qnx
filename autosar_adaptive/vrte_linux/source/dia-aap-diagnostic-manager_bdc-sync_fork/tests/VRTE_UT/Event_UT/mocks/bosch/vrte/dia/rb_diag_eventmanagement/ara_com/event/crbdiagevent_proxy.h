/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 */
/**
 * \\file  crbdiagevent_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for CRbDiagEvent
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */

#ifndef RB_DIAG_EVENTMANAGEMENT_ARA_COM_EVENT_CRBDIAGEVENT_PROXY_H_INCLUDED
#define RB_DIAG_EVENTMANAGEMENT_ARA_COM_EVENT_CRBDIAGEVENT_PROXY_H_INCLUDED

#include <stdint.h>
#include <stdio.h>
#include <vector>
#include <string>
#include "ara/runtime.h"
#include "ara/com/ProxyField.hpp"
#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/event/impl_type_eventstatustype.h"
#include "ara/com/types.h"
#include <com/Types.hpp>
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

namespace proxy {

namespace fields {

using EventStatus           = ara::com::ProxyField<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::EventStatusType>;
using FaultDetectionCounter = ara::com::ProxyField<int8_t>;

} // namespace fields

class CRbDiagEventProxy
{
public:
   using HandleType = ::com::ServiceHandle;

   explicit CRbDiagEventProxy( const HandleType& )
   {
   }

   static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> FindService(
      ara::com::InstanceIdentifier instance =
      ara::com::InstanceIdentifier::Any );

   static ara::core::Result<ara::com::FindServiceHandle> StartFindService(
      ara::com::FindServiceHandler<CRbDiagEventProxy::HandleType> handler,
      ara::com::InstanceIdentifier                                instance =
      ara::com::InstanceIdentifier::Any );

   static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> FindService(
      ara::core::InstanceSpecifier specifier );

   static ara::core::Result<ara::com::FindServiceHandle> StartFindService(
      ara::com::FindServiceHandler<CRbDiagEventProxy::HandleType> handler,
      ara::core::InstanceSpecifier                                specifier );

   static void StopFindService( ara::com::FindServiceHandle handle );

   fields::EventStatus           EventStatus;
   fields::FaultDetectionCounter FaultDetectionCounter;
private:

   static void StartFindServiceCallbackHandler(
      ara::com::ServiceHandleContainer<ara::com::InstanceIdentifier> svHandleContainer,
      ara::com::FindServiceHandle                                    handle );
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

   MOCK_METHOD( ara::core::Result<ara::com::ServiceHandleContainer<CRbDiagEventProxy::HandleType>>, FindService, ( ara::core::InstanceSpecifier specifier ) );
   MOCK_METHOD( ara::core::Result<ara::com::FindServiceHandle>, StartFindService, ( ara::com::FindServiceHandler<CRbDiagEventProxy::HandleType> handler,
                                                                                    ara::core::InstanceSpecifier specifier ) );
   MOCK_METHOD( void, StopFindService, ( ara::com::FindServiceHandle handle ) );
   MOCK_METHOD( void, StartFindServiceCallbackHandler, ( ara::com::ServiceHandleContainer<ara::com::InstanceIdentifier> svHandleContainer,
                                                         ara::com::FindServiceHandle handle ) );
};

} // namespace proxy

} // namespace event

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch


#endif /* RB_DIAG_EVENTMANAGEMENT_ARA_COM_EVENT_CRBDIAGEVENT_PROXY_H_INCLUDED */
