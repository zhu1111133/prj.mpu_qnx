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
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include "gtest/gtest.h"

#include <dia_MockDemEventRecordDebounceStrategy.h>
#include <dia_DemEventRecordData.h>

using namespace ::testing;

namespace dia {

namespace dem {

class UTDemEventRecordData
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<EventRecordData_v0> m_TestObj0 { nullptr };
   std::shared_ptr<EventRecordData_v1> m_TestObj1 { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTDemEventRecordData::SetUp()
{
   m_TestObj0 = std::make_shared<EventRecordData_v0>( 0U, 0U );
   ASSERT_NE( nullptr, m_TestObj0 );

   m_TestObj1 = std::make_shared<EventRecordData_v1>( 0U, 0U );
   ASSERT_NE( nullptr, m_TestObj1 );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTDemEventRecordData::TearDown()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Set trip counter algorithm.
///
/// Expected result:
///    No return value.
TEST_F( UTDemEventRecordData, setTripCounterAlgorithm )
{
   m_TestObj0->setTripCounterAlgorithm( TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED );
   m_TestObj1->setTripCounterAlgorithm( TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Set trip counter threshold.
///
/// Expected result:
///    No return value.
TEST_F( UTDemEventRecordData, setTripCounterThreshold )
{
   m_TestObj0->setTripCounterThreshold( 23U );
   m_TestObj1->setTripCounterThreshold( 23U );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Set operation cycle.
///
/// Expected result:
///    No return value.
TEST_F( UTDemEventRecordData, setOperationCycle )
{
   m_TestObj0->setOperationCycle( "newCycle" );
   m_TestObj1->setOperationCycle( "newCycle" );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Set debounce strategy.
///
/// Expected result:
///    No return value.
TEST_F( UTDemEventRecordData, setDebounceStrategy )
{
   std::shared_ptr<DebounceStrategyFake> tmpStrategy = std::make_shared<DebounceStrategyFake>();

   m_TestObj0->setDebounceStrategy( tmpStrategy );
   m_TestObj1->setDebounceStrategy( tmpStrategy );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Set aging allowed flag.
///
/// Expected result:
///    No return value.
TEST_F( UTDemEventRecordData, setAgingAllowed )
{
   m_TestObj1->setAgingAllowed( true );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Set aging requires tested cycle flag.
///
/// Expected result:
///    No return value.
TEST_F( UTDemEventRecordData, setAgingRequiresTestedCycle )
{
   m_TestObj1->setAgingRequiresTestedCycle( true );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Set aging threshold.
///
/// Expected result:
///    No return value.
TEST_F( UTDemEventRecordData, setAgingThreshold )
{
   m_TestObj1->setAgingThreshold( 12U );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Set aging cycle name.
///
/// Expected result:
///    Name is successfully changed after call of setAgingCycle.
TEST_F( UTDemEventRecordData, setAgingCycle )
{
   EXPECT_EQ( std::string( "IGNITION" ), m_TestObj1->getAgingCycle() );
   m_TestObj1->setAgingCycle( std::string( "testName" ) );
   EXPECT_EQ( std::string( "testName" ), m_TestObj1->getAgingCycle() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test IEventRecordDataImpl
///
/// Expected result:
///    Coverage of the default methods of base class.
TEST_F( UTDemEventRecordData, testIEventRecordDataImpl )
{
   IEventRecordDataImpl testObject;

   EXPECT_EQ( DEFAULT_DTC_VALUE, testObject.getDTC() );
   EXPECT_EQ( DEFAULT_ITC_VALUE, testObject.getITC() );
   EXPECT_EQ( DEFAULT_TRIP_COUNTER_ALGORITHM_VALUE, testObject.getTripCounterAlgorithm() );
   EXPECT_EQ( DEFAULT_TRIP_COUNTER_THRESHOLD_VALUE, testObject.getTripCounterThreshold() );
   EXPECT_EQ( DEFAULT_OCCURENCE_COUNTER_PROCESSING_VALUE, testObject.getOccurrenceCounterProcessing() );
   EXPECT_EQ( DEFAULT_AGING_THRESHOLD_VALUE, testObject.getAgingThreshold() );
   EXPECT_EQ( DEFAULT_AGING_ALLOWED_VALUE, testObject.getAgingAllowed() );
   EXPECT_EQ( DEFAULT_AGING_REQUIRES_TESTED_CYCLE_VALUE, testObject.getAgingRequiresTestedCycle() );
   EXPECT_EQ( DEFAULT_AGING_CYCLE_VALUE, testObject.getAgingCycle() );
   EXPECT_EQ( nullptr, testObject.getAgingStrategy() );
   EXPECT_EQ( DEFAULT_STATUS_BIT_HANDLING_TEST_FAILED_SINCE_LAST_CLEAR, testObject.getStatusBitHandlingTestFailedSinceLastClear() );
   EXPECT_EQ( DEFAULT_SEVERITY_VALUE, testObject.getSeverity() );
   EXPECT_EQ( DEFAULT_SIGNIFICANCE_VALUE, testObject.getSignificance() );
   EXPECT_EQ( DEFAULT_ON_FIRST_OCCURRENCE_STORAGE_VALUE, testObject.getImmediateNvDataStorageOnFirstOccurrence() );
   EXPECT_EQ( DEFAULT_SNAPSHOTDATA_NAME_VALUE, testObject.getSnapshotDataName() );
   EXPECT_EQ( DEFAULT_SNAPSHOTDATA_TYPE_RECORD_NUMERATION_VALUE, testObject.getSnapshotDataTypeOfRecordNumeration() );
   EXPECT_EQ( DEFAULT_SNAPSHOTDATA_MAX_NUMBER_OF_RECORDS_VALUE, testObject.getSnapshotDataMaxNumberOfRecords() );
   EXPECT_TRUE( testObject.getSnapshotDataFreezeFrameIDs().empty() );
   EXPECT_EQ( nullptr, testObject.getSnapshotDataCollectionStrategy() );
   EXPECT_TRUE( testObject.getSnapshotDataConfigured().empty() );
   EXPECT_EQ( DEFAULT_EXTENDEDDATA_NAME_VALUE, testObject.getExtendedDataName() );
   EXPECT_EQ( nullptr, testObject.getExtendedDataCollectionStrategy() );
   EXPECT_TRUE( testObject.getExtendedDataConfig().empty() );
   EXPECT_EQ( DEFAULT_OPERATION_CYCLE_VALUE, testObject.getOperationCycle() );
   EXPECT_EQ( nullptr, testObject.getDebounceStrategy() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test EventRecordData_v0
///
/// Expected result:
///    Coverage of the unused methods.
TEST_F( UTDemEventRecordData, testIEventRecordData_v0 )
{
   EventRecordData_v0 testObject1; // test default constructor

   DTC                dtc { 0x01U };
   ITC                itc { 0x02U };
   EventRecordData_v0 testObject( itc, dtc );

   EXPECT_EQ( dtc, testObject.getDTC() );
   EXPECT_EQ( itc, testObject.getITC() );
   EXPECT_EQ( DEFAULT_TRIP_COUNTER_ALGORITHM_VALUE, testObject.getTripCounterAlgorithm() );
   EXPECT_EQ( DEFAULT_TRIP_COUNTER_THRESHOLD_VALUE, testObject.getTripCounterThreshold() );
   EXPECT_EQ( DEFAULT_OCCURENCE_COUNTER_PROCESSING_VALUE, testObject.getOccurrenceCounterProcessing() );
   EXPECT_EQ( DEFAULT_AGING_ALLOWED_VALUE, testObject.getAgingAllowed() );
   EXPECT_EQ( DEFAULT_AGING_REQUIRES_TESTED_CYCLE_VALUE, testObject.getAgingRequiresTestedCycle() );
   EXPECT_EQ( DEFAULT_AGING_THRESHOLD_VALUE, testObject.getAgingThreshold() );
   EXPECT_EQ( DEFAULT_AGING_CYCLE_VALUE, testObject.getAgingCycle() );
   EXPECT_EQ( nullptr, testObject.getAgingStrategy() );
   EXPECT_EQ( DEFAULT_STATUS_BIT_HANDLING_TEST_FAILED_SINCE_LAST_CLEAR, testObject.getStatusBitHandlingTestFailedSinceLastClear() );
   EXPECT_EQ( DEFAULT_SEVERITY_VALUE, testObject.getSeverity() );
   EXPECT_EQ( DEFAULT_SIGNIFICANCE_VALUE, testObject.getSignificance() );
   EXPECT_EQ( DEFAULT_ON_FIRST_OCCURRENCE_STORAGE_VALUE, testObject.getImmediateNvDataStorageOnFirstOccurrence() );
   EXPECT_EQ( DEFAULT_SNAPSHOTDATA_NAME_VALUE, testObject.getSnapshotDataName() );
   EXPECT_EQ( DEFAULT_SNAPSHOTDATA_TYPE_RECORD_NUMERATION_VALUE, testObject.getSnapshotDataTypeOfRecordNumeration() );
   EXPECT_EQ( DEFAULT_SNAPSHOTDATA_MAX_NUMBER_OF_RECORDS_VALUE, testObject.getSnapshotDataMaxNumberOfRecords() );
   EXPECT_EQ( nullptr, testObject.getSnapshotDataCollectionStrategy() );
   EXPECT_TRUE( testObject.getSnapshotDataConfigured().empty() );
   EXPECT_EQ( DEFAULT_EXTENDEDDATA_NAME_VALUE, testObject.getExtendedDataName() );
   EXPECT_EQ( nullptr, testObject.getExtendedDataCollectionStrategy() );
   EXPECT_TRUE( testObject.getExtendedDataConfig().empty() );
   EXPECT_TRUE( testObject.getSnapshotDataFreezeFrameIDs().empty() );
   EXPECT_EQ( DEFAULT_OPERATION_CYCLE_VALUE, testObject.getOperationCycle() );
   EXPECT_EQ( nullptr, testObject.getDebounceStrategy() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test EventRecordData_v1
///
/// Expected result:
///    Coverage of the unused methods.
TEST_F( UTDemEventRecordData, testIEventRecordData_v1 )
{
   EventRecordData_v1 testObject1; // test default constructor
   DTC                dtc { 0x01U };
   ITC                itc { 0x02U };
   EventRecordData_v1 testObject( itc, dtc );

   testObject.setStatusBitHandlingTestFailedSinceLastClear( eDiagnosticStatusBitHandlingTestFailedSinceLastClear::AGING_AND_DISPLACEMENT );
   EXPECT_EQ( eDiagnosticStatusBitHandlingTestFailedSinceLastClear::AGING_AND_DISPLACEMENT, testObject.getStatusBitHandlingTestFailedSinceLastClear() );
   testObject.setStatusBitHandlingTestFailedSinceLastClear( eDiagnosticStatusBitHandlingTestFailedSinceLastClear::NORMAL );
   EXPECT_EQ( eDiagnosticStatusBitHandlingTestFailedSinceLastClear::NORMAL, testObject.getStatusBitHandlingTestFailedSinceLastClear() );

   testObject.setAgingRequiresTestedCycle( false );
   EXPECT_FALSE( testObject.getAgingRequiresTestedCycle() );
   testObject.setAgingRequiresTestedCycle( true );
   EXPECT_TRUE( testObject.getAgingRequiresTestedCycle() );

   testObject.setSeverity( 0x55U );
   EXPECT_EQ( 0x55U, testObject.getSeverity() );

   testObject.setSignificance( 0x55U );
   EXPECT_EQ( 0x55U, testObject.getSignificance() );

   testObject.setImmediateNvDataStorageOnFirstOccurrence( true );
   EXPECT_EQ( true, testObject.getImmediateNvDataStorageOnFirstOccurrence() );
   testObject.setImmediateNvDataStorageOnFirstOccurrence( false );
   EXPECT_EQ( false, testObject.getImmediateNvDataStorageOnFirstOccurrence() );

   testObject.setSnapshotData_Name( "test" );
   EXPECT_EQ( "test", testObject.getSnapshotDataName() );

   testObject.setSnapshotData_TypeOfRecordNumeration( eTypeOfSnapshotDataRecordNumeration::CONFIGURED );
   EXPECT_EQ( eTypeOfSnapshotDataRecordNumeration::CONFIGURED, testObject.getSnapshotDataTypeOfRecordNumeration() );

   testObject.setSnapshotData_RecordNumber( 0x55U );
   EXPECT_EQ( 0x55U, testObject.getSnapshotDataRecordNumber() );

   std::vector<uint16_t> snapshotData_FreezeFrameIDs { 0x01U, 0x02U, 0x03U };

   testObject.setSnapshotData_FreezeFrameIDs( snapshotData_FreezeFrameIDs );
   EXPECT_EQ( snapshotData_FreezeFrameIDs, testObject.getSnapshotDataFreezeFrameIDs() );

   testObject.setSnapshotData_CollectionStrategy( nullptr );
   EXPECT_EQ( nullptr, testObject.getSnapshotDataCollectionStrategy() );

   testObject.setSnapshotData_Configured( std::vector<std::shared_ptr<SnapshotDataConfiguration>>() );
   EXPECT_TRUE( testObject.getSnapshotDataConfigured().empty() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test EventRecordData_v1
///
/// Expected result:
///    Coverage of the unused methods.
TEST_F( UTDemEventRecordData, EventRecordData_v1_ctor )
{
   EventRecordData_v1 testObject1; // test default constructor
   DTC                dtc { 0x01U };
   ITC                itc { 0x02U };
   EventRecordData_v1 testObject( itc, dtc, DEFAULT_TRIP_COUNTER_ALGORITHM_VALUE, DEFAULT_TRIP_COUNTER_THRESHOLD_VALUE, std::string( DEFAULT_OPERATION_CYCLE_VALUE ), nullptr );
}

// ------------------------------------------------------------------------------------------------

} // namespace dem

} // namespace dia
