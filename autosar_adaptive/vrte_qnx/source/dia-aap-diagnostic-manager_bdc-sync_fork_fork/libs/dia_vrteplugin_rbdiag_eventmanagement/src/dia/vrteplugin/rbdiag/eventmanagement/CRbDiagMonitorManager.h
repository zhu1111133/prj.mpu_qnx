//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_SRC_DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGMONITORMANAGER_H_INCLUDED
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_SRC_DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGMONITORMANAGER_H_INCLUDED

#include <dia_IDemEventMemoryListener.h>
#include <dia/vrteplugin/rbdiag/eventmanagement/CEventConfigurationStorage.h>
#include <dia/vrteplugin/rbdiag/eventmanagement/CRbDiagMonitorWrapper.h>
#include <ara/core/string.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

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
   virtual void onSetControlDTC( uint16_t const f_memId, const uint8_t f_controlType, const uint8_t f_prevControlType ) override;

   //! see IDemEventMemoryListener::onGetFaultDetectionCounter
   virtual void onGetFaultDetectionCounter( dem::EventRecord const* f_eventRecord_p, int8_t& f_outFDC ) override;

   //! Method to extract and return the monitor from a given event record
   CRbDiagMonitorWrapper* getMonitorFromEventRecord( const dem::EventRecord* f_eventRecord_p ) const;

   //! Method to create monitor proxies for all com service handles
   void createMonitorProxies();

   //! Reference to configuration
   CEventConfigurationStorage& m_eventConfiguration;

   //! Mapping instance specifier to monitor wrapper. std::less<> is used here to allow find() to compare String and StringView
   std::map<ara::core::String, std::unique_ptr<CRbDiagMonitorWrapper>, std::less< >> m_monitors;
};

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_SRC_DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGMONITORMANAGER_H_INCLUDED
