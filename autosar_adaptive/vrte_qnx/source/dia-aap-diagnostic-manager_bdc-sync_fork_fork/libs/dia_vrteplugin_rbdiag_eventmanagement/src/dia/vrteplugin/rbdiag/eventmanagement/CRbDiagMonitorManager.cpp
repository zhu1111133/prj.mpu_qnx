//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "CRbDiagMonitorManager.h"
#include <dia_core.h>
#include <dia_InterfaceManager.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

// Anonymous
namespace {

using bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason;

}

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
   tDiaResult retCode { dia::ukernel::setInterfaceListener<IDemEventMemoryListener>( this ) };

   if( dia::DIA_FAILED == retCode )
   {
      return retCode;
   }
   createMonitorProxies();

   return retCode;
}

dia::tDiaResult CRbDiagMonitorManager::deactivate()
{
   DIA_TR_SCOPE();
   (void) dia::ukernel::unsetInterfaceListener<IDemEventMemoryListener>( this );

   m_monitors.clear();

   return dia::DIA_SUCCESS;
}

void CRbDiagMonitorManager::createMonitorProxies()
{
   DIA_TR_SCOPE();

   for( auto handle : m_eventConfiguration.getMonitorHandles() )
   {
      ara::core::String instanceId { std::move( std::string( handle.GetInstanceId() ) ) };

      DIA_TR_DBG( "instance_id: %s", instanceId.c_str() );
      auto it { m_monitors.find( instanceId ) };

      if( it == m_monitors.end() )
      {
         auto config { m_eventConfiguration.getConfig( instanceId ) };

         if( config != nullptr )
         {
            DIA_TR_DBG( "itc: %x", config->itc() );
            m_monitors.emplace( instanceId, std::move( std::make_unique<CRbDiagMonitorWrapper>( handle, config->itc() ) ) );
         }
         else
         {
            DIA_TR_ERR( "Instance identifier %s is not mapped in the configuration", instanceId.c_str() );
         }
      }
      else
      {
         DIA_TR_INF( "id already known" );
      }
   }
}

void CRbDiagMonitorManager::onEventMemoryClear( const uint16_t f_memId )
{
   DIA_TR_SCOPE();

   // trading off run time is fine here as the method is seldomly called.
   for(auto& monitor : m_monitors )
   {
      if( monitor.second == nullptr )
      {
         continue;
      }
      auto config { m_eventConfiguration.getConfig( monitor.first ) };

      if( ( nullptr == config ) || ( config->memoryId() != f_memId ) )
      {
         continue;
      }
      monitor.second->initMonitor( EInitMonitorReason::kClear );
   }
}

void CRbDiagMonitorManager::onEventMemoryClear( const uint16_t, std::vector<std::shared_ptr<const dem::EventRecord>>& f_eventRecords )
{
   DIA_TR_SCOPE();

   for( auto& eventRecord_sp : f_eventRecords )
   {
      auto monitor_p { getMonitorFromEventRecord( eventRecord_sp.get() ) };

      if( nullptr == monitor_p )
      {
         continue;
      }

      monitor_p->initMonitor( EInitMonitorReason::kClear );
   }
}

void CRbDiagMonitorManager::onSetControlDTC( uint16_t const f_memId, const uint8_t f_controlType, const uint8_t f_prevControlType )
{
   DIA_TR_SCOPE();

   if( f_controlType == f_prevControlType )
   {
      return;
   }

   bool isMonitorReEnabled { false };

   if( ( f_controlType == dem::DTC_CONTROL_ON ) && ( f_prevControlType == dem::DTC_CONTROL_OFF ) )
   {
      isMonitorReEnabled = true;
   }

   DIA_TR_INF( "Call handleControlDtcStatusChanged for all events due to Control DTC status change\n" );

   // trading off run time is fine here as the method is seldomly called.
   for(auto& monitor : m_monitors )
   {
      if( monitor.second == nullptr )
      {
         continue;
      }
      auto config = m_eventConfiguration.getConfig( monitor.first );

      if( ( nullptr == config ) || ( config->memoryId() != f_memId ) )
      {
         continue;
      }
      monitor.second->handleControlDtcStatusChanged( isMonitorReEnabled );
   }
}

void CRbDiagMonitorManager::onGetFaultDetectionCounter( dem::EventRecord const* f_eventRecord_p, int8_t& f_outFDC )
{
   DIA_TR_SCOPE();

   auto monitor_p { getMonitorFromEventRecord( f_eventRecord_p ) };

   if( nullptr == monitor_p )
   {
      return;
   }

   f_outFDC = monitor_p->getFaultDetectionCounter();
}

CRbDiagMonitorWrapper* CRbDiagMonitorManager::getMonitorFromEventRecord( const dem::EventRecord* f_eventRecord_p ) const
{
   DIA_TR_SCOPE();

   if( nullptr == f_eventRecord_p )
   {
      DIA_TR_WRN( "f_eventRecord_p is nullptr" );

      return nullptr;
   }

   auto itc { f_eventRecord_p->getITC() };

   auto monitorIdentifier { m_eventConfiguration.getMonitorIdentifierByItc( itc ) };

   if( !monitorIdentifier.has_value() )
   {
      DIA_TR_WRN( "Monitor instance identifier for ITC %u not available", itc );

      return nullptr;
   }

   auto it { m_monitors.find( *monitorIdentifier ) };

   if( it == m_monitors.end() )
   {
      DIA_TR_INF( "The monitor instance identifier %s is not yet registered at CRbDiagMonitorManager.", ara::core::String( *monitorIdentifier ).c_str() );

      return nullptr;
   }

   if( nullptr == it->second )
   {
      DIA_TR_WRN( "m_monitors map holds nullptr value" );

      return nullptr;
   }

   return it->second.get();
}

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
