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
 * \\file  crbdiagmonitor_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for CRbDiagMonitor
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */

#ifndef SERVICE_CRBDIAGMONITOR_PROXY_H_INCLUDED
#define SERVICE_CRBDIAGMONITOR_PROXY_H_INCLUDED
#include "ara/com/ProxyEvent.hpp"
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/impl_type_einitmonitorreason.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/impl_type_erbdiagmonitoraction.h>
#include "ara/com/types.h"
#include <gmock/gmock.h>
#include "mock_delegatee.h"
#include <ara/core/exception.h>

class ComErrorDomain
   : public ara::core::ErrorDomain
{
   constexpr static ErrorDomain::IdType kId = 0x8000000000000401;
public:
   constexpr ComErrorDomain() noexcept
      : ErrorDomain( kId )
   {
   }

   const char* Name() const noexcept override
   {
      return "ComErrorDomain";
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

namespace monitor {

using f_reason_t = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason;

namespace proxy {

namespace events {

using M_monitorAction = ara::com::ProxyEvent<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction>;

} // namespace events

class CRbDiagMonitorProxy
{
public:
   class HandleType
   {
public:

      HandleType( ara::com::InstanceIdentifier& f_instance )
         : m_instance( f_instance )
      {
      }

      inline bool operator==( const HandleType& other ) const
      {
         if( m_instance == other.GetInstanceId() )
         {
            return true;
         }
         else
         {
            return false;
         }
      }

      const ara::com::InstanceIdentifier& GetInstanceId() const
      {
         return m_instance;
      }

private:
      const ara::com::InstanceIdentifier m_instance;
   };

   CRbDiagMonitorProxy( const HandleType& )
   {
   }

   static ara::core::Result<ara::com::FindServiceHandle> StartFindService( ara::com::FindServiceHandler<CRbDiagMonitorProxy::HandleType> handle );


   static void StopFindService( ara::com::FindServiceHandle )
   {
   }

   static std::vector<HandleType> InstanceIds;
   ara::com::InstanceIdentifier   instance;

   events::M_monitorAction m_monitorAction;

   /*methods*/
   MOCK_METHOD1( initMonitor, void (f_reason_t) );
};

class CRbDiagMonitorProxyMock
   : public MockDelegatee<CRbDiagMonitorProxyMock>
{
public:
   static inline const char* GetMockName()
   {
      return "CRbDiagMonitorProxyMock";
   }

   static CRbDiagMonitorProxyMock& GetDelegatee()
   {
      return MockDelegatee<CRbDiagMonitorProxyMock>::GetDelegatee();
   }

   MOCK_METHOD( ara::core::Result<ara::com::FindServiceHandle>, StartFindService, ( ara::com::FindServiceHandler<CRbDiagMonitorProxy::HandleType> ) );
};

} // namespace proxy

} // namespace monitor

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch


#endif
