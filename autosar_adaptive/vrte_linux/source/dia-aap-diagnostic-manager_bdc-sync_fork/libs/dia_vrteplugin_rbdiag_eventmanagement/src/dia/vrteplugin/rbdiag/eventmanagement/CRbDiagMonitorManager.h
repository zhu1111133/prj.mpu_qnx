/*!
 * \file
 *
 * \brief CRbDiagMonitorManager class header
 *
 * \copyright (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGMONITORMANAGER_H_
#define DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGMONITORMANAGER_H_

#include <dia_IDemEventMemoryListener.h>
#include <dia/vrteplugin/rbdiag/eventmanagement/CEventConfigurationStorage.h>
#include <dia/vrteplugin/rbdiag/eventmanagement/CRbDiagMonitorWrapper.h>
#include <memory>
#include <mutex>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace monitor {

namespace proxy {

class CRbDiagMonitorProxy;     // forward declaration to avoid header include

}

}

}

}

}

}

}

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

using CRbDiagMonitorProxy = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::proxy::CRbDiagMonitorProxy;

//! CRbDiagMonitorManager manages all monitors of all applications in a private map.
class CRbDiagMonitorManager
   : private dem::IDemEventMemoryListener
{
public:
   //! ctor
   CRbDiagMonitorManager( CEventConfigurationStorage& eventConfiguration );

   //! dtor
   ~CRbDiagMonitorManager() override;

   //! Method activate is called in activation phase of plugin CVrtePluginRbDiagEventManagement to trigger
   //! creation of wrappers for all applicatoin monitors and register to monitor and DEM events.
   dia::tDiaResult activate();

   //! Method deactivate is called in deactivation phase of plugin CVrtePluginRbDiagEventManagement to unregister and clean up.
   dia::tDiaResult deactivate();

private:
   //! see IDemEventMemoryListener::onEventMemoryClear
   virtual void onEventMemoryClear( const uint16_t f_memId ) override;

   //! see IDemEventMemoryListener::onEventMemoryClear
   virtual void onEventMemoryClear( const uint16_t f_memId, std::vector<std::shared_ptr<const dem::EventRecord>>& f_eventRecords ) override;

   //! see IDemEventMemoryListener::onSetControlDTC
   virtual void onSetControlDTC( const uint8_t f_controlType, const uint8_t f_prevControlType ) override;

   //! ara::com CRbDiagMonitorProxy service found call back method
   void onServiceFound( std::vector<CRbDiagMonitorProxy::HandleType> handles, ara::com::FindServiceHandle startFindServiceHandle );

   // TODO void InitMonitorForDTC( const bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason, std::list<uint32_t>& );
   // TODO void InitMonitorForAllEvents( const bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason );

   CEventConfigurationStorage&                                   m_eventConfiguration;
   std::map<std::string, std::unique_ptr<CRbDiagMonitorWrapper>> m_monitors;
   ara::com::FindServiceHandle                                   m_findServiceHandle;
   std::mutex                                                    m_MonitorMutex;
};

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
