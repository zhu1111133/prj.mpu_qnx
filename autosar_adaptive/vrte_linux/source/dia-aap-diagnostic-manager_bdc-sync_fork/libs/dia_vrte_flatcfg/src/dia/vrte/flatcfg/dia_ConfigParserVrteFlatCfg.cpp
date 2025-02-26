//! @copyright 2022-2023 ETAS GmbH. All rights reserved.

#include "dia/vrte/flatcfg/dia_ConfigParserVrteFlatCfg.h"
#include <dia_DemExtendedDataCollectionStrategyVRTE.h>
#include <dia_DemSnapshotDataCollectionStrategyVRTE.h>
#include <ara/core/abort.h>
#include <flatcfg/flatcfg.h>
#include <dia_HashCalculator.h>
#include <dia_DemEventRecordData.h>
#include <dia_security.h>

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
   tDiaResult                              retCode { DIA_FAILED };
   std::unique_ptr<ukernel::Configuration> configuration;
   auto                                    flatbuffer = getFlatBufferPtr();

   if( nullptr != flatbuffer )
   {
      configuration = std::make_unique<ukernel::Configuration>( "FLAT_CFG" );
      addFlatBufferPtrToConfigTree( *configuration, flatbuffer );
      DIA_TR_INF( "Added flatbuffers pointer to config tree" );

      retCode = createCoreConfigurationTree( *configuration, *flatbuffer );
   }

   if( retCode == DIA_FAILED )
   {
      // If flatbuffers config cannot be loaded successfully, then a fatal log is logged and rb-dm process is terminated.
      DIA_TR_FAT( "Failed to initialize flatbuffers configuration. Aborting." );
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

void ConfigParserVrteFlatCfg::addFlatBufferPtrToConfigTree( ukernel::Configuration& f_config, const std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>& f_flatBuffer )
{
   DIA_TR_SCOPE();
   auto configurationItem = std::make_unique<ukernel::ConfigurationItem>( "DAEMON_CFG" );

   (void) configurationItem->setAttributeByID( std::string( "FlatBufferPointer" ), f_flatBuffer );
   (void) f_config.addConfigItem( configurationItem );
}

tDiaResult ConfigParserVrteFlatCfg::createCoreConfigurationTree( ukernel::Configuration& f_config, const ARADIAGDFlatBuffer::ARADIAGDEcuCfg& f_flatBufferRef )
{
   DIA_TR_SCOPE();
   auto rbDmFlatcfg = f_flatBufferRef.dia_vrte_rbdm_flatcfg();

   if( nullptr == rbDmFlatcfg )
   {
      DIA_TR_ERR( "Error while accessing dia_vrte_rbdm_flatcfg container." );

      return DIA_FAILED;
   }
   auto dcm = rbDmFlatcfg->Get( 0U )->dcm();

   if( nullptr == dcm )
   {
      DIA_TR_ERR( "Error while accessing DCM container." );

      return DIA_FAILED;
   }

   auto dcmFlatBufferPtr = dcm->Get( 0U );

   // create the config tree for DCM
   auto dcmConfigItem = createCoreDcmConfig( *dcmFlatBufferPtr );

   if( nullptr == dcmConfigItem )
   {
      DIA_TR_ERR( "Failed to add the DCM core configurations into config tree." );

      return DIA_FAILED;
   }

   (void) f_config.addConfigItem( dcmConfigItem );
   DIA_TR_INF( "Successfully added the DCM core configurations into config tree." );

   auto dem = rbDmFlatcfg->Get( 0U )->dem();

   if( nullptr == dem )
   {
      DIA_TR_INF( "DEM container is not available." );

      return DIA_SUCCESS;
   }

   auto demFlatBufferPtr = dem->Get( 0U );

   // create the config tree for DEM
   auto demConfigItem = createCoreDemConfig( *demFlatBufferPtr );

   if( nullptr == demConfigItem )
   {
      DIA_TR_ERR( "Failed to add the DEM core configurations into config tree." );

      return DIA_FAILED;
   }

   (void) f_config.addConfigItem( demConfigItem );
   DIA_TR_INF( "Successfully added the DEM core configurations into config tree." );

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

      (void) childItemCommonProps->setAttributeByID( std::string( "clearDtcLimitation" ), commonProp->clearDtcLimitation() );
      (void) childItemCommonProps->setAttributeByID( std::string( "maxNumberOfResponsePending" ), commonProp->maxNumberOfResponsePending() );
      (void) childItemCommonProps->setAttributeByID( std::string( "responseOnSecondDeclinedRequest" ), commonProp->responseOnSecondDeclinedRequest() );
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
      (void) childItemServiceClass->setAttributeByID( std::string( "maxDidToRead" ), iterator->maxDidToRead() );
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
            (void) childItemSubFunc->setAttributeByID( std::string( "allowedSessions" ), sessionsAllowed );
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
               secLevs.push_back( ukernel::getHashCodeFromString( securityLevel->str() ) );
            }
            (void) childItemSubFunc->setAttributeByID( std::string( "reqSecLvls" ), secLevs );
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

   auto manufacturerSupplierValidation = f_dcmFlatBufferRef.coreEngine()->Get( 0U )->manufacturerSupplierValidation();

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
         DIA_TR_WRN( "Unable to add child to config item memory" );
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

   auto memory = std::make_unique<ukernel::ConfigurationItem>( memoryId->str() );

   (void) memory->setAttributeByID( std::string( "MemoryID" ), memoryId->str() );
   (void) memory->setAttributeByID( std::string( "MemoryKind" ), memoryKind->str() );
   (void) memory->setAttributeByID( std::string( "UdsMemoryID" ), f_demFlatBufferMemoryRef.udsMemoryId() );
   (void) memory->setAttributeByID( std::string( "StatusAvailabilityMask" ), f_demFlatBufferMemoryRef.statusAvailabilityMask() );
   (void) memory->setAttributeByID( std::string( "FileName" ), fileName->str() );

   //eventRecords
   auto eventRecords = f_demFlatBufferMemoryRef.eventRecords();

   if( nullptr == eventRecords )
   {
      DIA_TR_WRN( "%s has no EventRecords", memoryId->str() );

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
   auto childItemEventRecord = std::make_unique<ukernel::ConfigurationItem>( f_demFlatBufferEventRecordRef.dtcName()->str() );

   (void) childItemEventRecord->setAttributeByID( std::string( "ITC" ), f_demFlatBufferEventRecordRef.itc() );
   (void) childItemEventRecord->setAttributeByID( std::string( "DTC" ), f_demFlatBufferEventRecordRef.dtc() );
   (void) childItemEventRecord->setAttributeByID( std::string( "TripCounterAlgorithm" ), static_cast<dem::TripCounterAlgorithm>( f_demFlatBufferEventRecordRef.tripCounterAlgorithm() ) );
   (void) childItemEventRecord->setAttributeByID( std::string( "TripCounterThreshold" ), f_demFlatBufferEventRecordRef.tripCounterThreshold() );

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
   std::shared_ptr<dia::dem::SnapshotDataCollectionStrategy> snapshotDataCollectionStrategy { dia::dem::getInstanceOfSnapshotDataCollectionStrategyVRTE() };

   (void) childItemEventRecord->setAttributeByID( std::string( "SnapshotDataCollectionStrategy" ), snapshotDataCollectionStrategy );
   std::shared_ptr<dia::dem::ExtendedDataCollectionStrategy> extendedDataCollectionStrategy { dia::dem::getInstanceOfExtendedDataCollectionStrategyVRTE() };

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
   auto recordNumber     = f_demFlatBufferExtendedDataRecordRef.recordNumber();
   auto extendedDataName = f_demFlatBufferExtendedDataRecordRef.extendedDataName();

   auto extendedData = std::make_unique<ukernel::ConfigurationItem>( std::string( extendedDataName->str() ) );

   (void) extendedData->setAttributeByID( std::string( "RecordNumber" ), recordNumber );
   (void) extendedData->setAttributeByID( std::string( "Update" ), f_demFlatBufferExtendedDataRecordRef.update() );
   (void) extendedData->setAttributeByID( std::string( "Trigger" ), static_cast<dem::eTriggerDataCapture>( f_demFlatBufferExtendedDataRecordRef.trigger() ) );

   auto dataElements = f_demFlatBufferExtendedDataRecordRef.recordElements();

   if( nullptr != dataElements )
   {
      std::vector<dem::DiagnosticParameter> recordElements;
      createCoreDemRecordElements( f_demFlatBufferExtendedDataRecordRef, recordElements );
      (void) extendedData->setAttributeByID( std::string( "RecordElement" ), recordElements );
   }
   else
   {
      DIA_TR_MIN( "No data Elements configured for Record Number %d ", recordNumber );
   }

   return extendedData;
}

void ConfigParserVrteFlatCfg::createCoreDemRecordElements( const ARADIAGDFlatBuffer::ExtendedDataRecord& f_demFlatBufferExtendedDataRecordRef, std::vector<dem::DiagnosticParameter>& f_recordElements )
{
   auto dataElements = f_demFlatBufferExtendedDataRecordRef.recordElements();

   for(const auto& dataElement : *dataElements )
   {
      auto recordName   = dataElement->recordName();
      auto baseTypeName = dataElement->baseTypeName();

      if( ( nullptr == recordName ) || ( nullptr == baseTypeName ) )
      {
         DIA_TR_ERR( "Record Name or Base Type Name is nullptr" );
         continue;
      }

      dem::DiagnosticParameter recordDataElement;
      recordDataElement.m_Name                = recordName->str();
      recordDataElement.m_BitOffset           = dataElement->bitOffset();
      recordDataElement.m_BaseType_Size       = static_cast<uint8_t>( dataElement->baseTypeSize() );
      recordDataElement.m_BaseType_Name       = baseTypeName->str();
      recordDataElement.m_ArraySizeSemantics  = static_cast<uint8_t>( dataElement->arraySizeSemantics() );
      recordDataElement.m_MaxNumberOfElements = dataElement->maxNumberOfElements();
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

} // namespace flatcfg

} // namespace vrte

} // namespace dia
