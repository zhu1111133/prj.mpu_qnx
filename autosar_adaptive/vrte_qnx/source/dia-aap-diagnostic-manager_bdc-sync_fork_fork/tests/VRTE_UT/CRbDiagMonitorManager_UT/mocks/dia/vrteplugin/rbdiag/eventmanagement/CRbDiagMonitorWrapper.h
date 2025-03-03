//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGMONITORWRAPPER_H_
#define DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGMONITORWRAPPER_H_

#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/crbdiagmonitor_proxy.h>
#include <gmock/gmock.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

using CRbDiagMonitorProxy = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::proxy::CRbDiagMonitorProxy;

//! CRbDiagMonitorWrapper encapsulates one monitor proxy handle from the ara::com CRbDiagMonitor service.
class CRbDiagMonitorWrapper
{
public:
   //! ctor
   CRbDiagMonitorWrapper( const CRbDiagMonitorProxy::HandleType& handle, dia::dem::ITC itc )
      : m_monitorProxy( handle ),
        m_itc( itc )
   {
   }

   //! dtor
   virtual ~CRbDiagMonitorWrapper()
   {
   }

   MOCK_METHOD( int8_t, getFaultDetectionCounter, ( ) );
   MOCK_METHOD( void, initMonitor, ( const bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason f_reason ) );
   MOCK_METHOD( void, handleControlDtcStatusChanged, ( bool const f_dtcControlEnabled ) );

private:
   //! Method onMonitorAction informs about status changes (failed or passed).
   void onMonitorAction();

   CRbDiagMonitorProxy m_monitorProxy;
   dia::dem::ITC       m_itc;
};

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
