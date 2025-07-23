/*!
 * \file
 *
 * \brief      Configuration Elements of an EventRecord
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

#include <dia_DemEventRecordData.h>
#include <dia_DemEventRecordConfiguration.h>

#include "dia_DemEventRecordDebounceStrategy_Default.h"

namespace dia {

namespace dem {

// ------------------------------------------------------------------------------------------------

EventRecordConfiguration::EventRecordConfiguration( IEventRecordData const& f_CfgData )
   : IEventRecordData(),
     m_ITC( f_CfgData.getITC() ),
     m_DTC( f_CfgData.getDTC() ),
     m_TripCounterAlgorithm( f_CfgData.getTripCounterAlgorithm() ),
     m_TripCounterThreshold( f_CfgData.getTripCounterThreshold() ),
     m_OccurrenceCounterProcessing( f_CfgData.getOccurrenceCounterProcessing() ),
     m_AgingAllowed( f_CfgData.getAgingAllowed() ),
     m_AgingRequiresTestedCycle( f_CfgData.getAgingRequiresTestedCycle() ),
     m_AgingThreshold( f_CfgData.getAgingThreshold() ),
     m_AgingCycle( f_CfgData.getAgingCycle() ),
     m_StatusBitHandlingTestFailedSinceLastClear( f_CfgData.getStatusBitHandlingTestFailedSinceLastClear() ),
     m_Severity( f_CfgData.getSeverity() ),
     m_Significance( f_CfgData.getSignificance() ),
     m_ImmediateNvDataStorageOnFirstOccurrence( f_CfgData.getImmediateNvDataStorageOnFirstOccurrence() ),
     m_SnapshotData_Name( f_CfgData.getSnapshotDataName() ),
     m_SnapshotData_TypeOfRecordNumeration( f_CfgData.getSnapshotDataTypeOfRecordNumeration() ),
     m_SnapshotData_MaxNumberOfRecords( f_CfgData.getSnapshotDataMaxNumberOfRecords() ),
     m_SnapshotData_FreezeFrameIDs( f_CfgData.getSnapshotDataFreezeFrameIDs() ),
     m_SnapshotData_CollectionStrategy( f_CfgData.getSnapshotDataCollectionStrategy() ),
     m_SnapshotData_Configured( f_CfgData.getSnapshotDataConfigured() ),
     m_ExtendedData_Name( f_CfgData.getExtendedDataName() ),
     m_ExtendedData_CollectionStrategy( f_CfgData.getExtendedDataCollectionStrategy() ),
     m_ExtendedData_Config( f_CfgData.getExtendedDataConfig() ),
     m_OperationCycle( f_CfgData.getOperationCycle() ),
     m_DebounceStrategy( f_CfgData.getDebounceStrategy() )
{
}

// ------------------------------------------------------------------------------------------------

EventRecordConfiguration::EventRecordConfiguration( std::unique_ptr<IEventRecordData> f_CfgData )
   : IEventRecordData(),
     m_ITC( ( nullptr != f_CfgData ) ? f_CfgData->getITC() : DEFAULT_ITC_VALUE ),
     m_DTC( ( nullptr != f_CfgData ) ? f_CfgData->getDTC() : DEFAULT_DTC_VALUE ),
     m_TripCounterAlgorithm( ( nullptr != f_CfgData ) ? f_CfgData->getTripCounterAlgorithm() : DEFAULT_TRIP_COUNTER_ALGORITHM_VALUE ),
     m_TripCounterThreshold( ( nullptr != f_CfgData ) ? f_CfgData->getTripCounterThreshold() : DEFAULT_TRIP_COUNTER_THRESHOLD_VALUE ),
     m_OccurrenceCounterProcessing( ( nullptr != f_CfgData ) ? f_CfgData->getOccurrenceCounterProcessing() : DEFAULT_OCCURENCE_COUNTER_PROCESSING_VALUE ),
     m_AgingAllowed( ( nullptr != f_CfgData ) ? f_CfgData->getAgingAllowed() : DEFAULT_AGING_ALLOWED_VALUE ),
     m_AgingRequiresTestedCycle( ( nullptr != f_CfgData ) ? f_CfgData->getAgingRequiresTestedCycle() : DEFAULT_AGING_REQUIRES_TESTED_CYCLE_VALUE ),
     m_AgingThreshold( ( nullptr != f_CfgData ) ? f_CfgData->getAgingThreshold() : DEFAULT_AGING_THRESHOLD_VALUE ),
     m_AgingCycle( ( nullptr != f_CfgData ) ? f_CfgData->getAgingCycle() : DEFAULT_AGING_CYCLE_VALUE ),
     m_StatusBitHandlingTestFailedSinceLastClear( ( nullptr != f_CfgData ) ? f_CfgData->getStatusBitHandlingTestFailedSinceLastClear() : DEFAULT_STATUS_BIT_HANDLING_TEST_FAILED_SINCE_LAST_CLEAR ),
     m_Severity( ( nullptr != f_CfgData ) ? f_CfgData->getSeverity() : DEFAULT_SEVERITY_VALUE ),
     m_Significance( ( nullptr != f_CfgData ) ? f_CfgData->getSignificance() : DEFAULT_SIGNIFICANCE_VALUE ),
     m_ImmediateNvDataStorageOnFirstOccurrence( ( nullptr != f_CfgData ) ? f_CfgData->getImmediateNvDataStorageOnFirstOccurrence() : DEFAULT_ON_FIRST_OCCURRENCE_STORAGE_VALUE ),
     m_SnapshotData_Name( ( nullptr != f_CfgData ) ? f_CfgData->getSnapshotDataName() : DEFAULT_SNAPSHOTDATA_NAME_VALUE ),
     m_SnapshotData_TypeOfRecordNumeration( ( nullptr != f_CfgData ) ? f_CfgData->getSnapshotDataTypeOfRecordNumeration() : DEFAULT_SNAPSHOTDATA_TYPE_RECORD_NUMERATION_VALUE ),
     m_SnapshotData_MaxNumberOfRecords( ( nullptr != f_CfgData ) ? f_CfgData->getSnapshotDataMaxNumberOfRecords() : DEFAULT_SNAPSHOTDATA_MAX_NUMBER_OF_RECORDS_VALUE ),
     m_SnapshotData_FreezeFrameIDs( ( nullptr != f_CfgData ) ? f_CfgData->getSnapshotDataFreezeFrameIDs() : std::vector<uint16_t>() ),
     m_SnapshotData_CollectionStrategy( ( nullptr != f_CfgData ) ? f_CfgData->getSnapshotDataCollectionStrategy() : nullptr ),
     m_SnapshotData_Configured( ( nullptr != f_CfgData ) ? f_CfgData->getSnapshotDataConfigured() : std::vector<std::shared_ptr<SnapshotDataConfiguration>>() ),
     m_ExtendedData_Name( ( nullptr != f_CfgData ) ? f_CfgData->getExtendedDataName() : DEFAULT_EXTENDEDDATA_NAME_VALUE ),
     m_ExtendedData_CollectionStrategy( ( nullptr != f_CfgData ) ? f_CfgData->getExtendedDataCollectionStrategy() : nullptr ),
     m_ExtendedData_Config( ( nullptr != f_CfgData ) ? f_CfgData->getExtendedDataConfig() : std::vector<std::shared_ptr<ExtendedDataConfiguration>>() ),
     m_OperationCycle( ( nullptr != f_CfgData ) ? f_CfgData->getOperationCycle() : DEFAULT_OPERATION_CYCLE_VALUE ),
     m_DebounceStrategy( ( nullptr != f_CfgData ) ? f_CfgData->getDebounceStrategy() : nullptr )
{
   // when replacing lines 57-74 with this code, we get rid of some SCA warnings, but it is nicer to have initialization via parameter list
//    if (nullptr != f_CfgData)
//    {
//       m_TripCounterAlgorithm = f_CfgData->getTripCounterAlgorithm();
//       m_TripCounterThreshold = f_CfgData->getTripCounterThreshold();
//       m_OccurrenceCounterProcessing = f_CfgData->getOccurrenceCounterProcessing();
//       m_AgingAllowed = f_CfgData->getAgingAllowed();
//       m_AgingRequiresTestedCycle = f_CfgData->getAgingRequiresTestedCycle();
//       m_AgingThreshold = f_CfgData->getAgingThreshold();
//       m_AgingCycle = f_CfgData->getAgingCycle();
//       m_StatusBitHandlingTestFailedSinceLastClear = f_CfgData->getStatusBitHandlingTestFailedSinceLastClear();
//       m_Severity = f_CfgData->getSeverity();
//       m_Significance = f_CfgData->getSignificance();
//       m_ImmediateNvDataStorageOnFirstOccurrence = f_CfgData->getImmediateNvDataStorageOnFirstOccurrence();
//       m_SnapshotData_Name = f_CfgData->getSnapshotDataName();
//       m_SnapshotData_TypeOfRecordNumeration = f_CfgData->getSnapshotDataTypeOfRecordNumeration();
//       m_SnapshotData_MaxNumberOfRecords = f_CfgData->getSnapshotDataMaxNumberOfRecords();
//       m_SnapshotData_FreezeFrameIDs = f_CfgData->getSnapshotDataFreezeFrameIDs();
//       m_SnapshotData_CollectionStrategy = f_CfgData->getSnapshotDataCollectionStrategy();
//       m_SnapshotData_Configured = f_CfgData->getSnapshotDataConfigured();
//       m_ExtendedData_Name = f_CfgData->getExtendedDataName();
//       m_ExtendedData_CollectionStrategy = f_CfgData->getExtendedDataCollectionStrategy();
//       m_ExtendedData_Config = f_CfgData->getExtendedDataConfig();
//       m_OperationCycle = f_CfgData->getOperationCycle();
//       m_DebounceStrategy = f_CfgData->getDebounceStrategy();
//    }
}

// ------------------------------------------------------------------------------------------------

EventRecordConfiguration::EventRecordConfiguration( EventRecordConfiguration const& f_Configuration )
   : IEventRecordData(),
     m_ITC( f_Configuration.getITC() ),
     m_DTC( f_Configuration.getDTC() ),
     m_TripCounterAlgorithm( f_Configuration.getTripCounterAlgorithm() ),
     m_TripCounterThreshold( f_Configuration.getTripCounterThreshold() ),
     m_OccurrenceCounterProcessing( f_Configuration.getOccurrenceCounterProcessing() ),
     m_AgingAllowed( f_Configuration.getAgingAllowed() ),
     m_AgingRequiresTestedCycle( f_Configuration.getAgingRequiresTestedCycle() ),
     m_AgingThreshold( f_Configuration.getAgingThreshold() ),
     m_AgingCycle( f_Configuration.getAgingCycle() ),
     m_StatusBitHandlingTestFailedSinceLastClear( f_Configuration.getStatusBitHandlingTestFailedSinceLastClear() ),
     m_Severity( f_Configuration.getSeverity() ),
     m_Significance( f_Configuration.getSignificance() ),
     m_ImmediateNvDataStorageOnFirstOccurrence( f_Configuration.getImmediateNvDataStorageOnFirstOccurrence() ),
     m_SnapshotData_Name( f_Configuration.getSnapshotDataName() ),
     m_SnapshotData_TypeOfRecordNumeration( f_Configuration.getSnapshotDataTypeOfRecordNumeration() ),
     m_SnapshotData_MaxNumberOfRecords( f_Configuration.getSnapshotDataMaxNumberOfRecords() ),
     m_SnapshotData_FreezeFrameIDs( f_Configuration.getSnapshotDataFreezeFrameIDs() ),
     m_SnapshotData_CollectionStrategy( f_Configuration.getSnapshotDataCollectionStrategy() ),
     m_SnapshotData_Configured( f_Configuration.getSnapshotDataConfigured() ),
     m_ExtendedData_Name( f_Configuration.getExtendedDataName() ),
     m_ExtendedData_CollectionStrategy( f_Configuration.getExtendedDataCollectionStrategy() ),
     m_ExtendedData_Config( f_Configuration.getExtendedDataConfig() ),
     m_OperationCycle( f_Configuration.getOperationCycle() ),
     m_DebounceStrategy( f_Configuration.getDebounceStrategy() )
{
}

// ------------------------------------------------------------------------------------------------

EventRecordConfiguration::EventRecordConfiguration( ITC const f_ITC, DTC const f_DTC )
   : IEventRecordData(),
     m_ITC( f_ITC ),
     m_DTC( f_DTC )
{
}

// ------------------------------------------------------------------------------------------------

TripCounterAlgorithm EventRecordConfiguration::getTripCounterAlgorithm() const
{
   return m_TripCounterAlgorithm;
}

// ------------------------------------------------------------------------------------------------

uint8_t EventRecordConfiguration::getTripCounterThreshold() const
{
   return m_TripCounterThreshold;
}

// ------------------------------------------------------------------------------------------------

OccurrenceCounterProcessing EventRecordConfiguration::getOccurrenceCounterProcessing() const
{
   return m_OccurrenceCounterProcessing;
}

// ------------------------------------------------------------------------------------------------

bool EventRecordConfiguration::getAgingAllowed() const
{
   return m_AgingAllowed;
}

// ------------------------------------------------------------------------------------------------

bool EventRecordConfiguration::getAgingRequiresTestedCycle() const
{
   return m_AgingRequiresTestedCycle;
}

// ------------------------------------------------------------------------------------------------

uint8_t EventRecordConfiguration::getAgingThreshold() const
{
   return m_AgingThreshold;
}

// ------------------------------------------------------------------------------------------------

std::string EventRecordConfiguration::getAgingCycle() const
{
   return m_AgingCycle;
}

// ------------------------------------------------------------------------------------------------

std::shared_ptr<AgingStrategy> const EventRecordConfiguration::getAgingStrategy() const
{
   return m_AgingStrategy;
}

// ------------------------------------------------------------------------------------------------

eDiagnosticStatusBitHandlingTestFailedSinceLastClear EventRecordConfiguration::getStatusBitHandlingTestFailedSinceLastClear() const
{
   return m_StatusBitHandlingTestFailedSinceLastClear;
}

// ------------------------------------------------------------------------------------------------

uint8_t EventRecordConfiguration::getSeverity() const
{
   return m_Severity;
}

// ------------------------------------------------------------------------------------------------

uint8_t EventRecordConfiguration::getSignificance() const
{
   return m_Significance;
}

// ------------------------------------------------------------------------------------------------

bool EventRecordConfiguration::getImmediateNvDataStorageOnFirstOccurrence() const
{
   return m_ImmediateNvDataStorageOnFirstOccurrence;
}

// ------------------------------------------------------------------------------------------------

std::string EventRecordConfiguration::getSnapshotDataName() const
{
   return m_SnapshotData_Name;
}

// ------------------------------------------------------------------------------------------------

eTypeOfSnapshotDataRecordNumeration EventRecordConfiguration::getSnapshotDataTypeOfRecordNumeration() const
{
   return m_SnapshotData_TypeOfRecordNumeration;
}

// ------------------------------------------------------------------------------------------------

uint16_t EventRecordConfiguration::getSnapshotDataMaxNumberOfRecords() const
{
   return m_SnapshotData_MaxNumberOfRecords;
}

// ------------------------------------------------------------------------------------------------

std::vector<uint16_t> const EventRecordConfiguration::getSnapshotDataFreezeFrameIDs() const
{
   return m_SnapshotData_FreezeFrameIDs;
}

// ------------------------------------------------------------------------------------------------

std::shared_ptr<SnapshotDataCollectionStrategy> const EventRecordConfiguration::getSnapshotDataCollectionStrategy() const
{
   return m_SnapshotData_CollectionStrategy;
}

// ------------------------------------------------------------------------------------------------

std::vector<std::shared_ptr<SnapshotDataConfiguration>> const EventRecordConfiguration::getSnapshotDataConfigured() const
{
   return m_SnapshotData_Configured;
}

// ------------------------------------------------------------------------------------------------

std::string EventRecordConfiguration::getExtendedDataName() const
{
   return m_ExtendedData_Name;
}

// ------------------------------------------------------------------------------------------------

std::shared_ptr<ExtendedDataCollectionStrategy> const EventRecordConfiguration::getExtendedDataCollectionStrategy() const
{
   return m_ExtendedData_CollectionStrategy;
}

// ------------------------------------------------------------------------------------------------

std::vector<std::shared_ptr<ExtendedDataConfiguration>> const EventRecordConfiguration::getExtendedDataConfig() const
{
   return m_ExtendedData_Config;
}

// ------------------------------------------------------------------------------------------------

std::string EventRecordConfiguration::getOperationCycle() const
{
   return m_OperationCycle;
}

// ------------------------------------------------------------------------------------------------

std::shared_ptr<DebounceStrategy> const EventRecordConfiguration::getDebounceStrategy() const
{
   DIA_TR_SCOPE();

   std::shared_ptr<DebounceStrategy> returnValue { m_DebounceStrategy };

   if( nullptr == returnValue )
   {
      DIA_TR_INF( "EventRecord has NO Debounce Strategy defined, therefore we will use DebounceStrategy_Default." );
      returnValue = std::make_shared<DebounceStrategy_Default>( "DebounceStrategy_Default" );
   }

   return returnValue;
}

// ------------------------------------------------------------------------------------------------

void EventRecordConfiguration::setSnapshotDataFreezeFrameIDs( std::vector<uint16_t> const f_FreezeFrameIDs )
{
   DIA_TR_SCOPE();

   m_SnapshotData_FreezeFrameIDs = f_FreezeFrameIDs;
}

// ------------------------------------------------------------------------------------------------

void EventRecordConfiguration::setSnapshotDataMaxNumberOfRecords( uint8_t const f_MaxNumber )
{
   DIA_TR_SCOPE();

   m_SnapshotData_MaxNumberOfRecords = f_MaxNumber;
}

// ------------------------------------------------------------------------------------------------

tDiaResult EventRecordConfiguration::setSnapshotDataCollectionStrategy( std::shared_ptr<SnapshotDataCollectionStrategy> f_Strategy )
{
   DIA_TR_SCOPE();

   m_SnapshotData_CollectionStrategy = f_Strategy;

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult EventRecordConfiguration::setExtendedDataCollectionStrategy( std::shared_ptr<ExtendedDataCollectionStrategy> f_Strategy )
{
   DIA_TR_SCOPE();

   m_ExtendedData_CollectionStrategy = f_Strategy;

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

void EventRecordConfiguration::setSnapshotDataTypeOfRecordNumeration( eTypeOfSnapshotDataRecordNumeration const f_Type )
{
   m_SnapshotData_TypeOfRecordNumeration = f_Type;
}

// ------------------------------------------------------------------------------------------------

void EventRecordConfiguration::setStatusBitHandlingTestFailedSinceLastClear( eDiagnosticStatusBitHandlingTestFailedSinceLastClear const f_type )
{
   m_StatusBitHandlingTestFailedSinceLastClear = f_type;
}

// ------------------------------------------------------------------------------------------------

void EventRecordConfiguration::setAgingRequiresTestedCycle( bool const f_val )
{
   m_AgingRequiresTestedCycle = f_val;
}

// ------------------------------------------------------------------------------------------------

tDiaResult EventRecordConfiguration::addSnapshotDataConfiguration( std::shared_ptr<SnapshotDataConfiguration> f_pConfig )
{
   DIA_TR_SCOPE();

   if( nullptr == f_pConfig )
   {
      return DIA_E_INVALID_POINTER;
   }

   tDiaResult retCode { DIA_FAILED };

   // we need to ensure unique record numbers in the list of configurations
   bool isAlreadyExisting { false };

   for( auto config : m_SnapshotData_Configured )
   {
      if( f_pConfig->m_RecordNumber == config->m_RecordNumber )
      {
         DIA_DBG_TR_INF( "We have a snapshot with record number %u already in our list.", f_pConfig->m_RecordNumber );
         isAlreadyExisting = true;
         break;
      }
   }

   if( !isAlreadyExisting )
   {
      m_SnapshotData_Configured.push_back( std::make_shared<SnapshotDataConfiguration>( f_pConfig->m_RecordNumber, f_pConfig->m_TriggerDataCapture, f_pConfig->m_IsUpdateEnabled ) );
      retCode = DIA_SUCCESS;
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

tDiaResult EventRecordConfiguration::addSnapshotDataConfigurations( std::vector<std::shared_ptr<SnapshotDataConfiguration>> const& f_pConfigs )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   for( auto config : f_pConfigs )
   {
      retCode = addSnapshotDataConfiguration( config );

      if( DIA_SUCCESS != retCode )
      {
         DIA_TR_WRN( "Failed to add snapshot data record configurations (ITC = 0x%08x)", this->getITC() );
         break;
      }
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

} // namespace dem

} // namespace dia
