//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "CEventConfigurationStorage.h"
#include <bosch/vrte/dia/rb_diag_common/ara_com/CAraComProxyFactory.h>
#include <ara/core/instance_specifier.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

CEventConfigurationStorage::CEventConfigurationStorage( dia::ukernel::ConfigurationManager& f_configurationManager )
{
   DIA_TR_SCOPE();

   initEventConfigurationStorage( f_configurationManager );
}

void CEventConfigurationStorage::initEventConfigurationStorage( dia::ukernel::ConfigurationManager& f_configurationManager )
{
   DIA_TR_SCOPE();

   std::vector<std::string>                                  daemonConfigPath { "DAEMON_CFG" };
   auto                                                      daemonConfigItem { f_configurationManager.queryConfigurationItem( daemonConfigPath ) };
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr;

   if( daemonConfigItem == nullptr )
   {
      DIA_TR_ERR( "daemonConfigItem is nullptr." );

      return;
   }

   (void) daemonConfigItem->getAttributeByID( "FlatBufferPointer", flatBufferPtr );

   if( flatBufferPtr == nullptr )
   {
      DIA_TR_ERR( "flatBufferPtr is nullptr." );

      return;
   }

   auto eventManagement { flatBufferPtr->dia_vrteplugin_rbdiag_eventmanagement() };

   if( ( eventManagement == nullptr ) || ( eventManagement->Get( 0 ) == nullptr ) || ( eventManagement->Get( 0 )->diagnosticEvents() == nullptr ) )
   {
      DIA_TR_ERR( "diagnostic events are not available." );

      return;
   }

   for( auto event : *eventManagement->Get( 0 )->diagnosticEvents() )
   {
      insertEventConfiguration( std::shared_ptr<const ARADIAGDFlatBuffer::DiagnosticEvent>( flatBufferPtr, event ) );
   }
}

void CEventConfigurationStorage::insertEventConfiguration( std::shared_ptr<const ARADIAGDFlatBuffer::DiagnosticEvent> f_event )
{
   DIA_TR_SCOPE();

   auto eventName { f_event->eventName() };
   auto itc { f_event->itc() };
   auto memoryId { f_event->memoryId() };

   if( ( eventName == nullptr ) || ( 0xFFFF == memoryId ) )
   {
      DIA_TR_ERR( "Diagnostic attributes are invalid." );

      return;
   }

   DIA_TR_VRB( "Adding event %s with ITC %u, memoryId %u", eventName->c_str(), itc, memoryId );

   auto handle { bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactory::getSingleProxyHandle( ara::core::InstanceSpecifier( "rb_dm/rb_dm_RootSwComponent/dia_vrteplugin_rbdiag_eventmanagement/" + eventName->str() + "__rCRbDiagMonitor" ) ) };

   m_monitorHandles.push_back( handle );

   auto instanceIdentifier { ara::core::String( handle.GetInstanceId().ToString() ) };

   auto insertInstanceResult { m_instanceConfigMapping.emplace( instanceIdentifier, f_event ) };

   if( insertInstanceResult.second == false )
   {
      DIA_TR_ERR( "Duplicate event instance identifier in the configuration: %s", instanceIdentifier.c_str() );

      // Don't insert a second ITC for the same instance identifier
      return;
   }

   auto insertItcResult { m_itcInstanceMapping.emplace( itc, instanceIdentifier ) };

   if( insertItcResult.second == false )
   {
      DIA_TR_ERR( "Duplicate ITC in the configuration: %u", itc );
   }
}

std::shared_ptr<const ARADIAGDFlatBuffer::DiagnosticEvent> CEventConfigurationStorage::getConfig( const ara::core::String& f_instanceIdentifier )
{
   DIA_TR_SCOPE();

   auto key = m_instanceConfigMapping.find( f_instanceIdentifier );

   if( key == m_instanceConfigMapping.end() )
   {
      return {};
   }

   return key->second;
}

ara::core::Optional<ara::core::StringView> CEventConfigurationStorage::getMonitorIdentifierByItc( uint32_t f_itc )
{
   DIA_TR_SCOPE();

   auto it = m_itcInstanceMapping.find( f_itc );

   if( it == m_itcInstanceMapping.end() )
   {
      return {};
   }

   return it->second;
}

const ara::core::Vector<::com::ServiceHandle>& CEventConfigurationStorage::getMonitorHandles() const
{
   return m_monitorHandles;
}

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
