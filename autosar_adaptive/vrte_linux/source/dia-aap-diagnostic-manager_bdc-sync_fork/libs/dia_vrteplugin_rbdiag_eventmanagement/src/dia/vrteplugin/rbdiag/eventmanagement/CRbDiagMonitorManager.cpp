//! @copyright 2021-2023 Robert Bosch GmbH. All rights reserved.

#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/crbdiagmonitor_proxy.h>
#include <dia/vrteplugin/rbdiag/eventmanagement/CRbDiagMonitorManager.h>
#include <dia_core.h>
#include <dia_InterfaceManager.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

CRbDiagMonitorManager::CRbDiagMonitorManager( CEventConfigurationStorage& eventConfiguration )
   : m_eventConfiguration( eventConfiguration )
{
}

CRbDiagMonitorManager::~CRbDiagMonitorManager()
{
}

dia::tDiaResult CRbDiagMonitorManager::activate()
{
   DIA_TR_SCOPE();
   tDiaResult retCode       = dia::ukernel::setInterfaceListener<IDemEventMemoryListener>( this );
   auto       handle_result = CRbDiagMonitorProxy::StartFindService( std::bind( &CRbDiagMonitorManager::onServiceFound, this, std::placeholders::_1, std::placeholders::_2 ) );

   if( handle_result.HasValue() )
   {
      this->m_findServiceHandle = handle_result.Value();
   }
   else
   {
      retCode = dia::DIA_FAILED;
   }

   return retCode;
}

dia::tDiaResult CRbDiagMonitorManager::deactivate()
{
   DIA_TR_SCOPE();
   (void) dia::ukernel::unsetInterfaceListener<IDemEventMemoryListener>( this );
   CRbDiagMonitorProxy::StopFindService( m_findServiceHandle );
   std::lock_guard<std::mutex> lock( m_MonitorMutex );

   m_monitors.clear();

   return dia::DIA_SUCCESS;
}

void CRbDiagMonitorManager::onServiceFound( ara::com::ServiceHandleContainer<CRbDiagMonitorProxy::HandleType> handles, ara::com::FindServiceHandle )
{
   DIA_TR_SCOPE();
   std::lock_guard<std::mutex> lock( m_MonitorMutex );

   for( const auto& handle : handles )
   {
      auto instanceIdentifier = handle.GetInstanceId();
      auto instance_id        = std::string( instanceIdentifier.ToString().data(), instanceIdentifier.ToString().size() );

      DIA_TR_INF( "instance_id: %s", instance_id );
      auto it = m_monitors.find( instance_id );

      if( it == m_monitors.end() )
      {
         std::unique_ptr<CRbDiagMonitorWrapper> monitor;
         ara::core::Optional<dia::dem::ITC>     itc = m_eventConfiguration.getItcByMonitorIdentifier( instanceIdentifier );

         if( itc.has_value() )
         {
            DIA_TR_INF( "itc: %d", *itc );
            monitor = std::make_unique<CRbDiagMonitorWrapper>( handle, *itc );
         }
         else
         {
            DIA_TR_ERR( "Found instance identifier %s but is not mapped in the configuration", instance_id );
         }
         m_monitors.emplace( instance_id, std::move( monitor ) );
      }
      else
      {
         DIA_DBG_TR_INF( "id already known" );
      }
   }
}

void CRbDiagMonitorManager::onEventMemoryClear( const uint16_t )
{
   DIA_TR_SCOPE();
   const auto f_reason = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason::kClear;

   for( auto& monitorWrapper : m_monitors )
   {
      if( monitorWrapper.second )
      {
         monitorWrapper.second->initMonitor( f_reason );
      }
      else
      {
         DIA_TR_WRN( "m_monitors map holds nullptr value" );
      }
   }
}

void CRbDiagMonitorManager::onEventMemoryClear( const uint16_t, std::vector<std::shared_ptr<const dem::EventRecord>>& f_eventRecords )
{
   DIA_TR_SCOPE();
   const auto f_reason = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason::kClear;

   for( auto& eventRecordPtr : f_eventRecords )
   {
      auto                             itc               = eventRecordPtr->getITC();
      ara::core::Optional<std::string> monitorIdentifier = m_eventConfiguration.getMonitorIdentifierByItc( itc );

      if( monitorIdentifier.has_value() )
      {
         DIA_TR_INF( "monitorIdentifier: %s", *monitorIdentifier );

         auto it = m_monitors.find( *monitorIdentifier );

         if( it != m_monitors.end() )
         {
            if( it->second )
            {
               it->second->initMonitor( f_reason );
            }
            else
            {
               DIA_TR_WRN( "m_monitors map holds nullptr value" );
            }
         }
         else
         {
            DIA_TR_INF( "The monitorIdentifier is not present in the map" );
         }
      }
      else
      {
         DIA_TR_WRN( "monitoridentifier for given itc not available" );
      }
   }
}

void CRbDiagMonitorManager::onSetControlDTC( const uint8_t f_controlType, const uint8_t f_prevControlType )
{
   DIA_TR_SCOPE();

   if( ( f_controlType == dem::DTC_CONTROL_ON ) && ( f_prevControlType == dem::DTC_CONTROL_OFF ) )
   {
      DIA_TR_INF( "Call handleControlDtcStatusChanged for all events due to Control DTC reenabling\n" );

      for( auto& monitorWrapper : m_monitors )
      {
         if( monitorWrapper.second )
         {
            DIA_TR_INF( "instance_id: %s", monitorWrapper.first );

            monitorWrapper.second->handleControlDtcStatusChanged( true );
         }
         else
         {
            DIA_TR_WRN( "m_monitors map holds nullptr value" );
         }
      }
   }
   else if( ( f_prevControlType == dem::DTC_CONTROL_ON ) && ( f_controlType == dem::DTC_CONTROL_OFF ) )
   {
      DIA_TR_INF( "Call handleControlDtcStatusChanged for all events as Control DTC is disabled\n" );

      for( auto& monitorWrapper : m_monitors )
      {
         if( monitorWrapper.second )
         {
            DIA_TR_INF( "instance_id: %s", monitorWrapper.first );

            monitorWrapper.second->handleControlDtcStatusChanged( false );
         }
         else
         {
            DIA_TR_WRN( "m_monitors map holds nullptr value" );
         }
      }
   }
}

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
