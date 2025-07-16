/*!
 * \file       dia_CorePluginRoe.cpp
 *
 * \brief      Core Plugin: Response On Event (ROE)
 *
 * \details    Core Plugin: Response On Event (ROE)
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// project headers
#include <dia_defsUds.h>
#include <dia_ContextManager.h>

#include "dia_CorePluginRoe.h"
#include "dia_ResponseOnEventManager.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace roe {

CorePluginRoe::CorePluginRoe( std::string const f_name )
   : ukernel::Object(),
     ukernel::Plugin( f_name ),
     m_isROEConfigured{ false },
     m_manager_sp{ nullptr }
{
}

CorePluginRoe::~CorePluginRoe()
{
}

tDiaResult CorePluginRoe::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult CorePluginRoe::shutdown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult CorePluginRoe::factoryMethodInstall( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (install) with ctxtId 0x%08X", getName().c_str(), f_ctxtId );

   m_isROEConfigured = isROEServiceConfigured();

   if( m_isROEConfigured )
   {
      m_manager_sp = getInstanceOfResponseOnEventManager();

      if( nullptr == m_manager_sp )
      {
         DIA_TR_ERR( "Failed to create the ResponseOnEventManager!" );

         return DIA_E_INVALID_POINTER;
      }
   }

   return DIA_SUCCESS;
}

tDiaResult CorePluginRoe::factoryMethodDeinstall( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (deinstall) with ctxtId 0x%08X", getName(), f_ctxtId );

   if( m_isROEConfigured )
   {
      releaseInstanceOfResponseOnEventManager();
      m_manager_sp = nullptr;
   }

   return DIA_SUCCESS;
}

tDiaResult CorePluginRoe::factoryMethodActivate( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (activate) with ctxtId 0x%08X", getName(), f_ctxtId );

   tDiaResult result { DIA_SUCCESS };

   if( m_isROEConfigured )
   {
      result = loadROEConfiguration();

      if( DIA_SUCCESS != result )
      {
         DIA_TR_ERR( "Failed load the ROE configuration!" );

         return result;
      }

      // [Placeholder] here the roe read DID strategy factory function can be updated
      // (before the ROEManager is activated )
      // Example: m_pManager->setCreateDIDCollectionStrategyFunction( []() -> std::unique_ptr<DefaultCollectionStrategyDID> { return std::make_unique<MyReadDIDStrategy>(); } );

      result = m_manager_sp->activate();

      if( DIA_SUCCESS != result )
      {
         DIA_TR_ERR( "Failed to activate the ROE manager!" );
      }
   }

   return result;
}

tDiaResult CorePluginRoe::factoryMethodDeactivate( UID f_ctxtId )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "%s factory method (deactivate) with ctxtId 0x%08X", getName(), f_ctxtId );

   tDiaResult result { DIA_SUCCESS };

   if( m_isROEConfigured )
   {
      result = m_manager_sp->deactivate();

      if( DIA_SUCCESS != result )
      {
         DIA_TR_ERR( "Failed to deactivate the ROE manager!" );
      }
   }

   return result;
}

//----------------------------------------------------------------------------------------

bool CorePluginRoe::isROEServiceConfigured()
{
   DIA_TR_SCOPE();

   ukernel::ConfigurationManager* configurationManager_p { ukernel::getInstanceOfConfigurationManager() };

   if( nullptr == configurationManager_p )
   {
      DIA_TR_ERR( "Failed to get the configuration manager!" );

      return false;
   }

   std::vector<std::string>                                serviceTablePath { std::string( "DCM" ), std::string( "ServiceTable" ) };
   std::shared_ptr<ukernel::ConfigurationItem const> const serviceTableCfgItems_sp { configurationManager_p->queryConfigurationItem( serviceTablePath ) };

   if( nullptr != serviceTableCfgItems_sp )
   {
      std::size_t const childCount { serviceTableCfgItems_sp->getNumberOfChildren() };

      for( std::size_t idx { 0U }; idx < childCount; idx++ )
      {
         std::shared_ptr<ukernel::ConfigurationItem const> const serviceInfoCfg_sp { serviceTableCfgItems_sp->getChildren( idx ) };

         if( nullptr != serviceInfoCfg_sp )
         {
            uint8_t sid {};

            if( DIA_SUCCESS != serviceInfoCfg_sp->getAttributeByID( std::string( "ServiceId" ), sid ) )
            {
               continue;
            }

            if( engine::defsUds::DIA_C_U8_UDS_SID_RESPONSE_ON_EVENT == sid )
            {
               // ROE service is configured in DEXT
               return true;
            }
         }
      }
   }

   DIA_TR_INF( "ResponseOnEvent service is not configured in DEXT..." );

   return false;
}

//----------------------------------------------------------------------------------------

tDiaResult CorePluginRoe::loadROEConfiguration() const
{
   DIA_TR_SCOPE();

   ukernel::ConfigurationManager* configManager_p { ukernel::getInstanceOfConfigurationManager() };

   if( nullptr == configManager_p )
   {
      DIA_TR_ERR( "Failed to get the configuration manager!" );

      return DIA_FAILED;
   }

   // Extract the parameters from config
   std::vector<std::string> roeInstancesPath { std::string( "DCM" ), std::string( "ResponseOnEventInstances" ) };

   std::shared_ptr<ukernel::ConfigurationItem const> const configItem_sp { configManager_p->queryConfigurationItem( roeInstancesPath ) };

   if( ( nullptr == configItem_sp ) ||
       ( 0U == configItem_sp->getNumberOfChildren() ) ||
       ( nullptr == configItem_sp->getChildren( 0U ) ) )
   {
      DIA_TR_ERR( "Could not find the DCM.ResponseOnEventInstances config item or no ROE service instances or null child from DCM.ResponseOnEventInstances config item!" );

      return DIA_FAILED;
   }

   if( DIA_SUCCESS != updateROEConfiguration( *configItem_sp ) )
   {
      return DIA_FAILED;
   }

   return DIA_SUCCESS;
}

//----------------------------------------------------------------------------------------

tDiaResult CorePluginRoe::updateROEConfiguration( ukernel::ConfigurationItem const& f_configItem ) const
{
   float    responseOnEventSchedulerRate { 0.0F };
   uint16_t maxNumChangeOfDataIdentifierEvents { 0U };
   uint16_t maxSupportedDIDLength { 0U };

   if( ( DIA_SUCCESS != f_configItem.getChildren( 0U )->getAttributeByID( std::string( "responseOnEventSchedulerRate" ), responseOnEventSchedulerRate ) ) ||
       ( DIA_SUCCESS != f_configItem.getChildren( 0U )->getAttributeByID( std::string( "maxNumChangeOfDataIdentifierEvents" ), maxNumChangeOfDataIdentifierEvents ) ) ||
       ( DIA_SUCCESS != f_configItem.getChildren( 0U )->getAttributeByID( std::string( "maxSupportedDidLength" ), maxSupportedDIDLength ) ) )
   {
      DIA_TR_ERR( "Failed to read the responseOnEventSchedulerRate/maxNumChangeOfDataIdentifierEvents/maxSupportedDidLength attributes from DCM.ResponseOnEventInstances[0] config item!" );

      return DIA_FAILED;
   }

   std::vector<uint8_t> respWindowTimes;
   uint8_t              subFunctionID { 0U };
   bool                 isEventWindowTimeConfigured { false };
   EventWindowType      eventWindowTime { EventWindowType::unknownWindowTime };
   const std::size_t    childCount { f_configItem.getNumberOfChildren() };

   for( std::size_t i = 0U; i < childCount ; ++i )
   {
      std::shared_ptr<ukernel::ConfigurationItem const> const child_sp { f_configItem.getChildren( i ) };

      if( nullptr == child_sp )
      {
         continue;
      }

      if( ( DIA_SUCCESS == child_sp->getAttributeByID( std::string( "subFunction" ), subFunctionID ) ) &&
          ( static_cast<uint8_t>( ResponseOnEventType::onChangeOfDataIdentifier ) == subFunctionID ) )
      {
         if( DIA_SUCCESS == child_sp->getAttributeByID( std::string( "eventWindows" ), respWindowTimes ) )
         {
            if( !respWindowTimes.empty() )
            {
               isEventWindowTimeConfigured = true;
               eventWindowTime             = static_cast<EventWindowType>( respWindowTimes[0U] );
            }
         }
         break;
      }
   }

   ResponseOnEventConfiguration roeConfig {
      roeConfig.m_msResponseOnEventSchedulerRate     = static_cast<uint32_t>( responseOnEventSchedulerRate ),
      roeConfig.m_maxNumChangeOfDataIdentifierEvents = maxNumChangeOfDataIdentifierEvents,
      roeConfig.m_maxSupportedDIDLength              = maxSupportedDIDLength,
      roeConfig.m_isEventWindowTimeConfigured        = isEventWindowTimeConfigured,
      roeConfig.m_eventWindowTime                    = eventWindowTime
   };

   if( false == m_manager_sp->setResponseOnEventConfiguration( roeConfig ) )
   {
      DIA_TR_ERR( "UNEXPECTED! Dont load the config after the ROE manager is activated!" );

      return DIA_FAILED;
   }

   return DIA_SUCCESS;
}

//----------------------------------------------------------------------------------------

} // end namespace roe

} // end namespace dia
