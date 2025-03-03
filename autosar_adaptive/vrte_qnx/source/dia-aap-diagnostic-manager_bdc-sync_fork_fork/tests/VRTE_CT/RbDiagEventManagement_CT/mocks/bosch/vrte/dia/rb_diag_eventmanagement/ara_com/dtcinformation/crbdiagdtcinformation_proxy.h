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
 * \\file  crbdiagdtcinformation_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for CRbDiagDTCInformation
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */

#ifndef SERVICE_CRBDIAGDTCINFORMATION_PROXY_H_INCLUDED
#define SERVICE_CRBDIAGDTCINFORMATION_PROXY_H_INCLUDED

#include <utility>
#include <vector>
#include <future>
#include <ara/com/types.h>
#include <ara/core/future.h>
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <ara/diag/diag_error_domain.h>
#include "ara/com/ProxyEvent.hpp"
#include <com/Types.hpp>
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "mock_delegatee.h"
#include "bosch/vrte/dia/rb_diag_eventmanagement/ara_com/dtcinformation/impl_type_dtcstatuschangedtype.h"


namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace dtcinformation {

namespace proxy {

/**
 * \brief  To separate all the events they are encapsulated in a namespace
 * called Events.
 */
namespace events {

using M_dtcStatusChanged = ara::com::ProxyEvent<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::DTCStatusChangedType>;

} // namespace events


class CRbDiagDTCInformationProxy
{
public:

   /**
    * @brief The Proxy's HandleType.
    */
   using HandleType = ::com::ServiceHandle;

   CRbDiagDTCInformationProxy()
   {
   };
   virtual ~CRbDiagDTCInformationProxy() = default;

   CRbDiagDTCInformationProxy( const HandleType& )
   {
   };

   // mock for com method
   ara::core::Future<OutputGetCurrentStatus> GetCurrentStatus( DTCType );

   ara::core::Future<OutputClear> Clear( DTCType );

   static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> FindService( ara::com::InstanceIdentifier );
   static ara::core::Result<ara::com::FindServiceHandle> StartFindService( ara::com::FindServiceHandler<CRbDiagDTCInformationProxy::HandleType> );

   static void StopFindService( ara::com::FindServiceHandle );

   // mock for com event class
   events::M_dtcStatusChanged m_dtcStatusChanged;
};

class CRbDiagDTCInformationProxyMock
   : public MockDelegatee<CRbDiagDTCInformationProxyMock>
{
public:
   static inline const char* GetMockName()
   {
      return "CRbDiagDTCInformationProxyMock";
   }

   static CRbDiagDTCInformationProxyMock& GetDelegatee()
   {
      return MockDelegatee<CRbDiagDTCInformationProxyMock>::GetDelegatee();
   }

   MOCK_METHOD( ara::core::Result<ara::com::FindServiceHandle>, StartFindService, ( ara::com::FindServiceHandler<CRbDiagDTCInformationProxy::HandleType> ) );
   MOCK_METHOD( ara::core::Future<OutputGetCurrentStatus>, GetCurrentStatus, ( DTCType ) );
   MOCK_METHOD( ara::core::Future<OutputClear>, Clear, ( DTCType ) );
   MOCK_METHOD( ara::core::Result<ara::com::ServiceHandleContainer<CRbDiagDTCInformationProxy::HandleType>>, FindService, ( ara::com::InstanceIdentifier ) );
   MOCK_METHOD( void, StopFindService, ( ara::com::FindServiceHandle ) );
};

} // namespace proxy

} // namespace dtcinformation

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch


#endif
