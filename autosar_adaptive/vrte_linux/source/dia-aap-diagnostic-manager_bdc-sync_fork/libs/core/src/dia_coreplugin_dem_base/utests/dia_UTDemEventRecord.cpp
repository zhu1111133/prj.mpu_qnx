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
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <dia_MockDemEventMemory.h>
#include <dia_MockDemEventMemoryConfiguration.h>
#include <dia_MockDemEventRecordConfiguration.h>
#include <dia_MockDemEventRecord.h>
#include <dia_MockDemSnapshotDataCollectionStrategy.h>
#include <dia_MockDemExtendedDataCollectionStrategy.h>
#include "matchers/dia_MatcherSnapshotDataTriggersEq.h"
#include "matchers/dia_MatcherExtendedDataTriggersEq.h"
#include <dia_DemSnapshotDataRecord.h>
#include <dia_DemFeatureToggle.h>
#include <dia_utilities.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers
#include <iostream>
#include <memory>


using namespace ::testing;

namespace dia {

namespace dem {

class UTDemEventRecord
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<MockDemEventRecord> m_spTestObj { nullptr };
   std::shared_ptr<MockDemEventRecord> m_spTestObj1 { nullptr };
   std::shared_ptr<MockDemEventRecord> m_spTestObj2 { nullptr };
   std::shared_ptr<MockDemEventRecord> m_spTestObj3 { nullptr };
   std::shared_ptr<MockDemEventRecord> m_spTestObjEventRecordSnapshotData01 { nullptr };             // CALCULATED
   std::shared_ptr<MockDemEventRecord> m_spTestObjEventRecordSnapshotData02 { nullptr };             // CALCULATED, maxRecordNum=1;
   std::shared_ptr<MockDemEventRecord> m_spTestObjEventRecordSnapshotData03 { nullptr };             // CALCULATED, maxRecordNum=2;
   std::shared_ptr<MockDemEventRecord> m_spTestObjEventRecordSnapshotDataConfigured01 { nullptr };   // CONFIGURED
   std::shared_ptr<MockDemEventRecord> m_spTestObjEventRecordSnapshotDataConfigured02 { nullptr };   // CONFIGURED, maxRecordNum=1;
   std::shared_ptr<MockDemEventRecord> m_spTestObjEventRecordSnapshotDataConfigured03 { nullptr };   // CONFIGURED, maxRecordNum=2;
   std::shared_ptr<MockDemEventRecord> m_spTestObjEventRecordSnapshotDataConfigured04 { nullptr };   // CONFIGURED
   std::shared_ptr<MockDemEventRecord> m_spTestObjEventRecordExtendedDataConfigured01 { nullptr };

   // holds Test Data for Memeroy Configuration
   MockMemoryData m_MemoryData;

   std::unique_ptr<MockDemEventMemoryConfiguration> m_upConfig { nullptr };
   std::unique_ptr<MockDemEventMemoryConfiguration> m_upConfigNull { nullptr };
   std::shared_ptr<MockDemEventMemory>              m_spMockDemEventMem { nullptr };
   std::shared_ptr<MockDemEventMemory>              m_spMockDemEventMemNullConfig { nullptr };
   std::shared_ptr<MockDemEventMemory>              m_spMockDemEventMemSnapshotDataConfigured { nullptr };

   std::shared_ptr<MockDemEventRecordConfiguration> m_spMockEventRecordConfig_0 { nullptr };
   std::shared_ptr<MockDemEventRecordConfiguration> m_spMockEventRecordConfig_1 { nullptr };
   std::shared_ptr<MockDemEventRecordConfiguration> m_spMockEventRecordConfig_3 { nullptr };

   std::shared_ptr<MockDemEventRecordConfiguration> m_spMockEventRecordConfig_CalculatedSnapshotData_01 { nullptr };
   std::shared_ptr<MockDemEventRecordConfiguration> m_spMockEventRecordConfig_CalculatedSnapshotData_02 { nullptr };
   std::shared_ptr<MockDemEventRecordConfiguration> m_spMockEventRecordConfig_CalculatedSnapshotData_03 { nullptr };

   std::shared_ptr<MockDemEventRecordConfiguration> m_spMockEventRecordConfig_ConfiguredSnapshotData_01 { nullptr };
   std::shared_ptr<MockDemEventRecordConfiguration> m_spMockEventRecordConfig_ConfiguredSnapshotData_02 { nullptr };
   std::shared_ptr<MockDemEventRecordConfiguration> m_spMockEventRecordConfig_ConfiguredSnapshotData_03 { nullptr };
   std::shared_ptr<MockDemEventRecordConfiguration> m_spMockEventRecordConfig_ConfiguredSnapshotData_04 { nullptr };

   std::shared_ptr<MockSnapshotDataCollectionStrategy> m_spMockSnapshotDataCollectionStrategy { nullptr };
   std::shared_ptr<MockDemEventRecordConfiguration>    m_spMockEventRecordConfig_ConfiguredExtendedData_01 { nullptr };
   std::shared_ptr<MockExtendedDataCollectionStrategy> m_spMockExtendedDataCollectionStrategy { nullptr };
};

void UTDemEventRecord::SetUp()
{
   //--- create event memory configurations -----------------------------------

   m_upConfig = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0] );

   //--- create event memory instances ----------------------------------------

   m_spMockDemEventMem = std::make_shared<MockDemEventMemory>( std::move( m_upConfig ) );

   //--- create event record configurations -----------------------------------

   m_spMockEventRecordConfig_0 = std::make_shared<MockDemEventRecordConfiguration>( m_MemoryData.m_MockEventRecordDefinitionTable[0] );
   m_spMockEventRecordConfig_1 = std::make_shared<MockDemEventRecordConfiguration>( m_MemoryData.m_MockEventRecordDefinitionTable[1] );
   m_spMockEventRecordConfig_3 = std::make_shared<MockDemEventRecordConfiguration>( m_MemoryData.m_MockEventRecordDefinitionTable[3] );

   // create event record configuration for creating maximum number of 2 snapshot data records with freeze frame DIDs 0x0001 and 0x0002
   m_spMockEventRecordConfig_CalculatedSnapshotData_01 = std::make_shared<MockDemEventRecordConfiguration>( m_MemoryData.m_MockEventRecordDefinitionTable[0] );
   m_spMockEventRecordConfig_CalculatedSnapshotData_01->setSnapshotDataFreezeFrameIDs( { 0x0001U, 0x0002U } );

   m_spMockEventRecordConfig_CalculatedSnapshotData_02 = std::make_shared<MockDemEventRecordConfiguration>( m_MemoryData.m_MockEventRecordDefinitionTable[0] );
   m_spMockEventRecordConfig_CalculatedSnapshotData_02->setSnapshotDataMaxNumberOfRecords( 1U );
   m_spMockEventRecordConfig_CalculatedSnapshotData_02->setSnapshotDataFreezeFrameIDs( { 0x0001U, 0x0002U } );

   m_spMockEventRecordConfig_CalculatedSnapshotData_03 = std::make_shared<MockDemEventRecordConfiguration>( m_MemoryData.m_MockEventRecordDefinitionTable[0] );
   m_spMockEventRecordConfig_CalculatedSnapshotData_03->setSnapshotDataMaxNumberOfRecords( 2U );
   m_spMockEventRecordConfig_CalculatedSnapshotData_03->setSnapshotDataFreezeFrameIDs( { 0x0001U, 0x0002U } );

   //
   // event record configurations for different scenarios within a CONFIGURED snapshot data record numeration type
   //

   // scenario 1: CONFIGURED snapshot data record numeration type, but no configuration for the records available
   m_spMockEventRecordConfig_ConfiguredSnapshotData_01 = std::make_shared<MockDemEventRecordConfiguration>( m_MemoryData.m_MockEventRecordDefinitionTable[1] );
   m_spMockEventRecordConfig_ConfiguredSnapshotData_01->setSnapshotDataMaxNumberOfRecords( 0U );
   m_spMockEventRecordConfig_ConfiguredSnapshotData_01->setSnapshotDataFreezeFrameIDs( { 0x0001U, 0x0002U } );
   m_spMockEventRecordConfig_ConfiguredSnapshotData_01->setSnapshotDataTypeOfRecordNumeration( eTypeOfSnapshotDataRecordNumeration::CONFIGURED );

   // scenario 2: CONFIGURED snapshot data record numeration type, configuration for the records available with different kind of triggers
   m_spMockEventRecordConfig_ConfiguredSnapshotData_02 = std::make_shared<MockDemEventRecordConfiguration>( m_MemoryData.m_MockEventRecordDefinitionTable[1] );
   m_spMockEventRecordConfig_ConfiguredSnapshotData_02->setSnapshotDataMaxNumberOfRecords( 0U );
   m_spMockEventRecordConfig_ConfiguredSnapshotData_02->setSnapshotDataTypeOfRecordNumeration( eTypeOfSnapshotDataRecordNumeration::CONFIGURED );
   m_spMockEventRecordConfig_ConfiguredSnapshotData_02->setSnapshotDataFreezeFrameIDs( { 0x0001U, 0x0002U } );
   m_spMockEventRecordConfig_ConfiguredSnapshotData_02->addSnapshotDataConfiguration( nullptr );
   m_spMockEventRecordConfig_ConfiguredSnapshotData_02->addSnapshotDataConfiguration( std::make_shared<SnapshotDataConfiguration>( 0x10U, eTriggerDataCapture::ON_FAILED, true ) );
   m_spMockEventRecordConfig_ConfiguredSnapshotData_02->addSnapshotDataConfiguration( std::make_shared<SnapshotDataConfiguration>( 0x20U, eTriggerDataCapture::ON_FAILED_THIS_OPERATION_CYCLE, true ) );
   m_spMockEventRecordConfig_ConfiguredSnapshotData_02->addSnapshotDataConfiguration( std::make_shared<SnapshotDataConfiguration>( 0x30U, eTriggerDataCapture::ON_CONFIRMED, true ) );
   m_spMockEventRecordConfig_ConfiguredSnapshotData_02->addSnapshotDataConfiguration( std::make_shared<SnapshotDataConfiguration>( 0x40U, eTriggerDataCapture::ON_PENDING, true ) );
   m_spMockEventRecordConfig_ConfiguredSnapshotData_02->addSnapshotDataConfiguration( std::make_shared<SnapshotDataConfiguration>( 0x10U, eTriggerDataCapture::ON_FAILED, true ) );
   std::vector<std::shared_ptr<SnapshotDataConfiguration>> snapshotData_Configured;

   m_spMockEventRecordConfig_ConfiguredSnapshotData_02->addSnapshotDataConfigurations( snapshotData_Configured );
   std::shared_ptr<SnapshotDataConfiguration> tmp_SnapshotDataConfigured_01 = std::make_shared<SnapshotDataConfiguration>( 0x10U, eTriggerDataCapture::ON_FAILED, true );

   snapshotData_Configured.push_back( tmp_SnapshotDataConfigured_01 );
   m_spMockEventRecordConfig_ConfiguredSnapshotData_02->addSnapshotDataConfigurations( snapshotData_Configured );
   std::shared_ptr<SnapshotDataConfiguration> tmp_SnapshotDataConfigured_02 = std::make_shared<SnapshotDataConfiguration>( 0x50U, eTriggerDataCapture::ON_FAILED, true );

   snapshotData_Configured.push_back( tmp_SnapshotDataConfigured_02 );
   m_spMockEventRecordConfig_ConfiguredSnapshotData_02->addSnapshotDataConfigurations( snapshotData_Configured );

   // scenario 3: CONFIGURED snapshot data record numeration type, configuration for the records available with same trigger for certain elements
   m_spMockEventRecordConfig_ConfiguredSnapshotData_03 = std::make_shared<MockDemEventRecordConfiguration>( m_MemoryData.m_MockEventRecordDefinitionTable[1] );
   m_spMockEventRecordConfig_ConfiguredSnapshotData_03->setSnapshotDataMaxNumberOfRecords( 0U );
   m_spMockEventRecordConfig_ConfiguredSnapshotData_03->setSnapshotDataFreezeFrameIDs( { 0x0001U, 0x0002U } );
   m_spMockEventRecordConfig_ConfiguredSnapshotData_03->addSnapshotDataConfiguration( std::make_shared<SnapshotDataConfiguration>( 0x10U, eTriggerDataCapture::ON_FAILED, false ) );
   m_spMockEventRecordConfig_ConfiguredSnapshotData_03->addSnapshotDataConfiguration( std::make_shared<SnapshotDataConfiguration>( 0x20U, eTriggerDataCapture::ON_FAILED, true ) );
   m_spMockEventRecordConfig_ConfiguredSnapshotData_03->addSnapshotDataConfiguration( std::make_shared<SnapshotDataConfiguration>( 0x30U, eTriggerDataCapture::ON_CONFIRMED, true ) );

   // scenario 4: CONFIGURED snapshot data record numeration type, but no configuration for the records available
   m_spMockEventRecordConfig_ConfiguredSnapshotData_04 = std::make_shared<MockDemEventRecordConfiguration>( m_MemoryData.m_MockEventRecordSnapshotEmptyDefinitionTable[0] );
   m_spMockEventRecordConfig_ConfiguredSnapshotData_04->setSnapshotDataMaxNumberOfRecords( 0U );
   m_spMockEventRecordConfig_ConfiguredSnapshotData_04->setSnapshotDataFreezeFrameIDs( { 0x0001U, 0x0002U } );
   m_spMockEventRecordConfig_ConfiguredSnapshotData_04->setSnapshotDataTypeOfRecordNumeration( eTypeOfSnapshotDataRecordNumeration::CONFIGURED );

   //Use NiceMock to suppress warnings about uninteresting mock calls
   m_spTestObj  = std::make_shared<NiceMock<MockDemEventRecord>>( m_spMockDemEventMem, 0x00U, 0x00U );
   m_spTestObj1 = std::make_shared<NiceMock<MockDemEventRecord>>( m_spMockDemEventMem, m_spMockEventRecordConfig_0 );
   m_spTestObj2 = std::make_shared<NiceMock<MockDemEventRecord>>( m_spMockDemEventMem, m_spMockEventRecordConfig_1 );
   m_spTestObj3 = std::make_shared<NiceMock<MockDemEventRecord>>( m_spMockDemEventMem, m_spMockEventRecordConfig_3 );

   m_spTestObjEventRecordSnapshotData01 = std::make_shared<NiceMock<MockDemEventRecord>>( m_spMockDemEventMem, m_spMockEventRecordConfig_CalculatedSnapshotData_01 );
   m_spTestObjEventRecordSnapshotData02 = std::make_shared<NiceMock<MockDemEventRecord>>( m_spMockDemEventMem, m_spMockEventRecordConfig_CalculatedSnapshotData_02 );
   m_spTestObjEventRecordSnapshotData03 = std::make_shared<NiceMock<MockDemEventRecord>>( m_spMockDemEventMem, m_spMockEventRecordConfig_CalculatedSnapshotData_03 );

   m_spTestObjEventRecordSnapshotDataConfigured01 = std::make_shared<NiceMock<MockDemEventRecord>>( m_spMockDemEventMem, m_spMockEventRecordConfig_ConfiguredSnapshotData_01 );
   m_spTestObjEventRecordSnapshotDataConfigured02 = std::make_shared<NiceMock<MockDemEventRecord>>( m_spMockDemEventMem, m_spMockEventRecordConfig_ConfiguredSnapshotData_02 );
   m_spTestObjEventRecordSnapshotDataConfigured03 = std::make_shared<NiceMock<MockDemEventRecord>>( m_spMockDemEventMem, m_spMockEventRecordConfig_ConfiguredSnapshotData_03 );
   m_spTestObjEventRecordSnapshotDataConfigured04 = std::make_shared<NiceMock<MockDemEventRecord>>( m_spMockDemEventMem, m_spMockEventRecordConfig_ConfiguredSnapshotData_04 );

   m_spMockSnapshotDataCollectionStrategy = std::make_shared<MockSnapshotDataCollectionStrategy>();

   m_spMockEventRecordConfig_ConfiguredExtendedData_01 = std::make_shared<MockDemEventRecordConfiguration>( m_MemoryData.m_MockEventRecordDefinitionTable[1] );

   m_spTestObjEventRecordExtendedDataConfigured01 = std::make_shared<NiceMock<MockDemEventRecord>>( m_spMockDemEventMem, m_spMockEventRecordConfig_ConfiguredExtendedData_01 );
   ASSERT_NE( nullptr, m_spTestObjEventRecordExtendedDataConfigured01 );
   m_spMockExtendedDataCollectionStrategy = std::make_shared<MockExtendedDataCollectionStrategy>();
   EXPECT_EQ( DIA_SUCCESS, m_spTestObjEventRecordExtendedDataConfigured01->setExtendedDataCollectionStrategy( m_spMockExtendedDataCollectionStrategy ) );

   EXPECT_EQ( DIA_SUCCESS, m_spTestObjEventRecordSnapshotData01->setSnapshotDataCollectionStrategy( m_spMockSnapshotDataCollectionStrategy ) );
   EXPECT_EQ( DIA_SUCCESS, m_spTestObjEventRecordSnapshotData02->setSnapshotDataCollectionStrategy( m_spMockSnapshotDataCollectionStrategy ) );
   EXPECT_EQ( DIA_SUCCESS, m_spTestObjEventRecordSnapshotData03->setSnapshotDataCollectionStrategy( m_spMockSnapshotDataCollectionStrategy ) );
   EXPECT_EQ( DIA_SUCCESS, m_spTestObjEventRecordSnapshotDataConfigured01->setSnapshotDataCollectionStrategy( m_spMockSnapshotDataCollectionStrategy ) );
   EXPECT_EQ( DIA_SUCCESS, m_spTestObjEventRecordSnapshotDataConfigured02->setSnapshotDataCollectionStrategy( m_spMockSnapshotDataCollectionStrategy ) );
   EXPECT_EQ( DIA_SUCCESS, m_spTestObjEventRecordSnapshotDataConfigured03->setSnapshotDataCollectionStrategy( m_spMockSnapshotDataCollectionStrategy ) );
   EXPECT_EQ( DIA_SUCCESS, m_spTestObjEventRecordSnapshotDataConfigured04->setSnapshotDataCollectionStrategy( m_spMockSnapshotDataCollectionStrategy ) );
}

// ----------------------------------------------------------------------------

void UTDemEventRecord::TearDown()
{
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_SetControlDTC_ON )
{
   uint8_t const controlType { 0x01U };

   m_spTestObj->EventRecord::setControlDTC( controlType );
   ASSERT_TRUE( m_spTestObj->isEnabledDTC() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_SetControlDTC_OFF )
{
   uint8_t const controlType { 0x02U };

   m_spTestObj->EventRecord::setControlDTC( controlType );
   ASSERT_FALSE( m_spTestObj->isEnabledDTC() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_Clear )
{
   UDSStatus tmpStatus { m_spTestObj->EventRecord::getStatus() };

   DIA_TR_INF( "Calling clear \n" );
   tmpStatus.clear();

   ASSERT_FALSE( tmpStatus.isFailed() );
   ASSERT_FALSE( tmpStatus.hasFailedThisOperatingCycle() );
   ASSERT_FALSE( tmpStatus.hasPendingDTC() );
   ASSERT_FALSE( tmpStatus.hasConfirmedDTC() );
   ASSERT_TRUE( tmpStatus.hasNotCompletedSinceLastClear() );
   ASSERT_FALSE( tmpStatus.hasFailedSinceLastClear() );
   ASSERT_TRUE( tmpStatus.hasNotCompletedThisOperatingCycle() );
   ASSERT_FALSE( tmpStatus.hasWarningIndicatorRequested() );

   DIA_TR_INF( "Calling clear after calling fail \n" );
   tmpStatus.fail();
   tmpStatus.clear();

   ASSERT_FALSE( tmpStatus.isFailed() );
   ASSERT_FALSE( tmpStatus.hasFailedThisOperatingCycle() );
   ASSERT_FALSE( tmpStatus.hasPendingDTC() );
   ASSERT_FALSE( tmpStatus.hasConfirmedDTC() );
   ASSERT_TRUE( tmpStatus.hasNotCompletedSinceLastClear() );
   ASSERT_FALSE( tmpStatus.hasFailedSinceLastClear() );
   ASSERT_TRUE( tmpStatus.hasNotCompletedThisOperatingCycle() );
   ASSERT_FALSE( tmpStatus.hasWarningIndicatorRequested() );

   DIA_TR_INF( "Calling clear after calling resettestfail \n" );
   tmpStatus.resettestfail();
   tmpStatus.clear();

   ASSERT_FALSE( tmpStatus.isFailed() );
   ASSERT_FALSE( tmpStatus.hasFailedThisOperatingCycle() );
   ASSERT_FALSE( tmpStatus.hasPendingDTC() );
   ASSERT_FALSE( tmpStatus.hasConfirmedDTC() );
   ASSERT_TRUE( tmpStatus.hasNotCompletedSinceLastClear() );
   ASSERT_FALSE( tmpStatus.hasFailedSinceLastClear() );
   ASSERT_TRUE( tmpStatus.hasNotCompletedThisOperatingCycle() );
   ASSERT_FALSE( tmpStatus.hasWarningIndicatorRequested() );

   DIA_TR_INF( "Calling clear after calling pass \n" );
   tmpStatus.pass();
   tmpStatus.clear();

   ASSERT_FALSE( tmpStatus.isFailed() );
   ASSERT_FALSE( tmpStatus.hasFailedThisOperatingCycle() );
   ASSERT_FALSE( tmpStatus.hasPendingDTC() );
   ASSERT_FALSE( tmpStatus.hasConfirmedDTC() );
   ASSERT_TRUE( tmpStatus.hasNotCompletedSinceLastClear() );
   ASSERT_FALSE( tmpStatus.hasFailedSinceLastClear() );
   ASSERT_TRUE( tmpStatus.hasNotCompletedThisOperatingCycle() );
   ASSERT_FALSE( tmpStatus.hasWarningIndicatorRequested() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_Pass )
{
   UDSStatus tmpStatus { m_spTestObj->EventRecord::getStatus() };

   DIA_TR_INF( "Calling pass \n" );
   tmpStatus.pass();

   ASSERT_FALSE( tmpStatus.isFailed() );
   ASSERT_FALSE( tmpStatus.hasNotCompletedSinceLastClear() );
   ASSERT_FALSE( tmpStatus.hasNotCompletedThisOperatingCycle() );

   DIA_TR_INF( "Calling pass after calling fail \n" );
   tmpStatus.fail();
   tmpStatus.pass();

   ASSERT_FALSE( tmpStatus.isFailed() );
   ASSERT_FALSE( tmpStatus.hasNotCompletedSinceLastClear() );
   ASSERT_FALSE( tmpStatus.hasNotCompletedThisOperatingCycle() );

   DIA_TR_INF( "Calling pass after calling resettestfail \n" );
   tmpStatus.resettestfail();
   tmpStatus.pass();

   ASSERT_FALSE( tmpStatus.isFailed() );
   ASSERT_FALSE( tmpStatus.hasNotCompletedSinceLastClear() );
   ASSERT_FALSE( tmpStatus.hasNotCompletedThisOperatingCycle() );

   DIA_TR_INF( "Calling pass after calling clear \n" );
   tmpStatus.clear();
   tmpStatus.pass();

   ASSERT_FALSE( tmpStatus.isFailed() );
   ASSERT_FALSE( tmpStatus.hasNotCompletedSinceLastClear() );
   ASSERT_FALSE( tmpStatus.hasNotCompletedThisOperatingCycle() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_Fail )
{
   UDSStatus tmpStatus { m_spTestObj->EventRecord::getStatus() };

   DIA_TR_INF( "Calling fail \n" );
   tmpStatus.fail();

   ASSERT_TRUE( tmpStatus.isFailed() );
   ASSERT_TRUE( tmpStatus.hasFailedThisOperatingCycle() );
   ASSERT_TRUE( tmpStatus.hasPendingDTC() );
   ASSERT_FALSE( tmpStatus.hasNotCompletedSinceLastClear() );
   ASSERT_TRUE( tmpStatus.hasFailedSinceLastClear() );
   ASSERT_FALSE( tmpStatus.hasNotCompletedThisOperatingCycle() );

   DIA_TR_INF( "Calling fail after calling pass \n" );
   tmpStatus.pass();
   tmpStatus.fail();

   ASSERT_TRUE( tmpStatus.isFailed() );
   ASSERT_TRUE( tmpStatus.hasFailedThisOperatingCycle() );
   ASSERT_TRUE( tmpStatus.hasPendingDTC() );
   ASSERT_FALSE( tmpStatus.hasNotCompletedSinceLastClear() );
   ASSERT_TRUE( tmpStatus.hasFailedSinceLastClear() );
   ASSERT_FALSE( tmpStatus.hasNotCompletedThisOperatingCycle() );

   DIA_TR_INF( "Calling fail after calling resettestfail \n" );
   tmpStatus.resettestfail();
   tmpStatus.fail();

   ASSERT_TRUE( tmpStatus.isFailed() );
   ASSERT_TRUE( tmpStatus.hasFailedThisOperatingCycle() );
   ASSERT_TRUE( tmpStatus.hasPendingDTC() );
   ASSERT_FALSE( tmpStatus.hasNotCompletedSinceLastClear() );
   ASSERT_TRUE( tmpStatus.hasFailedSinceLastClear() );
   ASSERT_FALSE( tmpStatus.hasNotCompletedThisOperatingCycle() );

   DIA_TR_INF( "Calling fail after calling clear \n" );
   tmpStatus.clear();
   tmpStatus.fail();

   ASSERT_TRUE( tmpStatus.isFailed() );
   ASSERT_TRUE( tmpStatus.hasFailedThisOperatingCycle() );
   ASSERT_TRUE( tmpStatus.hasPendingDTC() );
   ASSERT_FALSE( tmpStatus.hasNotCompletedSinceLastClear() );
   ASSERT_TRUE( tmpStatus.hasFailedSinceLastClear() );
   ASSERT_FALSE( tmpStatus.hasNotCompletedThisOperatingCycle() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_Fail_FailCounterThreshold_2_DIAGLOG_TRIP_COUNTER_ON_EACH_FAILED )
{
   uint8_t tripCounterValue { m_spTestObj1->EventRecord::getTripCounter() };

   m_spTestObj1->EventRecord::fail();

   // the fail counter should be incremented by 1 if the counter is below threshold value
   ASSERT_EQ( tripCounterValue + 1U, m_spTestObj1->EventRecord::getTripCounter() );

   DIA_TR_INF( "Calling fail 2 \n" ); // threshold is reached - Threshold value is set in the m_MemoryData.m_MockEventRecordDefinitionTable
   m_spTestObj1->EventRecord::fail();

   UDSStatus tmpStatus { m_spTestObj1->EventRecord::getStatus() };

   DIA_TR_INF( "fail counter: %u \n", m_spTestObj1->EventRecord::getTripCounter() );
   ASSERT_EQ( 0U, m_spTestObj1->EventRecord::getTripCounter() );  // the fail counter is reset
   // Once threshold is reached, check if confirmed status bit is updated to 1
   ASSERT_TRUE( tmpStatus.hasConfirmedDTC() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_Fail_FailCounterThreshold_2_DIAGLOG_TRIP_COUNTER_ON_EACH_FAILED_ONCE_A_OPERATION_CYCLE )
{
   uint8_t tripCounterValue { m_spTestObj2->EventRecord::getTripCounter() };

   ASSERT_EQ( tripCounterValue, m_spTestObj2->EventRecord::getTripCounter() );

   // determine the hash code of "IGNITION" which is the default aging cycle in UTs -> 4012541542
   UID agingCycle = ukernel::getHashCodeFromString( "IGNITION" );

   // before calling the fail, end the current OpCycle and  set a new operating cycle to simulate new opcycle
   m_spTestObj2->EventRecord::operationCycleEnd( agingCycle );
   m_spTestObj2->EventRecord::operationCycleStart();

   DIA_TR_INF( "Calling fail 1st time \n" );
   m_spTestObj2->EventRecord::fail();
   ASSERT_EQ( tripCounterValue, m_spTestObj2->EventRecord::getTripCounter() );

   // before calling the fail, end the current OpCycle and  set a new operating cycle to simulate new opcycle
   m_spTestObj2->EventRecord::operationCycleEnd( agingCycle );

   // the fail counter should be incremented by 1 if the counter is below threshold value
   ASSERT_EQ( tripCounterValue + 1U, m_spTestObj2->EventRecord::getTripCounter() );

   m_spTestObj2->EventRecord::operationCycleStart();

   DIA_TR_INF( "Calling fail 2nd  time \n" );
   m_spTestObj2->EventRecord::fail();
   ASSERT_EQ( tripCounterValue + 1U, m_spTestObj2->EventRecord::getTripCounter() );

   m_spTestObj2->EventRecord::operationCycleEnd( agingCycle );
   ASSERT_EQ( tripCounterValue + 2U, m_spTestObj2->EventRecord::getTripCounter() );

   // threshold is reached - Threshold value is set in the m_MemoryData.m_MockEventRecordDefinitionTable
   // --> TripCounter reset == 0
   DIA_TR_INF( "Calling fail 3rd  time \n" );
   m_spTestObj2->EventRecord::fail();
   ASSERT_EQ( tripCounterValue, m_spTestObj2->EventRecord::getTripCounter() );

   // Trip Counter should not be increased at the end of OpCycle even if test failed this opCycle,
   // because confirm bit is set
   m_spTestObj2->EventRecord::operationCycleEnd( agingCycle );

   DIA_TR_INF( "fail counter: %u \n", m_spTestObj2->EventRecord::getTripCounter() );
   ASSERT_EQ( 0U, m_spTestObj2->EventRecord::getTripCounter() );

   UDSStatus tmpStatus { m_spTestObj2->EventRecord::getStatus() };

   // Once threshold is reached, check if confirmed status bit is updated to 1
   ASSERT_TRUE( m_spTestObj2->EventRecord::isConfirmed() );
   ASSERT_TRUE( tmpStatus.hasConfirmedDTC() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_Fail_Pass_Pass_Pass_AgingCounterAgingDisplacementMode )
{
   // determine the hash code of "IGNITION" which is the default aging cycle in UTs -> 4012541542
   UID agingCycle { ukernel::getHashCodeFromString( "IGNITION" ) };

   // before calling the fail, end the current OpCycle and  set a new operating cycle to simulate new opcycle
   m_spTestObj2->EventRecord::operationCycleEnd( agingCycle );
   m_spTestObj2->EventRecord::operationCycleStart();

   EXPECT_EQ( eDiagnosticStatusBitHandlingTestFailedSinceLastClear::AGING_AND_DISPLACEMENT, m_spTestObj2->EventRecord::getStatusBitHandlingTestFailedSinceLastClear() );

   DIA_TR_INF( "Calling fail 1st time \n" );
   m_spTestObj2->EventRecord::fail();

   // before calling the fail, end the current OpCycle and set a new operating cycle to simulate new opcycle
   m_spTestObj2->EventRecord::operationCycleEnd( agingCycle );

   uint8_t agingCounterValue { m_spTestObj2->EventRecord::getAgingCounter() };

   EXPECT_EQ( m_spTestObj2->EventRecord::getAgingCounterThreshold(), m_spTestObj2->EventRecord::getAgingCounter() );

   ASSERT_EQ( agingCounterValue, m_spTestObj2->EventRecord::getAgingCounter() );

   // mark event record as confirmed. Otherwise the aging handling will not work
   m_spTestObj2->EventRecord::confirm();

   m_spTestObj2->EventRecord::operationCycleStart();

   DIA_TR_INF( "Calling pass 1st time \n" );
   m_spTestObj2->EventRecord::pass();
   ASSERT_EQ( agingCounterValue, m_spTestObj2->EventRecord::getAgingCounter() );

   m_spTestObj2->EventRecord::operationCycleEnd( agingCycle );
   ASSERT_EQ( agingCounterValue - 1U, m_spTestObj2->EventRecord::getAgingCounter() );

   m_spTestObj2->EventRecord::operationCycleStart();

   DIA_TR_INF( "Calling pass 2nd time \n" );
   m_spTestObj2->EventRecord::pass();
   ASSERT_EQ( agingCounterValue - 1U, m_spTestObj2->EventRecord::getAgingCounter() );

   m_spTestObj2->EventRecord::operationCycleEnd( agingCycle );
   ASSERT_EQ( agingCounterValue - 2U, m_spTestObj2->EventRecord::getAgingCounter() );

   EXPECT_TRUE( m_spTestObj2->EventRecord::getStatus().hasFailedSinceLastClear() );

   m_spTestObj2->EventRecord::operationCycleStart();

   DIA_TR_INF( "Calling pass 3rd time \n" );
   m_spTestObj2->EventRecord::pass();
   ASSERT_EQ( agingCounterValue - 2U, m_spTestObj2->EventRecord::getAgingCounter() );

   m_spTestObj2->EventRecord::operationCycleEnd( agingCycle );
   // threshold is reached - Threshold value is set in the m_MemoryData.m_MockEventRecordDefinitionTable
   // agingCounter is reset to Threshold value immediately

   EXPECT_FALSE( m_spTestObj2->EventRecord::getStatus().hasFailedSinceLastClear() );

   ASSERT_EQ( agingCounterValue, m_spTestObj2->EventRecord::getAgingCounter() );
   // threshold is reached - Threshold value is set in the m_MemoryData.m_MockEventRecordDefinitionTable
   ASSERT_EQ( m_spTestObj2->EventRecord::getAgingCounterThreshold(), m_spTestObj2->EventRecord::getAgingCounter() );

   m_spTestObj2->EventRecord::operationCycleStart();

   DIA_TR_INF( "Calling pass 4th time \n" );
   m_spTestObj2->EventRecord::pass();
   ASSERT_EQ( agingCounterValue, m_spTestObj2->EventRecord::getAgingCounter() );

   m_spTestObj2->EventRecord::operationCycleEnd( agingCycle );

   // TestFailedSinceLastClear will be reset in case of AGING_AND_DISPLACEMENT,
   // the agingCounter will not be changed anymore after the DTC had been cleared
   ASSERT_EQ( agingCounterValue, m_spTestObj2->EventRecord::getAgingCounter() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_Fail_Pass_Pass_Pass_Pass_AgingCounterNormalMode )
{
   // determine the hash code of "IGNITION" which is the default aging cycle in UTs -> 4012541542
   UID agingCycle { ukernel::getHashCodeFromString( "IGNITION" ) };

   // before calling the fail, end the current OpCycle and  set a new operating cycle to simulate new opcycle
   m_spTestObj1->EventRecord::operationCycleEnd( agingCycle );
   m_spTestObj1->EventRecord::operationCycleStart();
   EXPECT_EQ( eDiagnosticStatusBitHandlingTestFailedSinceLastClear::NORMAL, m_spTestObj1->EventRecord::getStatusBitHandlingTestFailedSinceLastClear() );

   DIA_TR_INF( "Calling fail 1st time \n" );
   m_spTestObj1->EventRecord::fail();

   // before calling the fail, end the current OpCycle and set a new operating cycle to simulate new opcycle
   m_spTestObj1->EventRecord::operationCycleEnd( agingCycle );

   uint8_t agingCounterValue { m_spTestObj1->EventRecord::getAgingCounter() };

   EXPECT_EQ( m_spTestObj1->EventRecord::getAgingCounterThreshold(), m_spTestObj1->EventRecord::getAgingCounter() );

   ASSERT_EQ( agingCounterValue, m_spTestObj1->EventRecord::getAgingCounter() );

   // optional: mark event record as confirmed. Dependent on settings, the aging handling might not work in non-confirmed case
   // m_spTestObj1->EventRecord::confirm();

   m_spTestObj1->EventRecord::operationCycleStart();

   DIA_TR_INF( "Calling pass 1st time \n" );
   m_spTestObj1->EventRecord::pass();
   ASSERT_EQ( agingCounterValue, m_spTestObj1->EventRecord::getAgingCounter() );

   m_spTestObj1->EventRecord::operationCycleEnd( agingCycle );
   ASSERT_EQ( agingCounterValue - 1U, m_spTestObj1->EventRecord::getAgingCounter() );

   m_spTestObj1->EventRecord::operationCycleStart();

   DIA_TR_INF( "Calling pass 2nd time \n" );
   m_spTestObj1->EventRecord::pass();
   ASSERT_EQ( agingCounterValue - 1U, m_spTestObj1->EventRecord::getAgingCounter() );

   m_spTestObj1->EventRecord::operationCycleEnd( agingCycle );
   ASSERT_EQ( agingCounterValue - 2U, m_spTestObj1->EventRecord::getAgingCounter() );

   EXPECT_TRUE( m_spTestObj1->EventRecord::getStatus().hasFailedSinceLastClear() );

   m_spTestObj1->EventRecord::operationCycleStart();

   DIA_TR_INF( "Calling pass 3rd time \n" );
   m_spTestObj1->EventRecord::pass();
   ASSERT_EQ( agingCounterValue - 2U, m_spTestObj1->EventRecord::getAgingCounter() );

   m_spTestObj1->EventRecord::operationCycleEnd( agingCycle );
   // threshold is reached - Threshold value is set in the m_MemoryData.m_MockEventRecordDefinitionTable
   // agingCounter is reset to Threshold value immediately

   EXPECT_TRUE( m_spTestObj1->EventRecord::getStatus().hasFailedSinceLastClear() );

   ASSERT_EQ( agingCounterValue, m_spTestObj1->EventRecord::getAgingCounter() );
   // threshold is reached - Threshold value is set in the m_MemoryData.m_MockEventRecordDefinitionTable
   ASSERT_EQ( m_spTestObj1->EventRecord::getAgingCounterThreshold(), m_spTestObj1->EventRecord::getAgingCounter() );

   m_spTestObj1->EventRecord::operationCycleStart();

   DIA_TR_INF( "Calling pass 4th time \n" );
   m_spTestObj1->EventRecord::pass();
   ASSERT_EQ( agingCounterValue, m_spTestObj1->EventRecord::getAgingCounter() );

   m_spTestObj1->EventRecord::operationCycleEnd( agingCycle );

   ASSERT_EQ( agingCounterValue - 1U, m_spTestObj1->EventRecord::getAgingCounter() );
}

// ----------------------------------------------------------------------------

// for coverage, because in the prototype phase some tests do not run completely
TEST_F( UTDemEventRecord, test_clearAgingValues_AgingAndDisplacement )
{
   m_spTestObj2->clearAgingValues();
}

// ----------------------------------------------------------------------------

// for coverage, because in the prototype phase some tests do not run completely
TEST_F( UTDemEventRecord, test_clearAgingValues_Normal )
{
   m_spTestObj1->clearAgingValues();
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_Prefail_FailCounterThreshold_2_DIAGLOG_TRIP_COUNTER_ON_EACH_FAILED_ONCE_A_OPERATION_CYCLE )
{
   DIA_TR_INF( "TripCounter Threshold == %u ", m_spTestObj3->EventRecord::getTripCounterThreshold() );
   uint8_t tripCounterValue { m_spTestObj3->EventRecord::getTripCounter() };

   // before calling the fail, end the current OpCycle and  set a new operating cycle to simulate new opcycle
   m_spTestObj3->EventRecord::operationCycleEnd( 0U );
   m_spTestObj3->EventRecord::operationCycleStart();

   // we need 2 times prefail for a qualified fail --> increase trip counter in a single operation cycle

   DIA_TR_INF( "Calling prefail 1st time \n" );
   m_spTestObj3->EventRecord::prefail();
   // the fail counter shouldn't be incremented by 1 because we dont have a qualified fail
   EXPECT_EQ( tripCounterValue, m_spTestObj3->EventRecord::getTripCounter() );
   ASSERT_FALSE( m_spTestObj3->EventRecord::getStatus().hasConfirmedDTC() );

   m_spTestObj3->EventRecord::prefail();

   // before calling the fail, end the current OpCycle and start a new operating cycle to simulate new opcycle
   m_spTestObj3->EventRecord::operationCycleEnd( 0U );

   // the fail counter should be incremented by 1 because we now have a qualified fail
   EXPECT_EQ( tripCounterValue + 1U, m_spTestObj3->EventRecord::getTripCounter() );
   ASSERT_FALSE( m_spTestObj3->EventRecord::getStatus().hasConfirmedDTC() );

   m_spTestObj3->EventRecord::operationCycleStart();

   // we need 2 times prefail for a qualified fail --> increase trip counter in a single operation cycle
   DIA_TR_INF( "Calling prefail 2nd time \n" );
   m_spTestObj3->EventRecord::prefail();
   m_spTestObj3->EventRecord::prefail();

   // the fail counter shouldn't be incremented by 1 because we dont have a qualified fail
   EXPECT_EQ( tripCounterValue + 1U, m_spTestObj3->EventRecord::getTripCounter() );
   ASSERT_FALSE( m_spTestObj3->EventRecord::getStatus().hasConfirmedDTC() );

   // before calling the fail, end the current OpCycle and  set a new operating cycle to simulate new opcycle
   m_spTestObj3->EventRecord::operationCycleEnd( 0U );

   EXPECT_EQ( tripCounterValue + 2U, m_spTestObj3->EventRecord::getTripCounter() );

   m_spTestObj3->EventRecord::operationCycleStart();
   DIA_TR_INF( "Calling prefail 3rd time \n" );
   m_spTestObj3->EventRecord::prefail();
   m_spTestObj3->EventRecord::prefail();
   m_spTestObj3->EventRecord::operationCycleEnd( 0U );

   ASSERT_TRUE( m_spTestObj3->EventRecord::getStatus().hasConfirmedDTC() );
   // the trip counter will be reset to 0 since we reach the threshold
   EXPECT_EQ( 0U, m_spTestObj3->EventRecord::getTripCounter() );

   DIA_TR_INF( "Calling prefail 4th time \n" );
   m_spTestObj3->EventRecord::prefail();
   m_spTestObj3->EventRecord::prefail();

   // before calling the fail, end the current OpCycle and  set a new operating cycle to simulate new opcycle
   m_spTestObj3->EventRecord::operationCycleEnd( 0U );

   UDSStatus tmpStatus { m_spTestObj3->EventRecord::getStatus() };

   DIA_TR_INF( "fail counter: %u \n", m_spTestObj3->EventRecord::getTripCounter() );

   // Once threshold is reached, check if confirmed status bit is updated to 1
   ASSERT_TRUE( tmpStatus.hasConfirmedDTC() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_Confirm )
{
   m_spTestObj->EventRecord::pass();
   DIA_TR_INF( "Calling confirm \n" );
   m_spTestObj->EventRecord::confirm();

   ASSERT_TRUE( m_spTestObj->EventRecord::getStatus().hasConfirmedDTC() );
   ASSERT_TRUE( m_spTestObj->EventRecord::isConfirmed() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_Resettestfail )
{
   DIA_TR_INF( "Calling fail \n" );
   m_spTestObj->EventRecord::resettestfail();

   ASSERT_FALSE( m_spTestObj->EventRecord::getStatus().isFailed() );

   DIA_TR_INF( "Calling resettestfail after calling pass \n" );
   m_spTestObj->EventRecord::pass();
   m_spTestObj->EventRecord::resettestfail();

   ASSERT_FALSE( m_spTestObj->EventRecord::getStatus().isFailed() );

   DIA_TR_INF( "Calling resettestfail after calling fail \n" );
   m_spTestObj->EventRecord::fail();
   ASSERT_TRUE( m_spTestObj->EventRecord::getStatus().isFailed() );
   m_spTestObj->EventRecord::resettestfail();

   ASSERT_FALSE( m_spTestObj->EventRecord::getStatus().isFailed() );

   DIA_TR_INF( "Calling resettestfail after calling clear \n" );
   m_spTestObj->EventRecord::clear();
   m_spTestObj->EventRecord::resettestfail();

   ASSERT_FALSE( m_spTestObj->EventRecord::getStatus().isFailed() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_IsActive )
{
   DIA_TR_INF( "Calling pass \n" );
   m_spTestObj->EventRecord::pass();
   ASSERT_FALSE( m_spTestObj->EventRecord::getStatus().isFailed() );

   m_spTestObj->EventRecord::fail();
   ASSERT_TRUE( m_spTestObj->EventRecord::isActive() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_Resettestfail_viaStatus )
{
   UDSStatus tmpStatus { m_spTestObj->EventRecord::getStatus() };

   DIA_TR_INF( "Calling fail \n" );
   tmpStatus.resettestfail();

   ASSERT_FALSE( tmpStatus.isFailed() );

   DIA_TR_INF( "Calling resettestfail after calling pass \n" );
   tmpStatus.pass();
   tmpStatus.resettestfail();

   ASSERT_FALSE( tmpStatus.isFailed() );

   DIA_TR_INF( "Calling resettestfail after calling fail \n" );
   tmpStatus.fail();
   tmpStatus.resettestfail();

   ASSERT_FALSE( tmpStatus.isFailed() );

   DIA_TR_INF( "Calling resettestfail after calling clear \n" );
   tmpStatus.clear();
   tmpStatus.resettestfail();

   ASSERT_FALSE( tmpStatus.isFailed() );
}

// ----------------------------------------------------------------------------

//!  test IDemEventStatusListener for EventStatusChanged when fail is called
//!  check if record is set as dirty when the DTC status is changed
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_Fail_DTCStatusChange )
{
   uint8_t const oldStatus { m_spTestObj1->EventRecord::getStatus().getStatus() };

   DIA_TR_INF( "Calling fail  \n" );

   m_spTestObj1->EventRecord::fail();

   uint8_t newStatus { m_spTestObj1->EventRecord::getStatus().getStatus() };

   DIA_TR_INF( "DTC old status: 0x%x new status: 0x%x \n", oldStatus, newStatus );

   if( oldStatus != newStatus )
   {
      EXPECT_CALL( *m_spTestObj1, setToDirty() ).Times( AtLeast( 1 ) );
      m_spTestObj1->EventRecord::processDTCStatusChange( oldStatus );
   }
   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObj1.get() );
}

// ----------------------------------------------------------------------------

//!  test IDemEventStatusListener for EventStatusChanged when pass is called
//!  check if record is set as dirty when the DTC status is changed
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_Pass_DTCStatusChange )
{
   uint8_t const oldStatus { m_spTestObj1->EventRecord::getStatus().getStatus() };

   DIA_TR_INF( "Calling pass \n" );

   m_spTestObj1->EventRecord::pass();

   uint8_t const newStatus { m_spTestObj1->EventRecord::getStatus().getStatus() };

   DIA_TR_INF( "DTC old status: 0x%x new status: 0x%x \n", oldStatus, newStatus );

   if( oldStatus != newStatus )
   {
      EXPECT_CALL( *m_spTestObj1, setToDirty() ).Times( AtLeast( 1 ) );
      m_spTestObj1->EventRecord::processDTCStatusChange( oldStatus );
   }
   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObj1.get() );
}

// ----------------------------------------------------------------------------

//!  test IDemEventStatusListener for EventStatusChanged when clear is called
//!  check if record is set as dirty when the DTC status is changed
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_Clear_DTCStatusChange )
{
   //First call pass and then clear to see change in DTC status
   DIA_TR_INF( "Calling pass \n" );
   m_spTestObj1->EventRecord::pass();

   uint8_t const oldStatus { m_spTestObj1->EventRecord::getStatus().getStatus() };

   DIA_TR_INF( "Calling clear \n" );
   m_spTestObj1->EventRecord::clear();

   uint8_t const newStatus { m_spTestObj1->EventRecord::getStatus().getStatus() };

   DIA_TR_INF( "DTC old status: 0x%x new status: 0x%x \n", oldStatus, newStatus );

   if( oldStatus != newStatus )
   {
      EXPECT_CALL( *m_spTestObj1, setToDirty() ).Times( AtLeast( 1 ) );
      m_spTestObj1->EventRecord::processDTCStatusChange( oldStatus );
   }
   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObj1.get() );
}

// ----------------------------------------------------------------------------

//!  test IDemEventStatusListener for EventStatusChanged when operationCycleStart is called
//!  check if record is set as dirty when the DTC status is changed
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_operationCycleStart_DTCStatusChange )
{
   uint8_t const oldStatus { m_spTestObj1->EventRecord::getStatus().getStatus() };

   DIA_TR_INF( "Calling operationCycleStart \n" );

   m_spTestObj1->EventRecord::operationCycleStart();

   uint8_t const newStatus { m_spTestObj1->EventRecord::getStatus().getStatus() };

   DIA_TR_INF( "DTC old status: 0x%x new status: 0x%x \n", oldStatus, newStatus );

   if( oldStatus != newStatus )
   {
      EXPECT_CALL( *m_spTestObj1, setToDirty() ).Times( AtLeast( 1 ) );
      m_spTestObj1->EventRecord::processDTCStatusChange( oldStatus );
   }
   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObj1.get() );
}

// ----------------------------------------------------------------------------

//!  test IDemEventStatusListener for EventStatusChanged when operationCycleEnd 0U is called
//!  check if record is set as dirty when the DTC status is changed
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_operationCycleEnd_DTCStatusChange )
{
   uint8_t const oldStatus { m_spTestObj1->EventRecord::getStatus().getStatus() };

   DIA_TR_INF( "Calling operationCycleEnd 0U\n" );

   m_spTestObj1->EventRecord::operationCycleEnd( 0U );

   uint8_t const newStatus { m_spTestObj1->EventRecord::getStatus().getStatus() };

   DIA_TR_INF( "DTC old status: 0x%x new status: 0x%x \n", oldStatus, newStatus );

   if( oldStatus != newStatus )
   {
      EXPECT_CALL( *m_spTestObj1, setToDirty() ).Times( AtLeast( 1 ) );
      m_spTestObj1->EventRecord::processDTCStatusChange( oldStatus );
   }
   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObj1.get() );
}

// ----------------------------------------------------------------------------

//!  test that in case of a status update initiated by a call to fail() the triggers for collecting the snapshot
//!  data elements are given properly
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_DTCStatusChange_Fail_with_SnapshotData_CALCULATED_TriggerFailed_Capture_Yes )
{
   UDSStatus testStatusEmpty, testStatusFailed;

   testStatusFailed.fail();

   m_spTestObjEventRecordSnapshotData01->mock_setStatusByte( testStatusFailed );

   DIA_TR_INF( "DTC old status: 0x%x new status: 0x%x \n", testStatusEmpty.getStatus(), testStatusFailed.getStatus() );

   EXPECT_CALL( *m_spTestObjEventRecordSnapshotData01, setToDirty() ).Times( AtLeast( 1 ) );
   EXPECT_CALL( *m_spTestObjEventRecordSnapshotData01, collectSnapshotData( eTriggerDataCapture::ON_FAILED ) ).Times( 1 );
   EXPECT_CALL( *m_spTestObjEventRecordSnapshotData01, collectSnapshotData( eTriggerDataCapture::ON_PENDING ) ).Times( 1 );
   EXPECT_CALL( *m_spTestObjEventRecordSnapshotData01, collectSnapshotData( eTriggerDataCapture::ON_FAILED_THIS_OPERATION_CYCLE ) ).Times( 1 );
   EXPECT_CALL( *m_spTestObjEventRecordSnapshotData01, collectSnapshotData( eTriggerDataCapture::ON_CONFIRMED ) ).Times( 0 );

   m_spTestObjEventRecordSnapshotData01->EventRecord::processDTCStatusChange( testStatusEmpty.getStatus() );

   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObjEventRecordSnapshotData01.get() );
}

// ----------------------------------------------------------------------------

//!  test that in case of a status update initiated by a call to confirm() the triggers for collecting the snapshot
//!  data elements are given properly
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_DTCStatusChange_Confirm_with_SnapshotData_CALCULATED_TriggerFailed_Capture_Yes )
{
   UDSStatus testStatusFailed, testStatusConfirmed;

   testStatusFailed.fail();
   testStatusConfirmed.fail();
   testStatusConfirmed.confirm();

   m_spTestObjEventRecordSnapshotData01->mock_setStatusByte( testStatusConfirmed );

   DIA_TR_INF( "DTC old status: 0x%x new status: 0x%x \n", testStatusFailed.getStatus(), testStatusConfirmed.getStatus() );

   EXPECT_CALL( *m_spTestObjEventRecordSnapshotData01, setToDirty() ).Times( AtLeast( 1 ) );
   EXPECT_CALL( *m_spTestObjEventRecordSnapshotData01, collectSnapshotData( eTriggerDataCapture::ON_FAILED ) ).Times( 0 );
   EXPECT_CALL( *m_spTestObjEventRecordSnapshotData01, collectSnapshotData( eTriggerDataCapture::ON_PENDING ) ).Times( 0 );
   EXPECT_CALL( *m_spTestObjEventRecordSnapshotData01, collectSnapshotData( eTriggerDataCapture::ON_FAILED_THIS_OPERATION_CYCLE ) ).Times( 0 );
   EXPECT_CALL( *m_spTestObjEventRecordSnapshotData01, collectSnapshotData( eTriggerDataCapture::ON_CONFIRMED ) ).Times( 1 );

   m_spTestObjEventRecordSnapshotData01->EventRecord::processDTCStatusChange( testStatusFailed.getStatus() );

   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObjEventRecordSnapshotData01.get() );
}

// ----------------------------------------------------------------------------

//!  test that in case of a status update initiated by a call to confirm() the triggers for collecting the snapshot
//!  data elements are given properly
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_CollectSnapshotData_CALCULATED_WrongTrigger_ON_CONFIRMED )
{
   std::list<eTriggerDataCapture> triggerList;

   triggerList.push_back( eTriggerDataCapture::ON_CONFIRMED );

   auto pRecords1 { m_spTestObjEventRecordSnapshotData02->mock_makeSnapshotDataRecordsCalculated( triggerList ) };

   ASSERT_EQ( static_cast<size_t>( 0U ), pRecords1.size() );

   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObjEventRecordSnapshotData02.get() );
}

// ----------------------------------------------------------------------------

//!  test that in case of a status update initiated by a call to confirm() the triggers for collecting the snapshot
//!  data elements are given properly
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_CollectSnapshotData_CALCULATED_WrongTrigger_CUSTOM )
{
   std::list<eTriggerDataCapture> triggerList;

   triggerList.push_back( eTriggerDataCapture::CUSTOM );

   auto pRecords1 { m_spTestObjEventRecordSnapshotData02->mock_makeSnapshotDataRecordsCalculated( triggerList ) };

   ASSERT_EQ( static_cast<size_t>( 0U ), pRecords1.size() );

   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObjEventRecordSnapshotData02.get() );
}

// ----------------------------------------------------------------------------

//!  test that in case of a status update initiated by a call to confirm() the triggers for collecting the snapshot
//!  data elements are given properly
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_CollectSnapshotData_CALCULATED_WrongTrigger_ON_FAILED_THIS_OPERATION_CYCLE )
{
   std::list<eTriggerDataCapture> triggerList;

   triggerList.push_back( eTriggerDataCapture::ON_FAILED_THIS_OPERATION_CYCLE );

   auto pRecords1 { m_spTestObjEventRecordSnapshotData02->mock_makeSnapshotDataRecordsCalculated( triggerList ) };

   ASSERT_EQ( static_cast<size_t>( 0U ), pRecords1.size() );

   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObjEventRecordSnapshotData02.get() );
}

// ----------------------------------------------------------------------------

//!  test that in case of a status update initiated by a call to confirm() the triggers for collecting the snapshot
//!  data elements are given properly
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_CollectSnapshotData_CALCULATED_WrongTrigger_ON_FDC_THRESHOLD )
{
   std::list<eTriggerDataCapture> triggerList;

   triggerList.push_back( eTriggerDataCapture::ON_FDC_THRESHOLD );

   auto pRecords1 { m_spTestObjEventRecordSnapshotData02->mock_makeSnapshotDataRecordsCalculated( triggerList ) };

   ASSERT_EQ( static_cast<size_t>( 0U ), pRecords1.size() );

   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObjEventRecordSnapshotData02.get() );
}

// ----------------------------------------------------------------------------

//!  test that in case of a status update initiated by a call to confirm() the triggers for collecting the snapshot
//!  data elements are given properly
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_CollectSnapshotData_CALCULATED_WrongTrigger_ON_PENDING )
{
   std::list<eTriggerDataCapture> triggerList;

   triggerList.push_back( eTriggerDataCapture::ON_PENDING );

   auto pRecords1 { m_spTestObjEventRecordSnapshotData02->mock_makeSnapshotDataRecordsCalculated( triggerList ) };

   ASSERT_EQ( static_cast<size_t>( 0U ), pRecords1.size() );

   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObjEventRecordSnapshotData02.get() );
}

// ----------------------------------------------------------------------------

//!  test that in case of a status update initiated by a call to confirm() the triggers for collecting the snapshot
//!  data elements are given properly
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_CollectSnapshotData_CALCULATED_TriggerFailed_SingleRecord_1st_Time )
{
   std::list<eTriggerDataCapture> triggerList;

   triggerList.push_back( eTriggerDataCapture::ON_FAILED );

   auto pRecords1 { m_spTestObjEventRecordSnapshotData02->mock_makeSnapshotDataRecordsCalculated( triggerList ) };

   ASSERT_EQ( static_cast<size_t>( 1U ), pRecords1.size() );

   auto pRecord1 { pRecords1.front() };

   ASSERT_EQ( 1U, pRecord1->getSnapshotRecordNumber() );

   ASSERT_EQ( static_cast<size_t>( 2U ), pRecord1->m_SnapshotDataRepo.size() );
   ASSERT_EQ( 0x0001U, pRecord1->m_SnapshotDataRepo[0]->m_DID );
   ASSERT_EQ( static_cast<size_t>( 0U ), pRecord1->m_SnapshotDataRepo[0]->m_Data.size() );
   ASSERT_EQ( 0x0002U, pRecord1->m_SnapshotDataRepo[1]->m_DID );
   ASSERT_EQ( static_cast<size_t>( 0U ), pRecord1->m_SnapshotDataRepo[1]->m_Data.size() );

   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObjEventRecordSnapshotData02.get() );
}

// ----------------------------------------------------------------------------

//!  test that in case of a status update initiated by a call to confirm() the triggers for collecting the snapshot
//!  data elements are given properly
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_CollectSnapshotData_CALCULATED_TriggerFailed_SingleRecord_2nd_Time )
{
   std::list<eTriggerDataCapture> triggerList;

   triggerList.push_back( eTriggerDataCapture::ON_FAILED );

   // 1st call: for UT please check test_CollectSnapshotData_TriggerFailed_SingleRecord_1st_Time
   auto pRecords1 { m_spTestObjEventRecordSnapshotData02->mock_makeSnapshotDataRecordsCalculated( triggerList ) };

   ASSERT_EQ( static_cast<size_t>( 1U ), pRecords1.size() );

   // 2nd call: we assume a null pointer as we have a maxNumber of 1 and in this case the last record (same as 1st one) shall not be overwritten
   // we return a nullptr in this case to indicate that no snapshot data need to be collected
   auto pRecords2 { m_spTestObjEventRecordSnapshotData02->mock_makeSnapshotDataRecordsCalculated( triggerList ) };

   ASSERT_EQ( static_cast<size_t>( 0U ), pRecords2.size() );

   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObjEventRecordSnapshotData02.get() );
}

// ----------------------------------------------------------------------------

//!  test that in case of a status update initiated by a call to confirm() the triggers for collecting the snapshot
//!  data elements are given properly
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_CollectSnapshotData_CALCULATED_TriggerFailed_MaxTwoRecords_1st_Time )
{
   std::list<eTriggerDataCapture> triggerList;

   triggerList.push_back( eTriggerDataCapture::ON_FAILED );

   auto pRecords1 { m_spTestObjEventRecordSnapshotData03->mock_makeSnapshotDataRecordsCalculated( triggerList ) };

   ASSERT_EQ( static_cast<size_t>( 1U ), pRecords1.size() );

   auto pRecord1 { pRecords1.front() };

   ASSERT_EQ( 1U, pRecord1->getSnapshotRecordNumber() );

   ASSERT_EQ( static_cast<size_t>( 2U ), pRecord1->m_SnapshotDataRepo.size() );
   ASSERT_EQ( 0x0001U, pRecord1->m_SnapshotDataRepo[0]->m_DID );
   ASSERT_EQ( static_cast<size_t>( 0U ), pRecord1->m_SnapshotDataRepo[0]->m_Data.size() );
   ASSERT_EQ( 0x0002U, pRecord1->m_SnapshotDataRepo[1]->m_DID );
   ASSERT_EQ( static_cast<size_t>( 0U ), pRecord1->m_SnapshotDataRepo[1]->m_Data.size() );

   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObjEventRecordSnapshotData02.get() );
}

// ----------------------------------------------------------------------------

//!  test that in case of a status update initiated by a call to confirm() the triggers for collecting the snapshot
//!  data elements are given properly
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_CollectSnapshotData_CALCULATED_TriggerFailed_MaxTwoRecords_2nd_Time )
{
   std::list<eTriggerDataCapture> triggerList;

   triggerList.push_back( eTriggerDataCapture::ON_FAILED );

   auto pRecords1 { m_spTestObjEventRecordSnapshotData03->mock_makeSnapshotDataRecordsCalculated( triggerList ) };

   ASSERT_EQ( static_cast<size_t>( 1U ), pRecords1.size() );

   auto pRecord1 { pRecords1.front() };

   ASSERT_EQ( 1U, pRecord1->getSnapshotRecordNumber() );

   ASSERT_EQ( 1U, pRecord1->m_SnapshotRecordNumber );
   ASSERT_EQ( static_cast<size_t>( 2U ), pRecord1->m_SnapshotDataRepo.size() );
   ASSERT_EQ( 0x0001U, pRecord1->m_SnapshotDataRepo[0]->m_DID );
   ASSERT_EQ( static_cast<size_t>( 0U ), pRecord1->m_SnapshotDataRepo[0]->m_Data.size() );
   ASSERT_EQ( 0x0002U, pRecord1->m_SnapshotDataRepo[1]->m_DID );
   ASSERT_EQ( static_cast<size_t>( 0U ), pRecord1->m_SnapshotDataRepo[1]->m_Data.size() );

   auto pRecords2 { m_spTestObjEventRecordSnapshotData03->mock_makeSnapshotDataRecordsCalculated( triggerList ) };

   ASSERT_EQ( static_cast<size_t>( 1U ), pRecords2.size() );

   auto pRecord2 { pRecords2.front() };

   ASSERT_EQ( 2U, pRecord2->getSnapshotRecordNumber() );

   ASSERT_EQ( static_cast<size_t>( 2U ), pRecord2->m_SnapshotDataRepo.size() );
   ASSERT_EQ( 0x0001U, pRecord2->m_SnapshotDataRepo[0]->m_DID );
   ASSERT_EQ( static_cast<size_t>( 0U ), pRecord2->m_SnapshotDataRepo[0]->m_Data.size() );
   ASSERT_EQ( 0x0002U, pRecord2->m_SnapshotDataRepo[1]->m_DID );
   ASSERT_EQ( static_cast<size_t>( 0U ), pRecord2->m_SnapshotDataRepo[1]->m_Data.size() );

   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObjEventRecordSnapshotData02.get() );
}

// ----------------------------------------------------------------------------

//!  test that in case of a status update initiated by a call to confirm() the triggers for collecting the snapshot
//!  data elements are given properly
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_CollectSnapshotData_CALCULATED_TriggerFailed_MaxTwoRecords_3rd_Time )
{
   std::list<eTriggerDataCapture> triggerList;

   triggerList.push_back( eTriggerDataCapture::ON_FAILED );

   auto pRecords1 { m_spTestObjEventRecordSnapshotData03->mock_makeSnapshotDataRecordsCalculated( triggerList ) };

   ASSERT_EQ( static_cast<size_t>( 1U ), pRecords1.size() /*(std::shared_ptr<SnapshotDataRecord>) nullptr, pRecord*/ );

   auto pRecord1 { pRecords1.front() };

   ASSERT_EQ( 1U, pRecord1->getSnapshotRecordNumber() );

   auto pRecords2 = m_spTestObjEventRecordSnapshotData03->mock_makeSnapshotDataRecordsCalculated( triggerList );

   ASSERT_EQ( static_cast<size_t>( 1U ), pRecords2.size() );

   auto pRecord2 { pRecords2.front() };

   ASSERT_EQ( 2U, pRecord2->getSnapshotRecordNumber() );

   // fill data
   pRecord2->m_SnapshotDataRepo[0]->m_Data.push_back( 0x01 );
   pRecord2->m_SnapshotDataRepo[1]->m_Data.push_back( 0x02 );
   ASSERT_EQ( static_cast<size_t>( 1U ), pRecord2->m_SnapshotDataRepo[0]->m_Data.size() );
   ASSERT_EQ( static_cast<size_t>( 1U ), pRecord2->m_SnapshotDataRepo[1]->m_Data.size() );

   // 3rd call: we assume to retrieve a pointer to the 2nd recored because maxNumber is greater than 1 and in this case the last record (2nd one) shall be overwritten
   auto pRecords3 { m_spTestObjEventRecordSnapshotData03->mock_makeSnapshotDataRecordsCalculated( triggerList ) };

   ASSERT_EQ( static_cast<size_t>( 1U ), pRecords3.size() );

   auto pRecord3 { pRecords3.front() };

   ASSERT_EQ( 2U, pRecord3->getSnapshotRecordNumber() );

   ASSERT_EQ( static_cast<size_t>( 2U ), pRecord3->m_SnapshotDataRepo.size() );
   ASSERT_EQ( 0x0001U, pRecord3->m_SnapshotDataRepo[0]->m_DID );
   ASSERT_EQ( static_cast<size_t>( 0U ), pRecord3->m_SnapshotDataRepo[0]->m_Data.size() );
   ASSERT_EQ( 0x0002U, pRecord3->m_SnapshotDataRepo[1]->m_DID );
   ASSERT_EQ( static_cast<size_t>( 0U ), pRecord3->m_SnapshotDataRepo[1]->m_Data.size() );

   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObjEventRecordSnapshotData02.get() );
}

// ----------------------------------------------------------------------------

//!  Test that in case of a status update initiated by a call to confirm() the triggers for collecting the snapshot
//!  data elements are given properly.
//!
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_CollectSnapshotData_CALCULATED )
{
   auto spRecord = std::make_shared<SnapshotDataRecord>( 1 );

   std::list<std::shared_ptr<SnapshotDataRecord>> pRecords;

   pRecords.push_back( spRecord );

   std::list<eTriggerDataCapture> triggerList;

   triggerList.push_back( eTriggerDataCapture::ON_FAILED );

   std::list<std::shared_ptr<SnapshotDataRecord>> emptySnapshotDataRecordList;

   EXPECT_CALL( *m_spTestObjEventRecordSnapshotData01, makeSnapshotDataRecordsConfigured( An<std::list<eTriggerDataCapture> const&>() ) ).Times( 0 );
   EXPECT_CALL( *m_spTestObjEventRecordSnapshotData01, makeSnapshotDataRecordsCalculated( SnapshotDataTriggersEq( triggerList ) ) ).WillOnce( Return( pRecords ) );
// EXPECT_CALL(*m_spMockSnapshotDataCollectionStrategy, collectSnapshotData(*m_spTestObjEventRecordSnapshotData01,pRecords)).WillOnce(Return(DIA_SUCCESS));
   EXPECT_CALL( *m_spMockSnapshotDataCollectionStrategy, collectSnapshotData( An<EventRecord const&>(), An<std::list<std::shared_ptr<SnapshotDataRecord>>&>() ) ).WillOnce( Return( DIA_SUCCESS ) );

   m_spTestObjEventRecordSnapshotData01->mock_collectSnapshotData( triggerList );

   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObjEventRecordSnapshotDataConfigured01.get() );
}

// ----------------------------------------------------------------------------

//! Test that in case of a status update initiated by a call to confirm() the triggers for collecting the snapshot
//! data elements are given properly.
//!
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_CollectSnapshotData_CALCULATED_NoRecord )
{
   auto spRecord = std::make_shared<SnapshotDataRecord>( 1U );

   std::list<std::shared_ptr<SnapshotDataRecord>> pRecords;

   pRecords.push_back( spRecord );

   std::list<eTriggerDataCapture> triggerList;

   triggerList.push_back( eTriggerDataCapture::ON_FAILED );

   std::list<std::shared_ptr<SnapshotDataRecord>> emptySnapshotDataRecordList;

   EXPECT_CALL( *m_spTestObjEventRecordSnapshotData01, makeSnapshotDataRecordsConfigured( An<std::list<eTriggerDataCapture> const&>() ) ).Times( 0 );
   EXPECT_CALL( *m_spTestObjEventRecordSnapshotData01, makeSnapshotDataRecordsCalculated( SnapshotDataTriggersEq( triggerList ) ) ).WillOnce( Return( emptySnapshotDataRecordList ) );
   EXPECT_CALL( *m_spMockSnapshotDataCollectionStrategy, collectSnapshotData( An<EventRecord const&>(), An<std::list<std::shared_ptr<SnapshotDataRecord>>&>() ) ).Times( 0 );

   m_spTestObjEventRecordSnapshotData01->mock_collectSnapshotData( triggerList );

   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObjEventRecordSnapshotDataConfigured01.get() );
}

// ----------------------------------------------------------------------------

//!  test that in case of a status update initiated by a call to confirm() the triggers for collecting the snapshot
//!  data elements are given properly
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_CollectSnapshotData_CONFIGURED )
{
   auto spRecord = std::make_shared<SnapshotDataRecord>( 1U );

   std::list<std::shared_ptr<SnapshotDataRecord>> pRecords;

   pRecords.push_back( spRecord );

   std::list<eTriggerDataCapture> triggerList;

   triggerList.push_back( eTriggerDataCapture::ON_FAILED );

   std::list<std::shared_ptr<SnapshotDataRecord>> emptySnapshotDataRecordList;

   EXPECT_CALL( *m_spTestObjEventRecordSnapshotDataConfigured01, makeSnapshotDataRecordsConfigured( SnapshotDataTriggersEq( triggerList ) ) ).WillOnce( Return( pRecords ) );
   EXPECT_CALL( *m_spTestObjEventRecordSnapshotDataConfigured01, makeSnapshotDataRecordsCalculated( An<std::list<eTriggerDataCapture> const&>() ) ).Times( 0 );
// EXPECT_CALL(*m_spMockSnapshotDataCollectionStrategy, collectSnapshotData(*m_spTestObjEventRecordSnapshotData01,pRecords)).WillOnce(Return(DIA_SUCCESS));
   EXPECT_CALL( *m_spMockSnapshotDataCollectionStrategy, collectSnapshotData( An<EventRecord const&>(), An<std::list<std::shared_ptr<SnapshotDataRecord>>&>() ) ).WillOnce( Return( DIA_SUCCESS ) );

   m_spTestObjEventRecordSnapshotDataConfigured01->mock_collectSnapshotData( triggerList );

   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObjEventRecordSnapshotDataConfigured01.get() );
}

// ----------------------------------------------------------------------------

//!  test that in case of a status update initiated by a call to confirm() the triggers for collecting the snapshot
//!  data elements are given properly
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_CollectSnapshotData_CONFIGURED_Numeration_NoRecord )
{
   auto spRecord { std::make_shared<SnapshotDataRecord>( 1U ) };

   std::list<std::shared_ptr<SnapshotDataRecord>> pRecords;

   pRecords.push_back( spRecord );

   std::list<eTriggerDataCapture> triggerList;

   triggerList.push_back( eTriggerDataCapture::ON_FAILED );

   std::list<std::shared_ptr<SnapshotDataRecord>> emptySnapshotDataRecordList;

   EXPECT_CALL( *m_spTestObjEventRecordSnapshotDataConfigured01, makeSnapshotDataRecordsConfigured( SnapshotDataTriggersEq( triggerList ) ) ).WillOnce( Return( emptySnapshotDataRecordList ) );
   EXPECT_CALL( *m_spTestObjEventRecordSnapshotDataConfigured01, makeSnapshotDataRecordsCalculated( An<std::list<eTriggerDataCapture> const&>() ) ).Times( 0 );
   EXPECT_CALL( *m_spMockSnapshotDataCollectionStrategy, collectSnapshotData( An<EventRecord const&>(), An<std::list<std::shared_ptr<SnapshotDataRecord>>&>() ) ).Times( 0 );

   m_spTestObjEventRecordSnapshotDataConfigured01->mock_collectSnapshotData( triggerList );

   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObjEventRecordSnapshotDataConfigured01.get() );
}

// ----------------------------------------------------------------------------

//! Test that in case of a status update initiated by a call to confirm() the triggers for collecting the snapshot
//! data elements are given properly.
//!
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_CollectSnapshotData_CONFIGURED_OnConfirmed_SingleEntryConfigured_UpdateYes )
{
   std::list<eTriggerDataCapture> triggerList;

   triggerList.push_back( eTriggerDataCapture::ON_CONFIRMED );

   auto pRecords { m_spTestObjEventRecordSnapshotDataConfigured02->mock_makeSnapshotDataRecordsConfigured( triggerList ) };

   ASSERT_EQ( static_cast<size_t>( 1U ), pRecords.size() );

   auto pRecord { pRecords.front() };

   ASSERT_EQ( 0x30U, pRecord->getSnapshotRecordNumber() );

   ASSERT_EQ( static_cast<size_t>( 2U ), pRecord->m_SnapshotDataRepo.size() );
   ASSERT_EQ( 0x0001U, pRecord->m_SnapshotDataRepo[0]->m_DID );
   ASSERT_EQ( static_cast<size_t>( 0U ), pRecord->m_SnapshotDataRepo[0]->m_Data.size() );
   ASSERT_EQ( 0x0002U, pRecord->m_SnapshotDataRepo[1]->m_DID );
   ASSERT_EQ( static_cast<size_t>( 0U ), pRecord->m_SnapshotDataRepo[1]->m_Data.size() );

   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObjEventRecordSnapshotData02.get() );
}

// ----------------------------------------------------------------------------

//! Test that in case of a status update initiated by a call to confirm() the triggers for collecting the snapshot
//! data elements are given properly.
//!
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_CollectSnapshotData_CONFIGURED_OnConfirmed_MultipleTriggers )
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA )
   {
      std::list<eTriggerDataCapture> triggerList;

      triggerList.push_back( eTriggerDataCapture::ON_FAILED );
      triggerList.push_back( eTriggerDataCapture::ON_FAILED_THIS_OPERATION_CYCLE );
      triggerList.push_back( eTriggerDataCapture::ON_PENDING );

      auto pRecords { m_spTestObjEventRecordSnapshotDataConfigured02->mock_makeSnapshotDataRecordsConfigured( triggerList ) };

      if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_DATA_V1 )
      {
         ASSERT_EQ( static_cast<size_t>( 4U ), pRecords.size() );

         auto recIter { pRecords.begin() };

         auto pRecord1 { *recIter };

         ASSERT_EQ( 0x00U, pRecord1->getSnapshotRecordNumber() );
         ASSERT_EQ( static_cast<size_t>( 2U ), pRecord1->m_SnapshotDataRepo.size() );
         ASSERT_EQ( 0x0001U, pRecord1->m_SnapshotDataRepo[0]->m_DID );
         ASSERT_EQ( static_cast<size_t>( 0U ), pRecord1->m_SnapshotDataRepo[0]->m_Data.size() );
         ASSERT_EQ( 0x0002U, pRecord1->m_SnapshotDataRepo[1]->m_DID );
         ASSERT_EQ( static_cast<size_t>( 0U ), pRecord1->m_SnapshotDataRepo[1]->m_Data.size() );
         recIter++;

         auto pRecord2 { *recIter };

         ASSERT_EQ( 0x10U, pRecord2->getSnapshotRecordNumber() );
         ASSERT_EQ( static_cast<size_t>( 2U ), pRecord2->m_SnapshotDataRepo.size() );
         ASSERT_EQ( 0x0001U, pRecord2->m_SnapshotDataRepo[0]->m_DID );
         ASSERT_EQ( static_cast<size_t>( 0U ), pRecord2->m_SnapshotDataRepo[0]->m_Data.size() );
         ASSERT_EQ( 0x0002U, pRecord2->m_SnapshotDataRepo[1]->m_DID );
         ASSERT_EQ( static_cast<size_t>( 0U ), pRecord2->m_SnapshotDataRepo[1]->m_Data.size() );
         recIter++;

         auto pRecord3 { *recIter };

         ASSERT_EQ( 0x20U, pRecord3->getSnapshotRecordNumber() );
         ASSERT_EQ( static_cast<size_t>( 2U ), pRecord3->m_SnapshotDataRepo.size() );
         ASSERT_EQ( 0x0001U, pRecord3->m_SnapshotDataRepo[0]->m_DID );
         ASSERT_EQ( static_cast<size_t>( 0U ), pRecord3->m_SnapshotDataRepo[0]->m_Data.size() );
         ASSERT_EQ( 0x0002U, pRecord3->m_SnapshotDataRepo[1]->m_DID );
         ASSERT_EQ( static_cast<size_t>( 0U ), pRecord3->m_SnapshotDataRepo[1]->m_Data.size() );
         recIter++;

         auto pRecord4 { *recIter };

         ASSERT_EQ( 0x40U, pRecord4->getSnapshotRecordNumber() );
         ASSERT_EQ( static_cast<size_t>( 2U ), pRecord4->m_SnapshotDataRepo.size() );
         ASSERT_EQ( 0x0001U, pRecord4->m_SnapshotDataRepo[0]->m_DID );
         ASSERT_EQ( static_cast<size_t>( 0U ), pRecord4->m_SnapshotDataRepo[0]->m_Data.size() );
         ASSERT_EQ( 0x0002U, pRecord4->m_SnapshotDataRepo[1]->m_DID );
         ASSERT_EQ( static_cast<size_t>( 0U ), pRecord4->m_SnapshotDataRepo[1]->m_Data.size() );
      }
   }


   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObjEventRecordSnapshotData02.get() );
}

// ----------------------------------------------------------------------------

//! Test that in case of a status update initiated by a call to confirm() the triggers for collecting the snapshot
//! data elements are given properly.
//!
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_CollectSnapshotData_CONFIGURED_OnFailed_FirstAndLastOccurence )
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA )
   {
      std::list<eTriggerDataCapture> triggerList;

      triggerList.push_back( eTriggerDataCapture::ON_FAILED );

      // two records are configured for ON_FAILED (0x01: 1st occurrence, update=false; 0x02: last occurrence, update=true)

      auto pRecords { m_spTestObjEventRecordSnapshotDataConfigured03->mock_makeSnapshotDataRecordsConfigured( triggerList ) };

      if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_DATA_V1 )
      {
         ASSERT_EQ( static_cast<size_t>( 3 ), pRecords.size() );

         auto recIter { pRecords.begin() };
         auto pRecord1 { *recIter };

         EXPECT_EQ( 0x00U, pRecord1->getSnapshotRecordNumber() );

         // added by fake strategy
         ASSERT_EQ( static_cast<size_t>( 2U ), pRecord1->m_SnapshotDataRepo.size() );
         ASSERT_EQ( 0x0001U, pRecord1->m_SnapshotDataRepo[0]->m_DID );
         ASSERT_EQ( static_cast<size_t>( 0U ), pRecord1->m_SnapshotDataRepo[0]->m_Data.size() );
         ASSERT_EQ( 0x0002U, pRecord1->m_SnapshotDataRepo[1]->m_DID );
         ASSERT_EQ( static_cast<size_t>( 0U ), pRecord1->m_SnapshotDataRepo[1]->m_Data.size() );
         recIter++;

         auto pRecord2 { *recIter };

         ASSERT_EQ( 0x10U, pRecord2->getSnapshotRecordNumber() );
         ASSERT_EQ( static_cast<size_t>( 2U ), pRecord2->m_SnapshotDataRepo.size() );
         ASSERT_EQ( 0x0001U, pRecord2->m_SnapshotDataRepo[0]->m_DID );
         ASSERT_EQ( static_cast<size_t>( 0U ), pRecord2->m_SnapshotDataRepo[0]->m_Data.size() );
         ASSERT_EQ( 0x0002U, pRecord2->m_SnapshotDataRepo[1]->m_DID );
         ASSERT_EQ( static_cast<size_t>( 0U ), pRecord2->m_SnapshotDataRepo[1]->m_Data.size() );

         recIter++;

         // 2nd call: only one record shall be returned
         pRecords = m_spTestObjEventRecordSnapshotDataConfigured03->mock_makeSnapshotDataRecordsConfigured( triggerList );
         ASSERT_EQ( static_cast<size_t>( 1U ), pRecords.size() );

         auto pRecord3 { pRecords.front() };

         ASSERT_EQ( 0x20U, pRecord3->getSnapshotRecordNumber() );
         ASSERT_EQ( static_cast<size_t>( 2U ), pRecord3->m_SnapshotDataRepo.size() );
         ASSERT_EQ( 0x0001U, pRecord3->m_SnapshotDataRepo[0]->m_DID );
         ASSERT_EQ( static_cast<size_t>( 0U ), pRecord3->m_SnapshotDataRepo[0]->m_Data.size() );
         ASSERT_EQ( 0x0002U, pRecord3->m_SnapshotDataRepo[1]->m_DID );
         ASSERT_EQ( static_cast<size_t>( 0U ), pRecord3->m_SnapshotDataRepo[1]->m_Data.size() );
      }
   }

   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObjEventRecordSnapshotDataConfigured03.get() );
}

// ----------------------------------------------------------------------------

//! Test that in case of a status update initiated by a call to confirm() the triggers for collecting the extended data
//! data elements are given properly.
//!
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_CollectExtendedData_CONFIGURED_OnFailed )
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
   {
      std::list<eTriggerDataCapture> triggerList;

      triggerList.push_back( eTriggerDataCapture::ON_FAILED );

      auto pRecords { m_spTestObjEventRecordExtendedDataConfigured01->mock_makeExtendedDataRecordsConfigured( triggerList ) };

      if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_DATA_V1 )
      {
         ASSERT_EQ( static_cast<size_t>( 2 ), pRecords.size() );

         auto recIter { pRecords.begin() };
         auto pRecord1 { *recIter };

         EXPECT_EQ( 0x01U, pRecord1->getExtendedRecordNumber() );

         // added by fake strategy
         ASSERT_EQ( static_cast<size_t>( 1U ), pRecord1->m_ExtendedDataRepo.size() );
         ASSERT_EQ( static_cast<size_t>( 0U ), pRecord1->m_ExtendedDataRepo[0]->m_Data.size() );
         ++recIter;

         auto pRecord2 { *recIter };
         EXPECT_EQ( 0x02U, pRecord2->getExtendedRecordNumber() );

         // added by fake strategy
         ASSERT_EQ( static_cast<size_t>( 1U ), pRecord2->m_ExtendedDataRepo.size() );
         ASSERT_EQ( static_cast<size_t>( 0U ), pRecord2->m_ExtendedDataRepo[0]->m_Data.size() );

         pRecords = m_spTestObjEventRecordExtendedDataConfigured01->mock_makeExtendedDataRecordsConfigured( triggerList );
         ASSERT_EQ( static_cast<size_t>( 1U ), pRecords.size() );
      }
   }

   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObjEventRecordExtendedDataConfigured01.get() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_Save_load_No_ExtendedData_Configured )
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD )
   {
      auto spSavedRecord { std::make_shared<SnapshotDataRecord>( 1U ) };
      ASSERT_NE( spSavedRecord, nullptr );

      auto upTestFreezeFrame1 { std::make_unique<SnapshotData>( 0x1234U ) };
      ASSERT_NE( upTestFreezeFrame1, nullptr );

      upTestFreezeFrame1->m_Data.push_back( 0x01U );
      upTestFreezeFrame1->m_Data.push_back( 0x02U );

      auto upTestFreezeFrame2 { std::make_unique<SnapshotData>( 0x5678U ) };
      ASSERT_NE( upTestFreezeFrame2, nullptr );

      upTestFreezeFrame2->m_Data.push_back( 0x03U );
      upTestFreezeFrame2->m_Data.push_back( 0x04U );

      spSavedRecord->m_SnapshotDataRepo.push_back( std::move( upTestFreezeFrame1 ) );
      spSavedRecord->m_SnapshotDataRepo.push_back( std::move( upTestFreezeFrame2 ) );
      m_spTestObj->mock_set_m_SnapshotDataRecordNumberIndex( 0x22U );
      m_spTestObj->mock_get_m_SnapshotDataRecords().push_back( spSavedRecord );

      std::vector<uint8_t> db;

      m_spTestObj->save( db );
      std::string dbString = ukernel::utils::bin2str( db, ' ', 100 );

      DIA_TR_INF( "%s", dbString.c_str() );
      (void) m_spTestObj1->load( db, db.begin() );

      auto loadedSnapshotDataRecords { m_spTestObj1->mock_get_m_SnapshotDataRecords() };

      auto loadedExtendedDataRecords { m_spTestObj1->mock_get_m_ExtDataRecords() };

      if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA )
      {
         EXPECT_EQ( m_spTestObj->mock_get_m_SnapshotDataRecordNumberIndex(), m_spTestObj1->mock_get_m_SnapshotDataRecordNumberIndex() );

         auto savedSnapshotDataRecords { m_spTestObj->mock_get_m_SnapshotDataRecords() };

         ASSERT_EQ( savedSnapshotDataRecords.size(), loadedSnapshotDataRecords.size() );

         for( size_t iSnapshotDataRecord { 0U }; iSnapshotDataRecord < loadedSnapshotDataRecords.size(); ++iSnapshotDataRecord )
         {
            EXPECT_EQ( *savedSnapshotDataRecords[iSnapshotDataRecord], *loadedSnapshotDataRecords[iSnapshotDataRecord] );
         }
      }
      else
      {
         EXPECT_EQ( 0U, m_spTestObj1->mock_get_m_SnapshotDataRecordNumberIndex() );
         ASSERT_EQ( static_cast<size_t>( 0U ), loadedSnapshotDataRecords.size() );
      } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA

      EXPECT_EQ( 0U, m_spTestObj1->mock_get_m_ExtendedDataRecordNumberIndex() );
      ASSERT_EQ( static_cast<size_t>( 0U ), loadedExtendedDataRecords.size() );
   }    // FeatureToggle::FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD
}

TEST_F( UTDemEventRecord, test_Save_load_No_Snapshot_Data_Configured )
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD )
   {
      auto spExtSavedRecord { std::make_shared<ExtendedDataRecord>( 1U ) };
      ASSERT_NE( spExtSavedRecord, nullptr );

      auto upTestFreezeFrame1 { std::make_unique<ExtendedData>() };
      ASSERT_NE( upTestFreezeFrame1, nullptr );

      upTestFreezeFrame1->m_Data.push_back( 0x01U );
      upTestFreezeFrame1->m_Data.push_back( 0x02U );

      auto upTestFreezeFrame2 { std::make_unique<ExtendedData>() };
      ASSERT_NE( upTestFreezeFrame2, nullptr );

      upTestFreezeFrame2->m_Data.push_back( 0x03U );
      upTestFreezeFrame2->m_Data.push_back( 0x04U );

      spExtSavedRecord->m_ExtendedDataRepo.push_back( std::move( upTestFreezeFrame1 ) );
      spExtSavedRecord->m_ExtendedDataRepo.push_back( std::move( upTestFreezeFrame2 ) );
      m_spTestObj->mock_set_m_ExtendedDataRecordNumberIndex( 0x22U );
      m_spTestObj->mock_get_m_ExtDataRecords().push_back( spExtSavedRecord );

      std::vector<uint8_t> db;

      m_spTestObj->save( db );
      std::string dbString { ukernel::utils::bin2str( db, ' ', 100 ) };

      DIA_TR_INF( "%s", dbString.c_str() );
      (void) m_spTestObj1->load( db, db.begin() );

      auto loadedSnapshotDataRecords { m_spTestObj1->mock_get_m_SnapshotDataRecords() };

      auto loadedExtendedDataRecords { m_spTestObj1->mock_get_m_ExtDataRecords() };

      EXPECT_EQ( 0U, m_spTestObj1->mock_get_m_SnapshotDataRecordNumberIndex() );
      ASSERT_EQ( static_cast<size_t>( 0U ), loadedSnapshotDataRecords.size() );

      if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
      {
         EXPECT_EQ( m_spTestObj->mock_get_m_ExtendedDataRecordNumberIndex(), m_spTestObj1->mock_get_m_ExtendedDataRecordNumberIndex() );

         auto savedExtendedDataRecords { m_spTestObj->mock_get_m_ExtDataRecords() };

         ASSERT_EQ( savedExtendedDataRecords.size(), loadedExtendedDataRecords.size() );

         for( size_t iExtendedDataRecord { 0U }; iExtendedDataRecord < loadedExtendedDataRecords.size(); ++iExtendedDataRecord )
         {
            EXPECT_EQ( *savedExtendedDataRecords[iExtendedDataRecord], *loadedExtendedDataRecords[iExtendedDataRecord] );
         }
      }
      else
      {
         EXPECT_EQ( 0U, m_spTestObj1->mock_get_m_ExtendedDataRecordNumberIndex() );
         ASSERT_EQ( static_cast<size_t>( 0U ), loadedExtendedDataRecords.size() );
      } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA
   }    // FeatureToggle::FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD
}

TEST_F( UTDemEventRecord, test_Save_load_Snapshot_and_Extended_Data_Configured )
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD )
   {
      auto spSavedRecord { std::make_shared<SnapshotDataRecord>( 1U ) };
      ASSERT_NE( spSavedRecord, nullptr );

      auto upTestFreezeFrame1 { std::make_unique<SnapshotData>( 0x3456U ) };
      ASSERT_NE( upTestFreezeFrame1, nullptr );

      upTestFreezeFrame1->m_Data.push_back( 0x03U );
      upTestFreezeFrame1->m_Data.push_back( 0x04U );

      auto upTestFreezeFrame2 { std::make_unique<SnapshotData>( 0x7891U ) };
      ASSERT_NE( upTestFreezeFrame2, nullptr );

      upTestFreezeFrame2->m_Data.push_back( 0x05U );
      upTestFreezeFrame2->m_Data.push_back( 0x06U );

      spSavedRecord->m_SnapshotDataRepo.push_back( std::move( upTestFreezeFrame1 ) );
      spSavedRecord->m_SnapshotDataRepo.push_back( std::move( upTestFreezeFrame2 ) );
      m_spTestObj->mock_set_m_SnapshotDataRecordNumberIndex( 0x22U );
      m_spTestObj->mock_get_m_SnapshotDataRecords().push_back( spSavedRecord );


      auto spExtSavedRecord { std::make_shared<ExtendedDataRecord>( 1U ) };
      ASSERT_NE( spExtSavedRecord, nullptr );

      auto upTestFreezeFrame3 { std::make_unique<ExtendedData>() };
      ASSERT_NE( upTestFreezeFrame3, nullptr );

      upTestFreezeFrame3->m_Data.push_back( 0x01U );
      upTestFreezeFrame3->m_Data.push_back( 0x02U );

      auto upTestFreezeFrame4 { std::make_unique<ExtendedData>() };
      ASSERT_NE( upTestFreezeFrame4, nullptr );

      upTestFreezeFrame4->m_Data.push_back( 0x03U );
      upTestFreezeFrame4->m_Data.push_back( 0x04U );

      spExtSavedRecord->m_ExtendedDataRepo.push_back( std::move( upTestFreezeFrame3 ) );
      spExtSavedRecord->m_ExtendedDataRepo.push_back( std::move( upTestFreezeFrame4 ) );
      m_spTestObj->mock_set_m_ExtendedDataRecordNumberIndex( 0x33U );
      m_spTestObj->mock_get_m_ExtDataRecords().push_back( spExtSavedRecord );

      std::vector<uint8_t> db;

      m_spTestObj->save( db );
      std::string dbString { ukernel::utils::bin2str( db, ' ', 100 ) };

      DIA_TR_INF( "%s", dbString.c_str() );
      (void) m_spTestObj1->load( db, db.begin() );

      auto loadedSnapshotDataRecords { m_spTestObj1->mock_get_m_SnapshotDataRecords() };

      auto loadedExtendedDataRecords { m_spTestObj1->mock_get_m_ExtDataRecords() };

      if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA )
      {
         EXPECT_EQ( m_spTestObj->mock_get_m_SnapshotDataRecordNumberIndex(), m_spTestObj1->mock_get_m_SnapshotDataRecordNumberIndex() );

         auto savedSnapshotDataRecords { m_spTestObj->mock_get_m_SnapshotDataRecords() };

         ASSERT_EQ( savedSnapshotDataRecords.size(), loadedSnapshotDataRecords.size() );

         for( size_t iSnapshotDataRecord { 0U }; iSnapshotDataRecord < loadedSnapshotDataRecords.size(); ++iSnapshotDataRecord )
         {
            EXPECT_EQ( *savedSnapshotDataRecords[iSnapshotDataRecord], *loadedSnapshotDataRecords[iSnapshotDataRecord] );
         }
      }
      else
      {
         EXPECT_EQ( 0U, m_spTestObj1->mock_get_m_SnapshotDataRecordNumberIndex() );
         ASSERT_EQ( static_cast<size_t>( 0U ), loadedSnapshotDataRecords.size() );
      } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA

      if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
      {
         EXPECT_EQ( m_spTestObj->mock_get_m_ExtendedDataRecordNumberIndex(), m_spTestObj1->mock_get_m_ExtendedDataRecordNumberIndex() );

         auto savedExtendedDataRecords { m_spTestObj->mock_get_m_ExtDataRecords() };

         ASSERT_EQ( savedExtendedDataRecords.size(), loadedExtendedDataRecords.size() );

         for( size_t iExtendedDataRecord { 0U }; iExtendedDataRecord < loadedExtendedDataRecords.size(); ++iExtendedDataRecord )
         {
            EXPECT_EQ( *savedExtendedDataRecords[iExtendedDataRecord], *loadedExtendedDataRecords[iExtendedDataRecord] );
         }
      }
      else
      {
         EXPECT_EQ( 0U, m_spTestObj1->mock_get_m_ExtendedDataRecordNumberIndex() );
         ASSERT_EQ( static_cast<size_t>( 0U ), loadedExtendedDataRecords.size() );
      } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA
   }    // FeatureToggle::FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD
}

TEST_F( UTDemEventRecord, test_Load_SnapshotData_fail )
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD )
   {
      //                       Status
      //                       |     SnapshotDataRecordNumberIndex                         m_SnapshotRecordNumber
      //                       |     |     |--- SnapshotDataRecords.size() -------------|  |     |--- m_SnapshotDataRepo.size() --------------|  |---DID--|  |----size------------------------------------|  |-data---|  |---DID--|  |----size------------------------------------|  |-data---|
      std::vector<uint8_t> db { 0x50U, 0x22U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U };
      //std::vector<uint8_t> db{ 0x50, 0x22, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x34, 0x12, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x78, 0x56, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x04 };
      //^^^^ if the db would be correct it would look like the line above. For this test the wrong content was intended.
      auto it = m_spTestObj1->load( db, db.begin() );
      EXPECT_EQ( it, db.end() );
   } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_GetSnapshotDataRecord_noRecordAvailable )
{
   std::shared_ptr<SnapshotDataRecord> spRecord = m_spTestObj->getSnapshotDataRecord( 1U );

   EXPECT_EQ( nullptr, spRecord );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, DISABLED_getSnapshotDataRecord_RecordAvailable )
{
   constexpr uint8_t  snapshotDataRecordNumberIndex { 0x22U };
   constexpr uint8_t  recordNumber_1 { 1U };
   constexpr uint16_t did_1 { 0x1234U };
   constexpr uint8_t  dataByte_11 { 1U };
   constexpr uint8_t  dataByte_12 { 2U };
   constexpr uint16_t did_2 { 0x5678U };
   constexpr uint8_t  dataByte_21 { 3U };
   constexpr uint8_t  dataByte_22 { 4U };

   // generate SnapshotDataRecord
   auto spSnapshotDataRecord { std::make_shared<SnapshotDataRecord>( recordNumber_1 ) };

   ASSERT_NE( nullptr, spSnapshotDataRecord );

   auto upTestFreezeFrame1 { std::make_unique<SnapshotData>( did_1 ) };

   upTestFreezeFrame1->m_Data.push_back( dataByte_11 );
   upTestFreezeFrame1->m_Data.push_back( dataByte_12 );
   spSnapshotDataRecord->m_SnapshotDataRepo.push_back( std::move( upTestFreezeFrame1 ) );

   auto upTestFreezeFrame2 { std::make_unique<SnapshotData>( did_2 ) };

   upTestFreezeFrame2->m_Data.push_back( dataByte_21 );
   upTestFreezeFrame2->m_Data.push_back( dataByte_22 );
   spSnapshotDataRecord->m_SnapshotDataRepo.push_back( std::move( upTestFreezeFrame2 ) );

   m_spTestObj->mock_set_m_SnapshotDataRecordNumberIndex( snapshotDataRecordNumberIndex );
   m_spTestObj->mock_get_m_SnapshotDataRecords().push_back( spSnapshotDataRecord );

   // request SnapshotDataRecord
   std::shared_ptr<SnapshotDataRecord> spRecord { m_spTestObj->getSnapshotDataRecord( recordNumber_1 ) };

   ASSERT_NE( nullptr, spRecord );
   EXPECT_EQ( *spSnapshotDataRecord, *spRecord );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_GetSnapshotDataCollectionStrategy_fail )
{
   std::shared_ptr<MockDemEventRecord> spTestObj { std::make_shared<NiceMock<MockDemEventRecord>>( nullptr, nullptr ) };

   EXPECT_EQ( nullptr, spTestObj->getSnapshotDataCollectionStrategy() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_GetSnapshotDataCollectionStrategy )
{
   EXPECT_EQ( nullptr, m_spTestObj->getSnapshotDataCollectionStrategy() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_SetSnapshotDataCollectionStrategy_fail )
{
   std::shared_ptr<MockDemEventRecord>             spTestObj { std::make_shared<NiceMock<MockDemEventRecord>>( nullptr, nullptr ) };
   std::shared_ptr<SnapshotDataCollectionStrategy> spStrategy { nullptr };

   EXPECT_EQ( DIA_FAILED, spTestObj->setSnapshotDataCollectionStrategy( spStrategy ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_SetExtendedDataCollectionStrategy_fail )
{
   std::shared_ptr<MockDemEventRecord>             spTestObj { std::make_shared<NiceMock<MockDemEventRecord>>( nullptr, nullptr ) };
   std::shared_ptr<ExtendedDataCollectionStrategy> spStrategy { nullptr };

   EXPECT_EQ( DIA_FAILED, spTestObj->setExtendedDataCollectionStrategy( spStrategy ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_isSupportedExtendedDataRecordNumber_fail )
{
   std::shared_ptr<MockDemEventRecord> spTestObj { std::make_shared<NiceMock<MockDemEventRecord>>( nullptr, nullptr ) };

   EXPECT_FALSE( spTestObj->isSupportedExtendedDataRecordNumber( 0U ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_GetMaxNumberOfSnapshotDataRecords_fail )
{
   std::shared_ptr<MockDemEventRecord> spTestObj { std::make_shared<NiceMock<MockDemEventRecord>>( nullptr, nullptr ) };

   EXPECT_EQ( DEFAULT_SNAPSHOTDATA_MAX_NUMBER_OF_RECORDS_VALUE, spTestObj->mock_getSnapshotDataMaxNumberOfRecords() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_SetMaxNumberOfSnapshotDataRecords_fail )
{
   constexpr uint8_t                   value { 123U };
   std::shared_ptr<MockDemEventRecord> spTestObj { std::make_shared<NiceMock<MockDemEventRecord>>( nullptr, nullptr ) };

   spTestObj->mock_setSnapshotDataMaxNumberOfRecords( value );
   // check manually on warning "mpEventRecordConfiguration is a nullptr."
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_SetMaxNumberOfSnapshotDataRecords )
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA )
   {
      constexpr uint8_t value { 123U };
      m_spTestObj->mock_setSnapshotDataMaxNumberOfRecords( value );
      EXPECT_EQ( value, m_spTestObj->mock_getSnapshotDataMaxNumberOfRecords() );
   }
   else
   {
      EXPECT_EQ( 1U, m_spTestObj->mock_getSnapshotDataMaxNumberOfRecords() );
   } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, makeSnapshotDataRecordsCalculated )
{
   std::list<std::shared_ptr<SnapshotDataRecord>> snapshotDataRecordsList { m_spTestObj->mock_makeSnapshotDataRecordsCalculated( eTriggerDataCapture::CUSTOM ) };

   EXPECT_TRUE( snapshotDataRecordsList.empty() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, makeSnapshotDataRecordsCalculated_fail )
{
   std::shared_ptr<MockDemEventRecord>            spTestObj { std::make_shared<NiceMock<MockDemEventRecord>>( nullptr, nullptr ) };
   std::list<std::shared_ptr<SnapshotDataRecord>> snapshotDataRecordsList { spTestObj->mock_makeSnapshotDataRecordsCalculated( eTriggerDataCapture::CUSTOM ) };

   EXPECT_TRUE( snapshotDataRecordsList.empty() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_GetAgingFunctions_fail )
{
   std::shared_ptr<MockDemEventRecord> spTestObj { std::make_shared<NiceMock<MockDemEventRecord>>( nullptr, nullptr ) };

   EXPECT_EQ( DEFAULT_AGING_CYCLE_VALUE, spTestObj->mock_getAgingCycle() );
   EXPECT_EQ( DEFAULT_AGING_THRESHOLD_VALUE, spTestObj->mock_getAgingCounterThreshold() );
   EXPECT_EQ( nullptr, spTestObj->mock_getAgingStrategy() );
   EXPECT_EQ( DEFAULT_AGING_ALLOWED_VALUE, spTestObj->mock_getAgingAllowed() );
   EXPECT_EQ( DEFAULT_AGING_REQUIRES_TESTED_CYCLE_VALUE, spTestObj->mock_getAgingRequiresTestedCycle() );
   EXPECT_EQ( DEFAULT_STATUS_BIT_HANDLING_TEST_FAILED_SINCE_LAST_CLEAR, spTestObj->mock_getStatusBitHandlingTestFailedSinceLastClear() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_GetAgingRequiresTestedCycle_success )
{
   EXPECT_EQ( false, m_spTestObj1->mock_getAgingRequiresTestedCycle() );

   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_DATA_V1 )
   {
      EXPECT_EQ( true, m_spTestObj2->mock_getAgingRequiresTestedCycle() );
   }
   else
   {
      EXPECT_EQ( DEFAULT_AGING_REQUIRES_TESTED_CYCLE_VALUE, m_spTestObj2->mock_getAgingRequiresTestedCycle() );
   }
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_GetStatusBitHandlingTestFailedSinceLastClear_success )
{
   EXPECT_EQ( eDiagnosticStatusBitHandlingTestFailedSinceLastClear::NORMAL, m_spTestObj1->mock_getStatusBitHandlingTestFailedSinceLastClear() );
   
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_DATA_V1 )
   {
      EXPECT_EQ( eDiagnosticStatusBitHandlingTestFailedSinceLastClear::AGING_AND_DISPLACEMENT, m_spTestObj2->mock_getStatusBitHandlingTestFailedSinceLastClear() );
   }
   else
   {
      EXPECT_EQ( DEFAULT_STATUS_BIT_HANDLING_TEST_FAILED_SINCE_LAST_CLEAR, m_spTestObj2->mock_getStatusBitHandlingTestFailedSinceLastClear() );
   }
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, makeSnapshotDataRecordsCalculated_TriggerList )
{
   std::list<eTriggerDataCapture>                 triggerList;
   std::list<std::shared_ptr<SnapshotDataRecord>> snapshotDataRecordsList { m_spTestObj->mock_makeSnapshotDataRecordsCalculated( triggerList ) };

   EXPECT_TRUE( snapshotDataRecordsList.empty() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, makeSnapshotDataRecordsCalculated_TriggerList_fail_usecase1 )
{
   std::shared_ptr<MockDemEventRecord>            spTestObj { std::make_shared<NiceMock<MockDemEventRecord>>( nullptr, nullptr ) };
   std::list<eTriggerDataCapture>                 triggerList;
   std::list<std::shared_ptr<SnapshotDataRecord>> snapshotDataRecordsList { spTestObj->mock_makeSnapshotDataRecordsCalculated( triggerList ) };

   EXPECT_TRUE( snapshotDataRecordsList.empty() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, makeSnapshotDataRecordsCalculated_TriggerList_fail_usecase2 )
{
   std::shared_ptr<MockDemEventRecord>            spTestObj { std::make_shared<NiceMock<MockDemEventRecord>>( m_spMockDemEventMemSnapshotDataConfigured, nullptr ) };
   std::list<eTriggerDataCapture>                 triggerList;
   std::list<std::shared_ptr<SnapshotDataRecord>> snapshotDataRecordsList { spTestObj->mock_makeSnapshotDataRecordsCalculated( triggerList ) };

   EXPECT_TRUE( snapshotDataRecordsList.empty() );
}

// ----------------------------------------------------------------------------

//!  test that in case of a status update initiated by a call to confirm() the triggers for collecting the extended data
//!  data elements are given properly
//! \ingroup    dia_coreplugin_dem_base_UT
TEST_F( UTDemEventRecord, test_CollectExtendedData_CONFIGURED )
{
   auto spRecord { std::make_shared<ExtendedDataRecord>( 1U ) };

   std::list<std::shared_ptr<ExtendedDataRecord>> pRecords;

   pRecords.push_back( spRecord );

   std::list<eTriggerDataCapture> triggerList;

   triggerList.push_back( eTriggerDataCapture::ON_FAILED );

   std::list<std::shared_ptr<ExtendedDataRecord>> emptyExtendedDataRecordList;

   EXPECT_CALL( *m_spTestObjEventRecordExtendedDataConfigured01, makeExtendedDataRecords( ExtendedDataTriggersEq( triggerList ) ) ).WillOnce( Return( pRecords ) );
   EXPECT_CALL( *m_spMockExtendedDataCollectionStrategy, collectExtendedData( An<EventRecord const&>(), An<std::list<std::shared_ptr<ExtendedDataRecord>>&>() ) ).WillOnce( Return( DIA_SUCCESS ) );

   m_spTestObjEventRecordExtendedDataConfigured01->mock_collectExtendedData( triggerList );

   //After the expect_call with Mock object, the object is not released by Gmock.Hence enforce a AllowLeak
   Mock::AllowLeak( m_spTestObjEventRecordExtendedDataConfigured01.get() );
}

TEST_F( UTDemEventRecord, test_Load_ExtendedData_fail )
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD )
   {
      std::vector<uint8_t> db { 0x50U, 0x22U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U };
      auto                 it = m_spTestObj1->load( db, db.begin() );
      EXPECT_EQ( it, db.end() );
   } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_GetDTC_fail )
{
   std::shared_ptr<MockDemEventRecord> spTestObj { std::make_shared<NiceMock<MockDemEventRecord>>( nullptr, nullptr ) };

   ASSERT_NE( nullptr, spTestObj );
   EXPECT_EQ( DEFAULT_DTC_VALUE, spTestObj->getDTC() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_GetITC_fail )
{
   std::shared_ptr<MockDemEventRecord> spTestObj { std::make_shared<NiceMock<MockDemEventRecord>>( nullptr, nullptr ) };

   ASSERT_NE( nullptr, spTestObj );
   EXPECT_EQ( DEFAULT_ITC_VALUE, spTestObj->getITC() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_GetMaskedStatus_fail )
{
   std::shared_ptr<MockDemEventRecord> spTestObj { std::make_shared<NiceMock<MockDemEventRecord>>( nullptr, nullptr ) };

   ASSERT_NE( nullptr, spTestObj );
   spTestObj->mock_getMaskedStatus();
   // check manually on warning "m_spEventMem == nullptr"
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_GetMaskedStatus_pass )
{
   std::shared_ptr<MockDemEventRecord> spTestObj { std::make_shared<NiceMock<MockDemEventRecord>>( m_spMockDemEventMem, nullptr ) };

   ASSERT_NE( nullptr, spTestObj );
   spTestObj->mock_getMaskedStatus();
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_GetMaskedStatus_Failcase_ConfigNullptr )
{
   m_upConfigNull                = nullptr;
   m_spMockDemEventMemNullConfig = std::make_shared<MockDemEventMemory>( std::move( m_upConfigNull ) );
   std::shared_ptr<MockDemEventRecord> spTestObj { std::make_shared<NiceMock<MockDemEventRecord>>( m_spMockDemEventMemNullConfig, nullptr ) };

   ASSERT_NE( nullptr, spTestObj );
   spTestObj->mock_getMaskedStatus();
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_SetToDirty_fail )
{
   std::shared_ptr<MockDemEventRecord> spTestObj { std::make_shared<NiceMock<MockDemEventRecord>>( nullptr, nullptr ) };

   ASSERT_NE( nullptr, spTestObj );
   spTestObj->mock_setToDirty();
   // check manually on warning "m_spEventMem == nullptr"
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_GetTripCounterAlgorithm_fail )
{
   std::shared_ptr<MockDemEventRecord> spTestObj { std::make_shared<NiceMock<MockDemEventRecord>>( nullptr, nullptr ) };

   ASSERT_NE( nullptr, spTestObj );
   EXPECT_EQ( DEFAULT_TRIP_COUNTER_ALGORITHM_VALUE, spTestObj->getTripCounterAlgorithm() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_GetFaultDetectionCounter_fail )
{
   std::shared_ptr<MockDemEventRecord> spTestObj { std::make_shared<NiceMock<MockDemEventRecord>>( nullptr, nullptr ) };

   ASSERT_NE( nullptr, spTestObj );
   EXPECT_EQ( 0U, spTestObj->getFaultDetectionCounter() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_GetTripCounterThreshold_fail )
{
   std::shared_ptr<MockDemEventRecord> spTestObj { std::make_shared<NiceMock<MockDemEventRecord>>( nullptr, nullptr ) };

   ASSERT_NE( nullptr, spTestObj );
   EXPECT_EQ( DEFAULT_TRIP_COUNTER_THRESHOLD_VALUE, spTestObj->getTripCounterThreshold() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_GetDebounceStrategy_fail )
{
   std::shared_ptr<MockDemEventRecord> spTestObj { std::make_shared<NiceMock<MockDemEventRecord>>( nullptr, nullptr ) };

   ASSERT_NE( nullptr, spTestObj );
   std::shared_ptr<DebounceStrategy> const spDebounceStrategy { spTestObj->mock_getDebounceStrategy() };

   ASSERT_NE( nullptr, spDebounceStrategy );
   EXPECT_EQ( std::string( "DebounceStrategy_Default" ), spDebounceStrategy->getName() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_MakeSnapshotDataRecordsConfigured_fail )
{
   std::shared_ptr<MockDemEventRecord>            spTestObj { std::make_shared<NiceMock<MockDemEventRecord>>( nullptr, nullptr ) };
   std::list<eTriggerDataCapture>                 triggerList;
   std::list<std::shared_ptr<SnapshotDataRecord>> snapshotDataRecordList { spTestObj->mock_makeSnapshotDataRecordsConfigured( triggerList ) };

   EXPECT_TRUE( snapshotDataRecordList.empty() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_MakeSnapshotDataRecordsConfigured_fail_usecase2 )
{
   std::list<eTriggerDataCapture>                 triggerList;
   std::list<std::shared_ptr<SnapshotDataRecord>> snapshotDataRecordList = m_spTestObj->mock_makeSnapshotDataRecordsConfigured( triggerList );

   EXPECT_TRUE( snapshotDataRecordList.empty() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_IsSupportedSnapshotDataRecordNumber_CONFIGURED )
{
   uint8_t const recNo { 0x10U };

   EXPECT_TRUE( m_spTestObjEventRecordSnapshotDataConfigured02->isSupportedSnapshotDataRecordNumber( recNo ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_IsSupportedSnapshotDataRecordNumber_CONFIGURED_fail_RecordNumbernotMatch )
{
   uint8_t const recNo { 0xFFU };

   EXPECT_FALSE( m_spTestObjEventRecordSnapshotDataConfigured02->isSupportedSnapshotDataRecordNumber( recNo ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_IsSupportedSnapshotDataRecordNumber_CONFIGURED_fail_SnapshotDataConfiguration_Empty )
{
   uint8_t const recNo { 0x10U };

   EXPECT_FALSE( m_spTestObjEventRecordSnapshotDataConfigured04->isSupportedSnapshotDataRecordNumber( recNo ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_IsSupportedSnapshotDataRecordNumber_CALCULATED )
{
   uint8_t const recNo { 0x1U };

   EXPECT_TRUE( m_spTestObjEventRecordSnapshotData02->isSupportedSnapshotDataRecordNumber( recNo ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_IsSupportedSnapshotDataRecordNumber_CALCULATED_fail_Invalid_RecNo )
{
   uint8_t const recNo { 0x10U };

   EXPECT_FALSE( m_spTestObjEventRecordSnapshotData02->isSupportedSnapshotDataRecordNumber( recNo ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_MakeExtendedDataRecordsConfigured_fail )
{
   std::shared_ptr<MockDemEventRecord>            spTestObj { std::make_shared<NiceMock<MockDemEventRecord>>( nullptr, nullptr ) };
   std::list<eTriggerDataCapture>                 triggerList;
   std::list<std::shared_ptr<ExtendedDataRecord>> extendedDataRecordList { spTestObj->mock_makeExtendedDataRecordsConfigured( triggerList ) };

   EXPECT_TRUE( extendedDataRecordList.empty() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEventRecord, test_MakeExtendedDataRecordsConfigured_fail_usecase1 )
{
   std::list<eTriggerDataCapture>                 triggerList;
   std::list<std::shared_ptr<ExtendedDataRecord>> extendedDataRecordList = m_spTestObj->mock_makeExtendedDataRecordsConfigured( triggerList );

   EXPECT_TRUE( extendedDataRecordList.empty() );
}

// ----------------------------------------------------------------------------

} // namespace dem

} // namespace dia
