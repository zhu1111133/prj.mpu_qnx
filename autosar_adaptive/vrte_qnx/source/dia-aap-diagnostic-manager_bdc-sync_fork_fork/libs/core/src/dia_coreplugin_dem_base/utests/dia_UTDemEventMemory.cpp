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
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_MockApplicationStateManager.h>
#include <dia_MockDemEventMemory.h>
#include <dia_MockDemEventRecord.h>
#include <dia_MockDemEventMemoryConfiguration.h>
#include <dia_MockDemEventRecordConfiguration.h>
#include <dia_MockDemTestReport.h>
#include <interfaces/dia_IMockDemEventStatusListener.h>
#include <interfaces/dia_IMockDemEventMemoryListener.h>

#define protected   public
#include "dia_DemEventMemory.h"
#undef protected
#include "dia_DemEventRecordData.h"
#include "dia_DemEventMemoryConfiguration.h"
#include "dia_IDemEventStatusListener.h"
#include "dia_IDemEventMemoryListener.h"
#include <dia_InterfaceManager.h>
#include "dia_DemStatus.h"
#include <dia_DemTestReport.h>
#include <dia_utilities.h>
#include <dia_IDem.h>
#include <dia_MockPersistenceModuleFile.h>
#include "dia_MockPersistenceManager.h"

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers
#include <chrono>
#include <iostream>
#include <thread>


using namespace ::testing;

namespace dia {

namespace dem {

class UTDemEventMemory
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<MockDemTestReport>               m_mockDemTestReport_sp;
   std::shared_ptr<MockDemEventMemory>              m_testObj_sp;
   std::unique_ptr<MockDemEventMemoryConfiguration> m_config_up;

   // holds Test Data for Memory Configuration
   MockMemoryData m_MemoryData;

#if defined( DEFINE_FEATURE_DEM_EVENT_RECORD_IMMEDIATE_STORAGE ) && ( 1 == DEFINE_FEATURE_DEM_EVENT_RECORD_IMMEDIATE_STORAGE )
   bool m_useMockSingleton_orig;
   bool m_preventSingletonCreation_orig;
#endif
};

// ------------------------------------------------------------------------------------------------

void UTDemEventMemory::SetUp()
{
   DIA_TR_INF( "dia_UTDemEventMemory::SetUp" );
   m_mockDemTestReport_sp = std::make_shared<MockDemTestReport>();
   m_config_up            = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] );
   m_testObj_sp           = std::make_shared<MockDemEventMemory>( std::move( m_config_up ) );
   ASSERT_NE( nullptr, m_testObj_sp );
   m_testObj_sp->mockAddEventRecords();  // add the records at setup

#if defined( DEFINE_FEATURE_DEM_EVENT_RECORD_IMMEDIATE_STORAGE ) && ( 1 == DEFINE_FEATURE_DEM_EVENT_RECORD_IMMEDIATE_STORAGE )
   m_useMockSingleton_orig         = dia::ukernel::MockApplicationStateManager::useMockSingleton;
   m_preventSingletonCreation_orig = dia::ukernel::MockApplicationStateManager::preventSingletonCreation;

   dia::ukernel::MockApplicationStateManager::useMockSingleton         = true;
   dia::ukernel::MockApplicationStateManager::preventSingletonCreation = true;

   ASSERT_EQ( nullptr, dia::ukernel::getInstanceOfApplicationStateManager() );
#endif
}

// ------------------------------------------------------------------------------------------------

void UTDemEventMemory::TearDown()
{
#if defined( DEFINE_FEATURE_DEM_EVENT_RECORD_IMMEDIATE_STORAGE ) && ( 1 == DEFINE_FEATURE_DEM_EVENT_RECORD_IMMEDIATE_STORAGE )
   dia::ukernel::MockApplicationStateManager::useMockSingleton         = m_useMockSingleton_orig;
   dia::ukernel::MockApplicationStateManager::preventSingletonCreation = m_preventSingletonCreation_orig;
#endif
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Get the number of DTC using status mask
///
/// Expected result:
///    DIA_SUCCESS is returned with valid no of DTC
TEST_F( UTDemEventMemory, processGetNumberOfDTCByStatusMask_SUCCESS )
{
   uint8_t const requestedStatusMask { 0x50U };
   uint32_t      countOfDTC { 0U };
   tDiaResult    retCode { DIA_FAILED };

   // iterate over all EventRecord
   for( auto recIter = m_testObj_sp->mpvecEventRecords.begin(); recIter != m_testObj_sp->mpvecEventRecords.end(); ++recIter )
   {
      auto const eventRecord_p = ( *recIter );

      if( nullptr != eventRecord_p )
      {
         // get trouble code and the status
         DTC const     dtc { eventRecord_p->getDTC() };
         uint8_t const status { eventRecord_p->getMaskedStatus() };

         DIA_TR_INF( "DTC = 0x%08x, DTCStatus = %u ", dtc, status );

         // compare DTC status and the requested statusMask
         if( 0U != ( status & requestedStatusMask ) )
         {
            ++countOfDTC;
            ASSERT_EQ( requestedStatusMask, ( eventRecord_p->getMaskedStatus() ) );
         }
         retCode = DIA_SUCCESS;
      }
   }
   ASSERT_EQ( DIA_SUCCESS, retCode );
   ASSERT_EQ( 4U, countOfDTC );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Get the number of DTC using a invalid status mask
///
/// Expected result:
///    DIA_SUCCESS is returned with no of DTC equaling 0
TEST_F( UTDemEventMemory, processGetNumberOfDTCByStatusMask_ValidStatusMask )
{
   uint8_t const  requestedStatusMask { 0x27U }; //All Failed pending DTC
   uint32_t       countOfDTC { 0U };
   uint32_t const failedDTC { 0x300011U };
   tDiaResult     retCode { DIA_FAILED };

   //Set 1 DTC to failed
   for( auto recIter = m_testObj_sp->mpvecEventRecords.begin(); recIter != m_testObj_sp->mpvecEventRecords.end(); ++recIter )
   {
      auto const eventRecord_p = ( *recIter );

      if( nullptr != eventRecord_p )
      {
         DTC const dtc { eventRecord_p->getDTC() };

         if( dtc == failedDTC )
         {
            ASSERT_EQ( dtc, failedDTC );
            m_testObj_sp->setFailed( eventRecord_p );
            ASSERT_EQ( requestedStatusMask, ( eventRecord_p->getMaskedStatus() ) );
         }
      }
   }

   // iterate over all EventRecord
   for( auto recIter = m_testObj_sp->mpvecEventRecords.begin(); recIter != m_testObj_sp->mpvecEventRecords.end(); ++recIter )
   {
      auto const eventRecord_p = ( *recIter );

      if( nullptr != eventRecord_p )
      {
         // get trouble code and the status
         DTC const     dtc { eventRecord_p->getDTC() };
         uint8_t const status { eventRecord_p->getMaskedStatus() };

         DIA_TR_INF( "DTC = 0x%08x, DTCStatus = %u ", dtc, status );

         // compare DTC status and the requested statusMask
         if( 0U != ( status & requestedStatusMask ) )
         {
            ++countOfDTC;
         }
         retCode = DIA_SUCCESS;
      }
   }
   ASSERT_EQ( DIA_SUCCESS, retCode );
   ASSERT_EQ( 1U, countOfDTC );
}
// ------------------------------------------------------------------------------------------------

/// Description:
///    Get the number of DTC using a invalid status mask
///
/// Expected result:
///    DIA_SUCCESS is returned with no of DTC equaling 0
TEST_F( UTDemEventMemory, processGetNumberOfDTCByStatusMask_InvalidStatusMask )
{
   uint8_t const requestedStatusMask { 0x01U }; //invalid mask, count is 0
   uint32_t      countOfDTC { 0U };
   tDiaResult    retCode { DIA_FAILED };

   // iterate over all EventRecord
   for( auto recIter = m_testObj_sp->mpvecEventRecords.begin(); recIter != m_testObj_sp->mpvecEventRecords.end(); ++recIter )
   {
      auto const eventRecord_p = ( *recIter );

      if( nullptr != eventRecord_p )
      {
         // get trouble code and the status
         DTC const     dtc    = eventRecord_p->getDTC();
         uint8_t const status = eventRecord_p->getMaskedStatus();

         DIA_TR_INF( "DTC = 0x%08x, DTCStatus = %u ", dtc, status );

         // compare DTC status and the requested statusMask
         if( 0U != ( status & requestedStatusMask ) )
         {
            ++countOfDTC;
         }
         retCode = DIA_SUCCESS;
      }
   }
   ASSERT_EQ( DIA_SUCCESS, retCode );
   ASSERT_EQ( 0U, countOfDTC );
}

// ------------------------------------------------------------------------------------------------
/// Description:
///    Get snapshot data by DTC
///
/// Expected result:
///    DIA_SUCCESS is returned along with vector of all snapshot Data
TEST_F( UTDemEventMemory, getSnapshotData_AllSnapShotData )
{
   //TODO: Extend this testcase when snapshot data is available for DTC
   tDiaResult                                       retCode { DIA_E_ITC_IGNORED };
   uint32_t const                                   requestedDTC { 0x300012U };
   uint8_t const                                    recNo { 0xFFU }; //0xFF means AllRecords
   std::vector<std::shared_ptr<SnapshotDataRecord>> snapShotRecordDataVector;

   // iterate over all EventRecord
   for( auto recIter = m_testObj_sp->mpvecEventRecords.begin(); recIter != m_testObj_sp->mpvecEventRecords.end(); ++recIter )
   {
      auto const eventRecord_p = ( *recIter );

      if( nullptr != eventRecord_p )
      {
         // get trouble code
         const DTC dtc = eventRecord_p->getDTC();
         DIA_TR_INF( "DTC = 0x%08x ", dtc );

         // compare DTC status and the requested statusMask
         if( dtc == requestedDTC )
         {
            if( recNo == 0xFFU )
            {
               snapShotRecordDataVector = eventRecord_p->getSnapshotDataRecords();
               retCode                  = DIA_SUCCESS;
            }
         }
      }
   }
   ASSERT_EQ( DIA_SUCCESS, retCode );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Get snapshot data by DTC
///
/// Expected result:
///    DIA_SUCCESS is returned along with vector of snapshot Data matching the recNo
TEST_F( UTDemEventMemory, getSnapshotData_SnapShotDataByRecNo )
{
   //TODO: Extend this testcase when snapshot data is available for DTC
   tDiaResult                                       retCode { DIA_E_ITC_IGNORED };
   uint32_t const                                   requestedDTC { 0x300012U };
   uint8_t const                                    recNo { 0x01U };
   std::vector<std::shared_ptr<SnapshotDataRecord>> snapShotRecordDataVector;

   // iterate over all EventRecord
   for( auto recIter = m_testObj_sp->mpvecEventRecords.begin(); recIter != m_testObj_sp->mpvecEventRecords.end(); ++recIter )
   {
      auto const eventRecord_p = ( *recIter );

      if( nullptr != eventRecord_p )
      {
         // get trouble code
         DTC const dtc = eventRecord_p->getDTC();
         DIA_TR_INF( "DTC = 0x%08x ", dtc );

         // compare DTC status and the requested statusMask
         if( dtc == requestedDTC )
         {
            if( recNo == 0xFFU )
            {
               snapShotRecordDataVector = eventRecord_p->getSnapshotDataRecords();
               retCode                  = DIA_SUCCESS;
            }
            else
            {
               retCode = DIA_SUCCESS;
               // TODO: Uncomment below once records are available
               // Currently records are unavailable and pSnapshotDataRecord is a nullptr
               //               std::shared_ptr<SnapshotDataRecord> pSnapshotDataRecord = eventRecord_p->getSnapshotDataRecord( recNo );
               //               if ( nullptr != pSnapshotDataRecord )
               //               {
               //                  snapShotRecordDataVector.push_back( pSnapshotDataRecord );
               //                  retCode = DIA_SUCCESS;
               //               }
            }
         }
      }
   }
   ASSERT_EQ( DIA_SUCCESS, retCode );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Get snapshot data by DTC
///
/// Expected result:
///    DIA_E_ITC_IGNORED is returned when EventRecord is nullptr
TEST_F( UTDemEventMemory, getSnapshotData_fail_EventRecordIsNullptr )
{
   uint8_t const                                    recNo { 0x01U };
   DTC const                                        dtc { 0x300000U };
   std::vector<std::shared_ptr<SnapshotDataRecord>> snapShotDataRecordVector;

   m_testObj_sp->mockAddNullptrEventRecord();

   EXPECT_EQ( DIA_E_ITC_IGNORED, m_testObj_sp->EventMemory::getSnapshotData( dtc, recNo, snapShotDataRecordVector ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Get snapshot data by DTC
///
/// Expected result:
///    DIA_SUCCESS is returned along with vector of snapshot Data matching the recNo
TEST_F( UTDemEventMemory, getSnapshotData_RecordNumberIsNotFF )
{
   uint8_t const                                    recNo { 0x01U };
   DTC const                                        dtc { 0x300012U };
   std::vector<std::shared_ptr<SnapshotDataRecord>> snapShotDataRecordVector;

   // SnapshotData
   constexpr uint16_t l_DID_1 { 0x1234U };
   constexpr uint8_t  l_DataByte_11 { 1U };
   constexpr uint8_t  l_DataByte_12 { 2U };
   constexpr uint16_t l_DID_2 { 0x5678U };
   constexpr uint8_t  l_DataByte_21 { 3U };
   constexpr uint8_t  l_DataByte_22 { 4U };

   for( auto recIter = m_testObj_sp->m_EventRecords.begin(); recIter != m_testObj_sp->m_EventRecords.end(); ++recIter )
   {
      auto const eventRecord_p = ( *recIter );
      uint8_t    l_SnapshotDataRecordNumberIndex { 0U };
      uint8_t    l_RecordNumber_1 { 0U };

      if( nullptr != eventRecord_p )
      {
         l_SnapshotDataRecordNumberIndex++;
         l_RecordNumber_1++;

         // generate SnapshotDataRecord
         std::shared_ptr<SnapshotDataRecord> l_SnapshotDataRecord = std::make_shared<SnapshotDataRecord>( l_RecordNumber_1 );
         ASSERT_NE( nullptr, l_SnapshotDataRecord );

         // generate SnapshotData 1
         std::unique_ptr<SnapshotData> l_pTestFreezeFrame1 = std::make_unique<SnapshotData>( l_DID_1 );
         l_pTestFreezeFrame1->m_Data.push_back( l_DataByte_11 );
         l_pTestFreezeFrame1->m_Data.push_back( l_DataByte_12 );
         l_SnapshotDataRecord->m_SnapshotDataRepo.push_back( std::move( l_pTestFreezeFrame1 ) );

         // generate SnapshotData 2
         std::unique_ptr<SnapshotData> l_pTestFreezeFrame2 = std::make_unique<SnapshotData>( l_DID_2 );
         l_pTestFreezeFrame2->m_Data.push_back( l_DataByte_21 );
         l_pTestFreezeFrame2->m_Data.push_back( l_DataByte_22 );
         l_SnapshotDataRecord->m_SnapshotDataRepo.push_back( std::move( l_pTestFreezeFrame2 ) );

         // add SnapshotDataRecord into SnapshotDataRecords
         eventRecord_p->m_SnapshotDataRecordNumberIndex                           = l_SnapshotDataRecordNumberIndex;
         eventRecord_p->m_SnapshotDataRecordsMap[l_SnapshotDataRecordNumberIndex] = l_SnapshotDataRecord;
      }
   }

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->EventMemory::getSnapshotData( dtc, recNo, snapShotDataRecordVector ) );

   EXPECT_EQ( 0x01U, snapShotDataRecordVector[0]->m_SnapshotRecordNumber );
   EXPECT_EQ( 0x1234U, snapShotDataRecordVector[0]->m_SnapshotDataRepo[0]->m_DID );
   EXPECT_EQ( 1U, snapShotDataRecordVector[0]->m_SnapshotDataRepo[0]->m_Data[0] );
   EXPECT_EQ( 2U, snapShotDataRecordVector[0]->m_SnapshotDataRepo[0]->m_Data[1] );
   EXPECT_EQ( 0x5678U, snapShotDataRecordVector[0]->m_SnapshotDataRepo[1]->m_DID );
   EXPECT_EQ( 3U, snapShotDataRecordVector[0]->m_SnapshotDataRepo[1]->m_Data[0] );
   EXPECT_EQ( 4U, snapShotDataRecordVector[0]->m_SnapshotDataRepo[1]->m_Data[1] );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Get snapshot data by DTC
///
/// Expected result:
///    DIA_E_NOT_FOUND is returned when recNo does not match snapshot record number
TEST_F( UTDemEventMemory, getSnapshotData_SnapshotDataRecordnotFound_with_invalidRecordNumber )
{
   uint8_t const                                    recNo { 0x10U };
   DTC const                                        dtc { 0x300012U };
   std::vector<std::shared_ptr<SnapshotDataRecord>> snapShotDataRecordVector;

   EXPECT_EQ( DIA_E_NOT_FOUND, m_testObj_sp->EventMemory::getSnapshotData( dtc, recNo, snapShotDataRecordVector ) );
   EXPECT_EQ( 0, snapShotDataRecordVector.size() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Get snapshot data by DTC
///
/// Expected result:
///    DIA_SUCCESS is returned when snapshot Data is nullptr
TEST_F( UTDemEventMemory, getSnapshotData_fail_SnapshotDataRecordIsNullptr )
{
   uint8_t const                                    recNo { 0x01U };
   DTC const                                        dtc { 0x300012U };
   std::vector<std::shared_ptr<SnapshotDataRecord>> snapShotDataRecordVector;
   uint8_t                                          l_SnapshotDataRecordNumberIndex { 0U };

   for( auto recIter = m_testObj_sp->m_EventRecords.begin(); recIter != m_testObj_sp->m_EventRecords.end(); ++recIter )
   {
      auto const eventRecord_p = ( *recIter );

      if( nullptr != eventRecord_p )
      {
         l_SnapshotDataRecordNumberIndex++;

         std::shared_ptr<SnapshotDataRecord> l_SnapshotDataRecord;

         // add SnapshotDataRecord into SnapshotDataRecords
         eventRecord_p->m_SnapshotDataRecordNumberIndex                           = l_SnapshotDataRecordNumberIndex;
         eventRecord_p->m_SnapshotDataRecordsMap[l_SnapshotDataRecordNumberIndex] = l_SnapshotDataRecord;
      }
   }

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->EventMemory::getSnapshotData( dtc, recNo, snapShotDataRecordVector ) );
   EXPECT_EQ( 0, snapShotDataRecordVector.size() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Get Extended data by DTC
///
/// Expected result:
///    DIA_SUCCESS is returned along with vector of all Extended Data
TEST_F( UTDemEventMemory, getExtendedData_AllExtendedData )
{
   tDiaResult                                       retCode { DIA_E_ITC_IGNORED };
   uint32_t const                                   requestedDTC { 0x300012U };
   std::vector<std::shared_ptr<ExtendedDataRecord>> extendedRecordDataVector;

   // iterate over all EventRecord
   for( auto recIter = m_testObj_sp->mpvecEventRecords.begin(); recIter != m_testObj_sp->mpvecEventRecords.end(); ++recIter )
   {
      auto const eventRecord_p = ( *recIter );

      if( nullptr != eventRecord_p )
      {
         // get trouble code
         const DTC dtc = eventRecord_p->getDTC();
         DIA_TR_INF( "DTC = 0x%08x ", dtc );

         // compare DTC status and the requested statusMask
         if( dtc == requestedDTC )
         {
            extendedRecordDataVector = eventRecord_p->getExtendedDataRecords();
            retCode                  = DIA_SUCCESS;
         }
      }
   }
   ASSERT_EQ( DIA_SUCCESS, retCode );
   EXPECT_EQ( 0U, extendedRecordDataVector.size() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Get Extended data by DTC
///
/// Expected result:
///    DIA_SUCCESS is returned along with vector of Extended Data matching the recNo
TEST_F( UTDemEventMemory, getExtendedData_ExtendedDataByRecNo )
{
   tDiaResult                                       retCode { DIA_E_ITC_IGNORED };
   uint32_t const                                   requestedDTC { 0x300012U };
   std::vector<std::shared_ptr<ExtendedDataRecord>> extendedRecordDataVector;

   // iterate over all EventRecord
   for( auto recIter = m_testObj_sp->mpvecEventRecords.begin(); recIter != m_testObj_sp->mpvecEventRecords.end(); ++recIter )
   {
      auto const eventRecord_p = ( *recIter );

      if( nullptr != eventRecord_p )
      {
         // get trouble code
         DTC const dtc = eventRecord_p->getDTC();
         DIA_TR_INF( "DTC = 0x%08x ", dtc );

         // compare DTC status and the requested statusMask
         if( dtc == requestedDTC )
         {
            retCode = DIA_SUCCESS;
         }
      }
   }
   ASSERT_EQ( DIA_SUCCESS, retCode );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Get Extended data by DTC
///
/// Expected result:
///    DIA_E_ITC_IGNORED is returned when EventRecord is nullptr
TEST_F( UTDemEventMemory, getExtendedData_fail_EventRecordIsNullptr )
{
   uint8_t const                                    recNo { 0x01U };
   DTC const                                        dtc { 0x300000U };
   std::vector<std::shared_ptr<ExtendedDataRecord>> extendedRecordDataVector;

   m_testObj_sp->mockAddNullptrEventRecord();

   EXPECT_EQ( DIA_E_ITC_IGNORED, m_testObj_sp->EventMemory::getExtendedData( dtc, recNo, extendedRecordDataVector ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Get Extended data by DTC
///
/// Expected result:
///    DIA_SUCCESS is returned along with vector of Extended Data matching the recNo
TEST_F( UTDemEventMemory, getExtendedData_RecordNumberIsNotFF )
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
   {
      uint8_t const                                    recNo { 0x01U };
      DTC const                                        dtc { 0x300012U };
      std::vector<std::shared_ptr<ExtendedDataRecord>> extendedRecordDataVector;

      // ExtendedData
      constexpr uint8_t dataByte_11 { 1U };
      constexpr uint8_t dataByte_12 { 2U };
      constexpr uint8_t dataByte_13 { 3U };
      constexpr uint8_t dataByte_14 { 4U };
      constexpr uint8_t dataByte_15 { 5U };

      for( auto recIter = m_testObj_sp->m_EventRecords.begin(); recIter != m_testObj_sp->m_EventRecords.end(); ++recIter )
      {
         auto const eventRecord_p = ( *recIter );
         uint8_t    extendedDataRecordNumberIndex { 0U };
         uint8_t    recordNumber_1 { 0U };

         if( nullptr != eventRecord_p )
         {
            ++extendedDataRecordNumberIndex;
            ++recordNumber_1;

            // generate ExtendedDataRecord
            std::shared_ptr<ExtendedDataRecord> extendedDataRecord { std::make_shared<ExtendedDataRecord>( recordNumber_1 ) };
            ASSERT_NE( nullptr, extendedDataRecord );

            // generate ExtendedData 1
            std::unique_ptr<ExtendedData> pTestExtendedData1 { std::make_unique<ExtendedData>() };
            pTestExtendedData1->m_Data.push_back( dataByte_11 );
            pTestExtendedData1->m_Data.push_back( dataByte_12 );
            pTestExtendedData1->m_Data.push_back( dataByte_13 );
            pTestExtendedData1->m_Data.push_back( dataByte_14 );
            pTestExtendedData1->m_Data.push_back( dataByte_15 );
            extendedDataRecord->m_ExtendedDataRepo.push_back( std::move( pTestExtendedData1 ) );

            // add ExtendedDataRecord into ExtendedDataRecords
            eventRecord_p->m_ExtendedDataRecordNumberIndex                         = extendedDataRecordNumberIndex;
            eventRecord_p->m_ExtendedDataRecordsMap[extendedDataRecordNumberIndex] = extendedDataRecord;
         }
      }

      if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_DATA_V1 )
      {
         EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->EventMemory::getExtendedData( dtc, recNo, extendedRecordDataVector ) );
         EXPECT_EQ( 1U, extendedRecordDataVector.size() );
      }
      else
      {
         EXPECT_EQ( DIA_E_NOT_FOUND, m_testObj_sp->EventMemory::getExtendedData( dtc, recNo, extendedRecordDataVector ) );
         EXPECT_EQ( 0U, extendedRecordDataVector.size() );
      }
   }
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Get Extended data by DTC
///
/// Expected result:
///    DIA_SUCCESS is returned along with vector of Extended Data matching the recNo
TEST_F( UTDemEventMemory, getExtendedData_RecordNumberIsNotFF_AgingNotAllowed_AgingThresholdNot0 )
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
   {
      uint8_t const                                    recNo { 0x01U };
      DTC const                                        dtc { 0x300013U };
      std::vector<std::shared_ptr<ExtendedDataRecord>> extendedRecordDataVector;

      // ExtendedData
      constexpr uint8_t dataByte_11 { 1U };
      constexpr uint8_t dataByte_12 { 2U };
      constexpr uint8_t dataByte_13 { 3U };
      constexpr uint8_t dataByte_14 { 4U };
      constexpr uint8_t dataByte_15 { 5U };

      for( auto recIter = m_testObj_sp->m_EventRecords.begin(); recIter != m_testObj_sp->m_EventRecords.end(); ++recIter )
      {
         auto const eventRecord_p = ( *recIter );
         uint8_t    extendedDataRecordNumberIndex { 0U };
         uint8_t    recordNumber_1 { 0U };

         if( nullptr != eventRecord_p )
         {
            ++extendedDataRecordNumberIndex;
            ++recordNumber_1;

            // generate ExtendedDataRecord
            std::shared_ptr<ExtendedDataRecord> extendedDataRecord { std::make_shared<ExtendedDataRecord>( recordNumber_1 ) };
            ASSERT_NE( nullptr, extendedDataRecord );

            // generate ExtendedData 1
            std::unique_ptr<ExtendedData> pTestExtendedData1 { std::make_unique<ExtendedData>() };
            pTestExtendedData1->m_Data.push_back( dataByte_11 );
            pTestExtendedData1->m_Data.push_back( dataByte_12 );
            pTestExtendedData1->m_Data.push_back( dataByte_13 );
            pTestExtendedData1->m_Data.push_back( dataByte_14 );
            pTestExtendedData1->m_Data.push_back( dataByte_15 );
            extendedDataRecord->m_ExtendedDataRepo.push_back( std::move( pTestExtendedData1 ) );

            // add ExtendedDataRecord into ExtendedDataRecords
            eventRecord_p->m_ExtendedDataRecordNumberIndex                         = extendedDataRecordNumberIndex;
            eventRecord_p->m_ExtendedDataRecordsMap[extendedDataRecordNumberIndex] = extendedDataRecord;
         }
      }

      if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_DATA_V1 )
      {
         EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->EventMemory::getExtendedData( dtc, recNo, extendedRecordDataVector ) );
         EXPECT_EQ( 1U, extendedRecordDataVector.size() );
      }
      else
      {
         EXPECT_EQ( DIA_E_NOT_FOUND, m_testObj_sp->EventMemory::getExtendedData( dtc, recNo, extendedRecordDataVector ) );
         EXPECT_EQ( 0U, extendedRecordDataVector.size() );
      }
   }
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Get Extended data by DTC
///
/// Expected result:
///    DIA_SUCCESS is returned along with vector of Extended Data matching the recNo
TEST_F( UTDemEventMemory, getExtendedData_RecordNumberIsFF )
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
   {
      uint8_t const                                    recNo { 0xFFU };
      DTC const                                        dtc { 0x300002U };
      std::vector<std::shared_ptr<ExtendedDataRecord>> extendedRecordDataVector;

      // ExtendedData
      constexpr uint8_t dataByte_11 { 1U };
      constexpr uint8_t dataByte_12 { 2U };
      constexpr uint8_t dataByte_13 { 3U };
      constexpr uint8_t dataByte_14 { 4U };
      constexpr uint8_t dataByte_15 { 5U };

      for( auto recIter = m_testObj_sp->m_EventRecords.begin(); recIter != m_testObj_sp->m_EventRecords.end(); ++recIter )
      {
         auto const eventRecord_p = ( *recIter );
         uint8_t    extendedDataRecordNumberIndex { 0U };
         uint8_t    recordNumber_1 { 0U };

         if( nullptr != eventRecord_p )
         {
            ++extendedDataRecordNumberIndex;
            ++recordNumber_1;

            // generate ExtendedDataRecord
            std::shared_ptr<ExtendedDataRecord> extendedDataRecord { std::make_shared<ExtendedDataRecord>( recordNumber_1 ) };
            ASSERT_NE( nullptr, extendedDataRecord );

            // generate ExtendedData 1
            std::unique_ptr<ExtendedData> pTestExtendedData1 { std::make_unique<ExtendedData>() };
            pTestExtendedData1->m_Data.push_back( dataByte_11 );
            pTestExtendedData1->m_Data.push_back( dataByte_12 );
            pTestExtendedData1->m_Data.push_back( dataByte_13 );
            pTestExtendedData1->m_Data.push_back( dataByte_14 );
            pTestExtendedData1->m_Data.push_back( dataByte_15 );
            extendedDataRecord->m_ExtendedDataRepo.push_back( std::move( pTestExtendedData1 ) );

            // add ExtendedDataRecord into ExtendedDataRecords
            eventRecord_p->m_ExtendedDataRecordNumberIndex                         = extendedDataRecordNumberIndex;
            eventRecord_p->m_ExtendedDataRecordsMap[extendedDataRecordNumberIndex] = extendedDataRecord;
         }
      }

      EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->EventMemory::getExtendedData( dtc, recNo, extendedRecordDataVector ) );
      EXPECT_EQ( 1U, extendedRecordDataVector.size() );
   }
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Get Extended data by DTC
///
/// Expected result:
///    DIA_E_NOT_FOUND is returned when recNo does not match Extended record number
TEST_F( UTDemEventMemory, getExtendedData_ExtendedDataRecordnotFound_with_invalidRecordNumber )
{
   uint8_t const                                    recNo { 0x10U };
   DTC const                                        dtc { 0x300012U };
   std::vector<std::shared_ptr<ExtendedDataRecord>> extendedRecordDataVector;

   EXPECT_EQ( DIA_E_NOT_FOUND, m_testObj_sp->EventMemory::getExtendedData( dtc, recNo, extendedRecordDataVector ) );
   EXPECT_EQ( 0U, extendedRecordDataVector.size() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Get Extended data by DTC
///
/// Expected result:
///    DIA_SUCCESS is returned when Extended Data is nullptr
TEST_F( UTDemEventMemory, getExtendedData_fail_ExtendedDataRecordIsNullptr )
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
   {
      uint8_t const                                    recNo { 0x01U };
      DTC const                                        dtc { 0x300012U };
      std::vector<std::shared_ptr<ExtendedDataRecord>> extendedRecordDataVector;
      uint8_t                                          extendedDataRecordNumberIndex { 0U };

      for( auto recIter = m_testObj_sp->m_EventRecords.begin(); recIter != m_testObj_sp->m_EventRecords.end(); ++recIter )
      {
         auto const eventRecord_p = ( *recIter );

         if( nullptr != eventRecord_p )
         {
            ++extendedDataRecordNumberIndex;

            std::shared_ptr<ExtendedDataRecord> extendedDataRecord { nullptr };

            // add ExtendedDataRecord into ExtendedDataRecords
            eventRecord_p->m_ExtendedDataRecordNumberIndex                         = extendedDataRecordNumberIndex;
            eventRecord_p->m_ExtendedDataRecordsMap[extendedDataRecordNumberIndex] = extendedDataRecord;
         }
         else
         {
            DIA_TR_WRN( "eventRecord_p is a nullptr" );
         }
      }

      if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_DATA_V1 )
      {
         EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->EventMemory::getExtendedData( dtc, recNo, extendedRecordDataVector ) );
      }
      else
      {
         EXPECT_EQ( DIA_E_NOT_FOUND, m_testObj_sp->EventMemory::getExtendedData( dtc, recNo, extendedRecordDataVector ) );
      }
      EXPECT_EQ( 0U, extendedRecordDataVector.size() );
   }
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Get the status using DTC
///
/// Expected result:
///    DIA_SUCCESS is returned with a valid Status
TEST_F( UTDemEventMemory, getStatusByDTC_SUCCESS )
{
   uint32_t const requestedDTC { 0x300012U };
   uint8_t        status { 0x0U };
   tDiaResult     retCode { DIA_E_ITC_IGNORED };

   // iterate over all EventRecord
   for( auto recIter = m_testObj_sp->mpvecEventRecords.begin(); recIter != m_testObj_sp->mpvecEventRecords.end(); ++recIter )
   {
      auto const eventRecord_p = ( *recIter );

      if( nullptr != eventRecord_p )
      {
         // get trouble code depending on mode
         const DTC dtc = eventRecord_p->getDTC();
         const ITC itc = eventRecord_p->getITC();

         if( dtc == requestedDTC )
         {
            status = eventRecord_p->getMaskedStatus();
            DIA_TR_INF( "getStatusByDTC => DTC = 0x%06x, ITC = 0x%04x, Status = 0x%02x", dtc, itc, status );
            retCode = DIA_SUCCESS;
            break;
         }
      }
   }
   ASSERT_EQ( DIA_SUCCESS, retCode );
   ASSERT_NE( 0U, status );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Get the status using an invalid DTC
///
/// Expected result:
///    DIA_E_ITC_IGNORED is returned with an invalid Status
TEST_F( UTDemEventMemory, getStatusByDTC_ITC_IGNORED )
{
   uint32_t const requestedDTC { 0x300018U }; // DTC not in the list
   uint8_t        status { 0 };
   tDiaResult     retCode { DIA_E_ITC_IGNORED };

   // iterate over all EventRecord
   for( auto recIter = m_testObj_sp->mpvecEventRecords.begin(); recIter != m_testObj_sp->mpvecEventRecords.end(); ++recIter )
   {
      auto const eventRecord_p = ( *recIter );

      if( nullptr != eventRecord_p )
      {
         // get trouble code depending on mode
         const DTC dtc = eventRecord_p->getDTC();
         const ITC itc = eventRecord_p->getITC();

         if( dtc == requestedDTC )
         {
            status = eventRecord_p->getMaskedStatus();
            DIA_TR_INF( "getStatusByDTC => DTC = 0x%06x, ITC = 0x%04x, Status = 0x%02x", dtc, itc, status );
            retCode = DIA_SUCCESS;
            break;
         }
      }
   }
   ASSERT_EQ( DIA_E_ITC_IGNORED, retCode );
   ASSERT_EQ( 0, status );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Get the status using an invalid DTC
///
/// Expected result:
///    DIA_E_ITC_IGNORED is returned with an invalid Status
TEST_F( UTDemEventMemory, getStatusByDTC_fail_EventRecordIsNullptr )
{
   DTC const dtc { 0x300000U };
   uint8_t   maskedStatus { 0 };

   m_testObj_sp->mockAddNullptrEventRecord();

   EXPECT_EQ( DIA_E_ITC_IGNORED, m_testObj_sp->EventMemory::getStatusByDTC( dtc, maskedStatus ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Get the status using ITC
///
/// Expected result:
///    DIA_SUCCESS is returned with a valid Status
TEST_F( UTDemEventMemory, getStatusByITC_SUCCESS )
{
   uint32_t const requestedITC { 0x00000003U };
   uint8_t        status { 0 };
   tDiaResult     retCode { DIA_E_ITC_IGNORED };

   // iterate over all EventRecord
   for( auto recIter = m_testObj_sp->mpvecEventRecords.begin(); recIter != m_testObj_sp->mpvecEventRecords.end(); ++recIter )
   {
      auto const eventRecord_p = ( *recIter );

      if( nullptr != eventRecord_p )
      {
         // get trouble code depending on mode
         const DTC dtc = eventRecord_p->getDTC();
         const ITC itc = eventRecord_p->getITC();

         if( itc == requestedITC )
         {
            status = eventRecord_p->getMaskedStatus();
            DIA_TR_INF( "getStatusByITC => DTC = 0x%06x, ITC = 0x%04x, Status = 0x%02x", dtc, itc, status );
            retCode = DIA_SUCCESS;
            break;
         }
      }
   }
   ASSERT_EQ( DIA_SUCCESS, retCode );
   ASSERT_NE( 0, status );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Get the status using an invalid ITC
///
/// Expected result:
///    DIA_E_ITC_IGNORED is returned with an invalid Status
TEST_F( UTDemEventMemory, getStatusByITC_ITC_IGNORED )
{
   uint32_t const requestedITC { 0x00000100U }; // ITC not in the list
   uint8_t        status { 0 };
   tDiaResult     retCode { DIA_E_ITC_IGNORED };

   // iterate over all EventRecord
   for( auto recIter = m_testObj_sp->mpvecEventRecords.begin(); recIter != m_testObj_sp->mpvecEventRecords.end(); ++recIter )
   {
      auto const eventRecord_p = ( *recIter );

      if( nullptr != eventRecord_p )
      {
         // get trouble code depending on mode
         const DTC dtc = eventRecord_p->getDTC();
         const ITC itc = eventRecord_p->getITC();

         if( itc == requestedITC )
         {
            status = eventRecord_p->getMaskedStatus();
            DIA_TR_INF( "getStatusByITC => DTC = 0x%06x, ITC = 0x%04x, Status = 0x%02x", dtc, itc, status );
            retCode = DIA_SUCCESS;
            break;
         }
      }
   }
   ASSERT_EQ( DIA_E_ITC_IGNORED, retCode );
   ASSERT_EQ( 0, status );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, clearAll )
{
   uint8_t const expectedStatus       = 0x50U;
   uint8_t       actualStatusFromTest = 0x00U;
   tDiaResult    getStatusByDTCResult = DIA_FAILED;

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->clear( DEM_CLEAR_ALL_DTC ) );
   DIA_TR_INF( "Check if DTC list is cleared" );
   uint32_t recCount = 0U;

   for( auto recIter = m_testObj_sp->mpvecEventRecords.begin(); recIter != m_testObj_sp->mpvecEventRecords.end(); ++recIter )
   {
      recCount++;
      DIA_TR_INF( "Test record:%d", recCount );
      auto const eventRecord_p = ( *recIter );

      if( nullptr != eventRecord_p )
      {
         getStatusByDTCResult = m_testObj_sp->EventMemory::getStatusByDTC( eventRecord_p->getDTC(), actualStatusFromTest ); // check for each DTC in test list

         if( DIA_SUCCESS == getStatusByDTCResult )
         {
            ASSERT_EQ( expectedStatus, actualStatusFromTest );
         }
      }//
   }   // for loop over no of test records
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, clearByMask_Success )
{
   uint32_t const                                  dtcMask { 0x50U };
   std::vector<std::shared_ptr<const EventRecord>> pvecEventRecords;

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->clearByMask( dtcMask, pvecEventRecords ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, clearByMask )
{
   uint32_t const dtcMask              = 0x3000FFU; // mask to check for list of DTC that satisfy the mask
   uint8_t const  expectedStatus       = 0x50U;
   uint8_t        actualStatusFromTest = 0x00U;
   tDiaResult     getStatusByDTCResult = DIA_FAILED;

   if( FeatureToggle::FEATURE_DEM_EVENT_MEMORY_DISABLE_CLEAR_DTC_BY_MASK )
   {
      ASSERT_EQ( DIA_E_OUT_OF_RANGE, m_testObj_sp->clear( dtcMask ) );  //group of dtcs
      ASSERT_EQ( DIA_E_OUT_OF_RANGE, m_testObj_sp->clear( 0xFFFFFE ) ); //Restricted group of dtc
      ASSERT_EQ( DIA_E_OUT_OF_RANGE, m_testObj_sp->clear( 0xABCDEF ) ); //single dtc
   }
   else
   {
      ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->clear( dtcMask ) );
      DIA_TR_INF( "Check if DTC list is cleared" );

      for( auto recIter = m_testObj_sp->mpvecEventRecords.begin(); recIter != m_testObj_sp->mpvecEventRecords.end(); ++recIter )
      {
         auto eventRecord_p = ( *recIter );

         if( nullptr != eventRecord_p )
         {
            const DTC dtc = eventRecord_p->getDTC();

            if( ( dtc & dtcMask ) == dtc )
            {
               DIA_TR_INF( "Test record with DTC mask %d", dtc );
               getStatusByDTCResult = m_testObj_sp->EventMemory::getStatusByDTC( dtc, actualStatusFromTest );

               if( DIA_SUCCESS == getStatusByDTCResult )
               {
                  ASSERT_EQ( expectedStatus, actualStatusFromTest );
               }
            } // check status of only DTC matching the mask
         }    //
      }       // for loop over no of test records
   }
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, operationCycleStart )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->processOperationCycleStart() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, operationCycleEnd )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->processOperationCycleEnd( 0U ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, setUp )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, addEventRecords )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->mockAddEventRecords() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Get number of EventRecords.
///
/// Expected result:
///    Should be 4 since we added 4 EventRecords at SetUp.
TEST_F( UTDemEventMemory, getNumOfEventRecords )
{
   ASSERT_EQ( 4U, m_testObj_sp->getNumOfEventRecords() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, checkAndNotifyStatusChange )
{
   ASSERT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemEventStatusListener, IDemEventStatusNotifier>() ) );
   IMockDemEventStatusListener mockDemEventStatusListener;

   ASSERT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemEventStatusListener>( &mockDemEventStatusListener ) );

   // add a dummy event record
   std::shared_ptr<MockDemEventRecord> l_testEventRecord { std::make_shared<MockDemEventRecord>( m_testObj_sp, 0U, 0U ) };

   m_testObj_sp->EventMemory::saveChangedEventRecords( l_testEventRecord );
   ASSERT_NE( 0U, m_testObj_sp->EventMemory::getNumOfChangedRecords() ); // expect that the number of changed records is not zero
   ASSERT_TRUE( m_testObj_sp->EventMemory::isDirty() );                  // expect that the dirty flag was set

   // test method
   EXPECT_CALL( mockDemEventStatusListener, onSendChangedEventRecords( 1U, testing::An<std::vector<std::shared_ptr<EventRecord>> const&>() ) ).Times( 1 );
   m_testObj_sp->EventMemory::checkAndNotifyStatusChange();  // To check if Listener is called on Status change when a record is dirty

   // post check
   EXPECT_EQ( 0U, m_testObj_sp->EventMemory::getNumOfChangedRecords() ); // expect that the changed records were reset
   EXPECT_FALSE( m_testObj_sp->EventMemory::isDirty() );                 // expect that the dirty flag was reset

   ASSERT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemEventStatusListener>( &mockDemEventStatusListener ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, setControlDTC_Disable )
{
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemEventMemoryListener, IDemEventMemoryNotifier>() ) );
   IMockDemEventMemoryListener mockDemEventMemoryListener;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemEventMemoryListener>( &mockDemEventMemoryListener ) );

   EXPECT_CALL( mockDemEventMemoryListener, onSetControlDTC( m_testObj_sp->EventMemory::getMemoryID(), DTC_CONTROL_OFF, DTC_CONTROL_ON ) ).Times( 1 );
   m_testObj_sp->EventMemory::setControlDTC( DTC_CONTROL_OFF ); // set control DTC to off

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemEventMemoryListener>( &mockDemEventMemoryListener ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, setControlDTC_Reenable )
{
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemEventMemoryListener, IDemEventMemoryNotifier>() ) );
   IMockDemEventMemoryListener mockDemEventMemoryListener;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemEventMemoryListener>( &mockDemEventMemoryListener ) );

   EXPECT_CALL( mockDemEventMemoryListener, onSetControlDTC( m_testObj_sp->EventMemory::getMemoryID(), DTC_CONTROL_OFF, DTC_CONTROL_ON ) ).Times( 1 );
   m_testObj_sp->EventMemory::setControlDTC( DTC_CONTROL_OFF ); // set control DTC to off

   EXPECT_CALL( mockDemEventMemoryListener, onSetControlDTC( m_testObj_sp->EventMemory::getMemoryID(), DTC_CONTROL_ON, DTC_CONTROL_OFF ) ).Times( 1 );
   m_testObj_sp->EventMemory::setControlDTC( DTC_CONTROL_ON ); // Reenable control DTC

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemEventMemoryListener>( &mockDemEventMemoryListener ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, processTestReport_nullptr )
{
   std::shared_ptr<const MockDemTestReport> l_testReport { nullptr };

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_sp->processTestReport( l_testReport ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, processTestReport_ITC_IGNORED )
{
   ITC              l_itc { 0 };
   TestReportStatus l_status { dem::TestReportStatus::PASSED };

   std::shared_ptr<const MockDemTestReport> l_testReport { nullptr };

   l_testReport = std::make_shared<MockDemTestReport>( l_itc, l_status );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );

   ASSERT_EQ( DIA_E_ITC_IGNORED, m_testObj_sp->processTestReport( l_testReport ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, processTestReport_PASSED )
{
   ITC              itc { 0x00000001U };
   TestReportStatus status { dem::TestReportStatus::PASSED };

   std::shared_ptr<const MockDemTestReport> testReport_sp { std::make_shared<MockDemTestReport>( itc, status ) };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->processTestReport( testReport_sp ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, processTestReport_PREPASSED )
{
   ITC              l_itc { 0x00000001U };
   TestReportStatus l_status { dem::TestReportStatus::PREPASSED };

   std::shared_ptr<const MockDemTestReport> l_testReport { nullptr };

   l_testReport = std::make_shared<MockDemTestReport>( l_itc, l_status );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->processTestReport( l_testReport ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, processTestReport_FAILED )
{
   ITC              l_itc { 0x00000001U };
   TestReportStatus l_status { dem::TestReportStatus::FAILED };

   std::shared_ptr<const MockDemTestReport> l_testReport { nullptr };

   l_testReport = std::make_shared<MockDemTestReport>( l_itc, l_status );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->processTestReport( l_testReport ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, processTestReport_PREFAILED )
{
   ITC              l_itc { 0x00000001U };
   TestReportStatus l_status { dem::TestReportStatus::PREFAILED };

   std::shared_ptr<const MockDemTestReport> l_testReport { nullptr };

   l_testReport = std::make_shared<MockDemTestReport>( l_itc, l_status );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->processTestReport( l_testReport ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, processTestReport_RESETTESTFAIL )
{
   ITC              l_itc { 0x00000001U };
   TestReportStatus l_status { dem::TestReportStatus::RESETTESTFAIL };

   std::shared_ptr<const MockDemTestReport> l_testReport { nullptr };

   l_testReport = std::make_shared<MockDemTestReport>( l_itc, l_status );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->processTestReport( l_testReport ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, saveChangedEventRecords_nullptr )
{
   std::shared_ptr<MockDemEventRecord> l_testEventRecord { nullptr };

   ASSERT_EQ( 0U, m_testObj_sp->getNumOfChangedRecords() );
   m_testObj_sp->saveChangedEventRecords( l_testEventRecord );
   // since we omit adding a nullptr this should be 0
   ASSERT_EQ( 0U, m_testObj_sp->getNumOfChangedRecords() );
}

// ------------------------------------------------------------------------------------------------

//! Handle nullptr as test report
//! since it is a FSM method we can not check anything, just to went through for coverage
TEST_F( UTDemEventMemory, vFsmUpdateStatus )
{
   m_testObj_sp->vFsmUpdateStatus( nullptr );
}

// ------------------------------------------------------------------------------------------------

//! Handle FSM calls
//! since it is a FSM method we can not check anything, just to went through for coverage
TEST_F( UTDemEventMemory, vFsmSnapshotDataTimeoutCollecting )
{
   m_testObj_sp->vFsmSnapshotDataTimeoutCollecting( nullptr );
}

// ------------------------------------------------------------------------------------------------

//! Handle FSM calls
//! since it is a FSM method we can not check anything, just to went through for coverage
TEST_F( UTDemEventMemory, vFsmExtendedDataStartCollecting )
{
   m_testObj_sp->vFsmExtendedDataStartCollecting( nullptr );
}

// ------------------------------------------------------------------------------------------------

//! Handle FSM calls
//! since it is a FSM method we can not check anything, just to went through for coverage
TEST_F( UTDemEventMemory, vFsmExtendedDataStopCollecting )
{
   m_testObj_sp->vFsmExtendedDataStopCollecting( nullptr );
}

// ------------------------------------------------------------------------------------------------

//! Handle FSM calls
//! since it is a FSM method we can not check anything, just to went through for coverage
TEST_F( UTDemEventMemory, vFsmExtendedDataTimeoutCollecting )
{
   m_testObj_sp->vFsmExtendedDataTimeoutCollecting( nullptr );
}

// ------------------------------------------------------------------------------------------------

//! Handle FSM calls
//! since it is a FSM method we can not check anything as return
TEST_F( UTDemEventMemory, vFsmPersistEventMemory )
{
   m_testObj_sp->resetPersistToNonDirty();
   ASSERT_EQ( false, m_testObj_sp->isPersistDirty() );

   m_testObj_sp->vFsmPersistEventMemory( nullptr );
   ASSERT_EQ( false, m_testObj_sp->isPersistDirty() );

   m_testObj_sp->setPersistToDirty();
   ASSERT_EQ( true, m_testObj_sp->isPersistDirty() );

   m_testObj_sp->vFsmPersistEventMemory( nullptr );
   ASSERT_EQ( false, m_testObj_sp->isPersistDirty() );
}

// ------------------------------------------------------------------------------------------------

//! Handle FSM calls
//! since it is a FSM method we can not check anything, just to went through for coverage
TEST_F( UTDemEventMemory, extendedDataCollected )
{
   m_testObj_sp->extendedDataCollected();
}

// ------------------------------------------------------------------------------------------------

//! Handle FSM calls
//! since it is a FSM method we can not check anything, just to went through for coverage
TEST_F( UTDemEventMemory, snapshotDataCollected )
{
   m_testObj_sp->snapshotDataCollected();
}


// ------------------------------------------------------------------------------------------------

//! Handle FSM calls
//! since it is a FSM method we can not check anything, just to went through for coverage
TEST_F( UTDemEventMemory, vOnTimerElapsed )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );
   m_testObj_sp->vFsmSnapshotDataStartCollecting( nullptr );
   m_testObj_sp->vOnTimerElapsed( 1 );
   m_testObj_sp->vOnTimerElapsed( m_testObj_sp->getTimerIdSnapshotData() );
   m_testObj_sp->vOnTimerElapsed( m_testObj_sp->getTimerIdExtendedData() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, saveChangedEventRecords_1 )
{
   std::shared_ptr<MockDemEventRecord> l_testEventRecord { nullptr };

   l_testEventRecord = std::make_shared<MockDemEventRecord>( m_testObj_sp, 0U, 0U );

   ASSERT_EQ( 0U, m_testObj_sp->getNumOfChangedRecords() );
   m_testObj_sp->saveChangedEventRecords( l_testEventRecord );
   ASSERT_EQ( 1U, m_testObj_sp->getNumOfChangedRecords() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, readByStatusMask_1 )
{
   const uint8_t         statusMask { 0XFFU };
   std::list<ReadResult> resultList;

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->readByStatusMask( statusMask, resultList ) );
   ASSERT_EQ( m_MemoryData.m_MockEventRecordDefinitionTable.size(), resultList.size() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->readByStatusMask( statusMask, resultList ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, readByStatusMask_fail_EventRecordIsNullptr )
{
   const uint8_t         statusMask { 0XFFU };
   std::list<ReadResult> resultList;

   m_testObj_sp->mockAddNullptrEventRecord();

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->readByStatusMask( statusMask, resultList ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, readByStatusMask_DTCIsFFFFFF )
{
   std::shared_ptr<MockDemEventMemory>              spTestObj { nullptr };
   std::unique_ptr<MockDemEventMemoryConfiguration> upConfig;

   upConfig  = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[2] );
   spTestObj = std::make_shared<MockDemEventMemory>( std::move( upConfig ) );
   spTestObj->mockAddEventRecords();  // add the records at setup

   const uint8_t         statusMask { 0XFFU };
   std::list<ReadResult> resultList;

   ASSERT_EQ( DIA_SUCCESS, spTestObj->readByStatusMask( statusMask, resultList ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, readSupportedDTC_success )
{
   std::list<ReadResult> resultList;

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->readSupportedDTC( resultList ) );
   ASSERT_EQ( m_MemoryData.m_MockEventRecordDefinitionTable.size(), resultList.size() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->readSupportedDTC( resultList ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, readSupportedDTC_fail_EventRecordIsNullptr )
{
   std::list<ReadResult> resultList;

   m_testObj_sp->mockAddNullptrEventRecord();

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->readSupportedDTC( resultList ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, readSupportedDTC_DTCIsFFFFFF )
{
   std::shared_ptr<MockDemEventMemory>              spTestObj { nullptr };
   std::unique_ptr<MockDemEventMemoryConfiguration> upConfig;

   upConfig  = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[2] );
   spTestObj = std::make_shared<MockDemEventMemory>( std::move( upConfig ) );
   spTestObj->mockAddEventRecords();  // add the records at setup

   std::list<ReadResult> resultList;

   ASSERT_EQ( DIA_SUCCESS, spTestObj->readSupportedDTC( resultList ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, setPrefailed )
{
   std::shared_ptr<MockDemEventRecord> l_testEventRecord { nullptr };

   m_testObj_sp->setPrefailed( l_testEventRecord );

   l_testEventRecord = std::make_shared<NiceMock<MockDemEventRecord>>( m_testObj_sp, 0x00U, 0x00U );

   ASSERT_FALSE( l_testEventRecord->isActive() );
   m_testObj_sp->setPrefailed( l_testEventRecord );
   // since we use default debounce strategy a prefail is a direct fail
   ASSERT_TRUE( l_testEventRecord->isActive() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, setFailed )
{
   std::shared_ptr<MockDemEventRecord> l_testEventRecord { nullptr };

   m_testObj_sp->setFailed( l_testEventRecord );

   l_testEventRecord = std::make_shared<NiceMock<MockDemEventRecord>>( m_testObj_sp, 0x00U, 0x00U );

   ASSERT_FALSE( l_testEventRecord->isActive() );
   m_testObj_sp->setFailed( l_testEventRecord );
   ASSERT_TRUE( l_testEventRecord->isActive() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, setPrepassed )
{
   std::shared_ptr<MockDemEventRecord> l_testEventRecord { nullptr };

   m_testObj_sp->setPrepassed( l_testEventRecord );

   l_testEventRecord = std::make_shared<NiceMock<MockDemEventRecord>>( m_testObj_sp, 0x00U, 0x00U );

   ASSERT_FALSE( l_testEventRecord->isActive() );
   // set to failed
   m_testObj_sp->setFailed( l_testEventRecord );
   ASSERT_TRUE( l_testEventRecord->isActive() );
   // set to pass (revert fail)
   m_testObj_sp->setPrepassed( l_testEventRecord );
   // since we use default debounce strategy a prepass is a direct pass
   ASSERT_FALSE( l_testEventRecord->isActive() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, setPassed )
{
   std::shared_ptr<MockDemEventRecord> l_testEventRecord { nullptr };

   m_testObj_sp->setPassed( l_testEventRecord );

   l_testEventRecord = std::make_shared<NiceMock<MockDemEventRecord>>( m_testObj_sp, 0x00U, 0x00U );

   m_testObj_sp->setPassed( l_testEventRecord );
   ASSERT_FALSE( l_testEventRecord->isActive() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, resetTestFailed )
{
   std::shared_ptr<MockDemEventRecord> l_testEventRecord { nullptr };

   m_testObj_sp->resetTestFailed( l_testEventRecord );

   l_testEventRecord = std::make_shared<NiceMock<MockDemEventRecord>>( m_testObj_sp, 0x00U, 0x00U );

   m_testObj_sp->setFailed( l_testEventRecord );
   ASSERT_TRUE( l_testEventRecord->isActive() );
   // reset
   m_testObj_sp->resetTestFailed( l_testEventRecord );
   ASSERT_FALSE( l_testEventRecord->isActive() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, save_load )
{
   std::vector<uint8_t> db;

   m_testObj_sp->save( db );
   {
      std::string l_string = ukernel::utils::bin2str( db, ' ', 100 );
      DIA_TR_INF( "db(%d elements) => HexDump: %s", db.size(), l_string.c_str() );
   }
   std::unique_ptr<MockDemEventMemoryConfiguration> l_upConfig      = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] );
   std::shared_ptr<MockDemEventMemory>              l_spTestObjLoad = std::make_shared<MockDemEventMemory>( std::move( l_upConfig ) );

   l_spTestObjLoad->mockAddEventRecords();     // add the records
   l_spTestObjLoad->load( db, db.begin() );    // prepare load-testobject

   ASSERT_EQ( l_spTestObjLoad->mock_get_m_EventRecords().size(), m_testObj_sp->mock_get_m_EventRecords().size() );

   for( size_t i { 0U }; i < l_spTestObjLoad->mock_get_m_EventRecords().size(); ++i )
   {
      std::shared_ptr<EventRecord> l_pLoadedEventRecord = l_spTestObjLoad->mock_get_m_EventRecords()[i];
      std::shared_ptr<EventRecord> l_pSavedEventRecord  = m_testObj_sp->mock_get_m_EventRecords()[i];
      ASSERT_NE( nullptr, l_pLoadedEventRecord );
      ASSERT_NE( nullptr, l_pSavedEventRecord );
      EXPECT_EQ( l_pLoadedEventRecord->getSnapshotDataRecords(), l_pSavedEventRecord->getSnapshotDataRecords() );
   }
}

TEST_F( UTDemEventMemory, load )
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD )
   {
      //                        |----- EventRecord[0] ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|  |----- EventRecord[1] ---------------------------------------------------------------------------------------------------------------------------------|  |----- EventRecord[2] ---------------------------------------------------------------------------------------------------------------------------------|  |----- EventRecord[3] ----------------------------------------------------------------------------------------------------------------------------------|
      //                                                                                                     |----- SnapshotDataRecord[0] --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
      //                        Status                                                                                                                                                                                                                                                                                                                                                                                           Status                                                                                                                                                    Status                                                                                                                                                    Status
      //                        |      TripCounter                                                                                                                                                                                                                                                                                                                                                                               |      TripCounter                                                                                                                                        |      TripCounter                                                                                                                                        |      TripCounter
      //                        |      |      AgingCounter                                                                                                                                                                                                                                                                                                                                                                       |      |      AgingCounter                                                                                                                                |      |      AgingCounter                                                                                                                                |      |      AgingCounter
      //                        |      |      |      OccurrenceCounter                                                                                                                                                                                                                                                                                                                                                           |      |      |      OccurrenceCounter                                                                                                                    |      |      |      OccurrenceCounter                                                                                                                    |      |      |      OccurrenceCounter
      //                        |      |      |      |      SnapshotDataRecordNumberIndex                                  m_SnapshotRecordNumber                                         |----- m_SnapshotDataRepo[0] ----------------------------------------------------|  |----- m_SnapshotDataRepo[1] ----------------------------------------------------|  ExtendedDataRecordNumberIndex                                  |      |      |      |      SnapshotDataRecordNumberIndex                                  ExtendedDataRecordNumberIndex                                  |      |      |      |      SnapshotDataRecordNumberIndex                                  ExtendedDataRecordNumberIndex                                  |      |      |      |      SnapshotDataRecordNumberIndex                                  ExtendedDataRecordNumberIndex                                  m_ExtendedRecordNumber                                         |----- m_ExtendedDataRepo[0] ----------------------------------------------------|  |----- m_ExtendedDataRepo[1] ----------------------------------------------------|
      //                        |      |      |      |      |      |--- m_SnapshotDataRecords.size() -------------------|  |      |--- m_SnapshotDataRepo.size() ----------------------|  |---DID----|  |----size--------------------------------------------|  |-data-----|  |---DID----|  |----size--------------------------------------------|  |-data-----|  |      |-----m_ExtendedDataRecords.size()-------------------|  |      |      |      |      |      |--- m_SnapshotDataRecords.size() -------------------|  |      |-----m_ExtendedDataRecords.size()-------------------|  |      |      |      |      |      |--- m_SnapshotDataRecords.size() --------------------| |      |-----m_ExtendedDataRecords.size()-------------------|  |      |      |      |      |      |--- m_SnapshotDataRecords.size() --------------------| |      |-----m_ExtendedDataRecords.size()--------------------| |      |--- m_ExtendedDataRepo.size() ----------------------|  |---DID----|  |----size--------------------------------------------|  |-data-----|  |---DID----|  |----size--------------------------------------------|  |-data-----|
      std::vector<uint8_t> db { 0x27U, 0x00U, 0x03U, 0x05U, 0x01U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x34U, 0x12U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x02U, 0x78U, 0x56U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x04U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x50U, 0x00U, 0x03U, 0x06U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x50U, 0x00U, 0x03U, 0x07U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x50U, 0x00U, 0x03U, 0x08U, 0x04U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x34U, 0x12U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x02U, 0x78U, 0x56U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x04U };
      m_testObj_sp->load( db, db.begin() );

      std::vector<std::shared_ptr<EventRecord>> const& eventRecords { m_testObj_sp->mock_get_m_EventRecords() };

      ASSERT_EQ( 4U, eventRecords.size() );

      // checking availability of EventRecords[0...3]
      ASSERT_NE( nullptr, eventRecords[0] );
      ASSERT_NE( nullptr, eventRecords[1] );
      ASSERT_NE( nullptr, eventRecords[2] );
      ASSERT_NE( nullptr, eventRecords[3] );

      // checking status of EventRecords[0...3]
      EXPECT_EQ( 0x27U, eventRecords[0]->getStatus().getStatus() );
      EXPECT_EQ( 0x50U, eventRecords[1]->getStatus().getStatus() );
      EXPECT_EQ( 0x50U, eventRecords[2]->getStatus().getStatus() );
      EXPECT_EQ( 0x50U, eventRecords[3]->getStatus().getStatus() );

      // checking AgingCounter value of EventRecords[0...3]
      EXPECT_EQ( 0x03U, eventRecords[0]->getAgingCounter() );
      EXPECT_EQ( 0x03U, eventRecords[1]->getAgingCounter() );
      EXPECT_EQ( 0x03U, eventRecords[2]->getAgingCounter() );
      EXPECT_EQ( 0x03U, eventRecords[3]->getAgingCounter() );

      // checking OccurrenceCounter value of EventRecords[0...3]
      EXPECT_EQ( 0x05U, eventRecords[0]->getOccurrenceCounter() );
      EXPECT_EQ( 0x06U, eventRecords[1]->getOccurrenceCounter() );
      EXPECT_EQ( 0x07U, eventRecords[2]->getOccurrenceCounter() );
      EXPECT_EQ( 0x08U, eventRecords[3]->getOccurrenceCounter() );

      // checking size of EventRecord[0...3]
      ASSERT_EQ( 1U, eventRecords[0]->getSnapshotDataRecords().size() );
      ASSERT_EQ( 0U, eventRecords[1]->getSnapshotDataRecords().size() );
      ASSERT_EQ( 0U, eventRecords[2]->getSnapshotDataRecords().size() );
      ASSERT_EQ( 0U, eventRecords[3]->getSnapshotDataRecords().size() );

      // checking EventRecord[0]
      std::vector<std::shared_ptr<SnapshotDataRecord>> const& snapshotDataRecords { eventRecords[0]->getSnapshotDataRecords() };

      ASSERT_EQ( 1U, snapshotDataRecords.size() );

      // checking SnapshotDataRecord[0]
      std::shared_ptr<SnapshotDataRecord> spSnapshotDataRecord { snapshotDataRecords[0] };

      ASSERT_NE( nullptr, spSnapshotDataRecord );
      EXPECT_EQ( 0x01U, spSnapshotDataRecord->getSnapshotRecordNumber() );

      // checking availability of m_SnapshotDataRepo elements
      ASSERT_EQ( 0x02U, spSnapshotDataRecord->m_SnapshotDataRepo.size() );

      // checking SnapshotDataRepo[0]
      std::unique_ptr<SnapshotData>& upSnapshotDataRecord_0 { spSnapshotDataRecord->m_SnapshotDataRepo[0] };

      ASSERT_NE( nullptr, upSnapshotDataRecord_0 );

      EXPECT_EQ( 0x1234U, upSnapshotDataRecord_0->m_DID );
      ASSERT_EQ( 2U, upSnapshotDataRecord_0->m_Data.size() );
      EXPECT_EQ( 0x01U, upSnapshotDataRecord_0->m_Data[0] );
      EXPECT_EQ( 0x02U, upSnapshotDataRecord_0->m_Data[1] );

      // checking SnapshotDataRepo[1]
      std::unique_ptr<SnapshotData>& upSnapshotDataRecord_1 { spSnapshotDataRecord->m_SnapshotDataRepo[1] };

      ASSERT_NE( nullptr, upSnapshotDataRecord_1 );

      EXPECT_EQ( 0x5678U, upSnapshotDataRecord_1->m_DID );
      ASSERT_EQ( 2U, upSnapshotDataRecord_1->m_Data.size() );
      EXPECT_EQ( 0x03U, upSnapshotDataRecord_1->m_Data[0] );
      EXPECT_EQ( 0x04U, upSnapshotDataRecord_1->m_Data[1] );
   }
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, processGetFDCByDTC_fail_noEventRecords )
{
   std::unique_ptr<MockDemEventMemoryConfiguration> upConfig;
   std::shared_ptr<MockDemEventMemory>              spTestObj;

   upConfig  = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] );
   spTestObj = std::make_shared<MockDemEventMemory>( std::move( upConfig ) );

   DTC    dtc { 0U };
   int8_t fdc { 0U };

   EXPECT_EQ( DIA_E_ITC_IGNORED, spTestObj->mock_processGetFDCByDTC( dtc, fdc ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, processGetFDCByDTC_fail_EventRecordIsNullptr )
{
   std::unique_ptr<MockDemEventMemoryConfiguration> upConfig;
   std::shared_ptr<MockDemEventMemory>              spTestObj;

   upConfig  = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] );
   spTestObj = std::make_shared<MockDemEventMemory>( std::move( upConfig ) );
   spTestObj->mockAddNullptrEventRecord();

   DTC    dtc { 0U };
   int8_t fdc { 0U };

   EXPECT_EQ( DIA_E_ITC_IGNORED, spTestObj->mock_processGetFDCByDTC( dtc, fdc ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, processGetFDCByITC_fail_noEventRecords )
{
   std::unique_ptr<MockDemEventMemoryConfiguration> l_upConfig;
   std::shared_ptr<MockDemEventMemory>              l_spTestObj;

   l_upConfig  = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] );
   l_spTestObj = std::make_shared<MockDemEventMemory>( std::move( l_upConfig ) );

   ITC    l_ITC { 0U };
   int8_t l_FDC { 0U };

   EXPECT_EQ( DIA_E_ITC_IGNORED, l_spTestObj->mock_processGetFDCByITC( l_ITC, l_FDC ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, processGetFDCByITC_fail_EventRecordIsNullptr )
{
   std::unique_ptr<MockDemEventMemoryConfiguration> upConfig;
   std::shared_ptr<MockDemEventMemory>              spTestObj;

   upConfig  = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] );
   spTestObj = std::make_shared<MockDemEventMemory>( std::move( upConfig ) );
   spTestObj->mockAddNullptrEventRecord();

   DTC    itc { 0U };
   int8_t fdc { 0U };

   EXPECT_EQ( DIA_E_ITC_IGNORED, spTestObj->mock_processGetFDCByITC( itc, fdc ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, processGetNumberOfDTCByStatusMask_fail_noEventRecords )
{
   std::unique_ptr<MockDemEventMemoryConfiguration> l_upConfig;
   std::shared_ptr<MockDemEventMemory>              l_spTestObj;

   l_upConfig  = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] );
   l_spTestObj = std::make_shared<MockDemEventMemory>( std::move( l_upConfig ) );

   uint8_t const l_StatusMask { 0U };
   uint32_t      l_NumberOfDTC { 0U };

   EXPECT_EQ( DIA_FAILED, l_spTestObj->mock_processGetNumberOfDTCByStatusMask( l_StatusMask, l_NumberOfDTC ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, processGetNumberOfDTCByStatusMask_fail_EventRecordIsNullptr )
{
   std::unique_ptr<MockDemEventMemoryConfiguration> l_upConfig;
   std::shared_ptr<MockDemEventMemory>              l_spTestObj;

   l_upConfig  = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] );
   l_spTestObj = std::make_shared<MockDemEventMemory>( std::move( l_upConfig ) );
   l_spTestObj->mockAddNullptrEventRecord();

   uint8_t const l_StatusMask { 0U };
   uint32_t      l_NumberOfDTC { 0U };

   EXPECT_EQ( DIA_FAILED, l_spTestObj->mock_processGetNumberOfDTCByStatusMask( l_StatusMask, l_NumberOfDTC ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, checkAndNotifyStatusChange_fail_queryListener )
{
   m_testObj_sp->setEventMemoryToDirty();
   m_testObj_sp->checkAndNotifyStatusChange();
   // no automatic check possible
   // check manually if warning "dia::dem::EventMemory::checkAndNotifyStatusChange() >>  IDemEventStatusListener not found" will be given out
}

// ------------------------------------------------------------------------------------------------

//! for coverage
TEST_F( UTDemEventMemory, setControlDTC_fail_noEventRecords )
{
   std::unique_ptr<MockDemEventMemoryConfiguration> l_upConfig;
   std::shared_ptr<MockDemEventMemory>              l_spTestObj;

   l_upConfig  = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] );
   l_spTestObj = std::make_shared<MockDemEventMemory>( std::move( l_upConfig ) );

   EXPECT_EQ( DIA_SUCCESS, l_spTestObj->setControlDTC( 0U ) );
}

// ------------------------------------------------------------------------------------------------

//! for coverage
TEST_F( UTDemEventMemory, setControlDTC_fail_queryListener )
{
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->setControlDTC( 0U ) );
}

// ------------------------------------------------------------------------------------------------

//! for coverage
TEST_F( UTDemEventMemory, clearAll_fail_noEventRecords_noListenerAvailable )
{
   std::unique_ptr<MockDemEventMemoryConfiguration> l_upConfig;
   std::shared_ptr<MockDemEventMemory>              l_spTestObj;

   l_upConfig  = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] );
   l_spTestObj = std::make_shared<MockDemEventMemory>( std::move( l_upConfig ) );

   EXPECT_EQ( DIA_SUCCESS, l_spTestObj->mock_clearAll() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, processOperationCycleStart_fail_noEventRecords )
{
   std::unique_ptr<MockDemEventMemoryConfiguration> l_upConfig;
   std::shared_ptr<MockDemEventMemory>              l_spTestObj;

   l_upConfig  = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] );
   l_spTestObj = std::make_shared<MockDemEventMemory>( std::move( l_upConfig ) );

   EXPECT_EQ( DIA_SUCCESS, l_spTestObj->processOperationCycleStart() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, processOperationCycleStart_fail_EventRecordIsNullptr )
{
   std::unique_ptr<MockDemEventMemoryConfiguration> l_upConfig;
   std::shared_ptr<MockDemEventMemory>              l_spTestObj;

   l_upConfig  = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] );
   l_spTestObj = std::make_shared<MockDemEventMemory>( std::move( l_upConfig ) );
   l_spTestObj->mockAddNullptrEventRecord();

   EXPECT_EQ( DIA_SUCCESS, l_spTestObj->processOperationCycleStart() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, processOperationCycleEnd_fail_noEventRecords )
{
   std::unique_ptr<MockDemEventMemoryConfiguration> l_upConfig;
   std::shared_ptr<MockDemEventMemory>              l_spTestObj;

   l_upConfig  = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] );
   l_spTestObj = std::make_shared<MockDemEventMemory>( std::move( l_upConfig ) );

   EXPECT_EQ( DIA_SUCCESS, l_spTestObj->processOperationCycleEnd( 0U ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, processOperationCycleEnd_fail_EventRecordIsNullptr )
{
   std::unique_ptr<MockDemEventMemoryConfiguration> l_upConfig;
   std::shared_ptr<MockDemEventMemory>              l_spTestObj;

   l_upConfig  = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] );
   l_spTestObj = std::make_shared<MockDemEventMemory>( std::move( l_upConfig ) );
   l_spTestObj->mockAddNullptrEventRecord();

   EXPECT_EQ( DIA_SUCCESS, l_spTestObj->processOperationCycleEnd( 0U ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, manageEventReport_ReportIsNullptr )
{
   std::unique_ptr<MockDemEventMemoryConfiguration> l_upConfig;
   std::shared_ptr<MockDemEventMemory>              l_spTestObj;
   auto                                             tmp_TestReport { std::make_shared<MockDemTestReport>( 0x01U, TestReportStatus::NONE ) };

   l_upConfig  = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] );
   l_spTestObj = std::make_shared<MockDemEventMemory>( std::move( l_upConfig ) );
   l_spTestObj->mockAddNullptrEventRecord();
   EXPECT_EQ( DIA_FAILED, l_spTestObj->manageEventReport( nullptr, tmp_TestReport ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, manageEventReport_Report_PASSED )
{
   std::unique_ptr<MockDemEventMemoryConfiguration> l_upConfig;
   std::shared_ptr<MockDemEventMemory>              l_spTestObj;
   auto                                             tmp_TestReport { std::make_shared<MockDemTestReport>( 0x01U, TestReportStatus::PASSED ) };

   l_upConfig  = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] );
   l_spTestObj = std::make_shared<MockDemEventMemory>( std::move( l_upConfig ) );
   l_spTestObj->mockAddEventRecords();

   auto l_eventRecord_p = *( l_spTestObj->mpvecEventRecords.begin() );

   l_eventRecord_p->setControlDTC( DTC_CONTROL_ON );
   EXPECT_EQ( DIA_SUCCESS, l_spTestObj->manageEventReport( l_eventRecord_p, tmp_TestReport ) );

   l_eventRecord_p->setControlDTC( DTC_CONTROL_OFF );
   EXPECT_EQ( DIA_SUCCESS, l_spTestObj->manageEventReport( l_eventRecord_p, tmp_TestReport ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, manageEventReport_Report_PREPASSED )
{
   std::unique_ptr<MockDemEventMemoryConfiguration> l_upConfig;
   std::shared_ptr<MockDemEventMemory>              l_spTestObj;
   auto                                             tmp_TestReport { std::make_shared<MockDemTestReport>( 0x01U, TestReportStatus::PREPASSED ) };

   l_upConfig  = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] );
   l_spTestObj = std::make_shared<MockDemEventMemory>( std::move( l_upConfig ) );
   l_spTestObj->mockAddEventRecords();

   auto l_eventRecord_p = *( l_spTestObj->mpvecEventRecords.begin() );

   l_eventRecord_p->setControlDTC( DTC_CONTROL_ON );
   EXPECT_EQ( DIA_SUCCESS, l_spTestObj->manageEventReport( l_eventRecord_p, tmp_TestReport ) );

   l_eventRecord_p->setControlDTC( DTC_CONTROL_OFF );
   EXPECT_EQ( DIA_SUCCESS, l_spTestObj->manageEventReport( l_eventRecord_p, tmp_TestReport ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, manageEventReport_Report_FAILED )
{
   std::unique_ptr<MockDemEventMemoryConfiguration> l_upConfig;
   std::shared_ptr<MockDemEventMemory>              l_spTestObj;
   auto                                             tmp_TestReport { std::make_shared<MockDemTestReport>( 0x01U, TestReportStatus::FAILED ) };

   l_upConfig  = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] );
   l_spTestObj = std::make_shared<MockDemEventMemory>( std::move( l_upConfig ) );
   l_spTestObj->mockAddEventRecords();

   auto l_eventRecord_p = *( l_spTestObj->mpvecEventRecords.begin() );

   l_eventRecord_p->setControlDTC( DTC_CONTROL_ON );
   EXPECT_EQ( DIA_SUCCESS, l_spTestObj->manageEventReport( l_eventRecord_p, tmp_TestReport ) );

   l_eventRecord_p->setControlDTC( DTC_CONTROL_OFF );
   EXPECT_EQ( DIA_SUCCESS, l_spTestObj->manageEventReport( l_eventRecord_p, tmp_TestReport ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, manageEventReport_Report_PREFAILED )
{
   std::unique_ptr<MockDemEventMemoryConfiguration> l_upConfig;
   std::shared_ptr<MockDemEventMemory>              l_spTestObj;
   auto                                             tmp_TestReport { std::make_shared<MockDemTestReport>( 0x01U, TestReportStatus::PREFAILED ) };

   l_upConfig  = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] );
   l_spTestObj = std::make_shared<MockDemEventMemory>( std::move( l_upConfig ) );
   l_spTestObj->mockAddEventRecords();

   auto l_eventRecord_p = *( l_spTestObj->mpvecEventRecords.begin() );

   l_eventRecord_p->setControlDTC( DTC_CONTROL_ON );
   EXPECT_EQ( DIA_SUCCESS, l_spTestObj->manageEventReport( l_eventRecord_p, tmp_TestReport ) );

   l_eventRecord_p->setControlDTC( DTC_CONTROL_OFF );
   EXPECT_EQ( DIA_SUCCESS, l_spTestObj->manageEventReport( l_eventRecord_p, tmp_TestReport ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, manageEventReport_Report_RESETTESTFAIL )
{
   std::unique_ptr<MockDemEventMemoryConfiguration> l_upConfig;
   std::shared_ptr<MockDemEventMemory>              l_spTestObj;
   auto                                             tmp_TestReport { std::make_shared<MockDemTestReport>( 0x01U, TestReportStatus::RESETTESTFAIL ) };

   l_upConfig  = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] );
   l_spTestObj = std::make_shared<MockDemEventMemory>( std::move( l_upConfig ) );
   l_spTestObj->mockAddEventRecords();

   auto l_eventRecord_p = *( l_spTestObj->mpvecEventRecords.begin() );

   l_eventRecord_p->setControlDTC( DTC_CONTROL_ON );
   EXPECT_EQ( DIA_SUCCESS, l_spTestObj->manageEventReport( l_eventRecord_p, tmp_TestReport ) );

   l_eventRecord_p->setControlDTC( DTC_CONTROL_OFF );
   EXPECT_EQ( DIA_SUCCESS, l_spTestObj->manageEventReport( l_eventRecord_p, tmp_TestReport ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, store_objIsNullptr )
{
   std::shared_ptr<EventMemory> object_sp { nullptr };
   std::string                  fileName { "" };
   bool                         forceMode { false };

   persistence::MockPersistenceManager::useMockSingleton = false;
   persistence::MockPersistenceManager* testObj_p { static_cast<persistence::MockPersistenceManager*>( persistence::getInstanceOfPersistenceManager() ) };

   EXPECT_EQ( DIA_E_INVALID_POINTER, testObj_p->save( object_sp, fileName, forceMode ) );
   persistence::releaseInstanceOfPersistenceManager();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, store_forceModeFalse )
{
   std::unique_ptr<EventMemoryConfiguration> config_up { std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] ) };

   std::shared_ptr<EventMemory> object_sp { std::make_shared<EventMemory>( std::move( config_up ) ) };
   std::string                  fileName { "" };
   bool                         forceMode { false };

   persistence::MockPersistenceManager::useMockSingleton = false;
   persistence::MockPersistenceManager* testObj_p { static_cast<persistence::MockPersistenceManager*>( persistence::getInstanceOfPersistenceManager() ) };

   EXPECT_EQ( DIA_SUCCESS, testObj_p->save( object_sp, fileName, forceMode ) );
   persistence::releaseInstanceOfPersistenceManager();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, load_objIsValid )
{
   std::unique_ptr<EventMemoryConfiguration> config_up { std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] ) };

   std::shared_ptr<EventMemory> object_sp { std::make_shared<EventMemory>( std::move( config_up ) ) };
   std::string                  fileName { "" };

   persistence::MockPersistenceManager::useMockSingleton = false;
   persistence::MockPersistenceManager* testObj_p { static_cast<persistence::MockPersistenceManager*>( persistence::getInstanceOfPersistenceManager() ) };

   auto mockPersistenceModule_up = std::make_unique<persistence::MockPersistenceModuleFile>();

   testObj_p->setPersistenceModule( std::move( mockPersistenceModule_up ) );

   EXPECT_EQ( DIA_SUCCESS, testObj_p->load( object_sp, fileName ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, load_objIsInvalid )
{
   std::unique_ptr<EventMemoryConfiguration> config_up { std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0U] ) };

   std::shared_ptr<EventMemory> object_sp { std::make_shared<EventMemory>( std::move( config_up ) ) };
   std::string                  fileName { "" };

   persistence::MockPersistenceManager::useMockSingleton = false;
   persistence::MockPersistenceManager* testObj_p { static_cast<persistence::MockPersistenceManager*>( persistence::getInstanceOfPersistenceManager() ) };

   testObj_p->setPersistenceModule( nullptr );

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, testObj_p->load( object_sp, fileName ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, load_InternalObjIsValidRestoreReturnsOpenFailed )
{
   std::string          fileName { "" };
   std::vector<uint8_t> outDb {};

   persistence::MockPersistenceManager::useMockSingleton = false;
   persistence::MockPersistenceManager* testObj_p { static_cast<persistence::MockPersistenceManager*>( persistence::getInstanceOfPersistenceManager() ) };

   auto mockPersistenceModule_up = std::make_unique<persistence::MockPersistenceModuleFile>();

   EXPECT_CALL( *mockPersistenceModule_up.get(), restore( _, _ ) ).WillOnce( Return( DIA_E_FILE_OPEN_FAILED ) );

   testObj_p->setPersistenceModule( std::move( mockPersistenceModule_up ) );

   EXPECT_EQ( DIA_E_FILE_OPEN_FAILED, testObj_p->mock_load( outDb, fileName ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, load_InternalObjIsValidRestoreReturnsSuccess )
{
   std::string          fileName { "" };
   std::vector<uint8_t> outDb {};

   persistence::MockPersistenceManager::useMockSingleton = false;
   persistence::MockPersistenceManager* testObj_p { static_cast<persistence::MockPersistenceManager*>( persistence::getInstanceOfPersistenceManager() ) };


   auto mockPersistenceModule_up = std::make_unique<persistence::MockPersistenceModuleFile>();

   EXPECT_CALL( *mockPersistenceModule_up.get(), restore( _, _ ) ).WillOnce( Return( DIA_SUCCESS ) );

   testObj_p->setPersistenceModule( std::move( mockPersistenceModule_up ) );

   EXPECT_EQ( DIA_SUCCESS, testObj_p->mock_load( outDb, fileName ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEventMemory, load_InternalObjIsInvalid )
{
   std::string          fileName { "" };
   std::vector<uint8_t> outDb {};

   persistence::MockPersistenceManager::useMockSingleton = false;
   persistence::MockPersistenceManager* testObj_p { static_cast<persistence::MockPersistenceManager*>( persistence::getInstanceOfPersistenceManager() ) };

   testObj_p->setPersistenceModule( nullptr );

   EXPECT_EQ( DIA_E_INVALID_POINTER, testObj_p->mock_load( outDb, fileName ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test processReadDTCFaultDetectionCounter when only a nullptr EventRecord entry is present in the event memory.
///
/// Expected result:
///    DIA_SUCCESS is returned and the result list is empty.
TEST_F( UTDemEventMemory, processReadDTCFaultDetectionCounter_Nullptr_EventRecord )
{
   std::list<ReadResult>       resultList {};
   IMockDemEventMemoryListener mockDemEventMemoryListener {};

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemEventMemoryListener, IDemEventMemoryNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemEventMemoryListener>( &mockDemEventMemoryListener ) );

   m_testObj_sp->mockEmptyRecordsVector();
   m_testObj_sp->mockAddNullptrEventRecord();

   EXPECT_CALL( mockDemEventMemoryListener, onGetFaultDetectionCounter( _, _ ) ).Times( 0 );

   // call the tested function
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->processReadDTCFaultDetectionCounter( resultList ) );
   EXPECT_TRUE( resultList.empty() );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemEventMemoryListener>( &mockDemEventMemoryListener ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test processReadDTCFaultDetectionCounter when only an invalid DTC is present in the event memory.
///
/// Expected result:
///    DIA_SUCCESS is returned and the result list is empty.
TEST_F( UTDemEventMemory, processReadDTCFaultDetectionCounter_DTC_Is_FFFFFF )
{
   std::list<ReadResult>       resultList {};
   IMockDemEventMemoryListener mockDemEventMemoryListener {};

   std::unique_ptr<MockDemEventMemoryConfiguration> config_up { std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[2U] ) };
   std::shared_ptr<MockDemEventMemory>              testObj_sp { std::make_shared<MockDemEventMemory>( std::move( config_up ) ) };

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemEventMemoryListener, IDemEventMemoryNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemEventMemoryListener>( &mockDemEventMemoryListener ) );

   testObj_sp->mockAddEventRecords();

   EXPECT_CALL( mockDemEventMemoryListener, onGetFaultDetectionCounter( _, _ ) ).Times( 0 );

   // call the tested function
   EXPECT_EQ( DIA_SUCCESS, testObj_sp->processReadDTCFaultDetectionCounter( resultList ) );
   EXPECT_TRUE( resultList.empty() );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemEventMemoryListener>( &mockDemEventMemoryListener ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test processReadDTCFaultDetectionCounter when several DTCs are present and they are not mapped to multiple ITCs.
///
/// Expected result:
///    DIA_SUCCESS is returned and the expected result list is provided.
TEST_F( UTDemEventMemory, processReadDTCFaultDetectionCounter_Success_NoDuplicated_DTCs )
{
   std::list<ReadResult>       resultList {};
   IMockDemEventMemoryListener mockDemEventMemoryListener {};
   std::vector<int8_t>         outFdcVec { -2, 0, 1, 126 };

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemEventMemoryListener, IDemEventMemoryNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemEventMemoryListener>( &mockDemEventMemoryListener ) );

   // instruct onGetFaultDetectionCounter() to repeatedly output the values from outFdcVec
   // seq is used to ensure that the values are provided in the correct order
   InSequence seq;

   for( auto const fdc : outFdcVec )
   {
      EXPECT_CALL( mockDemEventMemoryListener, onGetFaultDetectionCounter( _, _ ) ).WillOnce( DoAll( SetArgReferee<1>( fdc ) ) );
   }

   // call the tested function
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->processReadDTCFaultDetectionCounter( resultList ) );
   ASSERT_EQ( 2U, resultList.size() );

   // only the DTCs which have a FDC value greater than 0 and smaller than 127 should be added to the result list
   auto                 resultIt { resultList.begin() };
   std::vector<uint8_t> indexesOfExpectedFDCs { 2U, 3U };

   for( auto const index : indexesOfExpectedFDCs )
   {
      EXPECT_EQ( outFdcVec[index], resultIt->m_FDC );
      std::advance( resultIt, 1 );
   }

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemEventMemoryListener>( &mockDemEventMemoryListener ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test processReadDTCFaultDetectionCounter when several DTCs are present and they are also mapped to multiple ITCs.
///
/// Expected result:
///    DIA_SUCCESS is returned and the expected result list is provided.
TEST_F( UTDemEventMemory, processReadDTCFaultDetectionCounter_Success_Duplicated_DTCs )
{
   std::list<ReadResult>       resultList {};
   IMockDemEventMemoryListener mockDemEventMemoryListener {};
   std::vector<int8_t>         outFdcVec { -2, 0, 1, 126, 2, -7, 65, 125 };

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemEventMemoryListener, IDemEventMemoryNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemEventMemoryListener>( &mockDemEventMemoryListener ) );

   // instruct onGetFaultDetectionCounter() to repeatedly output the values from outFdcVec
   // seq is used to ensure that the values are provided in the correct order
   InSequence seq;

   for( auto const fdc : outFdcVec )
   {
      EXPECT_CALL( mockDemEventMemoryListener, onGetFaultDetectionCounter( _, _ ) ).WillOnce( DoAll( SetArgReferee<1>( fdc ) ) );
   }

   // call again mockAddEventRecords() to duplicate the existing DTCs, first call is made in Setup()
   m_testObj_sp->mockAddEventRecords();

   // call the tested function
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->processReadDTCFaultDetectionCounter( resultList ) );
   ASSERT_EQ( 3U, resultList.size() );

   // only the DTCs which have a FDC value greater than 0 and smaller than 127 should be added to the result list
   // if there are duplicated DTCs, the one with the greatest FDC value should be used
   auto                 resultIt { resultList.begin() };
   std::vector<uint8_t> indexesOfExpectedFDCs { 6U, 3U, 4U };

   for( auto const index : indexesOfExpectedFDCs )
   {
      EXPECT_EQ( outFdcVec[index], resultIt->m_FDC );
      std::advance( resultIt, 1 );
   }

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemEventMemoryListener>( &mockDemEventMemoryListener ) );
}

} // namespace dem

} // namespace dia
