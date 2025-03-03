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
#include <ara/com/types.h>
#include "ara/com/ProxyEvent.hpp"
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/impl_type_einitmonitorreason.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/impl_type_erbdiagmonitoraction.h>
#include <gmock/gmock.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace monitor {

using f_reason_t = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason;

namespace proxy {

/**
 * \brief  To separate all the events they are encapsulated in a namespace
 * called Events.
 */
namespace events {

using M_monitorAction = ara::com::ProxyEvent<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction>;

} // namespace events

class CRbDiagMonitorProxy
{
public:


   /**
    * brief : Implementation is platform vendor specific
    *
    * A HandleType must contain the information that is needed to create a proxy.
    * This information shall be hidden.
    * Since the platform vendor is responsible for creation of handles, the
    * ctor signature is not given as it is not of interest to the user.
    */
   class HandleType
   {
public:

      HandleType( const ara::com::InstanceIdentifier& f_instance )
         : m_instance( f_instance )
      {
      }

private:
      const ara::com::InstanceIdentifier m_instance;
   };
   CRbDiagMonitorProxy( const HandleType& )
   {
   }

   /*events*/
   events::M_monitorAction m_monitorAction;

   /*methods*/
   MOCK_METHOD1( initMonitor, void (f_reason_t) );
   MOCK_METHOD1( handleControlDtcStatusChanged, void (bool) );
};

} // namespace proxy

} // namespace monitor

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch


#endif
