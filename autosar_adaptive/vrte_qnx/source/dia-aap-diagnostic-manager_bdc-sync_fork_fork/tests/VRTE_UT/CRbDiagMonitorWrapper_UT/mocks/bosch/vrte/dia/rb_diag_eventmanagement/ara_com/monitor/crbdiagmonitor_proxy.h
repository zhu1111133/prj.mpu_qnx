//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef SERVICE_CRBDIAGMONITOR_PROXY_H_INCLUDED
#define SERVICE_CRBDIAGMONITOR_PROXY_H_INCLUDED
#include <ara/com/types.h>
#include "ara/com/ProxyEvent.hpp"
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/impl_type_einitmonitorreason.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/impl_type_erbdiagmonitoraction.h>
#include <gmock/gmock.h>
#include <ara/core/future.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace monitor {

using f_reason_t = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason;

struct OutputgetMonitorFaultDetectionCounter
{
   int8_t f_fdc;
};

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
   MOCK_METHOD0( getMonitorFaultDetectionCounter, ara::core::Future<ara_com::monitor::OutputgetMonitorFaultDetectionCounter>() );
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
