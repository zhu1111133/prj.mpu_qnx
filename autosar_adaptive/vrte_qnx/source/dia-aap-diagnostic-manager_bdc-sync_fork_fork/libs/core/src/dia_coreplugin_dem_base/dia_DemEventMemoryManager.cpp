/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_DemEventMemoryManager.h"
#include "dia_DemFeatureToggle.h"
#include "dia_PersistenceManager.h"

#include <dia_PropertyManager.h>

// for event memory creation via ConfigurationTree
#include <dia_ConfigurationManager.h>
#include <dia_DemEventMemoryConfiguration.h>

#include "dia_DemEventRecordDebounceStrategy_CounterBased_Default.h"

namespace dia {

namespace dem {

DIA_IMPL_SINGLETON_WITH_SETUP_AND_TEARDOWN( EventMemoryManager )

t_EventMemoryManagerFP getInstanceOfEventMemoryManagerFP = EventMemoryManager::getInstance;
t_voidFP releaseInstanceOfEventMemoryManagerFP = EventMemoryManager::deleteInstance;

// ----------------------------------------------------------------------------------------------------------------- //

void setEventMemoryManagerFunctionPointers( t_EventMemoryManagerFP getInstanceOfEventMemoryManager, t_voidFP releaseInstanceOfEventMemoryManager )
{
   getInstanceOfEventMemoryManagerFP     = getInstanceOfEventMemoryManager;
   releaseInstanceOfEventMemoryManagerFP = releaseInstanceOfEventMemoryManager;
}

// ----------------------------------------------------------------------------------------------------------------- //

EventMemoryManager* getInstanceOfEventMemoryManager()
{
   return getInstanceOfEventMemoryManagerFP();
}

// ----------------------------------------------------------------------------------------------------------------- //

void releaseInstanceOfEventMemoryManager()
{
   releaseInstanceOfEventMemoryManagerFP();
}

// ----------------------------------------------------------------------------------------------------------------- //

EventMemoryManager::EventMemoryManager()
   : ukernel::Object(),
     Manager<EventMemory, UID>( "EventMemoryManager" )
{
   DIA_TR_SCOPE();

   m_GeneralFileHandler = std::make_shared<GeneralDemInformationHandler>();
   //! \TODO: we have to move this to a setup/install call but this is not available in this class right now
   readClearDTCLimitation();
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult EventMemoryManager::readClearDTCLimitation()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   // Check which way to read clear limitation (ConfigTree vs Property Manager)
   if( FeatureToggle::FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG )
   {
      // Get DTC clear limitation from the config
      ukernel::ConfigurationManager* pConfigurationManager = ukernel::getInstanceOfConfigurationManager();

      // Extract the parameters from config
      std::vector<std::string> diagCommonPropsPath { "DCM", "DiagnosticCommonProps" };

      if( nullptr != pConfigurationManager )
      {
         auto diagCommonPropItems = pConfigurationManager->queryConfigurationItem( diagCommonPropsPath );

         if( nullptr != diagCommonPropItems )
         {
            uint8_t clearlimitation;
            // extract the values from Config and set it
            retCode = diagCommonPropItems->getAttributeByID( std::string( "ClearDtcLimitation" ), clearlimitation );

            if( DIA_SUCCESS == retCode )
            {
               m_ClearDTCLimitation = static_cast<bool>( clearlimitation );
               DIA_TR_INF( "clearlimitation: %u  ", m_ClearDTCLimitation );
            }
            else
            {
               DIA_TR_INF( "Reading clear limitation failed." );
            }
         }
         else
         {
            DIA_TR_INF( "diagCommonPropsPath is a nullptr." );
         }
      }
   }
   else
   {
      uint8_t clearlimitation;

      // Get value of property DIA_PROP_CLEAR_DTC_LIMITATION
      retCode = dia::props::getProperty( dia::props::DIA_PROP_CLEAR_DTC_LIMITATION, clearlimitation );

      if( DIA_SUCCESS == retCode )
      {
         m_ClearDTCLimitation = static_cast<bool>( clearlimitation );
         DIA_TR_INF( "clearlimitation from Property: %u  ", m_ClearDTCLimitation );
      }
      else
      {
         DIA_TR_WRN( "dia::props::getProperty: FAILED TO RETRIEVE clear DTC configuration (errCode = 0x%08X)", retCode );
      }
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult EventMemoryManager::readConfig( std::vector<std::string> const& f_ConfigPath )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   ////////////////
   // DEM CONFIG
   // see user docu for Configuration Parameter description
   ////////////////
   ukernel::ConfigurationManager const* const pConfigurationManager { ukernel::getInstanceOfConfigurationManager() };

   // set the path to our configuration element. Note: This path needs to be clarified!
   std::vector<std::string> searchPathMemoryConfig;

   // create configuration search path
   for( auto const& i : f_ConfigPath )
   {
      searchPathMemoryConfig.push_back( i );
   }
   // since this method focuses on EventMemory we need the subconfiguration tree
   searchPathMemoryConfig.push_back( "EventMemoryConfigurationData" );

   // query configuration item
   std::shared_ptr<ukernel::ConfigurationItem const> const eventMemoryConfigurationData_ConfigItem { pConfigurationManager->queryConfigurationItem(
                                                                                                        searchPathMemoryConfig ) };

   // check if the config item is inside our ConfigurationTree
   if( nullptr != eventMemoryConfigurationData_ConfigItem )
   {
      std::vector<std::shared_ptr<EventMemoryConfigurationData>> eventMemoryConfig;
      std::vector<std::vector<EventRecordData>>                  eventRecordDefinitionTable_multi;

      // get filename for the DEM general information
      std::string genFileName {};
      (void) eventMemoryConfigurationData_ConfigItem->getAttributeByID( std::string( "GeneralDemInformationFilename" ), genFileName );

      if( !genFileName.empty() )
      {
         m_GeneralFileHandler->setDemInfoFileName( genFileName );
      }
      DIA_TR_INF( "DEM GeneralDemInformationFilename -- %s", m_GeneralFileHandler->getDemInfoFileName() );

      eventRecordDefinitionTable_multi.reserve( eventMemoryConfigurationData_ConfigItem->getNumberOfChildren() );
      DIA_TR_INF( "We have %d configurations for Memory in our Config File.", eventMemoryConfigurationData_ConfigItem->getNumberOfChildren() );

      // \TODO: is it really ok if we have NO memory defined in our configuration file or should we return a failure?
      for( size_t i = 0U; i < eventMemoryConfigurationData_ConfigItem->getNumberOfChildren(); ++i )
      {
         DIA_TR_INF( " Name of ConfigItem %s  (%u)", eventMemoryConfigurationData_ConfigItem->getName(), i );

         std::shared_ptr<ukernel::ConfigurationItem const> const memory_sp = eventMemoryConfigurationData_ConfigItem->getChildren( static_cast<uint32_t>( i ) );

         if( nullptr != memory_sp )
         {
            DIA_TR_INF( "Size of EventRecordDefinition in Config = %u", static_cast<uint32_t>( memory_sp->getNumberOfChildren() ) );
            // reserve space
            std::vector<EventRecordData> eventRecordDefinitionTable_sub;
            eventRecordDefinitionTable_sub.reserve( memory_sp->getNumberOfChildren() );

            for( size_t j = 0U; j < memory_sp->getNumberOfChildren(); ++j )
            {
               DIA_TR_INF( "Creating ITC - DTC Mapping ... should be done by DEM plugin later." );
               std::shared_ptr<ukernel::ConfigurationItem const> const eventRecord = memory_sp->getChildren( static_cast<uint32_t>( j ) );

               if( nullptr != eventRecord )
               {
                  // \TODO define default values event record
                  ITC l_ITC { DEFAULT_ITC_VALUE };
                  (void) eventRecord->getAttributeByID( std::string( "ITC" ), l_ITC );
                  DIA_TR_INF( "Got ITC %u", l_ITC );

                  DTC l_DTC { DEFAULT_DTC_VALUE };
                  (void) eventRecord->getAttributeByID( std::string( "DTC" ), l_DTC );
                  DIA_TR_INF( "Got DTC %u (0x%X)", l_DTC, l_DTC );

                  TripCounterAlgorithm l_TripCounterAlgorithm { DEFAULT_TRIP_COUNTER_ALGORITHM_VALUE };
                  (void) eventRecord->getAttributeByID( std::string( "TripCounterAlgorithm" ), l_TripCounterAlgorithm );

                  uint8_t l_TripCounterThreshold { DEFAULT_TRIP_COUNTER_THRESHOLD_VALUE };
                  (void) eventRecord->getAttributeByID( std::string( "TripCounterThreshold" ), l_TripCounterThreshold );

                  OccurrenceCounterProcessing l_OccurrenceCounterProcessing { DEFAULT_OCCURENCE_COUNTER_PROCESSING_VALUE };
                  (void) eventRecord->getAttributeByID( std::string( "OccurrenceCounterProcessing" ), l_OccurrenceCounterProcessing );

                  bool l_AgingAllowed { DEFAULT_AGING_ALLOWED_VALUE };
                  (void) eventRecord->getAttributeByID( std::string( "AgingAllowed" ), l_AgingAllowed );

                  bool l_AgingRequiresTestedCycle { DEFAULT_AGING_REQUIRES_TESTED_CYCLE_VALUE };
                  (void) eventRecord->getAttributeByID( std::string( "AgingRequiresTestedCycle" ), l_AgingRequiresTestedCycle );

                  uint8_t l_AgingThreshold { DEFAULT_AGING_THRESHOLD_VALUE };
                  (void) eventRecord->getAttributeByID( std::string( "AgingThreshold" ), l_AgingThreshold );

                  std::string l_AgingCycle { DEFAULT_AGING_CYCLE_VALUE };
                  (void) eventRecord->getAttributeByID( std::string( "AgingCycle" ), l_AgingCycle );

                  std::shared_ptr<AgingStrategy> l_agingStrategy { nullptr };
                  (void) eventRecord->getAttributeByID( std::string( "AgingStrategy" ), l_agingStrategy );

                  eDiagnosticStatusBitHandlingTestFailedSinceLastClear l_statusBitHandlingTestFailedSinceLastClear { DEFAULT_STATUS_BIT_HANDLING_TEST_FAILED_SINCE_LAST_CLEAR };
                  (void) eventRecord->getAttributeByID( std::string( "StatusBitHandlingTestFailedSinceLastClear" ), l_statusBitHandlingTestFailedSinceLastClear );

                  uint8_t l_Severity { DEFAULT_SEVERITY_VALUE };
                  (void) eventRecord->getAttributeByID( std::string( "Severity" ), l_Severity );

                  uint8_t l_Significance { DEFAULT_SIGNIFICANCE_VALUE };
                  (void) eventRecord->getAttributeByID( std::string( "Significance" ), l_Significance );

                  std::string l_OperationCycle { DEFAULT_OPERATION_CYCLE_VALUE };
                  (void) eventRecord->getAttributeByID( std::string( "OperationCycle" ), l_OperationCycle );

                  bool l_ImmediateNvDataStorageOnFirstOccurrence { DEFAULT_ON_FIRST_OCCURRENCE_STORAGE_VALUE };
                  (void) eventRecord->getAttributeByID( std::string( "ImmediateNvDataStorageOnFirstOccurrence" ), l_ImmediateNvDataStorageOnFirstOccurrence );

                  std::shared_ptr<DebounceStrategy>                       l_DebounceStrategy;
                  std::shared_ptr<ukernel::ConfigurationItem const> const eventRecordData_DebounceStrategy = eventRecord->getChildren( "DebounceStrategy" );
                  (void) readDebounceStrategy( eventRecordData_DebounceStrategy, l_DebounceStrategy );

                  DIA_TR_INF( "Pushing to eventRecordDefinitionTable ... " );

#if defined( DEFINE_FEATURE_DEM_EVENT_RECORD_DATA_V1 ) && ( 1 == DEFINE_FEATURE_DEM_EVENT_RECORD_DATA_V1 )
                  // Name of the SnapshotData Node
                  std::string l_SnapshotData_Name { DEFAULT_SNAPSHOTDATA_NAME_VALUE };
                  (void) eventRecord->getAttributeByID( std::string( "SnapshotDataName" ), l_SnapshotData_Name );

                  // Number of Record
                  eTypeOfSnapshotDataRecordNumeration l_SnapshotData_TypeOfRecordNumeration { DEFAULT_SNAPSHOTDATA_TYPE_RECORD_NUMERATION_VALUE };
                  (void) eventRecord->getAttributeByID( std::string( "SnapshotDataTypeOfRecordNumeration" ), l_SnapshotData_TypeOfRecordNumeration );

                  // Number of Record
                  uint16_t l_SnapshotData_MaxNumberOfRecords { DEFAULT_SNAPSHOTDATA_MAX_NUMBER_OF_RECORDS_VALUE };
                  (void) eventRecord->getAttributeByID( std::string( "SnapshotDataMaxNumberOfRecords" ), l_SnapshotData_MaxNumberOfRecords );

                  // Vector with all freeze frame IDs captured within a Snapshot
                  std::vector<uint16_t> l_SnapshotData_FreezeFrameIDs {};
                  (void) eventRecord->getAttributeByID( std::string( "SnapshotDataFreezeFrameIDs" ), l_SnapshotData_FreezeFrameIDs );

                  std::shared_ptr<SnapshotDataCollectionStrategy> l_SnapshotData_CollectionStrategy { nullptr };
                  (void) eventRecord->getAttributeByID( std::string( "SnapshotDataCollectionStrategy" ), l_SnapshotData_CollectionStrategy );

                  std::vector<std::shared_ptr<SnapshotDataConfiguration>> l_SnapshotData_Configured;

                  // configured record numeration type
                  if( eTypeOfSnapshotDataRecordNumeration::CONFIGURED == l_SnapshotData_TypeOfRecordNumeration )
                  {
                     // read SnapshotData Configured elements
                     std::shared_ptr<ukernel::ConfigurationItem const> const eventRecordData_SnapshotDataConfiguredGroup = eventRecord->getChildren( "SnapshotDataConfigured" );

                     if( nullptr != eventRecordData_SnapshotDataConfiguredGroup )
                     {
                        for( size_t j = 0U; j < eventRecordData_SnapshotDataConfiguredGroup->getNumberOfChildren(); ++j )
                        {
                           std::shared_ptr<ukernel::ConfigurationItem const> const eventRecordData_SnapshotDataConfigured = eventRecordData_SnapshotDataConfiguredGroup->getChildren( static_cast<uint32_t>( j ) );

                           if( nullptr != eventRecordData_SnapshotDataConfigured )
                           {
                              // Create Configured SnapshotData Record
                              uint8_t l_RecordNumber { 0U };
                              (void) eventRecordData_SnapshotDataConfigured->getAttributeByID( std::string( "RecordNumber" ), l_RecordNumber );

                              bool l_Update { DEFAULT_SNAPSHOTDATA_CONFIGURED_UPDATE_VALUE };
                              (void) eventRecordData_SnapshotDataConfigured->getAttributeByID( std::string( "Update" ), l_Update );

                              eTriggerDataCapture l_Trigger { DEFAULT_SNAPSHOTDATA_CONFIGURED_TRIGGER_VALUE };
                              (void) eventRecordData_SnapshotDataConfigured->getAttributeByID( std::string( "Trigger" ), l_Trigger );

                              std::shared_ptr<SnapshotDataConfiguration> tmp_SnapshotDataConfigured = std::make_shared<SnapshotDataConfiguration>( l_RecordNumber, static_cast<eTriggerDataCapture>( l_Trigger ), l_Update );
                              l_SnapshotData_Configured.push_back( tmp_SnapshotDataConfigured );
                           }
                        }
                     }
                     else
                     {
                        DIA_TR_INF( "No configured SnapshotData" );
                     }
                  }

#if defined( DEFINE_FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
                  // Name of the ExtendedData Node
                  std::string l_ExtendedData_Name { DEFAULT_EXTENDEDDATA_NAME_VALUE };
                  (void) eventRecord->getAttributeByID( std::string( "ExtendedDataName" ), l_ExtendedData_Name );

                  std::shared_ptr<ExtendedDataCollectionStrategy> l_ExtendedData_CollectionStrategy { nullptr };
                  (void) eventRecord->getAttributeByID( std::string( "ExtendedDataCollectionStrategy" ), l_ExtendedData_CollectionStrategy );

                  std::vector<std::shared_ptr<ExtendedDataConfiguration>> l_ExtendedData_Config;

                  // read ExtendedData Configured elements
                  std::shared_ptr<ukernel::ConfigurationItem const> const eventRecordData_ExtendedDataConfigGroup { eventRecord->getChildren( "ExtendedDataRecord" ) };

                  if( nullptr != eventRecordData_ExtendedDataConfigGroup )
                  {
                     for( size_t k = 0U; k < eventRecordData_ExtendedDataConfigGroup->getNumberOfChildren(); ++k )
                     {
                        std::shared_ptr<ukernel::ConfigurationItem const> const eventRecordData_ExtendedDataConfig {
                           eventRecordData_ExtendedDataConfigGroup->getChildren( static_cast<uint32_t>( k ) ) };

                        if( nullptr != eventRecordData_ExtendedDataConfig )
                        {
                           // Create Configured ExtendedData Record
                           uint8_t l_RecordNumber { 0U };
                           (void) eventRecordData_ExtendedDataConfig->getAttributeByID( std::string( "RecordNumber" ), l_RecordNumber );
                           DIA_TR_INF( "eventRecordData_ExtendedDataConfig found - Create ExtendedData Record Config for RecordNumber %u", l_RecordNumber );

                           eTriggerDataCapture l_Trigger { DEFAULT_EXTENDEDDATA_TRIGGER_VALUE };
                           (void) eventRecordData_ExtendedDataConfig->getAttributeByID( std::string( "Trigger" ), l_Trigger );

                           bool l_Update { DEFAULT_EXTENDEDDATA_UPDATE_VALUE };
                           (void) eventRecordData_ExtendedDataConfig->getAttributeByID( std::string( "Update" ), l_Update );

                           std::vector<DiagnosticParameter> l_RecordElement {};
                           (void) eventRecordData_ExtendedDataConfig->getAttributeByID( std::string( "RecordElement" ), l_RecordElement );

                           bool l_isDataElementPortMappingAvailable { false };
                           (void) eventRecordData_ExtendedDataConfig->getAttributeByID( std::string( "IsDataElementPortMappingAvailable" ), l_isDataElementPortMappingAvailable );

                           std::vector<std::pair<std::string, std::string>> l_dataElementProcessProxyVect {};

                           if( l_isDataElementPortMappingAvailable )
                           {
                              (void) eventRecordData_ExtendedDataConfig->getAttributeByID( std::string( "DataElementProcessProxyList" ), l_dataElementProcessProxyVect );
                           }

                           std::shared_ptr<ExtendedDataConfiguration> tmp_ExtendedDataConfig = std::make_shared<ExtendedDataConfiguration>(
                              l_RecordNumber,
                              static_cast<eTriggerDataCapture>( l_Trigger ),
                              l_Update,
                              l_RecordElement,
                              l_isDataElementPortMappingAvailable,
                              l_dataElementProcessProxyVect );
                           l_ExtendedData_Config.push_back( tmp_ExtendedDataConfig );
                        }
                     }
                  }
                  else
                  {
                     DIA_TR_INF( "No configured ExtendedData" );
                  }

                  eventRecordDefinitionTable_sub.push_back( { l_ITC, l_DTC,
                                                              l_TripCounterAlgorithm,
                                                              l_TripCounterThreshold,
                                                              l_OccurrenceCounterProcessing,
                                                              l_AgingAllowed,
                                                              l_AgingRequiresTestedCycle,
                                                              l_AgingThreshold,
                                                              l_AgingCycle,
                                                              l_agingStrategy,
                                                              l_statusBitHandlingTestFailedSinceLastClear,
                                                              l_Severity,
                                                              l_Significance,
                                                              l_ImmediateNvDataStorageOnFirstOccurrence,
                                                              l_SnapshotData_Name,
                                                              l_SnapshotData_TypeOfRecordNumeration,
                                                              l_SnapshotData_MaxNumberOfRecords,
                                                              l_SnapshotData_FreezeFrameIDs,
                                                              l_SnapshotData_CollectionStrategy,
                                                              l_SnapshotData_Configured,
                                                              l_ExtendedData_Name,
                                                              l_ExtendedData_CollectionStrategy,
                                                              l_ExtendedData_Config,
                                                              l_OperationCycle,
                                                              l_DebounceStrategy } );
#else
                  eventRecordDefinitionTable_sub.push_back( { l_ITC, l_DTC,
                                                              l_TripCounterAlgorithm,
                                                              l_TripCounterThreshold,
                                                              l_OccurrenceCounterProcessing,
                                                              l_AgingAllowed,
                                                              l_AgingRequiresTestedCycle,
                                                              l_AgingThreshold,
                                                              l_AgingCycle,
                                                              l_agingStrategy,
                                                              l_statusBitHandlingTestFailedSinceLastClear,
                                                              l_Severity,
                                                              l_Significance,
                                                              l_ImmediateNvDataStorageOnFirstOccurrence,
                                                              l_SnapshotData_Name,
                                                              l_SnapshotData_TypeOfRecordNumeration,
                                                              l_SnapshotData_MaxNumberOfRecords,
                                                              l_SnapshotData_FreezeFrameIDs,
                                                              l_SnapshotData_CollectionStrategy,
                                                              l_SnapshotData_Configured } );
#endif
#else
                  eventRecordDefinitionTable_sub.push_back( { l_ITC, l_DTC, l_TripCounterAlgorithm, l_TripCounterThreshold, l_OperationCycle, l_DebounceStrategy } );
#endif

                  DIA_TR_INF( "Pushing to eventRecordDefinitionTable ... done" );
               }
               else
               {
                  DIA_TR_ERR( "Reading ConfigurationTree: Child: >>Events<< of >>EventRecordData<< is a nullptr." );
               }
            }

            eventRecordDefinitionTable_multi.push_back( eventRecordDefinitionTable_sub );

            // \TODO define default values for memory
            std::string MemoryID { "initMemory" };
            (void) memory_sp->getAttributeByID( std::string( "MemoryId" ), MemoryID );
            std::string MemoryKind { "initMemoryKind" };
            (void) memory_sp->getAttributeByID( std::string( "MemoryKind" ), MemoryKind );
            uint8_t UdsMemoryID_cfg { 0U };
            (void) memory_sp->getAttributeByID( std::string( "UdsMemoryId" ), UdsMemoryID_cfg );
            uint8_t ProtocolID { 0U };
            (void) memory_sp->getAttributeByID( std::string( "ProtocolId" ), ProtocolID );
            uint8_t StatusAvailabilityMask { 0U };
            (void) memory_sp->getAttributeByID( std::string( "StatusAvailabilityMask" ), StatusAvailabilityMask );
            std::string FileName { "dem.log" };
            (void) memory_sp->getAttributeByID( std::string( "FileName" ), FileName );

            uint16_t UdsMemoryID { DEM_PRIMARY_MEMORY_ID };

            if( DEM_MEMORY_DESTINATION_USER_DEFINED == MemoryKind )
            {
               UdsMemoryID = static_cast<uint16_t>( UdsMemoryID_cfg | DEM_USER_DEFINED_MEMORY_ID );
            }

            if( i < eventRecordDefinitionTable_multi.size() )
            {
               EventMemoryConfigurationData tmp { MemoryID, UdsMemoryID, ProtocolID, StatusAvailabilityMask, eventRecordDefinitionTable_multi[i],
                                                  FileName };

               DIA_TR_INF( "Adding EventMemoryConfigurationData to Repo." );
               eventMemoryConfig.push_back( std::make_shared<EventMemoryConfigurationData>( tmp ) );
            }
            else
            {
               DIA_TR_WRN( "We have no Record Data in eventRecordDefinitionTable_multi." );
            }
         }
         else
         {
            DIA_TR_ERR( "Reading ConfigurationTree: Child: >>EventRecordData<< of >>Memory<< is a nullptr." );
         }
      }

      DIA_TR_INF( "We have #memories = %zu", eventMemoryConfig.size() );
      DIA_TR_INF( "We will read the DEM general Information file now." );

      // we will read everything from general DEM information file
      // --> reset Operation Cycles to last stored state
      readDemInfoFile();

      // create memory for each memory config
      for( uint32_t i = 0U; i < eventMemoryConfig.size(); ++i )
      {
         std::unique_ptr<EventMemoryConfiguration> config_up { std::make_unique<EventMemoryConfiguration>( eventMemoryConfig.at( i ) ) };

         DIA_TR_INF( "config_up->getName                   %s", config_up->getName() );
         DIA_TR_INF( "config_up->getUdsMemoryID            %u", static_cast<uint32_t>( config_up->getUdsMemoryID() ) );
         DIA_TR_INF( "config_up->getProtocolID             %u", static_cast<uint32_t>( config_up->getProtocolID() ) );
         DIA_TR_INF( "config_up->getStatusAvailabilityMask %u", static_cast<uint32_t>( config_up->getStatusAvailabilityMask() ) );
         DIA_TR_INF( "config_up->getFileName               %s", config_up->getFileName() );

         // create new memory with a given config
         std::shared_ptr<EventMemory> const pMemory { std::make_shared<EventMemory>( std::move( config_up ) ) };

         // add new create memory to EventMemoryManager
         // will call setup of the memory
         tDiaResult const result { addEventMemory( pMemory ) };

         if( DIA_SUCCESS != result )
         {
            DIA_TR_WRN( "addEventMemory failed." );
         }
      }
   }
   else
   {
      std::string warningOut {};

      for( std::string& l_tmpStr : searchPathMemoryConfig )
      {
         warningOut += ( "/" + l_tmpStr );
      }
      DIA_TR_ERR( "pConfigurationManager->queryConfigurationItem( %s ); returned a nullptr. NO EventMemory added!", warningOut );
      retCode = DIA_E_NOT_FOUND;
   }

   return retCode;
}

// ----------------------------------------------------------------------------

tDiaResult EventMemoryManager::readDebounceStrategy( std::shared_ptr<ukernel::ConfigurationItem const> const f_eventRecordDataDebounceStrategy, std::shared_ptr<DebounceStrategy> f_debounceStrategy )
{
   DIA_TR_SCOPE();

   tDiaResult retVal { DIA_SUCCESS };

   if( nullptr != f_eventRecordDataDebounceStrategy )
   {
      std::string debounceType;
      (void) f_eventRecordDataDebounceStrategy->getAttributeByID( std::string( "Type" ), debounceType );

      if( debounceType == "CounterBased" )
      {
         // set default value -- can be overwritten by getAttributeByID() if a value is stored inside our ConfigurationTree
         int32_t counter { 0 };
         (void) f_eventRecordDataDebounceStrategy->getAttributeByID( std::string( "Counter" ), counter );
         // set default value -- can be overwritten by getAttributeByID() if a value is stored inside our ConfigurationTree
         int8_t counterFailedThreshold { 5 };
         (void) f_eventRecordDataDebounceStrategy->getAttributeByID( std::string( "CounterFailedThreshold" ), counterFailedThreshold );
         // set default value -- can be overwritten by getAttributeByID() if a value is stored inside our ConfigurationTree
         int8_t counterIncrementStepSize { 1 };
         (void) f_eventRecordDataDebounceStrategy->getAttributeByID( std::string( "CounterIncrementStepSize" ), counterIncrementStepSize );
         // set default value -- can be overwritten by getAttributeByID() if a value is stored inside our ConfigurationTree
         int8_t counterPassedThreshold { -5 };
         (void) f_eventRecordDataDebounceStrategy->getAttributeByID( std::string( "CounterPassedThreshold" ), counterPassedThreshold );
         // set default value -- can be overwritten by getAttributeByID() if a value is stored inside our ConfigurationTree
         int8_t counterDecrementStepSize { 1 };
         (void) f_eventRecordDataDebounceStrategy->getAttributeByID( std::string( "CounterDecrementStepSize" ), counterDecrementStepSize );
         // set default value -- can be overwritten by getAttributeByID() if a value is stored inside our ConfigurationTree
         bool counterJumpDown { false };
         (void) f_eventRecordDataDebounceStrategy->getAttributeByID( std::string( "CounterJumpDown" ), counterJumpDown );
         // set default value -- can be overwritten by getAttributeByID() if a value is stored inside our ConfigurationTree
         int8_t counterJumpDownValue { -5 };
         (void) f_eventRecordDataDebounceStrategy->getAttributeByID( std::string( "CounterJumpDownValue" ), counterJumpDownValue );
         // set default value -- can be overwritten by getAttributeByID() if a value is stored inside our ConfigurationTree
         bool counterJumpUp { false };
         (void) f_eventRecordDataDebounceStrategy->getAttributeByID( std::string( "CounterJumpUp" ), counterJumpUp );
         // set default value -- can be overwritten by getAttributeByID() if a value is stored inside our ConfigurationTree
         int8_t counterJumpUpValue { 5 };
         (void) f_eventRecordDataDebounceStrategy->getAttributeByID( std::string( "CounterJumpUpValue" ), counterJumpUpValue );

         f_debounceStrategy = std::make_shared<DebounceStrategy_CounterBased_Default>( "DebounceStrategy_CounterBased_Default", counter,
                                                                                       counterFailedThreshold, counterIncrementStepSize,
                                                                                       counterPassedThreshold, counterDecrementStepSize,
                                                                                       counterJumpDown, counterJumpDownValue, counterJumpUp,
                                                                                       counterJumpUpValue );

#if defined( DIA_ENABLE_DBG_TRACE )
         DIA_TR_INF( "DebounceStrategy: %s", debounceType );
         DIA_TR_INF( "Counter: %d", counter );
         DIA_TR_INF( "CounterFailedThreshold: %d", counterFailedThreshold );
         DIA_TR_INF( "CounterIncrementStepSize: %d", counterIncrementStepSize );
         DIA_TR_INF( "CounterPassedThreshold: %d", counterPassedThreshold );
         DIA_TR_INF( "CounterDecrementStepSize: %d", counterDecrementStepSize );
         DIA_TR_INF( "CounterJumpDown: %d", counterJumpDown );
         DIA_TR_INF( "CounterJumpDownValue: %d", counterJumpDownValue );
         DIA_TR_INF( "CounterJumpUp: %d", counterJumpUp );
         DIA_TR_INF( "CounterJumpUpValue: %d", counterJumpUpValue );
#endif
      }
      else
      {
         DIA_TR_WRN( "DebounceStrategy is unkown, we will use DebounceStrategy_Default" );
         f_debounceStrategy = std::make_shared<DebounceStrategy_Default>( "DebounceStrategy_Default" );
      }
   }
   else
   {
      DIA_TR_INF( "Input parameter was nullptr. We will use DebounceStrategy_Default" );
      f_debounceStrategy = std::make_shared<DebounceStrategy_Default>( "DebounceStrategy_Default" );
      retVal             = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult EventMemoryManager::readDemInfoFile()
{
   DIA_TR_SCOPE();

   return m_GeneralFileHandler->loadDemInfoFile();
}

// ----------------------------------------------------------------------------------------------------------------- //

EventMemoryManager::~EventMemoryManager()
{
   DIA_TR_SCOPE();
}

// ----------------------------------------------------------------------------------------------------------------- //

//! Handle teardown, will call shutdown for each Plugin and remove them afterwards.
//!
tDiaResult EventMemoryManager::tearDown()
{
   DIA_TR_SCOPE();

   tDiaResult retCode { this->shutdown() };

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult EventMemoryManager::queryEventMemoryByEventMemoryId( uint16_t const f_EventMemoryID, std::shared_ptr<EventMemory>& f_rpEventMemory )
{
   DIA_TR_SCOPE();
   tDiaResult retCode = DIA_E_NOT_FOUND;

   f_rpEventMemory = nullptr;

   for( auto iter = m_pluginRep.begin() ; iter != m_pluginRep.end(); ++iter )
   {
      std::shared_ptr<EventMemory> pActEventMemory { iter->second };

      if( pActEventMemory )
      {
         DIA_TR_INF( "uid=0x%08x, EventMemoryID=0x%04x", pActEventMemory->getUID(),
                     pActEventMemory->getMemoryID() );

         if( pActEventMemory->getMemoryID() == f_EventMemoryID )
         {
            DIA_TR_INF( "EventMemory found !" );
            f_rpEventMemory = pActEventMemory;
            retCode         = DIA_SUCCESS;
            break;
         }
      }
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

//!
//!
tDiaResult EventMemoryManager::processSystemEvent( DiaglogSystemState f_state )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   switch( f_state )
   {
      case ( DiaglogSystemState::DIAGLOG_EVENT_OPERATION_CYCLE_START ):
      {
         DIA_TR_INF( "DIAGLOG_EVENT_OPERATION_CYCLE_START" );

         // walk through all memories and inform them
         for( auto memIter = m_pluginRep.begin(); memIter != m_pluginRep.end(); ++memIter )
         {
            DIA_TR_INF( "process Memory ID = %u and state = %d", memIter->first, f_state );

            if( nullptr != memIter->second )
            {
               tDiaResult retCodeTmp { memIter->second->processOperationCycleStart() };

               if( DIA_SUCCESS != retCodeTmp )
               {
                  retCode = retCodeTmp;
                  DIA_TR_WRN( "call failed with Code %d", retCodeTmp );
               }
            }
            else
            {
               DIA_TR_WRN( "m_pluginRep contains a nullptr." );
               retCode = DIA_E_INVALID_POINTER;
            }
         }
         break;
      }

      case ( DiaglogSystemState::DIAGLOG_EVENT_OPERATION_CYCLE_END ):
      {
         DIA_TR_INF( "DIAGLOG_EVENT_OPERATION_CYCLE_END" );

         // walk through all memories and inform them
         for( auto memIter = m_pluginRep.begin(); memIter != m_pluginRep.end(); ++memIter )
         {
            if( nullptr != memIter->second )
            {
               DIA_TR_INF( "process Memory ID = %u and state = %d", memIter->first, f_state );
               tDiaResult retCodeTmp { memIter->second->processOperationCycleEnd( this->getUID() ) };

               if( DIA_SUCCESS != retCodeTmp )
               {
                  retCode = retCodeTmp;
                  DIA_TR_INF( "call failed with Code %d", retCodeTmp );
               }
            }
            else
            {
               DIA_TR_WRN( "m_pluginRep contains a nullptr." );
               retCode = DIA_E_INVALID_POINTER;
            }
         }
         break;
      }

      default:
      {
         // handle unsupported states
         std::string errMsg = "!!! => DiaglogSystemState: " + std::to_string( (int) f_state ) + " not supported";
         DIA_TR_WRN( ( errMsg.c_str() ) );
         retCode = DIA_FAILED;
         break;
      }
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult EventMemoryManager::processOperationCycleStart()
{
   DIA_TR_SCOPE();
   tDiaResult retCode = DIA_SUCCESS;

   // inform all EventMemories that an Operation Cycle is started
   for( auto memIter = m_pluginRep.begin(); memIter != m_pluginRep.end(); ++memIter )
   {
      DIA_TR_INF( "process Memory ID = %u", memIter->first );
      tDiaResult retCodeRun { DIA_FAILED };

      if( nullptr != memIter->second )
      {
         retCodeRun = memIter->second->processOperationCycleStart();
      }
      else
      {
         retCodeRun = DIA_E_INVALID_POINTER;
         DIA_TR_WRN( "m_pluginRep contains a nullptr." );
      }

      if( retCodeRun != DIA_SUCCESS )
      {
         DIA_TR_INF( "   processOperationCycleStart FAILED !" );
         retCode = retCodeRun;
      }
      else
      {
         DIA_TR_INF( "   processOperationCycleStart SUCCESSFUL !" );
      }
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult EventMemoryManager::processOperationCycleEnd( UID f_uid )
{
   DIA_TR_SCOPE();
   tDiaResult retCode = DIA_SUCCESS;

   // inform all EventMemories that an Operation Cycle ends
   for( auto memIter = m_pluginRep.begin(); memIter != m_pluginRep.end(); ++memIter )
   {
      DIA_TR_INF( "process Memory ID = %u", memIter->first );
      tDiaResult retCodeRun { DIA_FAILED };

      if( nullptr != memIter->second )
      {
         retCodeRun = memIter->second->processOperationCycleEnd( f_uid );
      }
      else
      {
         retCodeRun = DIA_E_INVALID_POINTER;
         DIA_TR_WRN( "m_pluginRep contains a nullptr." );
      }

      if( retCodeRun != DIA_SUCCESS )
      {
         DIA_TR_INF( "   processOperationCycleEnd FAILED !" );
         retCode = retCodeRun;
      }
      else
      {
         DIA_TR_INF( "   processOperationCycleEnd SUCCESSFUL !" );
      }
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //


tDiaResult EventMemoryManager::addEventMemory( std::shared_ptr<EventMemory> const pEventMemory )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   if( nullptr != pEventMemory )
   {
      // add mapping memory id --> uid
      mEventMemoryIdMapping[pEventMemory->getMemoryID()] = pEventMemory->getUID();

      retCode = addPlugin( pEventMemory );

      if( DIA_SUCCESS != retCode )
      {
         DIA_TR_WRN( "adding EventMemory failed!" );
      }
      else
      {
         DIA_TR_INF( "Calling setup method of EventMemory" );
         retCode = pEventMemory->setup();

         if( DIA_SUCCESS != retCode )
         {
            DIA_TR_ERR( "setup EventMemory failed!" );
         }
      }
   }
   else
   {
      DIA_TR_WRN( "pEventMemory is a nullptr" );
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

// Clear EventMemory identified by f_memID.
// Query for EventMemory using f_memID and call clear with f_dtcMask
tDiaResult EventMemoryManager::processClearRequest( uint16_t const f_MemID, uint32_t const f_dtcMask )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Clearing event memory: ID = %u, groupOfDTC = 0x%08x", f_MemID, f_dtcMask );
   DIA_TR_INF( "Number of event memory mappings: %zu", mEventMemoryIdMapping.size() );
   DIA_TR_INF( "Number of event memory instances: %zu", m_pluginRep.size() );

   tDiaResult retCode { DIA_E_NOT_FOUND };

   if( m_ClearDTCLimitation )
   {
      // Allow only clear all DTCs, due to configuration setting.
      if( f_dtcMask != DEM_CLEAR_ALL_DTC )
      {
         return DIA_E_OUT_OF_RANGE;
      }
   }

   // 0xFFFF -- clear all EventMemories, otherwise use ID to find EventMemory
   if( DEM_MEMORY_SELECT_ALL == f_MemID )
   {
      for( auto currentElement : mEventMemoryIdMapping )
      {
         DIA_TR_INF( "Event memory with ID = %u found!", currentElement.first );

         UID const                    uid { currentElement.second };
         std::shared_ptr<EventMemory> pEventMemory { nullptr };

         // get pointer to memory using uid
         if( ( DIA_SUCCESS == queryPluginByKey( uid, pEventMemory ) ) && ( nullptr != pEventMemory ) )
         {
            retCode = pEventMemory->clear( f_dtcMask );    //,itcVec);
         }
         else
         {
            DIA_TR_WRN( "queryPluginByKey using uid == %u failed!", uid );
            // TODO should be handled
         }
      }
   }
   else
   {
      // search for f_MemID in memory pool and clear
      auto const uidIter = mEventMemoryIdMapping.find( f_MemID );

      if( uidIter != mEventMemoryIdMapping.end() )
      {
         DIA_TR_INF( "Event memory with ID = %u found!", f_MemID );

         UID const                    uid { uidIter->second };
         std::shared_ptr<EventMemory> pEventMemory { nullptr };

         // get pointer to memory using uid
         if( ( DIA_SUCCESS == queryPluginByKey( uid, pEventMemory ) ) && ( nullptr != pEventMemory ) )
         {
            // Usecase for itcVec not known
            // std::vector<ITC> itcVec;
            retCode = pEventMemory->clear( f_dtcMask ); //,itcVec);
         }
         else
         {
            DIA_TR_WRN( "queryPluginByKey using uid == %u failed!", uid );
            // TODO should be handled
         }
      }
      else
      {
         DIA_TR_INF( "No event memory with ID = %u found!", f_MemID );
         retCode = DIA_E_OUT_OF_RANGE;
      }
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult EventMemoryManager::processControlDTCSettingRequest( uint8_t const controlType )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "Control Type = %d", controlType );
   tDiaResult retCode { DIA_FAILED };
   bool       isSetDTCFailed { false };

   for( auto memIter = m_pluginRep.begin(); memIter != m_pluginRep.end(); ++memIter )
   {
      DIA_TR_INF( "process Memory ID = %u", memIter->first );
      tDiaResult retValue { DIA_FAILED };

      if( nullptr != memIter->second )
      {
         retValue = memIter->second->setControlDTC( controlType );
         DIA_TR_INF( "   setControlDTC %s !", ( retValue == DIA_SUCCESS ) ? "SUCCESSFUL" : "FAILED" );
      }
      else
      {
         retCode = DIA_E_INVALID_POINTER;
      }

      // to handle multiple return values from each memItr, set the flag to true if one of updates is not successful
      if( ( DIA_SUCCESS != retValue ) && ( false == isSetDTCFailed ) )
      {
         isSetDTCFailed = true;
      }
   }

   if( isSetDTCFailed == false )
   {
      retCode = DIA_SUCCESS;
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult EventMemoryManager::processGetStatusByDTC( uint16_t const f_MemID, DTC const f_DTC, uint8_t& f_ResultStatus ) const
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "f_DTC= 0x%08x", f_DTC );
   tDiaResult retCode { DIA_FAILED };

   auto const uidIter = mEventMemoryIdMapping.find( f_MemID );

   if( uidIter != mEventMemoryIdMapping.end() )
   {
      DIA_TR_INF( "Event memory with ID = %d found!", f_MemID );

      UID                          uid { uidIter->second };
      std::shared_ptr<EventMemory> pEventMemory { nullptr };

      if( DIA_SUCCESS == queryPluginByKey( uid, pEventMemory ) )
      {
         retCode = pEventMemory->getStatusByDTC( f_DTC, f_ResultStatus );
      }
      else
      {
         DIA_TR_INF( "queryPluginByKey( %u, %p ) failed.", uid, pEventMemory.get() );
      }
   }
   else
   {
      DIA_TR_INF( "No event memory with ID = %d found!", f_MemID );
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult EventMemoryManager::processGetStatusByITC( uint16_t const f_MemID, ITC const f_ITC, uint8_t& f_ResultStatus ) const
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "f_ITC= %d", f_ITC );
   tDiaResult retCode { DIA_FAILED };

   auto const uidIter = mEventMemoryIdMapping.find( f_MemID );

   if( uidIter != mEventMemoryIdMapping.end() )
   {
      DIA_TR_INF( "Event memory with ID = %d found!", f_MemID );

      UID                          uid { uidIter->second };
      std::shared_ptr<EventMemory> pEventMemory { nullptr };

      if( DIA_SUCCESS == queryPluginByKey( uid, pEventMemory ) )
      {
         retCode = pEventMemory->getStatusByITC( f_ITC, f_ResultStatus );
      }
   }
   else
   {
      DIA_TR_INF( "No event memory with ID = %d found!", f_MemID );
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult EventMemoryManager::processGetFDCByDTC( DTC const f_DTC, int8_t& f_FDC ) const
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "f_DTC= %d", f_DTC );
   tDiaResult retCode { DIA_FAILED };
   bool       isGetFDCSuccessful = false;

   for( auto memIter = m_pluginRep.begin(); memIter != m_pluginRep.end(); ++memIter )
   {
      if( nullptr != memIter->second )
      {
         DIA_TR_INF( "process Memory ID = %u", memIter->first );
         tDiaResult retValue { memIter->second->processGetFDCByDTC( f_DTC, f_FDC ) };
         DIA_TR_INF( "   processGetFDCByDTC %s !", ( retValue == DIA_SUCCESS ) ? "SUCCESSFUL" : "FAILED" );

         // to handle multiple return values from each memItr, set the flag to true if one of getFDC method is successful
         if( ( DIA_SUCCESS == retValue ) && ( false == isGetFDCSuccessful ) )
         {
            isGetFDCSuccessful = true;
         }
      }
      else
      {
         DIA_TR_WRN( "memIter is a nullptr" );
      }
   }

   if( isGetFDCSuccessful == true )
   {
      retCode = DIA_SUCCESS;
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult EventMemoryManager::processGetFDCByITC( ITC const f_ITC, int8_t& f_FDC ) const
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "f_ITC= %d", f_ITC );
   tDiaResult retCode { DIA_FAILED };
   bool       isGetFDCSuccessful = false;

   for( auto memIter = m_pluginRep.begin(); memIter != m_pluginRep.end(); ++memIter )
   {
      if( nullptr != memIter->second )
      {
         DIA_TR_INF( "process Memory ID = %u", memIter->first );
         tDiaResult retValue { memIter->second->processGetFDCByITC( f_ITC, f_FDC ) };
         DIA_TR_INF( "   processGetFDCByITC %s !", ( retValue == DIA_SUCCESS ) ? "SUCCESSFUL" : "FAILED" );

         // to handle multiple return values from each memItr, set the flag to true if one of getFDC method is successful
         if( ( DIA_SUCCESS == retValue ) && ( false == isGetFDCSuccessful ) )
         {
            isGetFDCSuccessful = true;
         }
      }
      else
      {
         DIA_TR_WRN( "memIter is a nullptr" );
      }
   }

   if( isGetFDCSuccessful == true )
   {
      retCode = DIA_SUCCESS;
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult EventMemoryManager::processGetNumberOfDTCByStatusMask( uint16_t const f_MemID, uint8_t const f_StatusMask, uint32_t& f_NumberOfDTC ) const
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "f_MemID= %u f_StatusMask:%u f_NumberOfDTC:%u", f_MemID, f_StatusMask, f_NumberOfDTC );

   tDiaResult retCode { DIA_FAILED };

   DIA_TR_INF( "Number of event memory mappings:  %zu", mEventMemoryIdMapping.size() );

   auto const uidIter = mEventMemoryIdMapping.find( f_MemID );

   if( uidIter != mEventMemoryIdMapping.end() )
   {
      DIA_TR_INF( "Event memory with ID = %d found!", f_MemID );

      UID                               uid { uidIter->second };
      std::shared_ptr<dem::EventMemory> pEventMemory { nullptr };

      if( DIA_SUCCESS == queryPluginByKey( uid, pEventMemory ) )
      {
         retCode = pEventMemory->processGetNumberOfDTCByStatusMask( f_StatusMask, f_NumberOfDTC );
         DIA_TR_INF( "   processGetNumberOfDTCbyStatusMask %s !", ( DIA_SUCCESS == retCode ) ? "SUCCESSFUL" : "FAILED" );
      }
   }
   else
   {
      DIA_TR_INF( "No event memory with ID = %d found!", f_MemID );
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

uint8_t EventMemoryManager::getDTCStatusAvailabilityMask( uint16_t const f_MemID ) const
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "f_MemID= %u ", f_MemID );

   uint8_t DTCStatusAvailabilityMask { DEFAULT_EV_MEMORY_STATUS_AVAILABILITY_MASK_VALUE };

   DIA_TR_INF( "Number of event memory mappings:  %zu", mEventMemoryIdMapping.size() );

   auto const uidIter = mEventMemoryIdMapping.find( f_MemID );

   if( uidIter != mEventMemoryIdMapping.end() )
   {
      DIA_TR_INF( "Event memory with ID = %d found!", f_MemID );

      UID                               uid { uidIter->second };
      std::shared_ptr<dem::EventMemory> pEventMemory { nullptr };

      if( DIA_SUCCESS == queryPluginByKey( uid, pEventMemory ) )
      {
         auto const& config_up = pEventMemory->getConfiguration();

         if( nullptr != config_up )
         {
            DTCStatusAvailabilityMask = config_up->getStatusAvailabilityMask();
            DIA_TR_INF( " DTCStatusAvailabilityMask 0x%02x ", DTCStatusAvailabilityMask );
         }
      }
   }
   else
   {
      DIA_TR_INF( "No event memory with ID = %d found!", f_MemID );
   }

   return DTCStatusAvailabilityMask;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult EventMemoryManager::processGetSnapShotDataByDTCNumber( uint16_t const f_MemID, uint32_t const f_DTCMaskRecord, uint8_t const f_DTCSnapshotRecordNumber, std::vector<std::shared_ptr<SnapshotDataRecord>>& f_SnapShotDataVector ) const
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "f_MemID= %u f_DTCMaskRecord:%u f_DTCSnapshotRecordNumber:%u", f_MemID, f_DTCMaskRecord, f_DTCSnapshotRecordNumber );

   tDiaResult retCode { DIA_FAILED };

   DIA_TR_INF( "Number of event memory mappings:  %zu", mEventMemoryIdMapping.size() );

   auto const uidIter = mEventMemoryIdMapping.find( f_MemID );

   if( uidIter != mEventMemoryIdMapping.end() )
   {
      DIA_TR_INF( "Event memory with ID = %d found!", f_MemID );

      UID                               uid { uidIter->second };
      std::shared_ptr<dem::EventMemory> pEventMemory { nullptr };

      if( DIA_SUCCESS == queryPluginByKey( uid, pEventMemory ) )
      {
         retCode = pEventMemory->getSnapshotData( f_DTCMaskRecord, f_DTCSnapshotRecordNumber, f_SnapShotDataVector );

         if( DIA_SUCCESS != retCode )
         {
            DIA_TR_INF( "Getting SnapshotData failed with Error-Code %u", retCode );
         }
      }
      else
      {
         DIA_TR_ERR( "queryPluginByKey failed!" );
      }
   }
   else
   {
      DIA_TR_INF( "No event memory with ID = %d found!", f_MemID );
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult EventMemoryManager::processGetExtDataByDTCNumber( uint16_t const f_MemID, uint32_t const f_DTCMaskRecord, uint8_t const f_ExtDataRecordNumber, std::vector<std::shared_ptr<ExtendedDataRecord>>& f_ExtDataVector ) const
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "f_MemID= %u f_DTCMaskRecord:%u f_ExtDataRecordNumber:%u", f_MemID, f_DTCMaskRecord, f_ExtDataRecordNumber );

   tDiaResult retCode { DIA_FAILED };

   DIA_TR_INF( "Number of event memory mappings:  %zu", mEventMemoryIdMapping.size() );

   auto const uidIter = mEventMemoryIdMapping.find( f_MemID );

   if( uidIter != mEventMemoryIdMapping.end() )
   {
      DIA_TR_INF( "Event memory with ID = %u found!", f_MemID );

      UID                               uid { uidIter->second };
      std::shared_ptr<dem::EventMemory> pEventMemory { nullptr };

      if( DIA_SUCCESS == queryPluginByKey( uid, pEventMemory ) )
      {
         retCode = pEventMemory->getExtendedData( f_DTCMaskRecord, f_ExtDataRecordNumber, f_ExtDataVector );

         if( DIA_SUCCESS != retCode )
         {
            DIA_TR_INF( "Getting ExtData failed with Error-Code %u", retCode );
         }
      }
      else
      {
         DIA_TR_ERR( "queryPluginByKey failed!" );
      }
   }
   else
   {
      DIA_TR_INF( "No event memory with ID = %d found!", f_MemID );
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult EventMemoryManager::processReadRequest( uint16_t const f_MemID, uint8_t const f_StatusMask, std::list<ReadResult>& f_ResultList ) const
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Reading DTCs from event memory by status mask: ID = %u, mask = 0x%02x", f_MemID, f_StatusMask );

   DIA_TR_INF( "Number of event memory mappings:  %zu", mEventMemoryIdMapping.size() );
   DIA_TR_INF( "Number of event memory instances: %zu", m_pluginRep.size() );

   tDiaResult retCode { DIA_FAILED };

   auto const uidIter = mEventMemoryIdMapping.find( f_MemID );

   if( uidIter != mEventMemoryIdMapping.end() )
   {
      DIA_TR_INF( "Event memory with ID = %u found!", f_MemID );

      UID                          uid { uidIter->second };
      std::shared_ptr<EventMemory> pEventMemory { nullptr };

      if( DIA_SUCCESS == queryPluginByKey( uid, pEventMemory ) )
      {
         std::vector<ITC> itcVec;
         retCode = pEventMemory->readByStatusMask( f_StatusMask, f_ResultList );
      }
   }
   else
   {
      DIA_TR_INF( "No event memory with ID = %u found!", f_MemID );
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult EventMemoryManager::processReadSupportedDTCRequest( uint16_t const f_memId, std::list<ReadResult>& f_resultList )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Reading Supported DTCs from event memory: ID = %u", f_memId );

   DIA_TR_INF( "Number of event memory mappings:  %zu", mEventMemoryIdMapping.size() );
   DIA_TR_INF( "Number of event memory instances: %zu", m_pluginRep.size() );

   tDiaResult retCode { DIA_FAILED };

   const std::map<uint16_t, dia::UID>::iterator uidIter { mEventMemoryIdMapping.find( f_memId ) };

   if( uidIter != mEventMemoryIdMapping.end() )
   {
      DIA_TR_INF( "Event memory with ID = %u found!", f_memId );

      UID                          uid { uidIter->second };
      std::shared_ptr<EventMemory> pEventMemory { nullptr };

      if( DIA_SUCCESS == queryPluginByKey( uid, pEventMemory ) && ( nullptr != pEventMemory ) )
      {
         std::vector<ITC> itcVec;
         retCode = pEventMemory->readSupportedDTC( f_resultList );
      }
   }
   else
   {
      DIA_TR_INF( "No event memory with ID = %u found!", f_memId );
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

tDiaResult EventMemoryManager::processReadDTCFaultDetectionCounter( uint16_t const f_memId, std::list<ReadResult>& f_resultList )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Reading all prefailed DTCs from event memory" );

   DIA_TR_INF( "Number of event memory mappings:  %zu", mEventMemoryIdMapping.size() );
   DIA_TR_INF( "Number of event memory instances: %zu", m_pluginRep.size() );

   tDiaResult retCode { DIA_FAILED };

   const std::map<uint16_t, dia::UID>::iterator uidIter { mEventMemoryIdMapping.find( f_memId ) };

   if( uidIter != mEventMemoryIdMapping.end() )
   {
      DIA_TR_INF( "Event memory with ID = %u found!", f_memId );

      UID                          uid { uidIter->second };
      std::shared_ptr<EventMemory> eventMemory_sp { nullptr };

      if( ( DIA_SUCCESS == queryPluginByKey( uid, eventMemory_sp ) ) && ( nullptr != eventMemory_sp ) )
      {
         retCode = eventMemory_sp->processReadDTCFaultDetectionCounter( f_resultList );
      }
      else
      {
         DIA_TR_ERR( "queryPluginByKey using uid == %u failed!", uid );
      }
   }
   else
   {
      DIA_TR_INF( "No event memory with ID = %u found!", f_memId );
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

tDiaResult EventMemoryManager::processTestReport( std::shared_ptr<TestReport const> const& f_report_sp )
{
   DIA_TR_SCOPE();

   if( nullptr == f_report_sp )
   {
      DIA_TR_WRN( "f_report_sp == nullptr" );

      return DIA_E_INVALID_POINTER;
   }

   tDiaResult retCode { DIA_SUCCESS };

   // let all EventMemories process the test report
   for( auto memIter = m_pluginRep.begin(); memIter != m_pluginRep.end(); ++memIter )
   {
      tDiaResult retCodeRun { DIA_SUCCESS };

      if( nullptr != memIter->second )
      {
         retCodeRun = memIter->second->processTestReport( f_report_sp );
      }
      else
      {
         DIA_TR_WRN( "m_pluginRep has a nullptr in " );
         retCodeRun = DIA_E_INVALID_POINTER;
         retCode    = retCodeRun;
      }

      if( DIA_E_ITC_IGNORED == retCodeRun )  // if ITC is ignored, return value is set to success
      {
         DIA_TR_INF( "ITC NOT CONFIGURED: ITC = 0x%04x for Memory: %u", f_report_sp->getITC(), memIter->second->getMemoryID() );
      }
      else
      {
         DIA_TR_INF( "   processTestReport added for processing to FSM ! : ITC = 0x%04x", f_report_sp->getITC() );
      }
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult EventMemoryManager::processSnapShotIdentification( uint16_t const f_MemID, std::list<IErrorLogSnapshotIdResult>& f_SnapShotIdList ) const
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "f_MemID= %u", f_MemID );

   tDiaResult retCode { DIA_FAILED };

   DIA_TR_INF( "Number of event memory mappings:  %u", mEventMemoryIdMapping.size() );

   auto const uidIter = mEventMemoryIdMapping.find( f_MemID );

   if( uidIter != mEventMemoryIdMapping.end() )
   {
      DIA_TR_INF( "Event memory with ID = %u found!", f_MemID );

      UID                               uid { uidIter->second };
      std::shared_ptr<dem::EventMemory> pEventMemory { nullptr };

      if( ( DIA_SUCCESS == queryPluginByKey( uid, pEventMemory ) ) && ( nullptr != pEventMemory ) )
      {
         retCode = pEventMemory->processGetSnapShotIdList( f_SnapShotIdList );
         DIA_TR_INF( "   processGetSnapShotIdList %s !", ( DIA_SUCCESS == retCode ) ? "SUCCESSFUL" : "FAILED" );
      }
   }
   else
   {
      DIA_TR_INF( "No event memory with ID = %u found!", f_MemID );
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult EventMemoryManager::close()
{
   DIA_TR_SCOPE();

   uint16_t const   eventMemoryId { DEM_MEMORY_SELECT_ALL };
   tDiaResult const retCode { persistDataByMemoryId( eventMemoryId ) };

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

//! persist data
tDiaResult EventMemoryManager::persistDataByUID( UID const f_UID )
{
   DIA_TR_SCOPE();

   tDiaResult                   retCode { DIA_SUCCESS };
   std::shared_ptr<EventMemory> pEventMemory { nullptr };

   // get pointer to memory using uid
   if( DIA_SUCCESS == queryPluginByKey( f_UID, pEventMemory ) )
   {
      auto const& config_up = pEventMemory->getConfiguration();

      if( nullptr != config_up )
      {
         tDiaResult res { DIA_FAILED };
         auto       persistManager = persistence::getInstanceOfPersistenceManager();

         if( nullptr != persistManager )
         {
            res = persistManager->save( pEventMemory, config_up->getFileName(), true );
         }
         else
         {
            DIA_TR_WRN( "getInstanceOfPersistenceManager() failed." );
         }

         if( DIA_SUCCESS != res )
         {
            DIA_TR_ERR( "persisting data failed. ErrorCode(%u)", res );
            retCode = res;
         }
      }
   }
   else
   {
      DIA_TR_WRN( "queryPluginByKey using uid == %u failed!", f_UID );
      retCode = DIA_E_STORING_FAILED;
   }

   return retCode;
}

// ----------------------------------------------------------------------------

//! walk through all EventMemories and persist data.
tDiaResult EventMemoryManager::persistDataByMemoryId( uint16_t const f_MemoryId )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   m_GeneralFileHandler->clearDemInfoFile();

   if( DEM_MEMORY_SELECT_ALL == f_MemoryId )
   {
      for( auto iter = mEventMemoryIdMapping.begin(); iter != mEventMemoryIdMapping.end(); ++iter )
      {
         tDiaResult actRetCode = persistDataByUID( iter->second );

         if( DIA_SUCCESS != actRetCode )
         {
            // Ensure that DIA_SUCCESS is only returned if all elements in the loop succeeded.
            // This means that we must not overwrite an error by the result of the last list element which might be DIA_SUCCESS
            retCode = actRetCode;
         }
      }
   }
   else
   {
      auto it = mEventMemoryIdMapping.find( f_MemoryId );

      if( it != mEventMemoryIdMapping.end() )
      {
         retCode = persistDataByUID( it->second );
      }
      else
      {
         DIA_TR_WRN( "MemoryId %u not found in mEventMemoryIdMapping", f_MemoryId );
         retCode = DIA_E_MEMORY_ID_NOT_FOUND;
      }
   }

   if( DIA_SUCCESS != retCode )
   {
      DIA_TR_ERR( "Writing EventMemory failed." );
   }
   // Set state of persistence step and write out general information file
   m_GeneralFileHandler->setDemPersistenceState( retCode );
   m_GeneralFileHandler->writeDemInfoFile();

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace dem

} // namespace dia
