/*!
 * \file
 *
 * \brief CEventConfigurationStorage class implementation
 *
 * \copyright (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#include <bosch/vrte/dia/rb_diag_common/StringHasher.h>
#include <dia/vrteplugin/rbdiag/eventmanagement/CEventConfigurationStorage.h>

using bosch::vrte::dia::rb_diag_common::StringHasher;

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

CEventConfigurationStorage::CEventConfigurationStorage( dia::ukernel::ConfigurationManager& f_configurationManager )
   : m_configurationManager( f_configurationManager )
{
   initEventConfigurationStorage();
}

CEventConfigurationStorage::~CEventConfigurationStorage()
{
}

void CEventConfigurationStorage::initEventConfigurationStorage()
{
   std::vector<std::string>                                  daemonConfigPath { "DAEMON_CFG" };
   auto                                                      daemonConfigItem = m_configurationManager.queryConfigurationItem( daemonConfigPath );
   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr;

   if( daemonConfigItem == nullptr )
   {
      DIA_TR_ERR( "CEventConfigurationStorage::initEventConfigurationStorage: daemonConfigItem is nullptr." );

      return;
   }

   (void) daemonConfigItem->getAttributeByID( "FlatBufferPointer", flatBufferPtr );

   if( flatBufferPtr == nullptr )
   {
      DIA_TR_ERR( "CEventConfigurationStorage::initEventConfigurationStorage: flatBufferPtr is nullptr." );

      return;
   }

   auto eventManagement = flatBufferPtr->dia_vrteplugin_rbdiag_eventmanagement();

   if( eventManagement == nullptr )
   {
      DIA_TR_ERR( "CEventConfigurationStorage::initEventConfigurationStorage: eventManagement is nullptr." );

      return;
   }

   if( eventManagement->Get( 0 ) == nullptr )
   {
      DIA_TR_ERR( "CEventConfigurationStorage::initEventConfigurationStorage: eventManagement has no diagnosticEvents." );

      return;
   }

   if( eventManagement->Get( 0 )->diagnosticEvents() == nullptr )
   {
      DIA_TR_ERR( "CEventConfigurationStorage::initEventConfigurationStorage: diagnosticEvents is nullptr." );

      return;
   }

   for( auto event : *eventManagement->Get( 0 )->diagnosticEvents() )
   {
      auto eventName         = event->eventName();
      auto processIdentifier = event->rbdiagProcessIdentifier();
      auto instanceSpecifier = event->rbdiagInstanceSpecifier();
      auto itc               = event->itc();

      if( eventName == nullptr || processIdentifier == nullptr || instanceSpecifier == nullptr )
      {
         DIA_TR_ERR( "CEventConfigurationStorage::initEventConfigurationStorage: Diagnostic attributes are nullptr." );
      }
      else
      {
         DIA_TR_VRB( "CEventConfigurationStorage::initEventConfigurationStorage: Adding event %s with ITC %u, processIdentifier %s and instanceSpecifier %s.", eventName->str(), itc, processIdentifier->str(), instanceSpecifier->str() );
         auto instanceIdentifier = StringHasher::hash( processIdentifier->str() + "$" + instanceSpecifier->str() );
         m_instanceItcMpg.push_back( std::pair<ara::com::InstanceIdentifier, dia::dem::ITC>( ara::com::InstanceIdentifier( instanceIdentifier ), itc ) );
         m_itcInstanceMpg.insert( std::pair<dia::dem::ITC, std::string>( itc, instanceIdentifier ) );
      }
   }
}

ara::core::Optional<dia::dem::ITC> CEventConfigurationStorage::getItcByMonitorIdentifier( const ara::com::InstanceIdentifier& f_instance_identifier )
{
   DIA_TR_SCOPE();

   ara::core::Optional<dia::dem::ITC> itc;

   auto iter = std::find_if( m_instanceItcMpg.begin(), m_instanceItcMpg.end(), [f_instance_identifier](auto f_iter)
               {
                  return f_instance_identifier == f_iter.first;
               } );

   if( iter != m_instanceItcMpg.end() )
   {
      itc = iter->second;
   }

   return itc;
}

ara::core::Optional<std::string> CEventConfigurationStorage::getMonitorIdentifierByItc( uint32_t f_itc )
{
   DIA_TR_SCOPE();
   ara::core::Optional<std::string> instanceIdentifier;
   auto                             key = m_itcInstanceMpg.find( f_itc );

   if( key != m_itcInstanceMpg.end() )
   {
      instanceIdentifier = key->second;
   }

   return instanceIdentifier;
}

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
