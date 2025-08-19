//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGMONITORWRAPPER_H_
#define DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGMONITORWRAPPER_H_

#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/crbdiagmonitor_proxy.h>
#include <dia_DemTypes.h>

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
   CRbDiagMonitorWrapper( const CRbDiagMonitorProxy::HandleType&, dia::dem::ITC itc );

   //! dtor
   virtual ~CRbDiagMonitorWrapper();

   //! Method initMonitor triggers the application monitor to init anew via the ara::com CRbDiagMonitor service.
   void initMonitor( const bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason f_reason );

   //! Method handleControlDtcStatusChanged informs the application monitor about postControlDtcSetting re-enabling/disabling.
   void handleControlDtcStatusChanged( bool const f_dtcControlEnabled );

   //! Method getFaultDetectionCounter returns the fault detection counter from the application.
   int8_t getFaultDetectionCounter();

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
