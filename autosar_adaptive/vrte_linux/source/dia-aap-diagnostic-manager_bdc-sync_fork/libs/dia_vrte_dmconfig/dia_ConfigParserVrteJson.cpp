//! @copyright 2020-2023 ETAS GmbH. All rights reserved.

#include <dia_ConfigParserVrteJson.h>
#include <DmConfig_generated.h>


namespace dia {

//-----------------------------------------------------------------------------

ConfigParserVrteJson::ConfigParserVrteJson( std::string const& f_name, std::string const f_dmConfigFilepath )
   : ConfigurationParser( f_name ),
     m_dmConfigFilepath( f_dmConfigFilepath )
{
}

//-----------------------------------------------------------------------------

tDiaResult ConfigParserVrteJson::parseConfiguration( std::unique_ptr<ukernel::Configuration>& f_cfg_rup )
{
   DIA_TR_SCOPE();

   std::ifstream input_file( m_dmConfigFilepath.c_str(), std::ios::binary );

   if( !input_file.is_open() )
   {
      DIA_TR_ERR( "Cannot read file %s", m_dmConfigFilepath.c_str() );

      return DIA_FAILED;
   }

   auto binfile = std::vector<uint8_t>( std::istreambuf_iterator<char>( input_file ), std::istreambuf_iterator<char>() );

   flatbuffers::Verifier verifier( binfile.data(), binfile.size() );

   if( !dia::dmconfig::VerifyDmConfigTableBuffer( verifier ) )
   {
      // The buffer is not a valid dia::dmconfig::DmConfig object.
      DIA_TR_ERR( "The buffer is not a valid dia::dmconfig::DmConfig object %s", m_dmConfigFilepath.c_str() );

      return DIA_FAILED;
   }

   // Create Config
   std::string const configName { "ROOT_Config" };
   auto              configuration_up { std::make_unique<ukernel::Configuration>( configName ) };

   if( nullptr != configuration_up )
   {
      auto configDoIP_up = LoadDoIPConfiguration( binfile.data() );
      configuration_up->addConfigItem( configDoIP_up );

      auto configUds_up = LoadUdsConfiguration( binfile.data() );
      configuration_up->addConfigItem( configUds_up );

      auto configUCore_up = LoadUCoreConfiguration( binfile.data() );
      configuration_up->addConfigItem( configUCore_up );
   }

   f_cfg_rup = std::move( configuration_up );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

std::unique_ptr<ukernel::ConfigurationItem> ConfigParserVrteJson::LoadDoIPConfiguration( const void* flatbuffer )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "Parsing Configuration File For DoIP" );

   auto configurationItem_DoIP { std::make_unique<ukernel::ConfigurationItem>( "DoIP" ) };
   auto dmConfig { dia::dmconfig::GetDmConfigTable( flatbuffer ) };
   auto doipPtr { dmConfig->DoIp() };

   configurationItem_DoIP->setAttributeByID( "BusNumberEthernet", doipPtr->BusNumberEthernet() );
   configurationItem_DoIP->setAttributeByID( "DoIpProtocolVersion", doipPtr->DoIpProtocolVersion() );
   configurationItem_DoIP->setAttributeByID( "DoIpSaLocal", doipPtr->DoIpSaLocal() );
   configurationItem_DoIP->setAttributeByID( "Eid", doipPtr->Eid()->str() );
   configurationItem_DoIP->setAttributeByID( "EthernetName", doipPtr->EthernetName()->str() );
   configurationItem_DoIP->setAttributeByID( "EthernetNameParent", doipPtr->EthernetNameParent()->str() );
   

   configurationItem_DoIP->setAttributeByID( "Gid", doipPtr->Gid()->str() );
   configurationItem_DoIP->setAttributeByID( "RouteNumberLocal", doipPtr->RouteNumberLocal() );
   configurationItem_DoIP->setAttributeByID( "Port", doipPtr->Port() );
   // configurationItem_DoIP->setAttributeByID( "UDP_Port", static_cast<uint16_t>( 13400 ) );

   // Note: Use default VIN until VIN handling is provided
   configurationItem_DoIP->setAttributeByID( "Vin", doipPtr->Vin()->str() );
   configurationItem_DoIP->setAttributeByID( "OemSpecificRoutingActivationResponseBytesUsed", doipPtr->OemSpecificRoutingActivationResponseBytesUsed() );
   configurationItem_DoIP->setAttributeByID( "GidVinStatusByteUsed", doipPtr->GidVinStatusByteUsed() );

   auto configurationItem_DoIP_Server { std::make_unique<ukernel::ConfigurationItem>( "Server" ) };
   auto serverPtr = doipPtr->Server();

   configurationItem_DoIP_Server->setAttributeByID( "AliveCheckResponseTimeout", serverPtr->AliveCheckResponseTimeout() );
   configurationItem_DoIP_Server->setAttributeByID( "GeneralInactivityTime", serverPtr->GeneralInactivityTime() );
   configurationItem_DoIP_Server->setAttributeByID( "InitialInactivityTime", serverPtr->InitialInactivityTime() );
   configurationItem_DoIP_Server->setAttributeByID( "InitialVehicleAnnouncementTime", serverPtr->InitialVehicleAnnouncementTime() );
   configurationItem_DoIP_Server->setAttributeByID( "MaxUdpRequestPerMessage", 3 );
   configurationItem_DoIP_Server->setAttributeByID( "TcpBufferSize", serverPtr->TcpBufferSize() );
   configurationItem_DoIP_Server->setAttributeByID( "TcpMaxRequestSize", serverPtr->TcpMaxRequestSize() );
   configurationItem_DoIP_Server->setAttributeByID( "UdpBufferSize", serverPtr->UdpBufferSize() );
   configurationItem_DoIP_Server->setAttributeByID( "VehicleAnnouncementInterval", serverPtr->VehicleAnnouncementInterval() );
   configurationItem_DoIP_Server->setAttributeByID( "VehicleAnnouncementRepetition", serverPtr->VehicleAnnouncementRepetition() );

   auto serverThreadPtr { serverPtr->Thread() };

   if( nullptr != serverThreadPtr )
   {
      auto configItem_DoIPServerThread { std::make_unique<ukernel::ConfigurationItem>( "Thread" ) };

      DIA_TR_INF( "DoIP.Thread Setting Priority  == %d", serverThreadPtr->Priority() );
      DIA_TR_INF( "DoIP.Thread Setting Scheduler == %d", serverThreadPtr->Scheduler() );
      configItem_DoIPServerThread->setAttributeByID( "Priority", serverThreadPtr->Priority() );
      configItem_DoIPServerThread->setAttributeByID( "Scheduler", serverThreadPtr->Scheduler() );
      configurationItem_DoIP_Server->addChild( configItem_DoIPServerThread );
   }

   auto mapping_TargetSA_RoutingActivationTarget = serverPtr->TargetSaToRoutingActivationTarget();

   if( mapping_TargetSA_RoutingActivationTarget )
   {
      auto configurationItem_DoIP_Server_TargetSA { std::make_unique<ukernel::ConfigurationItem>( "TargetSaToRoutingActivationTarget" ) };
      auto num_mappings { mapping_TargetSA_RoutingActivationTarget->size() };

      for( flatbuffers::uoffset_t TargetSA_Counter = 0; TargetSA_Counter < num_mappings; ++TargetSA_Counter )
      {
         auto mapping = mapping_TargetSA_RoutingActivationTarget->Get( TargetSA_Counter );

         std::unique_ptr<ukernel::ConfigurationItem> configurationItem_DoIP_Server_TargetSA_List {
            std::make_unique<ukernel::ConfigurationItem>( "TargetSaToRoutingActivationTarget" + std::to_string( TargetSA_Counter ) )
         };

         std::string hex_string = mapping->TargetSa()->str();
         uint16_t    hex_value  = static_cast<uint16_t>( std::stoul( hex_string, nullptr, 16 ) );
         configurationItem_DoIP_Server_TargetSA_List->setAttributeByID( "TargetSa", hex_value );

         std::string hex_string2 = mapping->TargetRouting()->str();
         uint16_t    hex_value2  = static_cast<uint16_t>( std::stoul( hex_string2, nullptr, 16 ) );
         configurationItem_DoIP_Server_TargetSA_List->setAttributeByID( "TargetRouting", hex_value2 );
         configurationItem_DoIP_Server_TargetSA_List->setAttributeByID( "BusNumber", mapping->BusNumber() );

         configurationItem_DoIP_Server_TargetSA->addChild( configurationItem_DoIP_Server_TargetSA_List );
      }
      configurationItem_DoIP_Server->addChild( configurationItem_DoIP_Server_TargetSA );
   }

   auto mapping_RouteNumber_RouteTarget = serverPtr->RouteNumberToRouteTarget();

   if( mapping_RouteNumber_RouteTarget )
   {
      std::unique_ptr<ukernel::ConfigurationItem> configurationItem_DoIP_Server_RouteNumberToRouteTarget {
         std::make_unique<ukernel::ConfigurationItem>( "RouteNumberToRouteTarget" )
      };

      auto num_mappings = mapping_RouteNumber_RouteTarget->size();

      for( flatbuffers::uoffset_t TargetSA_Counter = 0; TargetSA_Counter < num_mappings; ++TargetSA_Counter )
      {
         auto mapping = mapping_RouteNumber_RouteTarget->Get( TargetSA_Counter );

         std::unique_ptr<ukernel::ConfigurationItem> configurationItem_DoIP_Server_RouteNumberToRouteTarget_List {
            std::make_unique<ukernel::ConfigurationItem>( "RouteNumberToRouteTarget" + std::to_string( TargetSA_Counter ) )
         };

         configurationItem_DoIP_Server_RouteNumberToRouteTarget_List->setAttributeByID( "RouteNumber", mapping->RouteNumber() );

         std::string hex_string = mapping->TargetSa()->str();
         uint16_t    hex_value  = static_cast<uint16_t>( std::stoul( hex_string, nullptr, 16 ) );
         configurationItem_DoIP_Server_RouteNumberToRouteTarget_List->setAttributeByID( "TargetSa", hex_value );

         configurationItem_DoIP_Server_RouteNumberToRouteTarget->addChild( configurationItem_DoIP_Server_RouteNumberToRouteTarget_List );
      }
      configurationItem_DoIP_Server->addChild( configurationItem_DoIP_Server_RouteNumberToRouteTarget );
   }

   auto mapping_TesterSA_TesterCfg = serverPtr->TesterSaToTesterCfg();

   if( mapping_TesterSA_TesterCfg )
   {
      std::unique_ptr<ukernel::ConfigurationItem> configurationItem_DoIP_Server_TesterSaToTesterCfg {
         std::make_unique<ukernel::ConfigurationItem>( "TesterSaToTesterCfg" )
      };

      auto num_mappings = mapping_TesterSA_TesterCfg->size();

      for( flatbuffers::uoffset_t TargetSA_Counter = 0; TargetSA_Counter < num_mappings; ++TargetSA_Counter )
      {
         auto mapping = mapping_TesterSA_TesterCfg->Get( TargetSA_Counter );

         std::unique_ptr<ukernel::ConfigurationItem> configurationItem_DoIP_Server_TesterSaToTesterCfg_List {
            std::make_unique<ukernel::ConfigurationItem>( "TesterSaToTesterCfg" + std::to_string( TargetSA_Counter ) )
         };

         std::string hex_string = mapping->TesterSa()->str();
         uint16_t    hex_value  = static_cast<uint16_t>( std::stoul( hex_string, nullptr, 16 ) );
         configurationItem_DoIP_Server_TesterSaToTesterCfg_List->setAttributeByID( "TesterSa", hex_value );
         configurationItem_DoIP_Server_TesterSaToTesterCfg_List->setAttributeByID( "NumEchoBytesDiagAckNack",
                                                                                   mapping->NumEchoBytesDiagAckNack() );
         uint8_t priority = mapping->Priority(); // defaults to 0, see flatbuffer schema
         DIA_TR_MIN( "DoIp.Server.TesterSaToTesterCfg: tester=0x%x priority=%d", hex_value, priority );
         configurationItem_DoIP_Server_TesterSaToTesterCfg_List->setAttributeByID( "Priority", priority );

         configurationItem_DoIP_Server_TesterSaToTesterCfg->addChild( configurationItem_DoIP_Server_TesterSaToTesterCfg_List );
      }
      configurationItem_DoIP_Server->addChild( configurationItem_DoIP_Server_TesterSaToTesterCfg );
   }

   auto mapping_TesterSA_RouteNumber = serverPtr->TesterSaToRouteNumber();

   if( mapping_TesterSA_RouteNumber )
   {
      auto configurationItem_DoIP_Server_TesterSaToRouteNumber { std::make_unique<ukernel::ConfigurationItem>( "TesterSaToRouteNumber" ) };

      auto num_mappings { mapping_TesterSA_RouteNumber->size() };

      for( flatbuffers::uoffset_t TargetSA_Counter = 0; TargetSA_Counter < num_mappings; ++TargetSA_Counter )
      {
         auto mapping = mapping_TesterSA_RouteNumber->Get( TargetSA_Counter );

         std::unique_ptr<ukernel::ConfigurationItem> configurationItem_DoIP_Server_TesterSaToRouteNumber_List {
            std::make_unique<ukernel::ConfigurationItem>( "TesterSaToRouteNumber" + std::to_string( TargetSA_Counter ) )
         };

         std::string hex_string = mapping->TesterSa()->str();
         uint16_t    hex_value  = static_cast<uint16_t>( std::stoul( hex_string, nullptr, 16 ) );
         configurationItem_DoIP_Server_TesterSaToRouteNumber_List->setAttributeByID( "TesterSa", hex_value );
         configurationItem_DoIP_Server_TesterSaToRouteNumber_List->setAttributeByID( "RouteNumber", mapping->RouteNumber() );

         configurationItem_DoIP_Server_TesterSaToRouteNumber->addChild( configurationItem_DoIP_Server_TesterSaToRouteNumber_List );
      }
      configurationItem_DoIP_Server->addChild( configurationItem_DoIP_Server_TesterSaToRouteNumber );
   }

   configurationItem_DoIP->addChild( configurationItem_DoIP_Server );

   return configurationItem_DoIP;
}

//-----------------------------------------------------------------------------

std::unique_ptr<ukernel::ConfigurationItem> ConfigParserVrteJson::LoadUdsConfiguration( const void* f_flatbuffer_p )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "Parsing Configuration File For UDS" );

   auto dmConfigFlatbuffer_p = dia::dmconfig::GetDmConfigTable( f_flatbuffer_p );

   // UDS -- Engine -- Thread Nodes
   auto udsConfigurationItem_up = std::make_unique<ukernel::ConfigurationItem>( "UDS" );

   if( ( nullptr != dmConfigFlatbuffer_p ) && ( nullptr != udsConfigurationItem_up ) )
   {
      auto udsEngineConfigurationItem_up       = std::make_unique<ukernel::ConfigurationItem>( "Engine" );
      auto udsEngineThreadConfigurationItem_up = std::make_unique<ukernel::ConfigurationItem>( "Thread" );

      auto udsServiceHandlerConfigurationItem_up = std::make_unique<ukernel::ConfigurationItem>( "ServiceHandler" );

      auto udsConversationManagerConfigurationItem_up       = std::make_unique<ukernel::ConfigurationItem>( "ConversationManager" );
      auto udsConversationManagerThreadConfigurationItem_up = std::make_unique<ukernel::ConfigurationItem>( "Thread" );

      // UDS node
      DIA_TR_INF( "Reading UDS Engine information" );
      auto udsFlatbuffer_p = dmConfigFlatbuffer_p->Uds();

      if( nullptr != udsFlatbuffer_p )
      {
         // UDS->Engine Node
         auto udsEngineFlatbuffer_p = udsFlatbuffer_p->Engine();

         if( nullptr != udsEngineFlatbuffer_p )
         {
            // UDS->Engine->Thread Node
            auto udsEngineThreadFlatbuffer_p = udsEngineFlatbuffer_p->Thread();

            if( ( nullptr != udsEngineThreadConfigurationItem_up ) && ( nullptr != udsEngineThreadFlatbuffer_p ) )
            {
               DIA_TR_INF( "Setting ThreadConfiguration-Priority  == %d", udsEngineThreadFlatbuffer_p->Priority() );
               DIA_TR_INF( "Setting ThreadConfiguration-Scheduler == %d", udsEngineThreadFlatbuffer_p->Scheduler() );
               udsEngineThreadConfigurationItem_up->setAttributeByID( "Priority", udsEngineThreadFlatbuffer_p->Priority() );
               udsEngineThreadConfigurationItem_up->setAttributeByID( "Scheduler", udsEngineThreadFlatbuffer_p->Scheduler() );
            }
            else
            {
               DIA_TR_WRN( "udsEngineFlatbuffer_p->Thread() or udsEngineThreadConfigurationItem_up is a nullptr" );
            }

            DIA_TR_INF( "Setting MaxTimeValidationAndConfirmation == %d", udsEngineFlatbuffer_p->MaxTimeValidationAndConfirmation() );
            DIA_TR_INF( "Setting MaxTimeWaitConfAndQuit           == %d", udsEngineFlatbuffer_p->MaxTimeWaitConfAndQuit() );

            if( udsEngineConfigurationItem_up )
            {
               udsEngineConfigurationItem_up->setAttributeByID( "MaxTimeValidationAndConfirmation",
                                                                udsEngineFlatbuffer_p->MaxTimeValidationAndConfirmation() );
               udsEngineConfigurationItem_up->setAttributeByID( "MaxTimeWaitConfAndQuit",
                                                                udsEngineFlatbuffer_p->MaxTimeWaitConfAndQuit() );
            }
         }
         else
         {
            DIA_TR_WRN( "udsFlatbuffer_p->Engine() is a nullptr" );
         }

         // UDS->ServiceHandler Node
         auto udsServiceHandlerFlatbuffer_p { udsFlatbuffer_p->ServiceHandler() };

         if( ( nullptr != udsServiceHandlerConfigurationItem_up ) && ( nullptr != udsServiceHandlerFlatbuffer_p ) )
         {
            DIA_TR_INF( "Setting MaxProcessingTime  == %u", udsServiceHandlerFlatbuffer_p->MaxProcessingTime() );
            udsServiceHandlerConfigurationItem_up->setAttributeByID( "MaxProcessingTime", udsServiceHandlerFlatbuffer_p->MaxProcessingTime() );
         }
         else
         {
            DIA_TR_WRN( "udsServiceHandlerFlatbuffer_p or udsServiceHandlerConfigurationItem_up is a nullptr" );
         }

         // UDS->ConversationManager Node
         auto udsConversationManagerFlatbuffer_p { udsFlatbuffer_p->ConversationManager() };

         if( nullptr != udsConversationManagerFlatbuffer_p )
         {
            // UDS->Engine->Thread Node
            auto udsConversationManagerThreadFlatbuffer_p { udsConversationManagerFlatbuffer_p->Thread() };

            if( ( nullptr != udsConversationManagerThreadConfigurationItem_up ) && ( nullptr != udsConversationManagerThreadFlatbuffer_p ) )
            {
               DIA_TR_INF( "Setting Priority  == %d", udsConversationManagerThreadFlatbuffer_p->Priority() );
               DIA_TR_INF( "Setting Scheduler == %d", udsConversationManagerThreadFlatbuffer_p->Scheduler() );
               udsConversationManagerThreadConfigurationItem_up->setAttributeByID( "Priority", udsConversationManagerThreadFlatbuffer_p->Priority() );
               udsConversationManagerThreadConfigurationItem_up->setAttributeByID( "Scheduler", udsConversationManagerThreadFlatbuffer_p->Scheduler() );
            }
            else
            {
               DIA_TR_WRN( "udsConversationManagerFlatbuffer_p->Thread() or udsConversationManagerThreadConfigurationItem_up is a nullptr" );
            }
         }
         else
         {
            DIA_TR_WRN( "udsFlatbuffer_p->ConversationManager() is a nullptr" );
         }
      }
      else
      {
         DIA_TR_WRN( "dmConfigFlatbuffer_p->Uds() is a nullptr" );
      }

      DIA_TR_INF( "Adding child nodes." );

      if( ( nullptr != udsEngineConfigurationItem_up ) && ( nullptr != udsEngineThreadConfigurationItem_up ) )
      {
         udsEngineConfigurationItem_up->addChild( udsEngineThreadConfigurationItem_up );
         udsConfigurationItem_up->addChild( udsEngineConfigurationItem_up );
      }

      if( nullptr != udsServiceHandlerConfigurationItem_up )
      {
         udsConfigurationItem_up->addChild( udsServiceHandlerConfigurationItem_up );
      }

      if( ( nullptr != udsConversationManagerConfigurationItem_up ) &&
          ( nullptr != udsConversationManagerThreadConfigurationItem_up ) )
      {
         udsConversationManagerConfigurationItem_up->addChild( udsConversationManagerThreadConfigurationItem_up );
         udsConfigurationItem_up->addChild( udsConversationManagerConfigurationItem_up );
      }
   }

   return udsConfigurationItem_up;
}

//-----------------------------------------------------------------------------

std::unique_ptr<ukernel::ConfigurationItem> ConfigParserVrteJson::LoadUCoreConfiguration( const void* flatbuffer )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "Parsing Configuration File For uCore" );

   auto dmConfig { dia::dmconfig::GetDmConfigTable( flatbuffer ) };

   // uCore -- Timer -- Thread Nodes
   auto configItem_uCore { std::make_unique<ukernel::ConfigurationItem>( "uCore" ) };

   if( nullptr != dmConfig )
   {
      auto configItem_uCoreTimer { std::make_unique<ukernel::ConfigurationItem>( "Timer" ) };
      auto configItem_uCoreTimerThread { std::make_unique<ukernel::ConfigurationItem>( "Thread" ) };

      // uCore node
      DIA_TR_INF( "Reading uCore information" );
      auto uCorePtr { dmConfig->uCore() };

      if( nullptr != uCorePtr )
      {
         // uCore->Timer Node
         auto uCoreTimerPtr { uCorePtr->Timer() };

         if( nullptr != uCoreTimerPtr )
         {
            // uCore->Timer->Thread Node
            auto uCoreTimerThreadPtr { uCoreTimerPtr->Thread() };

            if( ( nullptr != configItem_uCoreTimerThread ) && ( nullptr != uCoreTimerThreadPtr ) )
            {
               DIA_TR_INF( "Setting Priority  == %d", uCoreTimerThreadPtr->Priority() );
               DIA_TR_INF( "Setting Scheduler == %d", uCoreTimerThreadPtr->Scheduler() );
               configItem_uCoreTimerThread->setAttributeByID( "Priority", uCoreTimerThreadPtr->Priority() );
               configItem_uCoreTimerThread->setAttributeByID( "Scheduler", uCoreTimerThreadPtr->Scheduler() );
            }
            else
            {
               DIA_TR_WRN( "uCoreTimerPtr->Thread() is a nullptr" );
            }
         }
         else
         {
            DIA_TR_WRN( "uCorePtr->Timer() is a nullptr" );
         }
      }
      else
      {
         DIA_TR_WRN( "dmConfig->uCore() is a nullptr" );
      }

      DIA_TR_INF( "Adding child nodes." );

      if( ( nullptr != configItem_uCore ) &&
          ( nullptr != configItem_uCoreTimer ) &&
          ( nullptr != configItem_uCoreTimerThread ) )
      {
         configItem_uCoreTimer->addChild( configItem_uCoreTimerThread );
         configItem_uCore->addChild( configItem_uCoreTimer );
      }
   }

   return configItem_uCore;
}

//-----------------------------------------------------------------------------

} // namespace dia
