//! @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "dia/vrte/flatcfg/dia_ConfigParserVrteFlatCfg.h"
#include <dia/vrteplugin/rbdiag/udsservices/ReadVinByDid.h>
#include <ExtendedDataCollectionStrategyVrte.h>
#include <SnapshotDataCollectionStrategyVrte.h>
#include <ara/core/abort.h>
#include <flatcfg/flatcfg.h>
#include <dia_HashCalculator.h>
#include <dia_DemEventRecordData.h>
#include <dia_security.h>
#include <rb-diag/include/bosch/vrte/dia/code_annotation.h>
#include <dia_MicroCore.h>
#include <dia_Factory.h>

namespace dia {

namespace vrte {

namespace flatcfg {

ConfigParserVrteFlatCfg::ConfigParserVrteFlatCfg( std::string const& f_name )
   : ConfigurationParser( f_name )
{
}

tDiaResult ConfigParserVrteFlatCfg::parseConfiguration( std::unique_ptr<ukernel::Configuration>& f_cfg_up )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   auto flatbuffer = getFlatBufferPtr();

   if( nullptr == flatbuffer )
   {
      retCode = DIA_FAILED;
   }

   if( retCode == DIA_SUCCESS )
   {
      retCode = createDataCollectionStrategies( *flatbuffer );
   }

   std::unique_ptr<ukernel::Configuration> configuration {};

   if( retCode == DIA_SUCCESS )
   {
      configuration = std::make_unique<ukernel::Configuration>( "FLAT_CFG" );
      addFlatBufferPtrToConfigTree( *configuration, flatbuffer );
      DIA_TR_INF( "Added flatbuffers pointer to config tree" );

      retCode = createCoreConfigurationTree( *configuration, *flatbuffer );
   }

   if( retCode != DIA_SUCCESS )
   {
      // If flatbuffers config cannot be loaded successfully, then a fatal log is logged and rb-dm process is terminated.
      DIA_TR_FAT( "Failed to initialize flatbuffers configuration. Aborting." );
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Failed to initialize flatbuffers configuration" );
   }

   DIA_TR_INF( "Successfully added the core configurations into config tree." );
   f_cfg_up = std::move( configuration );

   return retCode;
}

std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> ConfigParserVrteFlatCfg::getFlatBufferPtr()
{
   DIA_TR_SCOPE();
   // Create FlatCfg object for FC DSL "ARADIAGD".
   ::flatcfg::FlatCfg flatCfg( flatbuffers::vrte::ARADIAGD {} );

   // Get the list of available SW clusters.
   auto listOfSwClusters = flatCfg.getSwClusterList();

   if( !listOfSwClusters )
   {
      DIA_TR_ERR( "Get SwCluster list failed with error: %s", listOfSwClusters.Error().Message().data() );

      return nullptr;
   }

   // Check if at least one SW cluster is available.
   if( listOfSwClusters.Value().empty() )
   {
      DIA_TR_ERR( "No SW cluster found." );

      return nullptr;
   }

   // Currently only one SWCL is supported.
   auto swClusterToLoad = listOfSwClusters.Value().front();

   DIA_TR_INF( "Loading ARADIAGD config for SWCL %s.", swClusterToLoad.data() );

   // Load the configuration for the selected SW cluster.
   auto loadConfigResult = flatCfg.load( swClusterToLoad );

   if( !loadConfigResult )
   {
      DIA_TR_ERR( "Loading the configuration failed with error: %s", loadConfigResult.Error().Message().data() );

      return nullptr;
   }

   if( !loadConfigResult.Value() )
   {
      DIA_TR_ERR( "Configuration load returned nullptr." );

      return nullptr;
   }

   const ARADIAGDFlatBuffer::ARADIAGDEcuCfg* flatbuffer = ARADIAGDFlatBuffer::GetARADIAGDEcuCfg( loadConfigResult.Value().get() );

   // Use the aliasing constructor of shared_ptr so that the new shared_ptr shares the same lifetime as the one in loadConfigResult.Value()
   return std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>( loadConfigResult.Value(), flatbuffer );
}

tDiaResult ConfigParserVrteFlatCfg::createDataCollectionStrategies( const ARADIAGDFlatBuffer::ARADIAGDEcuCfg& f_flatBufferRef )
{
   DIA_TR_SCOPE();

   auto diaVrtepluginDemContainer_p { f_flatBufferRef.dia_vrteplugin_dem() };

   if( ( nullptr == diaVrtepluginDemContainer_p ) || ( diaVrtepluginDemContainer_p->begin() == diaVrtepluginDemContainer_p->end() ) )
   {
      DIA_TR_ERR( "Error while accessing dia_vrteplugin_dem container." );

      return DIA_FAILED;
   }

   auto diaVrtepluginDem_p { *diaVrtepluginDemContainer_p->begin() };

   if( nullptr == diaVrtepluginDem_p )
   {
      DIA_TR_ERR( "Error while accessing dia_vrteplugin_dem container." );

      return DIA_FAILED;
   }

   (void) dia::dem::ExtendedDataCollectionStrategyVrte::createInstance( *diaVrtepluginDem_p );
   (void) dia::dem::SnapshotDataCollectionStrategyVrte::createInstance( *diaVrtepluginDem_p );

   return DIA_SUCCESS;
}

void ConfigParserVrteFlatCfg::addFlatBufferPtrToConfigTree( ukernel::Configuration& f_configRef, const std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>& f_flatBuffer )
{
   DIA_TR_SCOPE();
   auto configurationItem = std::make_unique<ukernel::ConfigurationItem>( "DAEMON_CFG" );

   (void) configurationItem->setAttributeByID( std::string( "FlatBufferPointer" ), f_flatBuffer );
   (void) f_configRef.addConfigItem( configurationItem );
}

void ConfigParserVrteFlatCfg::createTpConfigurationTree( ukernel::Configuration& f_configRef )
{
   DIA_TR_SCOPE();

   // configuration for the transport layer
   std::unique_ptr<ukernel::ConfigurationItem> configItem_RootTPLayer { std::make_unique<ukernel::ConfigurationItem>( "TPLayer" ) };
   // we assume that a transport layer encompasses multiple communication channels like DoIP, INC between uC and uP, ...
   std::unique_ptr<ukernel::ConfigurationItem> configItem_CommChannels { std::make_unique<ukernel::ConfigurationItem>( "CommChannels" ) };
   std::unique_ptr<ukernel::ConfigurationItem> configItem_CommChannelDoIP { std::make_unique<ukernel::ConfigurationItem>( "CommChannelDoIP" ) };

   configItem_CommChannelDoIP->setAttributeByID( "TransportProtocol", std::string( "DoIP" ) );
   configItem_CommChannelDoIP->setAttributeByID( "FactoryMethod", std::string( "FactoryMethodCommChannelDoIP" ) );
   configItem_CommChannelDoIP->setAttributeByID( "InstanceIdentifier", std::string( "COMMCHANNEL_UDS_ENGINE" ) );

   configItem_CommChannels->addChild( configItem_CommChannelDoIP );
   configItem_RootTPLayer->addChild( configItem_CommChannels );

   f_configRef.addConfigItem( configItem_RootTPLayer );
}

tDiaResult ConfigParserVrteFlatCfg::createCoreConfigurationTree( ukernel::Configuration& f_configRef, const ARADIAGDFlatBuffer::ARADIAGDEcuCfg& f_flatBufferRef )
{
   DIA_TR_SCOPE();

   auto rbDmFlatcfg { f_flatBufferRef.dia_vrte_rbdm_flatcfg() };

   if( nullptr == rbDmFlatcfg )
   {
      DIA_TR_ERR( "Error while accessing dia_vrte_rbdm_flatcfg container." );

      return DIA_FAILED;
   }

   auto rbDmFlatBufferPtr { rbDmFlatcfg->Get( 0U ) };

   if( nullptr == rbDmFlatBufferPtr )
   {
      DIA_TR_ERR( "Error while accessing rbdm_flatcfg container." );

      return DIA_FAILED;
   }

   auto dcm { rbDmFlatBufferPtr->dcm() };

   if( nullptr == dcm )
   {
      DIA_TR_ERR( "Error while accessing DCM container." );

      return DIA_FAILED;
   }

   auto dcmFlatBufferPtr { dcm->Get( 0U ) };

   if( nullptr != dcmFlatBufferPtr )
   {
      // create the config tree for DCM
      auto dcmConfigItem_up { createCoreDcmConfig( *dcmFlatBufferPtr ) };

      if( nullptr == dcmConfigItem_up )
      {
         DIA_TR_ERR( "Failed to add the DCM core configurations into config tree." );

         return DIA_FAILED;
      }

      (void) f_configRef.addConfigItem( dcmConfigItem_up );
      DIA_TR_INF( "Successfully added the DCM core configurations into config tree." );
   }
   else
   {
      DIA_TR_ERR( "dcmFlatBufferPtr is nullptr." );

      return DIA_FAILED;
   }

   auto dem { rbDmFlatBufferPtr->dem() };

   if( nullptr == dem )
   {
      DIA_TR_INF( "DEM container is not available." );

      return DIA_SUCCESS;
   }

   auto demFlatBufferPtr { dem->Get( 0U ) };

   if( nullptr != demFlatBufferPtr )
   {
      // create the config tree for DEM
      auto demConfigItem_up { createCoreDemConfig( *demFlatBufferPtr ) };

      if( nullptr == demConfigItem_up )
      {
         DIA_TR_ERR( "Failed to add the DEM core configurations into config tree." );

         return DIA_FAILED;
      }

      (void) f_configRef.addConfigItem( demConfigItem_up );
      DIA_TR_INF( "Successfully added the DEM core configurations into config tree." );
   }
   else
   {
      DIA_TR_ERR( "demFlatBufferPtr is nullptr." );

      return DIA_FAILED;
   }

   auto doip { rbDmFlatBufferPtr->doip() };

   if( nullptr == doip )
   {
      DIA_TR_ERR( "Error while accessing DoIP container." );

      return DIA_FAILED;
   }

   auto doipFlatBufferPtr { doip->Get( 0U ) };

   if( nullptr != doipFlatBufferPtr )
   {
      // create the config tree for DoIP
      (void) createCoreDoIpConfig( f_configRef, *doipFlatBufferPtr );
      DIA_TR_INF( "Successfully added the DoIP core configurations into config tree." );
   }
   else
   {
      DIA_TR_ERR( "doipFlatBufferPtr is nullptr." );

      return DIA_FAILED;
   }

   auto uds_p { rbDmFlatBufferPtr->uds() };

   if( nullptr == uds_p )
   {
      DIA_TR_ERR( "Error while accessing UDS container." );

      return DIA_FAILED;
   }

   auto udsFlatBuffer_p { uds_p->Get( 0U ) };

   if( nullptr != udsFlatBuffer_p )
   {
      // create the config tree for UDS
      (void) createCoreUdsConfig( f_configRef, *udsFlatBuffer_p );
      DIA_TR_INF( "Successfully added the UDS core configurations into config tree." );
   }
   else
   {
      DIA_TR_ERR( "udsFlatBuffer_p is nullptr." );

      return DIA_FAILED;
   }

   auto ucore_p { rbDmFlatBufferPtr->ucore() };

   if( nullptr == ucore_p )
   {
      DIA_TR_ERR( "Error while accessing UCore container." );

      return DIA_FAILED;
   }

   auto ucoreFlatBuffer_p { ucore_p->Get( 0U ) };

   if( nullptr != ucoreFlatBuffer_p )
   {
      // create the config tree for uCore
      (void) createCoreUCoreConfig( f_configRef, *ucoreFlatBuffer_p );
      DIA_TR_INF( "Successfully added the Core uCore configurations into config tree." );
   }
   else
   {
      DIA_TR_ERR( "ucoreFlatBuffer_p is nullptr." );

      return DIA_FAILED;
   }

   createTpConfigurationTree( f_configRef );

   // create the config tree for ConversationConfiguration
   auto conversationConfigItem_up { createCoreConversationConfig( f_flatBufferRef ) };

   if( nullptr != conversationConfigItem_up )
   {
      (void) f_configRef.addConfigItem( conversationConfigItem_up );
      DIA_TR_INF( "Successfully added the Conversation core configuration into config tree." );
   }

   return DIA_SUCCESS;
}

std::unique_ptr<ukernel::ConfigurationItem> ConfigParserVrteFlatCfg::createCoreDcmConfig( const ARADIAGDFlatBuffer::Dcm& f_dcmFlatBufferRef )
{
   DIA_TR_SCOPE();
   auto sessions                 = f_dcmFlatBufferRef.sessionParams();
   auto commonProps              = f_dcmFlatBufferRef.diagnosticCommonProps();
   auto coreEngine               = f_dcmFlatBufferRef.coreEngine();
   auto serviceTable             = f_dcmFlatBufferRef.serviceTables();
   auto responseOnEventInstances = f_dcmFlatBufferRef.responseOnEventInstances();
   auto allDIDs                  = f_dcmFlatBufferRef.allDIDs();

   if( ( nullptr == sessions ) || ( nullptr == coreEngine ) || ( nullptr == serviceTable ) )
   {
      DIA_TR_ERR( "configurations are not available." );

      return nullptr;
   }

   auto configItemDcm = std::make_unique<ukernel::ConfigurationItem>( "DCM" );

   auto childItemSessionParams = createCoreDcmSessionParams( f_dcmFlatBufferRef );

   (void) configItemDcm->addChild( childItemSessionParams );

   auto childItemCoreEngine = createCoreEngineParams( f_dcmFlatBufferRef );

   if( nullptr == childItemCoreEngine )
   {
      DIA_TR_ERR( "Failed to parse Engine Parameters." );

      return nullptr;
   }

   (void) configItemDcm->addChild( childItemCoreEngine );

   if( 0U == serviceTable->size() )
   {
      DIA_TR_ERR( "No service table configured." );

      return nullptr;
   }

   if( serviceTable->size() > 1U )
   {
      DIA_TR_WRN( "We only support one service table but there are %u service tables configured! We will use the first one.", serviceTable->size() );
   }

   auto childItemServiceTable = createCoreDcmServiceTable( *serviceTable->Get( 0U ) );

   if( nullptr == childItemServiceTable )
   {
      DIA_TR_ERR( "Failed to parse service table configuration." );

      return nullptr;
   }

   (void) configItemDcm->addChild( childItemServiceTable );

   if( nullptr != allDIDs )
   {
      auto childItemAllDids = createCoreDcmAllDids( f_dcmFlatBufferRef );
      (void) configItemDcm->addChild( childItemAllDids );
   }
   else
   {
      DIA_TR_MIN( "allDIDs is null" );
   }

   if( nullptr != responseOnEventInstances )
   {
      auto childItemResponseOnEventInstances = createCoreDcmResponseOnEvent( f_dcmFlatBufferRef );
      (void) configItemDcm->addChild( childItemResponseOnEventInstances );
   }
   else
   {
      DIA_TR_MIN( "ResponseOnEventInstances is null" );
   }

   // create and add config item DiagnosticCommonProps to config tree
   if( nullptr != commonProps )
   {
      auto commonProp           = commonProps->Get( 0U );
      auto childItemCommonProps = std::make_unique<ukernel::ConfigurationItem>( "DiagnosticCommonProps" );

      (void) childItemCommonProps->setAttributeByID( std::string( "ClearDtcLimitation" ), commonProp->clearDtcLimitation() );
      (void) childItemCommonProps->setAttributeByID( std::string( "MaxNumberOfResponsePending" ), commonProp->maxNumberOfResponsePending() );
      (void) childItemCommonProps->setAttributeByID( std::string( "ResponseOnSecondDeclinedRequest" ), commonProp->responseOnSecondDeclinedRequest() );
      (void) configItemDcm->addChild( childItemCommonProps );
   }
   else
   {
      DIA_TR_MIN( "DiagnosticCommonProps not available." );
   }

   return configItemDcm;
}

std::unique_ptr<ukernel::ConfigurationItem> ConfigParserVrteFlatCfg::createCoreDcmAllDids( const ARADIAGDFlatBuffer::Dcm& f_dcmFlatBufferRef )
{
   DIA_TR_SCOPE();

   auto allDIDs          = f_dcmFlatBufferRef.allDIDs();
   auto childItemAllDIDs = std::make_unique<ukernel::ConfigurationItem>( "AllDIDs" );

   for( const auto& DIDItem : *allDIDs )
   {
      if( nullptr != DIDItem->name() )
      {
         auto childItemDID = std::make_unique<ukernel::ConfigurationItem>( DIDItem->name()->str() );
         (void) childItemDID->setAttributeByID( std::string( "id" ), DIDItem->id() );
         (void) childItemDID->setAttributeByID( std::string( "minimumLength" ), DIDItem->dataMinimumLength() );
         (void) childItemDID->setAttributeByID( std::string( "maximumLength" ), DIDItem->dataMaximumLength() );

         (void) childItemAllDIDs->addChild( childItemDID );
      }
      else
      {
         DIA_TR_ERR( "allDIDs[i].name not available DID:%hu.", DIDItem->id() );
      }
   }

   return childItemAllDIDs;
}

std::unique_ptr<ukernel::ConfigurationItem> ConfigParserVrteFlatCfg::createCoreDcmServiceTable( const ARADIAGDFlatBuffer::ServiceTableItem& f_serviceTableFlatBufferRef )
{
   DIA_TR_SCOPE();
   // create and add config item ServiceTable to config tree
   auto childItemServiceTable = std::make_unique<ukernel::ConfigurationItem>( "ServiceTable" );

   if( nullptr == f_serviceTableFlatBufferRef.instances() )
   {
      DIA_TR_ERR( "No service instances configured!" );

      return nullptr;
   }

   for( const auto& iterator : *f_serviceTableFlatBufferRef.instances() )
   {
      auto sid                   = iterator->serviceId();
      auto childItemServiceClass = std::make_unique<ukernel::ConfigurationItem>( std::to_string( static_cast<unsigned>( sid ) ) );
      (void) childItemServiceClass->setAttributeByID( std::string( "ServiceId" ), sid );
      (void) childItemServiceClass->setAttributeByID( std::string( "MaxDidToRead" ), iterator->maxDidToRead() );
      auto subFunctions = iterator->subFunctionIds();

      if( nullptr == subFunctions )
      {
         DIA_TR_ERR( "SubFunctionIds are not available for sid %x.", sid );
         continue;
      }

      for(const auto& subFunc : *subFunctions)
      {
         auto childItemSubFunc = std::make_unique<ukernel::ConfigurationItem>( std::to_string( static_cast<unsigned>( subFunc->subFuncId() ) ) );
         (void) childItemSubFunc->setAttributeByID( std::string( "SubFuncId" ), subFunc->subFuncId() );
         (void) childItemSubFunc->setAttributeByID( std::string( "RunLevel" ), subFunc->runLevel() );
         (void) childItemSubFunc->setAttributeByID( std::string( "LengthOfDID" ), subFunc->lengthOfDid() );
         auto bytesLength = subFunc->bytesLengthMap();

         if( ( ( 0x22U == sid ) || ( 0x2EU == sid ) || ( 0x31U == sid ) ) && ( nullptr != bytesLength ) ) // bytesLengthMAp only available for Routine, RDBI and WDBI
         {
            std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesLenMap;

            for(const auto& lengthMap : *bytesLength)
            {
               bytesLenMap[lengthMap->subFunctionId()] = std::make_pair( lengthMap->minMessagePayloadLength(), lengthMap->maxMessagePayloadLength() );
            }
            (void) childItemSubFunc->setAttributeByID( std::string( "BytesLengthMap" ), bytesLenMap );
         }

         auto allowedSessions = subFunc->allowedSessions();

         if( nullptr != allowedSessions )
         {
            std::vector<uint8_t> sessionsAllowed;

            for(const auto& allowedSession : *allowedSessions)
            {
               sessionsAllowed.push_back( allowedSession->accessPermLevelSession() );
            }
            (void) childItemSubFunc->setAttributeByID( std::string( "AllowedSessions" ), sessionsAllowed );
         }
         else
         {
            DIA_TR_ERR( "AllowedSessions are not available." );
         }

         auto reqSecLvls = subFunc->reqSecLvls();

         if( nullptr != reqSecLvls )
         {
            std::vector<uint32_t> secLevs;

            for(const auto& reqSecLvl : *reqSecLvls)
            {
               auto securityLevel = reqSecLvl->securityAccessPermissionLevel();

               if( nullptr != securityLevel )
               {
                  secLevs.push_back( ukernel::getHashCodeFromString( securityLevel->str() ) );
               }
               else
               {
                  DIA_TR_ERR( "SecurityAccessPermissionLevel not available" );
               }
            }

            if( secLevs.empty() )
            {
               DIA_TR_ERR( "There are no correctly configured ReqSecLvls available. Please check the SecurityAcessPermissionLevel." );
            }
            else
            {
               (void) childItemSubFunc->setAttributeByID( std::string( "RequiredSecurityLevels" ), secLevs );
            }
         }
         else
         {
            DIA_TR_ERR( "ReqSecLvls are not available." );
         }
         (void) childItemServiceClass->addChild( childItemSubFunc );
      }
      (void) childItemServiceTable->addChild( childItemServiceClass );
   }

   return childItemServiceTable;
}

std::unique_ptr<ukernel::ConfigurationItem> ConfigParserVrteFlatCfg::createCoreDcmSessionParams( const ARADIAGDFlatBuffer::Dcm& f_dcmFlatBufferRef )
{
   DIA_TR_SCOPE();

   auto sessions = f_dcmFlatBufferRef.sessionParams();

   // create and add config item SessionParams into the config tree
   auto childItemSessionParams = std::make_unique<ukernel::ConfigurationItem>( "SessionParams" );

   for( const auto& session : *sessions )
   {
      auto name = session->sessionName();

      if( nullptr != name )
      {
         auto childItemSession = std::make_unique<ukernel::ConfigurationItem>( name->str() );
         (void) childItemSession->setAttributeByID( std::string( "SessionId" ), session->sessionId() );
         (void) childItemSession->setAttributeByID( std::string( "P2ServerMax" ), session->p2ServerMax() );
         (void) childItemSession->setAttributeByID( std::string( "P2StarServerMax" ), session->p2StarServerMax() );
         (void) childItemSession->setAttributeByID( std::string( "P2ServerMaxThreshold" ), session->p2ServerMaxThreshold() );
         (void) childItemSession->setAttributeByID( std::string( "P2StarServerMaxThreshold" ), session->p2StarServerMaxThreshold() );
         (void) childItemSessionParams->addChild( childItemSession );
      }
      else
      {
         DIA_TR_ERR( "Session name not available." );
      }
   }

   return childItemSessionParams;
}

std::unique_ptr<ukernel::ConfigurationItem> ConfigParserVrteFlatCfg::createCoreEngineParams( const ARADIAGDFlatBuffer::Dcm& f_dcmFlatBufferRef )
{
   DIA_TR_SCOPE();

   if( nullptr == f_dcmFlatBufferRef.coreEngine() )
   {
      DIA_TR_ERR( "CoreEngine configuration not available." );

      return nullptr;
   }

   auto coreEngineCfg = f_dcmFlatBufferRef.coreEngine()->Get( 0U );

   if( nullptr == coreEngineCfg )
   {
      DIA_TR_ERR( "CoreEngine container does not contain valid pointer." );

      return nullptr;
   }

   auto manufacturerSupplierValidation = coreEngineCfg->manufacturerSupplierValidation();

   if( nullptr == manufacturerSupplierValidation )
   {
      DIA_TR_ERR( "ManufacturerSupplierValidation container does not contain valid pointer." );

      return nullptr;
   }
   // create and add config item CoreEngine to config tree
   auto childItemCoreEngine = std::make_unique<ukernel::ConfigurationItem>( "CoreEngine" );

   auto validation                              = manufacturerSupplierValidation->Get( 0U );
   auto childItemManufacturerSupplierValidation = std::make_unique<ukernel::ConfigurationItem>( "ManufacturerSupplierValidation" );

   (void) childItemManufacturerSupplierValidation->setAttributeByID( std::string( "ManufacturerValidation" ), validation->manufacturerValidation() );
   (void) childItemManufacturerSupplierValidation->setAttributeByID( std::string( "SupplierValidation" ), validation->supplierValidation() );
   (void) childItemCoreEngine->addChild( childItemManufacturerSupplierValidation );

   return childItemCoreEngine;
}

std::unique_ptr<ukernel::ConfigurationItem> ConfigParserVrteFlatCfg::createCoreDcmResponseOnEvent( const ARADIAGDFlatBuffer::Dcm& f_dcmFlatBufferRef )
{
   DIA_TR_SCOPE();
   auto responseOnEventInstances = f_dcmFlatBufferRef.responseOnEventInstances();

   auto childItemResponseOnEventInstances = std::make_unique<ukernel::ConfigurationItem>( "ResponseOnEventInstances" );

   for( const auto& eventInstance : *responseOnEventInstances )
   {
      auto name = eventInstance->roeInstanceName();

      if( nullptr != name )
      {
         auto childItemEventInstance = std::make_unique<ukernel::ConfigurationItem>( name->str() );
         (void) childItemEventInstance->setAttributeByID( std::string( "subFunction" ), eventInstance->subFunction() );
         std::vector<uint8_t> respWindowTimes;
         auto                 eventWindows = eventInstance->eventWindows();

         if( nullptr != eventWindows )
         {
            for( const auto& eventWindow: *eventWindows )
            {
               respWindowTimes.push_back( static_cast<uint8_t>( eventWindow->eventWindowTime() ) );
            }
         }
         else
         {
            DIA_TR_MIN( "EventWindows is nullptr" );
         }

         (void) childItemEventInstance->setAttributeByID( std::string( "eventWindows" ), respWindowTimes );
         (void) childItemEventInstance->setAttributeByID( std::string( "maxNumberOfStoredDtcStatusChangedEvents" ), eventInstance->maxNumberOfStoredDtcStatusChangedEvents() );
         (void) childItemEventInstance->setAttributeByID( std::string( "maxNumChangeOfDataIdentifierEvents" ), eventInstance->maxNumChangeOfDataIdentifierEvents() );
         (void) childItemEventInstance->setAttributeByID( std::string( "maxNumComparisonOfValueEvents" ), eventInstance->maxNumComparisonOfValueEvents() );
         (void) childItemEventInstance->setAttributeByID( std::string( "maxSupportedDidLength" ), eventInstance->maxSupportedDidLength() );
         (void) childItemEventInstance->setAttributeByID( std::string( "responseOnEventSchedulerRate" ), eventInstance->responseOnEventSchedulerRate() );

         (void) childItemResponseOnEventInstances->addChild( childItemEventInstance );
      }
      else
      {
         DIA_TR_ERR( "Response On Event Instance Name not available." );
      }
   }

   return childItemResponseOnEventInstances;
}

std::unique_ptr<ukernel::ConfigurationItem> ConfigParserVrteFlatCfg::createCoreDemConfig( const ARADIAGDFlatBuffer::Dem& f_demFlatBufferRef )
{
   DIA_TR_SCOPE();
   auto eventMemories = f_demFlatBufferRef.eventMemoryConfigurationData();

   if( nullptr == eventMemories )
   {
      DIA_TR_ERR( "EventMemories is nullptr" );

      return nullptr;
   }

   auto memories = eventMemories->Get( 0U )->memories();

   if( nullptr == memories )
   {
      DIA_TR_ERR( "Memories container is nullptr" );

      return nullptr;
   }
   auto demFileName = eventMemories->Get( 0U )->generalDemInformationFilename();

   if( nullptr == demFileName )
   {
      DIA_TR_ERR( "DemFileName container is nullptr" );

      return nullptr;
   }

   auto configItemDem = std::make_unique<ukernel::ConfigurationItem>( "DEM" );
   // create and add config Item eventMemoryConfigurationData into the config tree
   auto childItemEventMemoryParams = std::make_unique<ukernel::ConfigurationItem>( "EventMemoryConfigurationData" );

   (void) childItemEventMemoryParams->setAttributeByID( std::string( "GeneralDemInformationFilename" ), demFileName->str() );

   for( const auto& eventMemory : *memories )
   {
      auto fileName   = eventMemory->fileName();
      auto memoryId   = eventMemory->memoryId();
      auto memoryKind = eventMemory->memoryKind();

      if( ( nullptr == fileName ) || ( nullptr == memoryId ) || ( nullptr == memoryKind ) )
      {
         DIA_TR_ERR( "FileName or MemoryId or MemoryKind is nullptr" );

         continue;
      }

      auto memory = createCoreDemMemories( *eventMemory );

      if( nullptr != memory )
      {
         (void) childItemEventMemoryParams->addChild( memory );
      }
      else
      {
         DIA_TR_INF( "Unable to add child to config item memory" );
      }
   }
   (void) configItemDem->addChild( childItemEventMemoryParams );

   return configItemDem;
}

std::unique_ptr<ukernel::ConfigurationItem> ConfigParserVrteFlatCfg::createCoreDemMemories( const ARADIAGDFlatBuffer::Memory& f_demFlatBufferMemoryRef )
{
   DIA_TR_SCOPE();
   auto fileName   = f_demFlatBufferMemoryRef.fileName();
   auto memoryId   = f_demFlatBufferMemoryRef.memoryId();
   auto memoryKind = f_demFlatBufferMemoryRef.memoryKind();

   if( ( nullptr == memoryId ) || ( nullptr == memoryKind ) || ( nullptr == fileName ) )
   {
      DIA_TR_ERR( "FileName or MemoryId or MemoryKind is nullptr" );

      return nullptr;
   }

   auto memory = std::make_unique<ukernel::ConfigurationItem>( memoryId->str() );

   (void) memory->setAttributeByID( std::string( "MemoryId" ), memoryId->str() );

   (void) memory->setAttributeByID( std::string( "MemoryKind" ), memoryKind->str() );

   (void) memory->setAttributeByID( std::string( "UdsMemoryId" ), f_demFlatBufferMemoryRef.udsMemoryId() );
   (void) memory->setAttributeByID( std::string( "StatusAvailabilityMask" ), f_demFlatBufferMemoryRef.statusAvailabilityMask() );

   (void) memory->setAttributeByID( std::string( "FileName" ), fileName->str() );

   //eventRecords
   auto eventRecords = f_demFlatBufferMemoryRef.eventRecords();

   if( nullptr == eventRecords )
   {
      DIA_TR_INF( "%s has no EventRecords", memoryId->str() );

      return nullptr;
   }

   for( const auto& eventRecord : *eventRecords )
   {
      auto dtcName   = eventRecord->dtcName();
      auto opCycName = eventRecord->operationCycle();

      if( ( nullptr == dtcName ) || ( nullptr == opCycName ) )
      {
         DIA_TR_ERR( "dtcName or operationCycle is nullptr" );
         continue;
      }
      auto childItemEventRecord = createCoreDemEventRecords( *eventRecord );
      (void) memory->addChild( childItemEventRecord );
   }

   return memory;
}

std::unique_ptr<ukernel::ConfigurationItem> ConfigParserVrteFlatCfg::createCoreDemEventRecords( const ARADIAGDFlatBuffer::EventRecord& f_demFlatBufferEventRecordRef )
{
   DIA_TR_SCOPE();

   if( ( nullptr == f_demFlatBufferEventRecordRef.dtcName() ) || ( nullptr == f_demFlatBufferEventRecordRef.operationCycle() ) )
   {
      DIA_TR_ERR( "dtcName or operationCycle is nullptr" );

      return nullptr;
   }

   auto childItemEventRecord = std::make_unique<ukernel::ConfigurationItem>( f_demFlatBufferEventRecordRef.dtcName()->str() );

   (void) childItemEventRecord->setAttributeByID( std::string( "ITC" ), f_demFlatBufferEventRecordRef.itc() );
   (void) childItemEventRecord->setAttributeByID( std::string( "DTC" ), f_demFlatBufferEventRecordRef.dtc() );
   (void) childItemEventRecord->setAttributeByID( std::string( "TripCounterAlgorithm" ), static_cast<dem::TripCounterAlgorithm>( f_demFlatBufferEventRecordRef.tripCounterAlgorithm() ) );
   (void) childItemEventRecord->setAttributeByID( std::string( "TripCounterThreshold" ), f_demFlatBufferEventRecordRef.tripCounterThreshold() );
   (void) childItemEventRecord->setAttributeByID( std::string( "OccurrenceCounterProcessing" ), static_cast<dem::OccurrenceCounterProcessing>( f_demFlatBufferEventRecordRef.occurrenceCounterProcessing() ) );

   //aging
   auto isAgingAllowed = f_demFlatBufferEventRecordRef.agingAllowed();

   (void) childItemEventRecord->setAttributeByID( std::string( "AgingAllowed" ), isAgingAllowed );

   if( isAgingAllowed )
   {
      (void) childItemEventRecord->setAttributeByID( std::string( "AgingThreshold" ), f_demFlatBufferEventRecordRef.agingThreshold() );
      auto agingCycle = f_demFlatBufferEventRecordRef.agingCycle();

      if( nullptr != agingCycle )
      {
         (void) childItemEventRecord->setAttributeByID( std::string( "AgingCycle" ), agingCycle->str() );
      }
      else
      {
         DIA_TR_ERR( "AgingCycle is nullptr" );
      }
      (void) childItemEventRecord->setAttributeByID( std::string( "AgingRequiresTestedCycle" ), f_demFlatBufferEventRecordRef.agingRequiresTestedCycle() );
      (void) childItemEventRecord->setAttributeByID( std::string( "StatusBitHandlingTestFailedSinceLastClear" ), static_cast<dem::eDiagnosticStatusBitHandlingTestFailedSinceLastClear>( f_demFlatBufferEventRecordRef.statusBitHandlingTestFailedSinceLastClear() ) );
   }

   (void) childItemEventRecord->setAttributeByID( std::string( "Severity" ), f_demFlatBufferEventRecordRef.severity() );
   (void) childItemEventRecord->setAttributeByID( std::string( "Significance" ), f_demFlatBufferEventRecordRef.significance() );

   (void) childItemEventRecord->setAttributeByID( std::string( "OperationCycle" ), f_demFlatBufferEventRecordRef.operationCycle()->str() );

   (void) childItemEventRecord->setAttributeByID( std::string( "ImmediateNvDataStorageOnFirstOccurrence" ), f_demFlatBufferEventRecordRef.immediateNvDataStorageOnFirstOccurrence() );

   (void) childItemEventRecord->setAttributeByID( std::string( "SnapshotDataTypeOfRecordNumeration" ), static_cast<dem::eTypeOfSnapshotDataRecordNumeration>( f_demFlatBufferEventRecordRef.snapshotDataTypeOfRecordNumeration() ) );
   (void) childItemEventRecord->setAttributeByID( std::string( "SnapshotDataMaxNumberOfRecords" ), f_demFlatBufferEventRecordRef.snapshotDataMaxNumberOfRecords() );
   std::vector<uint16_t> snapshotDataFreezeFrameIdVec {};
   auto                  snapshotDataFreezeFrameIds = f_demFlatBufferEventRecordRef.snapshotDataFreezeFrameIds();

   //snapshotDataFreezeFrameIds
   if( nullptr != snapshotDataFreezeFrameIds )
   {
      for( const auto& snapshotDataFreezeFrameId : *snapshotDataFreezeFrameIds )
      {
         snapshotDataFreezeFrameIdVec.push_back( snapshotDataFreezeFrameId->snapShotRecordDid() );
      }
   }
   else
   {
      DIA_TR_MIN( "SnapshotDataFreezeFrameIds is nullptr" );
   }
   (void) childItemEventRecord->setAttributeByID( std::string( "SnapshotDataFreezeFrameIDs" ), snapshotDataFreezeFrameIdVec );
   std::shared_ptr<dia::dem::SnapshotDataCollectionStrategy> snapshotDataCollectionStrategy { dia::dem::SnapshotDataCollectionStrategyVrte::getInstance() };

   (void) childItemEventRecord->setAttributeByID( std::string( "SnapshotDataCollectionStrategy" ), snapshotDataCollectionStrategy );
   std::shared_ptr<dia::dem::ExtendedDataCollectionStrategy> extendedDataCollectionStrategy { dia::dem::ExtendedDataCollectionStrategyVrte::getInstance() };

   (void) childItemEventRecord->setAttributeByID( std::string( "ExtendedDataCollectionStrategy" ), extendedDataCollectionStrategy );

   //extended data records
   auto extendedDataRecords = f_demFlatBufferEventRecordRef.extendedDataRecords();

   if( nullptr != extendedDataRecords )
   {
      auto childItemExtendedDataRecord = createCoreDemExtendedDataRecords( f_demFlatBufferEventRecordRef );

      (void) childItemEventRecord->addChild( childItemExtendedDataRecord );
   }
   else
   {
      DIA_TR_MIN( "Extended Data Record is nullptr" );
   }
   //Snapshot Data Configured
   auto snapshotDataConfigured = f_demFlatBufferEventRecordRef.snapshotDataConfigured();

   if( nullptr != snapshotDataConfigured )
   {
      auto childItemSnapshotData = createCoreDemSnapshotData( f_demFlatBufferEventRecordRef );

      (void) childItemEventRecord->addChild( childItemSnapshotData );
   }
   else
   {
      DIA_TR_MIN( "Snapshot data is nullptr" );
   }

   return childItemEventRecord;
}

std::unique_ptr<ukernel::ConfigurationItem> ConfigParserVrteFlatCfg::createCoreDemExtendedDataRecords( const ARADIAGDFlatBuffer::EventRecord& f_demFlatBufferEventRecordRef )
{
   DIA_TR_SCOPE();
   auto extendedDataRecords         = f_demFlatBufferEventRecordRef.extendedDataRecords();
   auto childItemExtendedDataRecord = std::make_unique<ukernel::ConfigurationItem>( std::string( "ExtendedDataRecord" ) );

   for( const auto& extendedDataRecord : *extendedDataRecords )
   {
      auto recordNumber     = extendedDataRecord->recordNumber();
      auto extendedDataName = extendedDataRecord->extendedDataName();

      if( nullptr != extendedDataName )
      {
         auto extendedData = createCoreDemExtendedRecord( *extendedDataRecord );
         (void) childItemExtendedDataRecord->addChild( extendedData );
      }
      else
      {
         DIA_TR_ERR( "No extendedDataName configured for Record Number %d ", recordNumber );
      }
   }

   return childItemExtendedDataRecord;
}

std::unique_ptr<ukernel::ConfigurationItem> ConfigParserVrteFlatCfg::createCoreDemExtendedRecord( const ARADIAGDFlatBuffer::ExtendedDataRecord& f_demFlatBufferExtendedDataRecordRef )
{
   auto recordNumber { f_demFlatBufferExtendedDataRecordRef.recordNumber() };

   DIA_DBG_TR_INF1( "Create Record number == %u", static_cast<uint32_t>( recordNumber ) );
   auto extendedDataName { f_demFlatBufferExtendedDataRecordRef.extendedDataName() };

   if( nullptr == extendedDataName )
   {
      DIA_TR_ERR( "No extendedDataName configured for Record Number %d ", recordNumber );

      return nullptr;
   }

   auto extendedData_up { std::make_unique<ukernel::ConfigurationItem>( std::string( extendedDataName->str() ) ) };

   (void) extendedData_up->setAttributeByID( std::string( "RecordNumber" ), recordNumber );
   (void) extendedData_up->setAttributeByID( std::string( "Update" ), f_demFlatBufferExtendedDataRecordRef.update() );
   (void) extendedData_up->setAttributeByID( std::string( "Trigger" ), static_cast<dem::eTriggerDataCapture>( f_demFlatBufferExtendedDataRecordRef.trigger() ) );

   auto dataElements { f_demFlatBufferExtendedDataRecordRef.recordElements() };

   if( nullptr != dataElements )
   {
      std::vector<dem::DiagnosticParameter> recordElements;
      createCoreDemRecordElements( f_demFlatBufferExtendedDataRecordRef, recordElements );
      (void) extendedData_up->setAttributeByID( std::string( "RecordElement" ), recordElements );
   }
   else
   {
      DIA_TR_MIN( "No data Elements configured for Record Number %d ", recordNumber );
   }

   return extendedData_up;
}

void ConfigParserVrteFlatCfg::createCoreDemRecordElements( const ARADIAGDFlatBuffer::ExtendedDataRecord& f_demFlatBufferExtendedDataRecordRef, std::vector<dem::DiagnosticParameter>& f_recordElements )
{
   auto dataElements { f_demFlatBufferExtendedDataRecordRef.recordElements() };

   for(const auto& dataElement : *dataElements )
   {
      auto recordName { dataElement->recordName() };
      auto baseTypeName { dataElement->baseTypeName() };

      if( ( nullptr == recordName ) || ( nullptr == baseTypeName ) )
      {
         DIA_TR_ERR( "Record Name or Base Type Name is nullptr" );
         continue;
      }

      dem::DiagnosticParameter recordDataElement;
      recordDataElement.m_Name = recordName->str();
      DIA_DBG_TR_INF5( "Record Name: %s", recordDataElement.m_Name );
      recordDataElement.m_BitOffset = dataElement->bitOffset();
      DIA_DBG_TR_INF5( "Record BitOffset: %u", recordDataElement.m_BitOffset );
      recordDataElement.m_BaseType_Size = static_cast<uint8_t>( dataElement->baseTypeSize() );
      DIA_DBG_TR_INF5( "Record BaseType_Size: %u", static_cast<uint32_t>( recordDataElement.m_BaseType_Size ) );
      recordDataElement.m_BaseType_Name = baseTypeName->str();
      DIA_DBG_TR_INF5( "Record m_BaseType_Name: %s", recordDataElement.m_BaseType_Name );
      recordDataElement.m_ArraySizeSemantics = static_cast<uint8_t>( dataElement->arraySizeSemantics() );
      DIA_DBG_TR_INF5( "Record ArraySizeSemantics: %u", static_cast<uint32_t>( recordDataElement.m_ArraySizeSemantics ) );
      recordDataElement.m_MaxNumberOfElements = dataElement->maxNumberOfElements();
      DIA_DBG_TR_INF5( "Record MaxNumberOfElements: %u", recordDataElement.m_MaxNumberOfElements );
      recordDataElement.m_DataElementType = static_cast<dem::eDataElementType>( dataElement->dataElementType() );
      f_recordElements.push_back( recordDataElement );
   }
}

std::unique_ptr<ukernel::ConfigurationItem> ConfigParserVrteFlatCfg::createCoreDemSnapshotData( const ARADIAGDFlatBuffer::EventRecord& f_demFlatBufferEventRecordRef )
{
   DIA_TR_SCOPE();
   auto snapshotDataConfigured = f_demFlatBufferEventRecordRef.snapshotDataConfigured();
   auto childItemSnapshotData  = std::make_unique<ukernel::ConfigurationItem>( std::string( "SnapshotDataConfigured" ) );

   for( const auto& snapshotData : *snapshotDataConfigured )
   {
      auto snapshotDataName = snapshotData->snapshotName();

      if( nullptr != snapshotDataName )
      {
         std::unique_ptr<ukernel::ConfigurationItem> snapshotConfig { std::make_unique<ukernel::ConfigurationItem>( std::string( snapshotDataName->str() ) ) };
         (void) snapshotConfig->setAttributeByID( std::string( "RecordNumber" ), snapshotData->recordNumber() );
         (void) snapshotConfig->setAttributeByID( std::string( "Update" ), snapshotData->update() );
         (void) snapshotConfig->setAttributeByID( std::string( "Trigger" ), static_cast<dem::eTriggerDataCapture>( snapshotData->trigger() ) );
         (void) childItemSnapshotData->addChild( snapshotConfig );
      }
      else
      {
         DIA_TR_ERR( "Snapshot name is nullptr" );
      }
   }

   return childItemSnapshotData;
}

void ConfigParserVrteFlatCfg::createCoreDoIpConfig( dia::ukernel::Configuration& f_configRef, const ARADIAGDFlatBuffer::DoIP& f_flatBufferRef )
{
   DIA_TR_SCOPE();

   std::unique_ptr<ukernel::ConfigurationItem> configItemDoIp_up { std::make_unique<ukernel::ConfigurationItem>( "DoIp" ) };

   if( nullptr == f_flatBufferRef.ethernetName() )
   {
      DIA_TR_FAT( "No Ethernet name is given, system will shut down!" );
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "No Ethernet name is given" );
   }
   else
   {
      (void) configItemDoIp_up->setAttributeByID( "EthernetName", f_flatBufferRef.ethernetName()->str() );
   }

   auto server_p { f_flatBufferRef.doIpServer() };

   if( nullptr == server_p )
   {
      DIA_TR_FAT( "DoIP.Server is not configured" );
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "DoIP.Server is not configured" );
   }
   auto doipServerFlatBuffer_p { server_p->Get( 0U ) };

   if( nullptr != doipServerFlatBuffer_p )
   {
      // create the config tree for DoIPServer
      (void) createCoreDoIpServerConfig( configItemDoIp_up, *doipServerFlatBuffer_p );
      DIA_TR_INF( "Successfully added the DoIPServer core configurations into config tree." );
   }
   else
   {
      DIA_TR_ERR( "doipServerFlatBuffer_p is nullptr." );
   }

   std::string dynamicVinFactoryMethodName { "ReadDynamicVin" };

   (void) configItemDoIp_up->setAttributeByID( "DynamicVinFactoryMethodName", dynamicVinFactoryMethodName );

   ukernel::MicroCore* const microCore_p { ukernel::getInstanceOfMicroCore() };

   if( nullptr != microCore_p )
   {
      // get reference to Factory
      ukernel::Factory* factory_p { microCore_p->getFactory() };

      if( nullptr != factory_p )
      {
         auto isVINfromDID { f_flatBufferRef.VINfromDID() };

         // if there is a DID with representsVin as true, then register method to read dynamic VIN
         if( isVINfromDID )
         {
            if( DIA_SUCCESS != factory_p->addFactoryMethodGeneric( dynamicVinFactoryMethodName, dia::vrteplugin::rbdiag::udsservices::ReadVinByDid::readDynamicVIN ) )
            {
               DIA_TR_WRN( "Failed to add dynamic Vin factory method!" );
            }
         }
      }
      else
      {
         DIA_TR_WRN( "factory_p is a nullptr" );
      }
   }
   else
   {
      DIA_TR_WRN( "microCore_p is a nullptr" );
   }

   (void) configItemDoIp_up->setAttributeByID( "BusNumberEthernet", static_cast<uint8_t>( 0U ) );
   (void) configItemDoIp_up->setAttributeByID( "RouteNumberLocal", static_cast<uint8_t>( 0U ) );

   if( nullptr == f_flatBufferRef.eid() )
   {
      const std::string defaultEid { "000000000000" };
      DIA_TR_ERR( "DoIP Eid is not configured and it is set to default value: %s", defaultEid );
      (void) configItemDoIp_up->setAttributeByID( "Eid", defaultEid );
   }
   else
   {
      (void) configItemDoIp_up->setAttributeByID( "Eid", f_flatBufferRef.eid()->str() );
   }

   if( nullptr == f_flatBufferRef.gid() )
   {
      const std::string defaultGid { "000000000000" };
      DIA_TR_ERR( "DoIP Gid is not configured and it is set to default value: %s", defaultGid );
      (void) configItemDoIp_up->setAttributeByID( "Gid", defaultGid );
   }
   else
   {
      (void) configItemDoIp_up->setAttributeByID( "Gid", f_flatBufferRef.gid()->str() );
   }

   (void) configItemDoIp_up->setAttributeByID( "DoIpProtocolVersion", f_flatBufferRef.doIpProtocolVersion() );
   (void) configItemDoIp_up->setAttributeByID( "DoIpSaLocal", f_flatBufferRef.serverAddress() );
   (void) configItemDoIp_up->setAttributeByID( "Port", f_flatBufferRef.port() );

   // Note: Use default VIN until VIN handling is provided
   if( nullptr != f_flatBufferRef.vin() )
   {
      (void) configItemDoIp_up->setAttributeByID( "Vin", f_flatBufferRef.vin()->str() );
   }
   else
   {
      std::string const defaultVin { "00000000000000000" };
      DIA_TR_INF( "VIN not configured we will use default value: %s", defaultVin );
      (void) configItemDoIp_up->setAttributeByID( "Vin", defaultVin );
   }

   (void) configItemDoIp_up->setAttributeByID( "OemSpecificRoutingActivationResponseBytesUsed", f_flatBufferRef.oemSpecificRoutingActivationResponseBytesUsed() );
   (void) configItemDoIp_up->setAttributeByID( "GidVinStatusByteUsed", f_flatBufferRef.gidVinStatusByteUsed() );

   (void) f_configRef.addConfigItem( configItemDoIp_up );
}

void ConfigParserVrteFlatCfg::createCoreDoIpServerConfig( std::unique_ptr<dia::ukernel::ConfigurationItem>& configItem_up, const ARADIAGDFlatBuffer::DoIpServer& f_flatBufferRef )
{
   auto configItemDoIpServer_up { std::make_unique<ukernel::ConfigurationItem>( "Server" ) };

   (void) configItemDoIpServer_up->setAttributeByID( "UdpBufferSize", static_cast<uint32_t>( 128U ) );

   (void) configItemDoIpServer_up->setAttributeByID( "AliveCheckResponseTimeout", f_flatBufferRef.aliveCheckResponseTimeout() );
   (void) configItemDoIpServer_up->setAttributeByID( "GeneralInactivityTime", f_flatBufferRef.generalInactivityTime() );
   (void) configItemDoIpServer_up->setAttributeByID( "InitialInactivityTime", f_flatBufferRef.initialInactivityTime() );
   (void) configItemDoIpServer_up->setAttributeByID( "InitialVehicleAnnouncementTime", f_flatBufferRef.initialVehicleAnnouncementTime() );
   (void) configItemDoIpServer_up->setAttributeByID( "MaxUdpRequestPerMessage", static_cast<uint16_t>( 3U ) );
   (void) configItemDoIpServer_up->setAttributeByID( "TcpBufferSize", f_flatBufferRef.tcpBufferSize() );
   (void) configItemDoIpServer_up->setAttributeByID( "TcpMaxMessageSize", f_flatBufferRef.tcpMaxMessageSize() );
   (void) configItemDoIpServer_up->setAttributeByID( "VehicleAnnouncementInterval", f_flatBufferRef.vehicleAnnouncementInterval() );
   (void) configItemDoIpServer_up->setAttributeByID( "VehicleAnnouncementRepetition", f_flatBufferRef.vehicleAnnouncementRepetition() );

   auto thread_p { f_flatBufferRef.doIpServerThread() };

   if( nullptr != thread_p )
   {
      auto doIpThread_up { createThread( thread_p->Get( 0U ) ) };

      if( nullptr == doIpThread_up )
      {
         DIA_TR_ERR( "Failed to add the DoIP.Server.Thread configurations into config tree." );
      }
      else
      {
         (void) configItemDoIpServer_up->addChild( doIpThread_up );
         DIA_TR_INF( "Successfully added the DoIp.Server.Thread configurations into config tree." );
      }
   }
   else
   {
      DIA_TR_WRN( "DoIP.Server.Thread is not configured." );
   }

   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
   auto routeNumberToRouteTarget_p { f_flatBufferRef.routeNumberToRouteTarget() };

   if( nullptr == routeNumberToRouteTarget_p )
   {
      DIA_TR_ERR( "routeNumberToRouteTarget is not configured" );
   }
   else
   {
      auto configItemRouteNumberToRouteTarget_up { std::make_unique<ukernel::ConfigurationItem>( "RouteNumberToRouteTarget" ) };

      auto configItemTargetSAToRoutingActivationTarget_up { std::make_unique<ukernel::ConfigurationItem>( "TargetSaToRoutingActivationTarget" ) };

      for( flatbuffers::uoffset_t TargetSA_Counter { 0U }; TargetSA_Counter < routeNumberToRouteTarget_p->size(); ++TargetSA_Counter )
      {
         auto elem_p { routeNumberToRouteTarget_p->Get( TargetSA_Counter ) };

         if( nullptr != elem_p )
         {
            auto configItemRouteNumberToRouteTargetList_up { std::make_unique<ukernel::ConfigurationItem>( "RouteNumberToRouteTarget" + std::to_string( TargetSA_Counter ) ) };
            auto configItemTargetSAToRoutingActivationTargetList_up { std::make_unique<ukernel::ConfigurationItem>( "TargetSaToRoutingActivationTarget" + std::to_string( TargetSA_Counter ) ) };

            (void) configItemRouteNumberToRouteTargetList_up->setAttributeByID( "RouteNumber", static_cast<uint8_t>( 0U ) ); // RouteNumber is always 0 in VRTE
            (void) configItemRouteNumberToRouteTargetList_up->setAttributeByID( "TargetSa", elem_p->targetSa() );

            (void) configItemTargetSAToRoutingActivationTargetList_up->setAttributeByID( "TargetSa", elem_p->targetSa() );
            (void) configItemTargetSAToRoutingActivationTargetList_up->setAttributeByID( "TargetRouting", elem_p->targetSa() );     // in VRTE this is the same value as TargetSa
            (void) configItemTargetSAToRoutingActivationTargetList_up->setAttributeByID( "BusNumber", static_cast<uint8_t>( 0U ) ); // in VRTE always 0

            (void) configItemRouteNumberToRouteTarget_up->addChild( configItemRouteNumberToRouteTargetList_up );
            (void) configItemTargetSAToRoutingActivationTarget_up->addChild( configItemTargetSAToRoutingActivationTargetList_up );
         }
         else
         {
            DIA_TR_ERR( "DoIP.Server.RouteNumberToRouteTarget is not configured." );
         }
      }

      (void) configItemDoIpServer_up->addChild( configItemRouteNumberToRouteTarget_up );
      (void) configItemDoIpServer_up->addChild( configItemTargetSAToRoutingActivationTarget_up );
   }

   //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
   auto testerSAToTesterCfg_p { f_flatBufferRef.testerSaToTesterCfg() };

   if( nullptr == testerSAToTesterCfg_p )
   {
      DIA_TR_ERR( "testerSAToTesterCfg_p is not configured" );
   }
   else
   {
      auto configItemTesterSaToTesterCfg_up { std::make_unique<ukernel::ConfigurationItem>( "TesterSaToTesterCfg" ) };
      auto configItemTesterSaToRouteNumber_up { std::make_unique<ukernel::ConfigurationItem>( "TesterSaToRouteNumber" ) };

      // store MaxTesterConnections directly in DoIp config for easier use
      (void) configItem_up->setAttributeByID( "MaxTesterConnections", static_cast<uint8_t>( std::min( 255U, static_cast<uint32_t>( testerSAToTesterCfg_p->size() ) ) ) );

      for( flatbuffers::uoffset_t TargetSA_Counter { 0U }; TargetSA_Counter < testerSAToTesterCfg_p->size(); ++TargetSA_Counter )
      {
         auto mapping { testerSAToTesterCfg_p->Get( TargetSA_Counter ) };

         auto configItemTesterSaToTesterCfgList_up { std::make_unique<ukernel::ConfigurationItem>( "TesterSaToTesterCfg" + std::to_string( TargetSA_Counter ) ) };
         auto configItemTesterSaToRouteNumberList_up { std::make_unique<ukernel::ConfigurationItem>( "TesterSaToRouteNumber" + std::to_string( TargetSA_Counter ) ) };

         if( nullptr == mapping )
         {
            DIA_TR_ERR( "DoIP.Server.TesterSaToTesterCfg is not configured." );
         }
         else
         {
            configItemTesterSaToTesterCfgList_up->setAttributeByID( "TesterSa", mapping->testerSa() );
            configItemTesterSaToTesterCfgList_up->setAttributeByID( "NumEchoBytesDiagAckNack", mapping->numEchoBytesDiagAckNack() );
            configItemTesterSaToTesterCfgList_up->setAttributeByID( "Priority", mapping->priority() );

            configItemTesterSaToRouteNumberList_up->setAttributeByID( "TesterSa", mapping->testerSa() );
            configItemTesterSaToRouteNumberList_up->setAttributeByID( "RouteNumber", static_cast<uint8_t>( 0U ) ); // route number is always 0 in VRTE

            configItemTesterSaToTesterCfg_up->addChild( configItemTesterSaToTesterCfgList_up );
            configItemTesterSaToRouteNumber_up->addChild( configItemTesterSaToRouteNumberList_up );
         }
      }
      configItemDoIpServer_up->addChild( configItemTesterSaToTesterCfg_up );
      configItemDoIpServer_up->addChild( configItemTesterSaToRouteNumber_up );
   }

   (void) configItem_up->addChild( configItemDoIpServer_up );
}

std::unique_ptr<ukernel::ConfigurationItem> ConfigParserVrteFlatCfg::createThread( const ARADIAGDFlatBuffer::Thread* f_thread_p )
{
   if( nullptr == f_thread_p )
   {
      DIA_TR_ERR( "Thread config is missing at element 0. Return nullptr" );

      return nullptr;
   }

   auto configItemThread_up { std::make_unique<ukernel::ConfigurationItem>( "Thread" ) };

   DIA_TR_INF( "DoIP.Thread Setting Priority  == %d", f_thread_p->priority() );
   DIA_TR_INF( "DoIP.Thread Setting Scheduler == %d", f_thread_p->scheduler() );
   (void) configItemThread_up->setAttributeByID( "Priority", f_thread_p->priority() );
   (void) configItemThread_up->setAttributeByID( "Scheduler", f_thread_p->scheduler() );

   if( 0U != f_thread_p->stackSize() )
   {
      DIA_TR_INF( "DoIP.Thread Setting StackSize == %u", f_thread_p->stackSize() );
      (void) configItemThread_up->setAttributeByID( "StackSize", f_thread_p->stackSize() );
   }
   else
   {
      DIA_TR_INF( "DoIP.Thread StackSize not configured. Will be set outside to the appropriate default value" );
   }

   return configItemThread_up;
}

std::unique_ptr<ukernel::ConfigurationItem> ConfigParserVrteFlatCfg::createCoreUdsEngineConfig( const ARADIAGDFlatBuffer::UdsEngine* f_udsEngine_p )
{
   if( nullptr == f_udsEngine_p )
   {
      DIA_TR_ERR( "UdsEngine config is missing at element 0. Return nullptr" );

      return nullptr;
   }

   auto configItemUdsEngine_up { std::make_unique<ukernel::ConfigurationItem>( "Engine" ) };

   DIA_TR_INF( "UdsEngine Setting MaxTimeValidationAndConfirmation == %u", f_udsEngine_p->maxTimeValidationAndConfirmation() );
   DIA_TR_INF( "UdsEngine Setting MaxTimeWaitConfAndQuit           == %u", f_udsEngine_p->maxTimeWaitConfAndQuit() );
   (void) configItemUdsEngine_up->setAttributeByID( "MaxTimeValidationAndConfirmation", f_udsEngine_p->maxTimeValidationAndConfirmation() );
   (void) configItemUdsEngine_up->setAttributeByID( "MaxTimeWaitConfAndQuit", f_udsEngine_p->maxTimeWaitConfAndQuit() );

   auto engineThread_p { f_udsEngine_p->engineThread() };

   if( nullptr == engineThread_p )
   {
      DIA_TR_WRN( "UdsEngine Thread config is missing" );
   }
   else
   {
      auto engineThread_up { createThread( engineThread_p->Get( 0U ) ) };

      if( nullptr == engineThread_up )
      {
         DIA_TR_ERR( "Failed to add the Engine Thread configurations into config tree." );
      }
      else
      {
         (void) configItemUdsEngine_up->addChild( engineThread_up );
         DIA_TR_INF( "Successfully added the Engine Thread configurations into config tree." );
      }
   }

   return configItemUdsEngine_up;
}

std::unique_ptr<ukernel::ConfigurationItem> ConfigParserVrteFlatCfg::createCoreUdsServiceHandlerConfig( const ARADIAGDFlatBuffer::UdsServiceHandler* f_udsServiceHandler_p )
{
   if( nullptr == f_udsServiceHandler_p )
   {
      DIA_TR_ERR( "UdsServiceHandler config is missing at element 0. Return nullptr" );

      return nullptr;
   }

   auto configItemUdsServiceHandler_up { std::make_unique<ukernel::ConfigurationItem>( "ServiceHandler" ) };

   DIA_TR_INF( "UdsServiceHandler Setting MaxProcessingTime == %u", f_udsServiceHandler_p->maxProcessingTime() );
   (void) configItemUdsServiceHandler_up->setAttributeByID( "MaxProcessingTime", f_udsServiceHandler_p->maxProcessingTime() );

   return configItemUdsServiceHandler_up;
}

std::unique_ptr<ukernel::ConfigurationItem> ConfigParserVrteFlatCfg::createCoreUdsConversationManagerConfig( const ARADIAGDFlatBuffer::UdsConversationManager* f_udsConversationManager_p )
{
   if( nullptr == f_udsConversationManager_p )
   {
      DIA_TR_ERR( "UdsConversationManager config is missing at element 0. Return nullptr" );

      return nullptr;
   }

   auto configItemUdsConversationManager_up { std::make_unique<ukernel::ConfigurationItem>( "ConversationManager" ) };

   auto conversationManagerThread_p { f_udsConversationManager_p->udsThread() };

   if( nullptr == conversationManagerThread_p )
   {
      DIA_TR_WRN( "UDS ConversationManager Thread config is missing" );
   }
   else
   {
      auto conversationManagerThread_up { createThread( conversationManagerThread_p->Get( 0U ) ) };

      if( nullptr == conversationManagerThread_up )
      {
         DIA_TR_ERR( "Failed to add the UDS ConversationManager Thread configurations into config tree." );
      }
      else
      {
         (void) configItemUdsConversationManager_up->addChild( conversationManagerThread_up );
         DIA_TR_INF( "Successfully added the UDS ConversationManager Thread configurations into config tree." );
      }
   }

   return configItemUdsConversationManager_up;
}

void ConfigParserVrteFlatCfg::createCoreUCoreConfig( dia::ukernel::Configuration& f_configRef, const ARADIAGDFlatBuffer::uCore& f_flatBufferRef )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "Parsing Configuration File For UCore" );

   auto uCoreConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "UCore" ) };

   auto thread_p { f_flatBufferRef.uCoreThread() };

   if( nullptr == thread_p )
   {
      DIA_TR_WRN( "uCore Thread config is missing" );
   }
   else
   {
      auto thread_up { createThread( thread_p->Get( 0U ) ) };

      if( nullptr == thread_up )
      {
         DIA_TR_ERR( "Failed to add the uCore Thread configurations into config tree." );
      }
      else
      {
         (void) uCoreConfigItem_up->addChild( thread_up );
         DIA_TR_DBG( "Successfully added the uCore Thread configurations into config tree." );
      }
   }

   (void) f_configRef.addConfigItem( uCoreConfigItem_up );
}

void ConfigParserVrteFlatCfg::createCoreUdsConfig( dia::ukernel::Configuration& f_configRef, const ARADIAGDFlatBuffer::Uds& f_UdsFlatBufferRef )
{
   DIA_TR_SCOPE();
   DIA_TR_DBG( "Parsing Configuration File For UDS" );

   auto udsConfigurationItem_up { std::make_unique<ukernel::ConfigurationItem>( "UDS" ) };

   auto udsEngineConfig_p { f_UdsFlatBufferRef.udsEngine() };

   if( nullptr == udsEngineConfig_p )
   {
      DIA_TR_WRN( "UdsEngine config is missing" );
   }
   else
   {
      auto engineConfig_up { createCoreUdsEngineConfig( udsEngineConfig_p->Get( 0U ) ) };

      if( nullptr != engineConfig_up )
      {
         (void) udsConfigurationItem_up->addChild( engineConfig_up );
         DIA_TR_DBG( "Successfully added UDS engine configuration into config tree" );
      }
      else
      {
         DIA_TR_ERR( "Failed to add the UDS Engine configurations into config tree." );
      }
   }

   auto udsServiceHandlerConfig_p { f_UdsFlatBufferRef.udsServiceHandler() };

   if( nullptr == udsServiceHandlerConfig_p )
   {
      DIA_TR_WRN( "UdsServiceHandler config is missing" );
   }
   else
   {
      auto serviceHandlerConfig_up { createCoreUdsServiceHandlerConfig( udsServiceHandlerConfig_p->Get( 0U ) ) };

      if( nullptr != serviceHandlerConfig_up )
      {
         (void) udsConfigurationItem_up->addChild( serviceHandlerConfig_up );
         DIA_TR_DBG( "Successfully added UDS ServiceHandler configuration into config tree" );
      }
      else
      {
         DIA_TR_ERR( "Failed to add the UDS ServiceHandler configurations into config tree." );
      }
   }

   auto udsConversationManagerConfig_p { f_UdsFlatBufferRef.udsConversationManager() };

   if( nullptr == udsConversationManagerConfig_p )
   {
      DIA_TR_WRN( "UdsConversationManager config is missing" );
   }
   else
   {
      auto conversationManager_up { createCoreUdsConversationManagerConfig( udsConversationManagerConfig_p->Get( 0U ) ) };

      if( nullptr != conversationManager_up )
      {
         (void) udsConfigurationItem_up->addChild( conversationManager_up );
         DIA_TR_DBG( "Successfully added UDS ConversationManager configuration into config tree" );
      }
      else
      {
         DIA_TR_ERR( "Failed to add the UDS ConversationManager configurations into config tree." );
      }
   }

   (void) f_configRef.addConfigItem( udsConfigurationItem_up );
}

std::unique_ptr<ukernel::ConfigurationItem> ConfigParserVrteFlatCfg::createCoreConversationConfig( const ARADIAGDFlatBuffer::ARADIAGDEcuCfg& f_flatBufferRef )
{
   DIA_TR_SCOPE();

   if( nullptr == f_flatBufferRef.dia_vrteplugin_rbdiag_udsservices() )
   {
      DIA_TR_ERR( "dia_vrteplugin_rbdiag_udsservices() is nullptr." );

      return nullptr;
   }

   auto udsServicesConfig { f_flatBufferRef.dia_vrteplugin_rbdiag_udsservices()->Get( 0U ) };

   if( nullptr == udsServicesConfig )
   {
      DIA_TR_ERR( "UDS services config is nullptr." );

      return nullptr;
   }

   auto conversationFlatcfg { udsServicesConfig->conversation() };

   if( nullptr == conversationFlatcfg )
   {
      DIA_TR_WRN( "Conversation is not configured." );

      return nullptr;
   }

   auto conversationFlatBufferPtr { conversationFlatcfg->Get( 0U ) };

   if( nullptr == conversationFlatBufferPtr )
   {
      DIA_TR_WRN( "Conversation config is nullptr." );

      return nullptr;
   }

   std::unique_ptr<ukernel::ConfigurationItem> configItemDoIp_up { std::make_unique<ukernel::ConfigurationItem>( "ConversationConfiguration" ) };

   // several attributes will be added in the future for ConversationConfiguration
   (void) configItemDoIp_up->setAttributeByID( std::string( "MaxConversations" ), conversationFlatBufferPtr->maxConversations() );

   return configItemDoIp_up;
}

// implementation of the plugin specific function getTraceContext used to retrieve the context id derived from the namespace name,
DIA_IMPL_TRACE_CONTEXT( "flatcfg" )

} // namespace flatcfg

} // namespace vrte

} // namespace dia
