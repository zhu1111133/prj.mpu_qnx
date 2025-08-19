/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <dia_DemEventRecordConfiguration.h>
#include <dia_DemEventRecordDebounceStrategy_CounterBased_Default.h>

namespace dia {

namespace dem {

class UTEventRecordConfiguration
   : public ::testing::Test
{
public:
   UTEventRecordConfiguration()
   {
   }

   ~UTEventRecordConfiguration()
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::unique_ptr<EventRecordConfiguration> m_upTestObj0 { nullptr };
   std::unique_ptr<EventRecordConfiguration> m_upTestObj1 { nullptr };
   std::unique_ptr<EventRecordConfiguration> m_upTestObj2 { nullptr };
   std::unique_ptr<EventRecordConfiguration> m_upTestObj3 { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTEventRecordConfiguration::SetUp()
{
   std::shared_ptr<DebounceStrategy> spDebounceStrategy = std::make_shared<DebounceStrategy_CounterBased_Default>( "MY_DEBOUNCE" );
   // \TODO use default values
   ITC const                                            l_ITC                  = 23U;                                                                           //!< internal trouble code (might be mapped to external DTC)
   DTC const                                            l_DTC                  = 42U;                                                                           //!< diagnostic trouble code (used by customer diagnostics)
   TripCounterAlgorithm const                           l_TripCounterAlgorithm = TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED;                         //!< The algorithm used to increment TripCounter
   uint8_t const                                        l_TripCounterThreshold = 0U;                                                                            //!< The TripCounter threshold -- Confirmation threshold (as per ISO)
   OccurrenceCounterProcessing                          l_OccurrenceCounterProcessing { DEFAULT_OCCURENCE_COUNTER_PROCESSING_VALUE };                           //!< The occurrence counter triggering type
   bool const                                           l_AgingAllowed                              = false;                                                    //!< Aging allowed configuration for DTC
   bool const                                           l_AgingRequiresTestedCycle                  = false;                                                    //!< Aging requires tested cycle configuration for DTC
   uint8_t const                                        l_AgingThreshold                            = 0U;                                                       //!< Aging counter threshold for DTC
   std::string const                                    l_AgingCycle                                = "IGNITION";                                               //!< Name of the operation cycle used for aging
   std::shared_ptr<AgingStrategy>                       l_agingStrategy_sp                          = std::make_shared<AgingStrategy>( "AgingStrategy" );       //!< Aging strategy
   eDiagnosticStatusBitHandlingTestFailedSinceLastClear l_StatusBitHandlingTestFailedSinceLastClear = DEFAULT_STATUS_BIT_HANDLING_TEST_FAILED_SINCE_LAST_CLEAR; //!< Strategy for status bit handling if aging reached threshold
   uint8_t const                                        l_Severity                                  = 0U;                                                       //!< severity of DTC
   uint8_t const                                        l_Significance                              = 0U;                                                       //!< Significance of DTC
   bool const                                           l_ImmediateNvDataStorageOnFirstOccurrence   = DEFAULT_ON_FIRST_OCCURRENCE_STORAGE_VALUE;                //!< ImmediateDataStorageOnFirstOccurrence for the DTC
   std::string                                          l_SnapshotData_Name                         = "TestSnapshot";                                           //!< Name of the SnapshotData Node
   uint16_t                                             l_SnapshotData_MaxNumberOfRecords           = DEFAULT_SNAPSHOTDATA_MAX_NUMBER_OF_RECORDS_VALUE;         //!< Number of Record
   std::vector<uint16_t>                                l_SnapshotData_FreezeFrameIDs               = {};                                                       //!< Vector with all freeze frame IDs captured within a Snapshot
   std::shared_ptr<SnapshotDataCollectionStrategy>      l_SnapshotData_CollectionStrategy { nullptr };                                                          //!< Strategy for collecting SnapshotData
   std::string const                                    l_OperationCycle { "TestOpCycle" };                                                                     //!< Mapping between ITC and Operation Cycle
   std::shared_ptr<DebounceStrategy> const              l_DebounceStrategy { nullptr };

#if defined( DEFINE_FEATURE_DEM_EVENT_RECORD_DATA_V1 ) && ( 1 == DEFINE_FEATURE_DEM_EVENT_RECORD_DATA_V1 )
   std::vector<std::shared_ptr<SnapshotDataConfiguration>> const l_ConfiguredSnapshot { std::make_shared<SnapshotDataConfiguration>( 0U, DEFAULT_SNAPSHOTDATA_CONFIGURED_TRIGGER_VALUE, DEFAULT_SNAPSHOTDATA_CONFIGURED_UPDATE_VALUE ) };
   eTypeOfSnapshotDataRecordNumeration                           l_SnapshotData_TypeOfRecordNumeration = eTypeOfSnapshotDataRecordNumeration::CALCULATED;
   std::string                                                   l_ExtendedData_Name                   = "TestExtendedData"; //!< Name of the ExtendedData Node
   std::shared_ptr<ExtendedDataCollectionStrategy>               l_ExtendedData_CollectionStrategy     = nullptr;            //!< Strategy for collecting SnapshotData
   std::vector<std::shared_ptr<ExtendedDataConfiguration>> const l_ConfigExtendedData { std::make_shared<ExtendedDataConfiguration>( 0U, DEFAULT_EXTENDEDDATA_TRIGGER_VALUE, DEFAULT_EXTENDEDDATA_UPDATE_VALUE, std::vector<DiagnosticParameter>{}, false, std::vector<std::pair<std::string, std::string>>{} ) };

   EventRecordData EvRecordData { l_ITC,
                                  l_DTC,
                                  l_TripCounterAlgorithm,
                                  l_TripCounterThreshold,
                                  l_OccurrenceCounterProcessing,
                                  l_AgingAllowed,
                                  l_AgingRequiresTestedCycle,
                                  l_AgingThreshold,
                                  l_AgingCycle,
                                  l_agingStrategy_sp,
                                  l_StatusBitHandlingTestFailedSinceLastClear,
                                  l_Severity,
                                  l_Significance,
                                  l_ImmediateNvDataStorageOnFirstOccurrence,
                                  l_SnapshotData_Name,
                                  l_SnapshotData_TypeOfRecordNumeration,
                                  l_SnapshotData_MaxNumberOfRecords,
                                  l_SnapshotData_FreezeFrameIDs,
                                  l_SnapshotData_CollectionStrategy,
                                  l_ConfiguredSnapshot,
                                  l_ExtendedData_Name,
                                  l_ExtendedData_CollectionStrategy,
                                  l_ConfigExtendedData,
                                  l_OperationCycle,
                                  spDebounceStrategy };

   EventRecordData EvRecordDataDefault { l_ITC,
                                         l_DTC,
                                         l_TripCounterAlgorithm,
                                         l_TripCounterThreshold,
                                         l_OccurrenceCounterProcessing,
                                         l_AgingAllowed,
                                         l_AgingRequiresTestedCycle,
                                         l_AgingThreshold,
                                         l_AgingCycle,
                                         l_agingStrategy_sp,
                                         l_StatusBitHandlingTestFailedSinceLastClear,
                                         l_Severity,
                                         l_Significance,
                                         l_ImmediateNvDataStorageOnFirstOccurrence,
                                         l_SnapshotData_Name,
                                         l_SnapshotData_TypeOfRecordNumeration,
                                         l_SnapshotData_MaxNumberOfRecords,
                                         l_SnapshotData_FreezeFrameIDs,
                                         l_SnapshotData_CollectionStrategy,
                                         l_ConfiguredSnapshot,
                                         l_ExtendedData_Name,
                                         l_ExtendedData_CollectionStrategy,
                                         l_ConfigExtendedData,
                                         l_OperationCycle,
                                         l_DebounceStrategy };

   std::unique_ptr<EventRecordData> upEvRecordData( new EventRecordData( l_ITC,
                                                                         l_DTC,
                                                                         l_TripCounterAlgorithm,
                                                                         l_TripCounterThreshold,
                                                                         l_OccurrenceCounterProcessing,
                                                                         l_AgingAllowed,
                                                                         l_AgingRequiresTestedCycle,
                                                                         l_AgingThreshold,
                                                                         l_AgingCycle,
                                                                         l_agingStrategy_sp,
                                                                         l_StatusBitHandlingTestFailedSinceLastClear,
                                                                         l_Severity,
                                                                         l_Significance,
                                                                         l_ImmediateNvDataStorageOnFirstOccurrence,
                                                                         l_SnapshotData_Name,
                                                                         l_SnapshotData_TypeOfRecordNumeration,
                                                                         l_SnapshotData_MaxNumberOfRecords,
                                                                         l_SnapshotData_FreezeFrameIDs,
                                                                         l_SnapshotData_CollectionStrategy,
                                                                         l_ConfiguredSnapshot,
                                                                         l_ExtendedData_Name,
                                                                         l_ExtendedData_CollectionStrategy,
                                                                         l_ConfigExtendedData,
                                                                         l_OperationCycle,
                                                                         spDebounceStrategy ) );
#else
   (void) l_AgingAllowed;
   (void) l_AgingRequiresTestedCycle;
   (void) l_AgingThreshold;
   (void) l_AgingCycle;
   (void) l_agingStrategy_sp;
   (void) l_StatusBitHandlingTestFailedSinceLastClear;
   (void) l_Severity;
   (void) l_Significance;
   (void) l_ImmediateNvDataStorageOnFirstOccurrence;
   (void) l_SnapshotData_MaxNumberOfRecords;
   EventRecordData                  EvRecordData { l_ITC, l_DTC, l_TripCounterAlgorithm, l_TripCounterThreshold, "test", spDebounceStrategy };
   EventRecordData                  EvRecordDataDefault { l_ITC, l_DTC, l_TripCounterAlgorithm, l_TripCounterThreshold, "test" };
   std::unique_ptr<EventRecordData> upEvRecordData( new EventRecordData( l_ITC, l_DTC, l_TripCounterAlgorithm, l_TripCounterThreshold, "test", spDebounceStrategy ) );
#endif

   EventRecordConfiguration const& EvRecordCfg = EventRecordConfiguration( EvRecordData );

   m_upTestObj0 = std::make_unique<EventRecordConfiguration>( EvRecordDataDefault );
   m_upTestObj1 = std::make_unique<EventRecordConfiguration>( EvRecordData );
   m_upTestObj2 = std::make_unique<EventRecordConfiguration>( EvRecordCfg );
   m_upTestObj3 = std::make_unique<EventRecordConfiguration>( std::move( upEvRecordData ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTEventRecordConfiguration::TearDown()
{
   m_upTestObj0 = nullptr;
   m_upTestObj1 = nullptr;
   m_upTestObj2 = nullptr;
   m_upTestObj3 = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEventRecordConfiguration, getITC )
{
   EXPECT_EQ( 23U, m_upTestObj0->getITC() );
   EXPECT_EQ( 23U, m_upTestObj1->getITC() );
   EXPECT_EQ( 23U, m_upTestObj2->getITC() );
   EXPECT_EQ( 23U, m_upTestObj3->getITC() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEventRecordConfiguration, getDTC )
{
   EXPECT_EQ( 42U, m_upTestObj0->getDTC() );
   EXPECT_EQ( 42U, m_upTestObj1->getDTC() );
   EXPECT_EQ( 42U, m_upTestObj2->getDTC() );
   EXPECT_EQ( 42U, m_upTestObj3->getDTC() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEventRecordConfiguration, getDebounceStrategy )
{
   std::shared_ptr<DebounceStrategy> spDebStrategy0;
   std::shared_ptr<DebounceStrategy> spDebStrategy1;
   std::shared_ptr<DebounceStrategy> spDebStrategy2;
   std::shared_ptr<DebounceStrategy> spDebStrategy3;

   spDebStrategy0 = m_upTestObj0->getDebounceStrategy();
   spDebStrategy1 = m_upTestObj1->getDebounceStrategy();
   spDebStrategy2 = m_upTestObj2->getDebounceStrategy();
   spDebStrategy3 = m_upTestObj2->getDebounceStrategy();

   EXPECT_EQ( "DebounceStrategy_Default", spDebStrategy0->getName() );
   EXPECT_EQ( "MY_DEBOUNCE", spDebStrategy1->getName() );
   EXPECT_EQ( "MY_DEBOUNCE", spDebStrategy2->getName() );
   EXPECT_EQ( "MY_DEBOUNCE", spDebStrategy3->getName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEventRecordConfiguration, getTripCounterAlgorithm )
{
   EXPECT_EQ( TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED, m_upTestObj0->getTripCounterAlgorithm() );
   EXPECT_EQ( TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED, m_upTestObj1->getTripCounterAlgorithm() );
   EXPECT_EQ( TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED, m_upTestObj2->getTripCounterAlgorithm() );
   EXPECT_EQ( TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED, m_upTestObj3->getTripCounterAlgorithm() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEventRecordConfiguration, getTripCounterThreshold )
{
   EXPECT_EQ( 0U, m_upTestObj0->getTripCounterThreshold() );
   EXPECT_EQ( 0U, m_upTestObj1->getTripCounterThreshold() );
   EXPECT_EQ( 0U, m_upTestObj2->getTripCounterThreshold() );
   EXPECT_EQ( 0U, m_upTestObj3->getTripCounterThreshold() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEventRecordConfiguration, getOccurrenceCounterProcessing )
{
   EXPECT_EQ( OccurrenceCounterProcessing::TEST_FAILED_BIT, m_upTestObj0->getOccurrenceCounterProcessing() );
   EXPECT_EQ( OccurrenceCounterProcessing::TEST_FAILED_BIT, m_upTestObj1->getOccurrenceCounterProcessing() );
   EXPECT_EQ( OccurrenceCounterProcessing::TEST_FAILED_BIT, m_upTestObj2->getOccurrenceCounterProcessing() );
   EXPECT_EQ( OccurrenceCounterProcessing::TEST_FAILED_BIT, m_upTestObj3->getOccurrenceCounterProcessing() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEventRecordConfiguration, ConfigWithNullptr )
{
   EventRecordConfiguration const& EventRecordCfg = EventRecordConfiguration( nullptr );

   auto upTestObj = std::make_unique<EventRecordConfiguration>( EventRecordCfg );

   ASSERT_NE( nullptr, upTestObj );
   EXPECT_EQ( DEFAULT_ITC_VALUE, upTestObj->getITC() );
   EXPECT_EQ( DEFAULT_DTC_VALUE, upTestObj->getDTC() );
   EXPECT_EQ( DEFAULT_TRIP_COUNTER_THRESHOLD_VALUE, upTestObj->getTripCounterThreshold() );
   EXPECT_EQ( TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED_ONCE_A_OPERATION_CYCLE, upTestObj->getTripCounterAlgorithm() );
   EXPECT_EQ( DEFAULT_STATUS_BIT_HANDLING_TEST_FAILED_SINCE_LAST_CLEAR, upTestObj->getStatusBitHandlingTestFailedSinceLastClear() );
   upTestObj->setStatusBitHandlingTestFailedSinceLastClear( eDiagnosticStatusBitHandlingTestFailedSinceLastClear::AGING_AND_DISPLACEMENT );
   EXPECT_EQ( eDiagnosticStatusBitHandlingTestFailedSinceLastClear::AGING_AND_DISPLACEMENT, upTestObj->getStatusBitHandlingTestFailedSinceLastClear() );
   EXPECT_EQ( DEFAULT_AGING_REQUIRES_TESTED_CYCLE_VALUE, upTestObj->getAgingRequiresTestedCycle() );
   upTestObj->setAgingRequiresTestedCycle( true );
   EXPECT_TRUE( upTestObj->getAgingRequiresTestedCycle() );
   EXPECT_EQ( nullptr, upTestObj->getAgingStrategy() );
   EXPECT_EQ( DEFAULT_ON_FIRST_OCCURRENCE_STORAGE_VALUE, upTestObj->getImmediateNvDataStorageOnFirstOccurrence() );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace dem

} // namespace dia
