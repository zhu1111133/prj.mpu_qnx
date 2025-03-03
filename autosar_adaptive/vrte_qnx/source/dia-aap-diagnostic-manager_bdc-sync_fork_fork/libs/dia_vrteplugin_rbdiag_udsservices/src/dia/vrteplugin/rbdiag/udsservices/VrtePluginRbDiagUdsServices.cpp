//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "VrtePluginRbDiagUdsServices.h"

#include "aradiagd_flatcfg_generated.h"
#include <dia/vrteplugin/rbdiag/udsservices/AraComUdsServiceFactory.h>
#include <dia_ConfigurationManager.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

VrtePluginRbDiagUdsServices::VrtePluginRbDiagUdsServices()
   : ukernel::Object(),
     ukernel::Plugin( "dia_vrteplugin_rbdiag_udsservices" )
{
}

tDiaResult VrtePluginRbDiagUdsServices::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult VrtePluginRbDiagUdsServices::shutdown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult VrtePluginRbDiagUdsServices::factoryMethodInstall( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (install) with ctxtId 0x%08X", getName(), f_ctxtId );

   // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
   const auto configurationManager_p = ukernel::getInstanceOfConfigurationManager();

   if( nullptr == configurationManager_p )
   {
      DIA_TR_ERR( "ConfigurationManager is nullptr." );

      return DIA_FAILED;
   }

   std::vector<std::string> daemonConfigPath { "DAEMON_CFG" };

   // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
   auto daemonConfigItem = configurationManager_p->queryConfigurationItem( daemonConfigPath );

   if( daemonConfigItem == nullptr )
   {
      DIA_TR_ERR( "DAEMON_CFG config item is nullptr." );

      return DIA_FAILED;
   }

   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr {};

   (void) daemonConfigItem->getAttributeByID( "FlatBufferPointer", flatBufferPtr );

   if( flatBufferPtr == nullptr )
   {
      DIA_TR_ERR( "flatBufferPtr is nullptr." );

      return DIA_FAILED;
   }

   if( nullptr == flatBufferPtr->dia_vrteplugin_rbdiag_udsservices() )
   {
      DIA_TR_ERR( "dia_vrteplugin_rbdiag_udsservices() is nullptr." );

      return DIA_FAILED;
   }

   // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
   auto udsServicesConfig = flatBufferPtr->dia_vrteplugin_rbdiag_udsservices()->Get( 0U );

   if( nullptr == udsServicesConfig )
   {
      DIA_TR_ERR( "UDS services config is nullptr." );

      return DIA_FAILED;
   }

   m_authenticationManager = std::make_unique<dia::vrteplugin::rbdiag::udsservices::authentication::AuthenticationManager>( *udsServicesConfig );

   auto externalAuthentication { udsServicesConfig->externalAuthentication() };

   if( nullptr != externalAuthentication && ( 0U != externalAuthentication->size() ) )
   {
      auto element { externalAuthentication->Get( 0U ) };

      if( nullptr != element && nullptr != element->authenticationPortMappingShortName() )
      {
         m_authenticationStateHandler = std::make_unique<dia::vrteplugin::rbdiag::udsservices::authentication::AuthenticationStateHandler>( element->authenticationPortMappingShortName()->str() );
      }
   }

   m_authenticationValidator = std::make_unique<dia::vrteplugin::rbdiag::udsservices::authentication::AuthenticationValidator>();

   uint8_t maxConversationAdapters { 1U };

   if( nullptr == udsServicesConfig->conversation() )
   {
      DIA_TR_INF( "ConversationConfiguration is nullptr. Default value 1 will be used for MaxConversations." );
   }
   else
   {
      auto conversationConfig { udsServicesConfig->conversation()->Get( 0U ) };

      if( ( nullptr != conversationConfig ) && ( 0U != conversationConfig->maxConversations() ) )
      {
         maxConversationAdapters = conversationConfig->maxConversations();
      }
      else
      {
         DIA_TR_WRN( "MaxConversations is not configured and hence default value of 1 will be used." );
      }
   }

   for(uint8_t convAdapterId { 0U }; convAdapterId < maxConversationAdapters; ++convAdapterId)
   {
      m_conversationAdapters.push_back( std::make_shared<ConversationAdapter>( std::to_string( convAdapterId + 1U ) ) );
   }

   AraComUdsServiceFactory serviceFactory {};

   // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
   tDiaResult result = serviceCreator.createServices( *udsServicesConfig, serviceFactory );

   return result;
}

tDiaResult VrtePluginRbDiagUdsServices::factoryMethodActivate( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (activate) with ctxtId 0x%08X", getName(), f_ctxtId );
   serviceCreator.activateServices();

   return DIA_SUCCESS;
}

tDiaResult VrtePluginRbDiagUdsServices::factoryMethodDeactivate( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (deactivate) with ctxtId 0x%08X", getName(), f_ctxtId );

   serviceCreator.deactivateServices();

   return DIA_SUCCESS;
}

tDiaResult VrtePluginRbDiagUdsServices::factoryMethodDeinstall( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (deinstall) with ctxtId 0x%08X", getName(), f_ctxtId );

   m_conversationAdapters.clear();

   return DIA_SUCCESS;
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
