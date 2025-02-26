/*!
 * \file
 *
 * \brief
 *
 * \details    Contains unit tests for class dia::dem::EventMemoryManager
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 */

// C++ standard library headers
#include <memory>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// project headers
#include <dia_MockDemEventMemory.h>
#include <dia_MockDemEventMemoryConfiguration.h>
#include <dia_MockDemEventRecordConfiguration.h>
#include <dia_MockDemEventMemoryPersistenceModuleFile.h>
#include <dia_MockDemTestReport.h>
#include <dia_MockDemEventMemoryManager.h>
#include <dia_MockDemPersistenceManager.h>
#include <dia_MockPlugin.h>

#define protected   public
#include <dia_DemEventMemory.h>
#undef protected
#include <dia_DemEventRecordData.h>

#if defined( DEFINE_FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG ) && ( 1 == DEFINE_FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG )
   #include <dia_ConfigurationManager.h>
#else
   #include <dia_MockPropertyManager.h>
#endif

#include <dia_defsProps.h>

#include <dia_DemEventMemoryConfiguration.h>
#include <dia_DemEventMemoryManager.h>

#include "dia_UTDemEventMemoryManager_ConfigCreator.h"

#include <dia_IDem.h>  // contains definition of struct IErrorLogSnapshotIdResult

using namespace ::testing;

namespace dia {

namespace dem {

class EventMemoryManagerWrapper
   : public EventMemoryManager
{
public:
   void removePluginByMemId( uint16_t const f_MemID )
   {
      DIA_TR_SCOPE();

      auto const uidIter = mEventMemoryIdMapping.find( f_MemID );

      if( uidIter != mEventMemoryIdMapping.end() )
      {
         UID uid { uidIter->second };
         (void) removePlugin( uid );
      }
   }
};

class UTDemEventMemoryManager
   : public ::testing::Test
{
public:
   UTDemEventMemoryManager()
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

protected:
   EventMemoryManager*                                      m_TestObj { nullptr };
   std::shared_ptr<UTDemEventMemoryManager_ukernelManager>  m_TestObjMock;
   std::shared_ptr<MockDemEventMemory>                      m_MockEventMemory;
   std::shared_ptr<MockDemEventMemory>                      m_MockEventMemoryConfiguredSnapshot;
   PersistenceManager*                                      m_MockPersistenceManager { nullptr };
   std::unique_ptr<MockDemEventMemoryPersistenceModuleFile> m_MockDemEventMemoryPersistenceModule { nullptr };


   std::unique_ptr<MockDemEventMemoryConfiguration> m_pConfig;
   std::unique_ptr<MockDemEventMemoryConfiguration> m_pConfigConfiguredSnapshot;

#if defined( DEFINE_FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG ) && ( 1 == DEFINE_FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG )
   ukernel::ConfigurationManager* m_pConfigMgr { nullptr };
#else
   props::MockPropertyManager* m_pPropertyManager { nullptr };
#endif

   // holds Test Data for Memory Configuration
   MockMemoryData m_MemoryData;
};

// ------------------------------------------------------------------

tDiaResult fakePropertyUTClearDTCLimitation_1( uint32_t /*propID*/, props::tPropBackendU8& propValue )
{
   propValue = 0x1U;

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------

void UTDemEventMemoryManager::SetUp( void )
{
   MockDemPersistenceManager::useMockSingleton = true;

   m_MockPersistenceManager = getInstanceOfPersistenceManager();
   ASSERT_NE( nullptr, m_MockPersistenceManager );

   m_MockDemEventMemoryPersistenceModule = std::make_unique<MockDemEventMemoryPersistenceModuleFile>();
   ASSERT_NE( nullptr, m_MockDemEventMemoryPersistenceModule );
   m_MockPersistenceManager->setDemEventMemoryPersistenceModule( std::move( m_MockDemEventMemoryPersistenceModule ) );

   m_TestObj     = (EventMemoryManagerWrapper*) getInstanceOfEventMemoryManager();
   m_TestObjMock = std::make_shared<UTDemEventMemoryManager_ukernelManager>();

   m_pConfig                   = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0] );
   m_pConfigConfiguredSnapshot = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[1] );

   m_MockEventMemory                   = std::make_shared<MockDemEventMemory>( std::move( m_pConfig ) );
   m_MockEventMemoryConfiguredSnapshot = std::make_shared<MockDemEventMemory>( std::move( m_pConfigConfiguredSnapshot ) );

   m_MockEventMemory->mockAddEventRecords();                   // add the records at setup
   m_MockEventMemoryConfiguredSnapshot->mockAddEventRecords(); // add the records at setup

#if defined( DEFINE_FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG ) && ( 1 == DEFINE_FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG )
   m_pConfigMgr = ukernel::getInstanceOfConfigurationManager();
   ASSERT_NE( nullptr, m_pConfigMgr );
#else
   m_pPropertyManager = (props::MockPropertyManager*) props::getInstanceOfPropertyManager();
   ASSERT_NE( nullptr, m_pPropertyManager );
#endif
}

// ------------------------------------------------------------------

void UTDemEventMemoryManager::TearDown( void )
{
   releaseInstanceOfEventMemoryManager();

   m_TestObj = nullptr;
   //clear mock expectations to allow mock object destruction
   EXPECT_TRUE( Mock::VerifyAndClearExpectations( m_MockEventMemory.get() ) );
   m_MockEventMemory = nullptr;

   releaseInstanceOfPersistenceManager();
   m_MockPersistenceManager                    = nullptr;
   m_MockDemEventMemoryPersistenceModule       = nullptr;
   MockDemPersistenceManager::useMockSingleton = false;

#if defined( DEFINE_FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG ) && ( 1 == DEFINE_FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG )
   ukernel::releaseInstanceOfConfigurationManager();
#else
   props::releaseInstanceOfPropertyManager();
   m_pPropertyManager = nullptr;
#endif

   const int result { remove( "dem.log" ) };

   if( 0 == result )
   {
      printf( "success\n" );
   }
   else
   {
      printf( "%s\n", strerror( errno ) ); // No such file or directory
   }
}

// ------------------------------------------------------------------

TEST_F( UTDemEventMemoryManager, processSystemEvent_OperationCycleStart_emptyRepo )
{
   DiaglogSystemState f_state { DiaglogSystemState::DIAGLOG_EVENT_OPERATION_CYCLE_START };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processSystemEvent( f_state ) );
}

// ------------------------------------------------------------------

TEST_F( UTDemEventMemoryManager, processSystemEvent_OperationCycleStart )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   DiaglogSystemState f_state { DiaglogSystemState::DIAGLOG_EVENT_OPERATION_CYCLE_START };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processSystemEvent( f_state ) );
}

// ------------------------------------------------------------------

TEST_F( UTDemEventMemoryManager, processSystemEvent_OperationCycleEnd_emptyRepo )
{
   DiaglogSystemState f_state { DiaglogSystemState::DIAGLOG_EVENT_OPERATION_CYCLE_END };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processSystemEvent( f_state ) );
}

// ------------------------------------------------------------------

TEST_F( UTDemEventMemoryManager, processSystemEvent_OperationCycleEnd )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   DiaglogSystemState f_state { DiaglogSystemState::DIAGLOG_EVENT_OPERATION_CYCLE_END };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processSystemEvent( f_state ) );
}

// ------------------------------------------------------------------

TEST_F( UTDemEventMemoryManager, processSystemEvent_OperationCycleEnd_ConfiguredSnapshot )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemoryConfiguredSnapshot ) );

   DiaglogSystemState f_state { DiaglogSystemState::DIAGLOG_EVENT_OPERATION_CYCLE_END };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processSystemEvent( f_state ) );
}

// ------------------------------------------------------------------

TEST_F( UTDemEventMemoryManager, processSystemEvent_Default_emptyRepo )
{
   // use a value not defined in DiaglogSystemState
   DiaglogSystemState f_state { static_cast<DiaglogSystemState>( 10 ) };

   EXPECT_EQ( DIA_FAILED, m_TestObj->processSystemEvent( f_state ) );
}

// ------------------------------------------------------------------

TEST_F( UTDemEventMemoryManager, processSystemEvent_Default )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   // use a value not defined in DiaglogSystemState
   DiaglogSystemState f_state { static_cast<DiaglogSystemState>( 10 ) };

   EXPECT_EQ( DIA_FAILED, m_TestObj->processSystemEvent( f_state ) );
}

// ------------------------------------------------------------------

#if defined( DEFINE_FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG ) && ( 1 == DEFINE_FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG )
TEST_F( UTDemEventMemoryManager, readClearDTCLimitation_Success_1 )
{
   auto mConfigurationItemDCM    = std::make_unique<ukernel::ConfigurationItem>( "DCM" );
   auto diagCommonPropConfigItem = std::make_unique<ukernel::ConfigurationItem>( "DiagnosticCommonProps" );

   diagCommonPropConfigItem->setAttributeByID( "clearDtcLimitation", static_cast<uint8_t>( 1U ) );
   mConfigurationItemDCM->addChild( diagCommonPropConfigItem );
   std::unique_ptr<ukernel::Configuration> upCfg = std::make_unique<ukernel::Configuration>( "Test" );

   upCfg->addConfigItem( mConfigurationItemDCM );
   m_pConfigMgr->addConfiguration( "TestConfig", std::move( upCfg ) );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->readClearDTCLimitation() );
}

// ------------------------------------------------------------------

// TODO rename
TEST_F( UTDemEventMemoryManager, readClearDTCLimitation_Success_2 )
{
   auto mConfigurationItemDCM    = std::make_unique<ukernel::ConfigurationItem>( "DCM" );
   auto diagCommonPropConfigItem = std::make_unique<ukernel::ConfigurationItem>( "DiagnosticCommonProps" );

   diagCommonPropConfigItem->setAttributeByID( "clearDtcLimitation", static_cast<uint8_t>( 0U ) );
   mConfigurationItemDCM->addChild( diagCommonPropConfigItem );
   std::unique_ptr<ukernel::Configuration> upCfg = std::make_unique<ukernel::Configuration>( "Test" );

   upCfg->addConfigItem( mConfigurationItemDCM );
   m_pConfigMgr->addConfiguration( "TestConfig", std::move( upCfg ) );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->readClearDTCLimitation() );
}
#endif

// ------------------------------------------------------------------

// TODO rename
TEST_F( UTDemEventMemoryManager, readClearDTCLimitation_NoConfig )
{
#if !defined( DEFINE_FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG ) || ( 0 == DEFINE_FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG )
   EXPECT_CALL( *m_pPropertyManager, getProperty( _, An<props::tPropBackendU8&>() ) ).WillOnce( Return( DIA_FAILED ) );
#endif
   EXPECT_EQ( DIA_FAILED, m_TestObj->readClearDTCLimitation() );
}

// ------------------------------------------------------------------

//! Perform a clear request with an invalid memory ID
//!
TEST_F( UTDemEventMemoryManager, processClearRequest_InvalidEventMemoryID )
{
   //Memory ID 10 is not a valid MemID in this case
   uint8_t  memID { 10U };
   uint32_t dtcMask { DEM_CLEAR_ALL_DTC };

   // EXPECT_CALL(*mpPropertyManager, getProperty(_,An<props::tPropBackendU8&>())).WillOnce(Return(DIA_FAILED));
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_TestObj->processClearRequest( memID, dtcMask ) );
}

// ------------------------------------------------------------------

//! Perform a clear request with a valid memory ID
//!
//! Expected result:
//! clear() was called internally with the given dtcMask value.
//!
TEST_F( UTDemEventMemoryManager, processClearRequest_ValidEventMemoryID )
{
   uint16_t memID { m_MockEventMemory->getMemoryID() };
   uint32_t dtcMask { DEM_CLEAR_ALL_DTC };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   EXPECT_CALL( *m_MockEventMemory, clear( dtcMask ) ).WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processClearRequest( memID, dtcMask ) );

   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}

// ------------------------------------------------------------------

//! Perform a clear request for all memory IDs - Failing branch with [DIA_E_NOT_FOUND]
//!
TEST_F( UTDemEventMemoryManager, processClearRequest_InvalidAllEventMemoryIDs )
{
   uint16_t memID { DEM_MEMORY_SELECT_ALL };
   uint32_t dtcMask { 0x0U };

   dem::getInstanceOfEventMemoryManager()->setClearDTCLimitation( false ); // to test that processClearRequest goes into other branch
   EXPECT_EQ( DIA_E_NOT_FOUND, m_TestObj->processClearRequest( memID, dtcMask ) );
   dem::getInstanceOfEventMemoryManager()->setClearDTCLimitation( true );  // reset value
}

// ------------------------------------------------------------------

//! Perform a clear request for all memory IDs - Failing branch with [DIA_E_OUT_OF_RANGE]
//!
TEST_F( UTDemEventMemoryManager, processClearRequest_InvalidDTCMaskAllEventMemoryIDs )
{
   uint16_t memID { DEM_MEMORY_SELECT_ALL };
   uint32_t dtcMask { 0x0U };

   dem::getInstanceOfEventMemoryManager()->setClearDTCLimitation( true );  // reset value
   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_TestObj->processClearRequest( memID, dtcMask ) );
}

// ------------------------------------------------------------------

//! Perform a clear request for all memory IDs - Success branch, calling EventMemory::clear() for all even memories
//!
TEST_F( UTDemEventMemoryManager, processClearRequest_ValidAllEventMemoryIDs )
{
   uint16_t memID { DEM_MEMORY_SELECT_ALL };
   uint32_t dtcMask { DEM_CLEAR_ALL_DTC };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   EXPECT_CALL( *m_MockEventMemory, clear( dtcMask ) ).WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processClearRequest( memID, dtcMask ) );

   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}

//! Perform a clear request for all event memories where `EventMemoryManager::queryPluginByKey` will fail
//!
//! Note: Because the tested branch is not implemented, this UT is just to cover the failing branch
TEST_F( UTDemEventMemoryManager, processClearRequest_AllMemories_FailToGetPlugin )
{
   uint16_t memID { DEM_MEMORY_SELECT_ALL };
   uint32_t dtcMask { DEM_CLEAR_ALL_DTC };

   EXPECT_EQ( DIA_SUCCESS, m_TestObjMock->addEventMemory( m_MockEventMemory ) );
   m_TestObjMock->setClearDTCLimitation( false );

   EXPECT_CALL( *m_TestObjMock, queryPluginByKey( _, _ ) )
   .WillRepeatedly(
      DoAll( SetArgReferee<1>( nullptr ), Return( DIA_FAILED ) )
      );

   EXPECT_EQ( DIA_E_NOT_FOUND, m_TestObjMock->processClearRequest( memID, dtcMask ) );

   ::testing::Mock::AllowLeak( m_TestObjMock.get() );
}

//! Perform a clear request for a specific event memory where `EventMemoryManager::queryPluginByKey` will fail
//!
//! Note: Because the tested branch is not implemented, this UT is just to cover the branch
TEST_F( UTDemEventMemoryManager, processClearRequest_SpecificMemory_FailToGetPlugin )
{
   uint16_t memID { m_MockEventMemory->getMemoryID() };
   uint32_t dtcMask { DEM_CLEAR_ALL_DTC };

   EXPECT_EQ( DIA_SUCCESS, m_TestObjMock->addEventMemory( m_MockEventMemory ) );
   m_TestObjMock->setClearDTCLimitation( false );

   EXPECT_CALL( *m_TestObjMock, queryPluginByKey( _, _ ) ).WillRepeatedly( Return( DIA_FAILED ) );

   EXPECT_EQ( DIA_E_NOT_FOUND, m_TestObjMock->processClearRequest( memID, dtcMask ) );

   ::testing::Mock::AllowLeak( m_TestObjMock.get() );
}
// ------------------------------------------------------------------

// mrd6hi   temporarily disabled because we dont read DTC limitation on each request anymore. Therefore, we need a
//          new Test
TEST_F( UTDemEventMemoryManager, DISABLED_processClearRequest_Dtcmaskcheck )
{
   uint8_t  memID { 1U };
   uint32_t dtcMask { 0xFFU };

#if !defined( DEFINE_FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG )
   EXPECT_CALL( *m_pPropertyManager, getProperty( _, An<props::tPropBackendU8&>() ) ).WillOnce( Invoke( fakePropertyUTClearDTCLimitation_1 ) );
#endif

   EXPECT_EQ( DIA_E_OUT_OF_RANGE, m_TestObj->processClearRequest( memID, dtcMask ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

//! Add Event Memory and check the number of added Memories
//!
TEST_F( UTDemEventMemoryManager, addEventMemory )
{
   EXPECT_EQ( 0U, m_TestObj->getNumberOfEventMemories() );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );
   EXPECT_EQ( 1U, m_TestObj->getNumberOfEventMemories() );
}

// ----------------------------------------------------------------------------------------------------------------- //

//! Query an Event Memory which does not exists
//!
TEST_F( UTDemEventMemoryManager, queryEventMemoryByEventMemoryID_nonExist )
{
   std::shared_ptr<EventMemory> l_queryEventMemory;

   EXPECT_EQ( DIA_E_NOT_FOUND, m_TestObj->queryEventMemoryByEventMemoryID( 1U, l_queryEventMemory ) );
}

// ------------------------------------------------------------------

//! Add Event Memory and query for this Memory
//!
TEST_F( UTDemEventMemoryManager, queryEventMemoryByEventMemoryID )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   std::shared_ptr<EventMemory> l_queryEventMemory;

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->queryEventMemoryByEventMemoryID( m_MemoryData.m_MockEventMemoryConfigs[0]->m_UdsMemoryID, l_queryEventMemory ) );
}

// ------------------------------------------------------------------

//! Perform Operation Cycle Start with an empty Repo (Memory Repo)
//!
TEST_F( UTDemEventMemoryManager, processOperationCycleStart_emptyRepo )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processOperationCycleStart() );
}

// ------------------------------------------------------------------

//! Perform Operation Cycle Start with an added Repo (Memory Repo)
//!
TEST_F( UTDemEventMemoryManager, processOperationCycleStart )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processOperationCycleStart() );
}

// ------------------------------------------------------------------

//! Perform Operation Cycle End with an empty Repo (Memory Repo)
//!
TEST_F( UTDemEventMemoryManager, processOperationCycleEnd_emptyRepo )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processOperationCycleEnd( 0U ) );
}

// ------------------------------------------------------------------

//! Perform Operation Cycle End with an added Repo (Memory Repo)
//!
TEST_F( UTDemEventMemoryManager, processOperationCycleEnd )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processOperationCycleEnd( 0U ) );
}

// ------------------------------------------------------------------

//! Process a Test Report with an empty Repo (Memory Repo)
//!
TEST_F( UTDemEventMemoryManager, processTestReport_emptyRepo )
{
   auto tmp_TestReport = std::make_shared<MockDemTestReport>();

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processTestReport( tmp_TestReport ) );
}

//------------------------------------------------------------------

//!  Process a Test Report with a nullptr
//!
TEST_F( UTDemEventMemoryManager, processTestReport_nullPointer )
{
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_TestObj->processTestReport( nullptr ) );
}

// ------------------------------------------------------------------

//! Process a Test Report with memory process report fail
//!
TEST_F( UTDemEventMemoryManager, processTestReport_memoryProcessReportFail )
{
   auto tmp_TestReport = std::make_shared<MockDemTestReport>();

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );
   EXPECT_CALL( *m_MockEventMemory, processTestReport( _ ) ).WillOnce( testing::Return( DIA_FAILED ) );
   EXPECT_EQ( DIA_FAILED, m_TestObj->processTestReport( tmp_TestReport ) );
}

// ------------------------------------------------------------------

//! Process a Test Report with an added Repo (Memory Repo) and wrong ITC
//!
TEST_F( UTDemEventMemoryManager, processTestReport_withWrongITC )
{
   auto tmp_TestReport = std::make_shared<MockDemTestReport>();

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processTestReport( tmp_TestReport ) ); // even when ITC is ignored by the event memories, the result is set to success
}

// ------------------------------------------------------------------

//! Process a Test Report with an added Repo (Memory Repo) and correct ITC
//!
TEST_F( UTDemEventMemoryManager, processTestReport_withCorrectITC )
{
   auto tmp_TestReport = std::make_shared<MockDemTestReport>( 0x01, TestReportStatus::NONE );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processTestReport( tmp_TestReport ) );
}

// ------------------------------------------------------------------

//! Process a Test Report with an added Repo (Memory Repo) and correct ITC
//!
TEST_F( UTDemEventMemoryManager, processTestReport_EventRecordIsNullptr )
{
   std::unique_ptr<MockDemEventMemoryConfiguration> upConfig;
   std::shared_ptr<MockDemEventMemory>              spTestObj;

   upConfig  = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0] );
   spTestObj = std::make_shared<MockDemEventMemory>( std::move( upConfig ) );
   spTestObj->mockAddNullptrEventRecord();
   auto tmp_TestReport = std::make_shared<MockDemTestReport>( 0x01U, TestReportStatus::NONE );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( spTestObj ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processTestReport( tmp_TestReport ) );
}

// ------------------------------------------------------------------

/// Description:
///    Get the status using DTC
///
/// Expected result:
///    DIA_SUCCESS is returned  after processGetStatusByDTC
TEST_F( UTDemEventMemoryManager, processGetStatusByDTC_Success )
{
   DTC const dtc { 0x300012U };
   uint8_t   memID { 0x01U };
   uint8_t   status { 0 };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   EXPECT_CALL( *m_MockEventMemory, getStatusByDTC( dtc, An<uint8_t&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processGetStatusByDTC( memID, dtc, status ) );

   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}
// ------------------------------------------------------------------

/// Description:
///    Get the status using DTC with invalid memid
///
/// Expected result:
///    DIA_FAILED is returned  after processGetStatusByDTC
TEST_F( UTDemEventMemoryManager, processGetStatusByDTC_InvalidMemID )
{
   DTC const dtc { 0x300012U };
   uint8_t   memID { 0x09U };//Invalid memid
   uint8_t   status { 0 };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   EXPECT_EQ( DIA_FAILED, m_TestObj->processGetStatusByDTC( memID, dtc, status ) );

   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}

// ------------------------------------------------------------------

/// Description:
///    Get the status using DTC when queryPluginByKey return DIA_FAILED
///
/// Expected result:
///    DIA_FAILED is returned after processGetStatusByDTC
TEST_F( UTDemEventMemoryManager, processGetStatusByDTC_Fail_queryPluginByKey_failed )
{
   uint16_t  memID { 0x01U };
   DTC const dtc { 0x300012U };
   uint8_t   resultStatus { 0 };

   EXPECT_EQ( DIA_SUCCESS, m_TestObjMock->addEventMemory( m_MockEventMemory ) );

   EXPECT_CALL( *m_TestObjMock, queryPluginByKey( _, _ ) ).WillOnce( testing::Return( DIA_FAILED ) );

   EXPECT_EQ( DIA_FAILED, m_TestObjMock->processGetStatusByDTC( memID, dtc, resultStatus ) );
}

// ------------------------------------------------------------------

/// Description:
///    Get the status using ITC
///
/// Expected result:
///    DIA_SUCCESS is returned  after processGetStatusByITC
TEST_F( UTDemEventMemoryManager, processGetStatusByITC_Success )
{
   ITC const itc { 0x00000003U };
   uint8_t   memID { 0x01U };
   uint8_t   status { 0 };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   EXPECT_CALL( *m_MockEventMemory, getStatusByITC( itc, An<uint8_t&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processGetStatusByITC( memID, itc, status ) );

   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}
// ------------------------------------------------------------------

/// Description:
///    Get the status using ITC with invalid memid
///
/// Expected result:
///    DIA_FAILED is returned  after processGetStatusByITC
TEST_F( UTDemEventMemoryManager, processGetStatusByITC_InvalidMemID )
{
   ITC const itc { 0x00000003U };
   uint8_t   memID { 0x09U };//Invalid memid
   uint8_t   status { 0 };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   EXPECT_EQ( DIA_FAILED, m_TestObj->processGetStatusByITC( memID, itc, status ) );

   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}

// ------------------------------------------------------------------

/// Description:
///    Get number of DTC using status mask
///
/// Expected result:
///    DIA_SUCCESS is returned  after processGetNumberOfDTCbyStatusMask
TEST_F( UTDemEventMemoryManager, processGetNumberOfDTCbyStatusMask_Success )
{
   uint8_t  statusMask { 0x50U }; //Check for no of DTCs with initial Status value
   uint8_t  memID { 0x01U };
   uint32_t numberOfDTC { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   EXPECT_CALL( *m_MockEventMemory, processGetNumberOfDTCByStatusMask( statusMask, An<uint32_t&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processGetNumberOfDTCByStatusMask( memID, statusMask, numberOfDTC ) );

   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}
// ------------------------------------------------------------------

/// Description:
///    Get number of DTC using status mask , fail case
///
/// Expected result:
///    DIA_FAILED is returned  after processGetNumberOfDTCbyStatusMask
TEST_F( UTDemEventMemoryManager, processGetNumberOfDTCbyStatusMask_Failed )
{
   uint8_t  statusMask { 0x50U }; //Check for no of DTCs with initial Status value
   uint8_t  memID { 0x01U };
   uint32_t numberOfDTC { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   m_MockEventMemory->mockEmptyRecordsVector(); // This enforces a DIA_FAILED from processGetNumberOfDTCByStatusMask
   EXPECT_EQ( DIA_FAILED, m_TestObj->processGetNumberOfDTCByStatusMask( memID, statusMask, numberOfDTC ) );

   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}
// ------------------------------------------------------------------

/// Description:
///    Get number of DTC using invalid status mask
///
/// Expected result:
///    DIA_SUCCESS is returned  after processGetNumberOfDTCbyStatusMask with Count 0
TEST_F( UTDemEventMemoryManager, processGetNumberOfDTCbyStatusMask_InvalidStatusMask )
{
   uint8_t  statusMask { 0x01U }; //invalid mask, count is 0
   uint8_t  memID { 0x01U };
   uint32_t numberOfDTC { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   EXPECT_CALL( *m_MockEventMemory, processGetNumberOfDTCByStatusMask( statusMask, An<uint32_t&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processGetNumberOfDTCByStatusMask( memID, statusMask, numberOfDTC ) );
   ASSERT_EQ( 0U, numberOfDTC );

   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}
// ------------------------------------------------------------------

/// Description:
///    Get number of DTC using status mask with invalid memID
///
/// Expected result:
///    DIA_FAILED is returned  due to invalid memID
TEST_F( UTDemEventMemoryManager, processGetNumberOfDTCbyStatusMask_InvalidMemID )
{
   uint8_t  statusMask { 0x50U }; //Check for no of DTCs with initial Status value
   uint8_t  memID { 0x09U };
   uint32_t numberOfDTC { 0U };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   EXPECT_EQ( DIA_FAILED, m_TestObj->processGetNumberOfDTCByStatusMask( memID, statusMask, numberOfDTC ) );

   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}
// ------------------------------------------------------------------

/// Description:
///    Get number of DTC with invalid Memory
///
/// Expected result:
///    DIA_FAILED is returned  due to invalid memID
TEST_F( UTDemEventMemoryManager, processGetNumberOfDTCbyStatusMask_InvalidMemory )
{
   uint8_t  statusMask { 0x50U }; //Check for no of DTCs with initial Status value
   uint8_t  memID { 0x01U };      // Valid memID but the Eventmemory is not added
   uint32_t numberOfDTC { 0U };

   EXPECT_EQ( DIA_FAILED, m_TestObj->processGetNumberOfDTCByStatusMask( memID, statusMask, numberOfDTC ) );
}
// ------------------------------------------------------------------

/// Description:
///    Get snapshot data by DTC
///
/// Expected result:
///    DIA_SUCCESS is returned  after processGetSnapShotDataByDTCNumber
TEST_F( UTDemEventMemoryManager, processGetSnapShotDataByDTCNumber_Success )
{
   uint8_t                                          memID { 0x01U };
   uint8_t const                                    recNo { 0xFFU }; //All Records
   DTC const                                        dtc { 0x300012U };
   std::vector<std::shared_ptr<SnapshotDataRecord>> snapShotDataRecordVector;

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   EXPECT_CALL( *m_MockEventMemory, getSnapshotData( dtc, recNo, An<std::vector<std::shared_ptr<SnapshotDataRecord>>&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processGetSnapShotDataByDTCNumber( memID, dtc, recNo, snapShotDataRecordVector ) );

   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}

// ------------------------------------------------------------------

/// Description:
///    Get snapshot data by DTC with invalid memid
///
/// Expected result:
///    DIA_FAILED is returned  after processGetSnapShotDataByDTCNumber
TEST_F( UTDemEventMemoryManager, processGetSnapShotDataByDTCNumber_Fail_InvalidMemID )
{
   uint8_t                                          memID { 0x03U }; //Invalid memID
   uint8_t const                                    recNo { 0xFFU };
   DTC const                                        dtc { 0x300012U };
   std::vector<std::shared_ptr<SnapshotDataRecord>> snapShotDataRecordVector;

   EXPECT_EQ( DIA_FAILED, m_TestObj->processGetSnapShotDataByDTCNumber( memID, dtc, recNo, snapShotDataRecordVector ) );
}

// ------------------------------------------------------------------

/// Description:
///    Get snapshot data by invalid DTC
///
/// Expected result:
///    DIA_E_ITC_IGNORED is returned  after processGetSnapShotDataByDTCNumber
TEST_F( UTDemEventMemoryManager, processGetSnapShotDataByDTCNumber_Fail_InvalidDTC )
{
   uint8_t                                          memID { 0x01U };
   uint8_t const                                    recNo { 0x01U };
   DTC const                                        dtc { 0x000000U }; //Invalid DTC
   std::vector<std::shared_ptr<SnapshotDataRecord>> snapShotDataRecordVector;

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   EXPECT_EQ( DIA_E_ITC_IGNORED, m_TestObj->processGetSnapShotDataByDTCNumber( memID, dtc, recNo, snapShotDataRecordVector ) );

   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}

// ------------------------------------------------------------------

/// Description:
///    Get snapshot data by DTC with invalid recNo
///
/// Expected result:
///    DIA_E_NOT_FOUND is returned  after processGetSnapShotDataByDTCNumber
TEST_F( UTDemEventMemoryManager, processGetSnapShotDataByDTCNumber_Fail_InvalidRecNo )
{
   uint8_t                                          memID { 0x01U };
   uint8_t const                                    recNo { 0x00U }; //Invalid recNo
   DTC const                                        dtc { 0x300012U };
   std::vector<std::shared_ptr<SnapshotDataRecord>> snapShotDataRecordVector;

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   EXPECT_EQ( DIA_E_NOT_FOUND, m_TestObj->processGetSnapShotDataByDTCNumber( memID, dtc, recNo, snapShotDataRecordVector ) );

   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}

// ------------------------------------------------------------------

/// Description:
///    Get snapshot data by DTC when queryPluginByKey return DIA_FAILED
///
/// Expected result:
///    DIA_FAILED is returned after processGetSnapShotDataByDTCNumber
TEST_F( UTDemEventMemoryManager, processGetSnapShotDataByDTCNumber_Fail_queryPluginByKey_failed )
{
   uint16_t                                         memID { 0x01U };
   uint8_t const                                    recNo { 0xFFU };
   DTC const                                        dtc { 0x300012U };
   std::vector<std::shared_ptr<SnapshotDataRecord>> snapShotDataRecordVector;

   EXPECT_EQ( DIA_SUCCESS, m_TestObjMock->addEventMemory( m_MockEventMemory ) );

   EXPECT_CALL( *m_TestObjMock, queryPluginByKey( _, _ ) ).WillOnce( testing::Return( DIA_FAILED ) );

   EXPECT_EQ( DIA_FAILED, m_TestObjMock->processGetSnapShotDataByDTCNumber( memID, dtc, recNo, snapShotDataRecordVector ) );
}

// ------------------------------------------------------------------

/// Description:
///    Get Extended data by DTC
///
/// Expected result:
///    DIA_SUCCESS is returned  after processGetExtDataByDTCNumber
TEST_F( UTDemEventMemoryManager, processGetExtDataByDTCNumber_Success )
{
   uint8_t                                          memID { 0x01U };
   uint8_t const                                    recNo { 0xFFU }; //All Records
   DTC const                                        dtc { 0x300012U };
   std::vector<std::shared_ptr<ExtendedDataRecord>> extendedDataRecordVector;

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   EXPECT_CALL( *m_MockEventMemory, getExtendedData( dtc, recNo, An<std::vector<std::shared_ptr<ExtendedDataRecord>>&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processGetExtDataByDTCNumber( memID, dtc, recNo, extendedDataRecordVector ) );

   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}

// ------------------------------------------------------------------

/// Description:
///    Get extended data by DTC with invalid memid
///
/// Expected result:
///    DIA_FAILED is returned  after processGetExtDataByDTCNumber
TEST_F( UTDemEventMemoryManager, processGetExtDataByDTCNumber_Fail_InvalidMemID )
{
   uint8_t                                          memID { 0x03U }; //Invalid memID
   uint8_t const                                    recNo { 0xFFU };
   DTC const                                        dtc { 0x300012U };
   std::vector<std::shared_ptr<ExtendedDataRecord>> extendedDataRecordVector;

   EXPECT_EQ( DIA_FAILED, m_TestObj->processGetExtDataByDTCNumber( memID, dtc, recNo, extendedDataRecordVector ) );
}

// ------------------------------------------------------------------

/// Description:
///    Get extended data by invalid DTC
///
/// Expected result:
///    DIA_E_ITC_IGNORED is returned  after processGetExtDataByDTCNumber
TEST_F( UTDemEventMemoryManager, processGetExtDataByDTCNumber_Fail_InvalidDTC )
{
   uint8_t                                          memID { 0x01U };
   uint8_t const                                    recNo { 0x01U };
   DTC const                                        dtc { 0x000000U }; //Invalid DTC
   std::vector<std::shared_ptr<ExtendedDataRecord>> extendedDataRecordVector;

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   EXPECT_EQ( DIA_E_ITC_IGNORED, m_TestObj->processGetExtDataByDTCNumber( memID, dtc, recNo, extendedDataRecordVector ) );

   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}

// ------------------------------------------------------------------

/// Description:
///    Get extended data by DTC with invalid recNo
///
/// Expected result:
///    DIA_E_NOT_FOUND is returned  after processGetExtDataByDTCNumber
TEST_F( UTDemEventMemoryManager, processGetExtDataByDTCNumber_Fail_InvalidRecNo )
{
   uint8_t                                          memID { 0x01U };
   uint8_t const                                    recNo { 0x00U }; //Invalid recNo
   DTC const                                        dtc { 0x300012U };
   std::vector<std::shared_ptr<ExtendedDataRecord>> extendedDataRecordVector;

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   EXPECT_EQ( DIA_E_NOT_FOUND, m_TestObj->processGetExtDataByDTCNumber( memID, dtc, recNo, extendedDataRecordVector ) );

   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}

// ------------------------------------------------------------------

/// Description:
///    Get extended data by DTC when queryPluginByKey return DIA_FAILED
///
/// Expected result:
///    DIA_FAILED is returned after processGetExtDataByDTCNumber
TEST_F( UTDemEventMemoryManager, processGetExtDataByDTCNumber_Fail_queryPluginByKey_failed )
{
   uint16_t                                         memID { 0x01U };
   uint8_t const                                    recNo { 0xFFU };
   DTC const                                        dtc { 0x300012U };
   std::vector<std::shared_ptr<ExtendedDataRecord>> extendedDataRecordVector;

   EXPECT_EQ( DIA_SUCCESS, m_TestObjMock->addEventMemory( m_MockEventMemory ) );

   EXPECT_CALL( *m_TestObjMock, queryPluginByKey( _, _ ) ).WillOnce( testing::Return( DIA_FAILED ) );

   EXPECT_EQ( DIA_FAILED, m_TestObjMock->processGetExtDataByDTCNumber( memID, dtc, recNo, extendedDataRecordVector ) );
}

// ------------------------------------------------------------------

//! Process a call to get the FaultDetectionCOunter (FDC)using DTC
//!
TEST_F( UTDemEventMemoryManager, processGetFDCByDTC )
{
   DTC const dtc { 0x300012 };
   int8_t    fdc { 0 };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   EXPECT_CALL( *m_MockEventMemory, processGetFDCByDTC( dtc, An<int8_t&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processGetFDCByDTC( dtc, fdc ) );

   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}

// ------------------------------------------------------------------

//! Process a call to get the FaultDetectionCOunter (FDC) using ITC
//!
TEST_F( UTDemEventMemoryManager, processGetFDCByITC )
{
   ITC const itc { 0x00000003 };
   int8_t    fdc { 0 };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   EXPECT_CALL( *m_MockEventMemory, processGetFDCByITC( itc, An<int8_t&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processGetFDCByITC( itc, fdc ) );

   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}

// ------------------------------------------------------------------

//! Process a close operation with an empty Repo (Memory Repo)
//!
TEST_F( UTDemEventMemoryManager, close_emptyRepo )
{
   m_TestObj->close();
}

// ------------------------------------------------------------------

//! Process a close operation with an added Repo (Memory Repo)
//!
TEST_F( UTDemEventMemoryManager, close )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );
   m_TestObj->close();
}

// ------------------------------------------------------------------

//! Process a read config
//!
TEST_F( UTDemEventMemoryManager, readConfig )
{
   std::vector<std::string> l_ConfigPath;

   m_TestObj->readConfig( l_ConfigPath );
}

// ------------------------------------------------------------------

//! Process a read of snapshotData
//! - check if we only record a Snapshot if FAILED bit change from 0 to 1
TEST_F( UTDemEventMemoryManager, getSnapshotDataRecord_ForFailedTestReportCalculated )
{
   ITC const     itc { 0x00000003U };
   DTC const     dtc { 0x300012U };
   uint8_t const memID { 0x01U };
   uint8_t const recNo { 0xFFU };

   auto tmp_TestReportPassed = std::make_shared<MockDemTestReport>( itc, TestReportStatus::PASSED );
   auto tmp_TestReportFailed = std::make_shared<MockDemTestReport>( itc, TestReportStatus::FAILED );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processTestReport( tmp_TestReportPassed ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processTestReport( tmp_TestReportFailed ) );
   // This calls should not be recorded because FAIL bit does not change from 0 to 1
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processTestReport( tmp_TestReportFailed ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processTestReport( tmp_TestReportPassed ) );

   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA )
   {
      std::vector<std::shared_ptr<SnapshotDataRecord>> snapRecords;
      tDiaResult                                       retCode = m_TestObj->processGetSnapShotDataByDTCNumber( memID, dtc, recNo, snapRecords );

      ASSERT_EQ( DIA_SUCCESS, retCode );

      // we will record one snapshot
      ASSERT_EQ( static_cast<size_t>( 1U ), snapRecords.size() );
      EXPECT_EQ( 1U, snapRecords[0]->m_SnapshotRecordNumber );

      // we will collect data from 2 DIDs
      if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_DATA_V1 )
      {
         ASSERT_EQ( static_cast<size_t>( 2U ), snapRecords[0]->m_SnapshotDataRepo.size() );

         EXPECT_EQ( 1U, snapRecords[0]->m_SnapshotDataRepo[0]->m_DID );
         // Data size is 4U for each DID
         EXPECT_EQ( static_cast<size_t>( 4U ), snapRecords[0]->m_SnapshotDataRepo[0]->m_Data.size() );

         EXPECT_EQ( 2U, snapRecords[0]->m_SnapshotDataRepo[1]->m_DID );
         // Data size is 4U for each DID
         EXPECT_EQ( static_cast<size_t>( 4U ), snapRecords[0]->m_SnapshotDataRepo[1]->m_Data.size() );
      }
   } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA

   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}

// ------------------------------------------------------------------

//! Process a read of extendedData
//! - check if we only record a Extended if FAILED bit change from 0 to 1
TEST_F( UTDemEventMemoryManager, getExtendedDataRecord_ForFailedTestReport )
{
   ITC const     itc { 0x00000003U };
   DTC const     dtc { 0x300012U };
   uint8_t const memID { 0x01U };
   uint8_t const recNo { 0xFFU };

   auto tmp_TestReportPassed = std::make_shared<MockDemTestReport>( itc, TestReportStatus::PASSED );
   auto tmp_TestReportFailed = std::make_shared<MockDemTestReport>( itc, TestReportStatus::FAILED );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processTestReport( tmp_TestReportPassed ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processTestReport( tmp_TestReportFailed ) );
   // This calls should not be recorded because FAIL bit does not change from 0 to 1
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processTestReport( tmp_TestReportFailed ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processTestReport( tmp_TestReportPassed ) );

   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
   {
      std::vector<std::shared_ptr<ExtendedDataRecord>> extendedRecords;
      tDiaResult                                       retCode { m_TestObj->processGetExtDataByDTCNumber( memID, dtc, recNo, extendedRecords ) };

      ASSERT_EQ( DIA_SUCCESS, retCode );

      if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_DATA_V1 )
      {
         ASSERT_EQ( static_cast<size_t>( 2U ), extendedRecords.size() );
         EXPECT_EQ( 1U, extendedRecords[0]->m_ExtendedRecordNumber );
         EXPECT_EQ( 2U, extendedRecords[1]->m_ExtendedRecordNumber );
      }
      else
      {
         ASSERT_EQ( static_cast<size_t>( 0U ), extendedRecords.size() );
      }
   } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA

   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}

//! Process a read of snapshot identification
//! - check if we only record a Snapshot if FAILED bit change from 0 to 1
TEST_F( UTDemEventMemoryManager, getSnapshotIdentification_ForFailedTestReportCalculated )
{
   ITC const     itc { 0x00000003U };
   DTC const     dtc { 0x300012U };
   uint8_t const memID { 0x01U };

   auto tmp_TestReportPassed = std::make_shared<MockDemTestReport>( itc, TestReportStatus::PASSED );
   auto tmp_TestReportFailed = std::make_shared<MockDemTestReport>( itc, TestReportStatus::FAILED );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processTestReport( tmp_TestReportPassed ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processTestReport( tmp_TestReportFailed ) );
   // This calls should not be recorded because FAIL bit does not change from 0 to 1
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processTestReport( tmp_TestReportFailed ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processTestReport( tmp_TestReportPassed ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processTestReport( tmp_TestReportFailed ) );

   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA )
   {
      std::list<IErrorLogSnapshotIdResult> snapShotIdList;
      std::list<IErrorLogSnapshotIdResult> snapShotIdList_copy;
      tDiaResult                           retCode = m_TestObj->processSnapShotIdentification( memID, snapShotIdList );

      // to check assign operator
      snapShotIdList_copy = snapShotIdList;

      ASSERT_EQ( DIA_SUCCESS, retCode );

      ASSERT_EQ( snapShotIdList.size(), snapShotIdList_copy.size() );

      auto iter1 = snapShotIdList.begin();
      auto iter2 = snapShotIdList_copy.begin();

      for( auto i = 0U; i < snapShotIdList.size(); ++i )
      {
         ASSERT_EQ( iter1->dtc, iter2->dtc );
         ASSERT_EQ( iter1->recNo, iter2->recNo );
         ++iter1;
         ++iter2;
      }

      // we will have two snapshots
      if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_DATA_V1 )
      {
         ASSERT_EQ( static_cast<size_t>( 2U ), snapShotIdList.size() );
         EXPECT_EQ( dtc, snapShotIdList.front().dtc );
         EXPECT_EQ( 1U, snapShotIdList.front().recNo );
         EXPECT_EQ( dtc, snapShotIdList.back().dtc );
         EXPECT_EQ( 2U, snapShotIdList.back().recNo );
      }
   } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA
   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}

/// Description:
///    Test of processSnapShotIdentification() in case of failed result of queryPluginByKey().
///
/// Expected result:
///    Method processSnapShotIdentification() returns DIA_FAILED.
TEST_F( UTDemEventMemoryManager, processSnapShotIdentification_BadCase1 )
{
   uint8_t const memID { 0x01U };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA )
   {
      std::list<IErrorLogSnapshotIdResult> snapShotIdList;

      // remove key to provoce error into processSnapShotIdentification()
      ( (EventMemoryManagerWrapper*) m_TestObj )->removePluginByMemId( memID );

      // call to be tested method
      EXPECT_EQ( DIA_FAILED, m_TestObj->processSnapShotIdentification( memID, snapShotIdList ) );
   } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA
   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}

/// Description:
///    Test of call of processSnapShotIdentification for the case that one event record contains
///    a nullptr.
///
/// Expected result:
///    No crash, method returns a DIA_FAILED.
TEST_F( UTDemEventMemoryManager, processSnapShotIdentification_BadCase2_EventRecordIsNull )
{
   uint8_t const                                    memID { 0x01U };
   EventMemoryManager*                              pTestObj { getInstanceOfEventMemoryManager() };
   std::unique_ptr<MockDemEventMemoryConfiguration> pConfig { std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0] ) };
   std::shared_ptr<MockDemEventMemory>              mockEventMemory { std::make_shared<MockDemEventMemory>( std::move( pConfig ) ) };

   mockEventMemory->mockAddNullptrEventRecord();

   // add new event memory
   EXPECT_EQ( DIA_SUCCESS, pTestObj->addEventMemory( mockEventMemory ) );

   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA )
   {
      std::list<IErrorLogSnapshotIdResult> snapShotIdList;
      EXPECT_EQ( DIA_FAILED, pTestObj->processSnapShotIdentification( memID, snapShotIdList ) );
   } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA
}

/// Description:
///    Test call of processSnapShotIdentification() for the case that there is an invalid
///    event record in EventMemory (SnapshotDataRecord is nullptr).
///
/// Expected result:
///    No crash, method returns DIA_SUCCESS.
TEST_F( UTDemEventMemoryManager, processSnapShotIdentification_SnapshotDataRecordIsNull )
{
   ITC const                                        itc { 0x00000003U };
   uint8_t const                                    memID { 0x01U };
   EventMemoryManager*                              pTestObj { getInstanceOfEventMemoryManager() };
   std::unique_ptr<MockDemEventMemoryConfiguration> pConfig { std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0] ) };
   std::shared_ptr<MockDemEventMemory>              mockEventMemory { std::make_shared<MockDemEventMemory>( std::move( pConfig ) ) };

   mockEventMemory->mockAddEventRecords();

   // add new event memory
   EXPECT_EQ( DIA_SUCCESS, pTestObj->addEventMemory( mockEventMemory ) );

   // add passed test report
   auto tmp_TestReportPassed = std::make_shared<MockDemTestReport>( itc, TestReportStatus::PASSED );

   EXPECT_EQ( DIA_SUCCESS, pTestObj->processTestReport( tmp_TestReportPassed ) );
   // add failed test report
   auto tmp_TestReportFailed = std::make_shared<MockDemTestReport>( itc, TestReportStatus::FAILED );

   EXPECT_EQ( DIA_SUCCESS, pTestObj->processTestReport( tmp_TestReportFailed ) );

   mockEventMemory->mock_invalidateEventRecord();

   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA )
   {
      std::list<IErrorLogSnapshotIdResult> snapShotIdList;
      EXPECT_EQ( DIA_SUCCESS, pTestObj->processSnapShotIdentification( memID, snapShotIdList ) );
   } // FeatureToggle::FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA
}

TEST_F( UTDemEventMemoryManager, getSnapshotDataRecord_ForFailedTestReportCalculated_2 )
{
   ITC const     l_ITC { 0x01U };
   DTC const     l_DTC { 0x300012U };
   uint8_t const l_MemID { 0x01U };
   uint8_t const l_RecNo { 0xFFU };

   auto tmp_TestReportFailed = std::make_shared<MockDemTestReport>( l_ITC, TestReportStatus::FAILED );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processTestReport( tmp_TestReportFailed ) );
   // This call should not be recorded because not bits change
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processTestReport( tmp_TestReportFailed ) );

   std::vector<std::shared_ptr<SnapshotDataRecord>> snapShotDataRecordVector;

   EXPECT_CALL( *m_MockEventMemory, getSnapshotData( l_DTC, l_RecNo, An<std::vector<std::shared_ptr<SnapshotDataRecord>>&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processGetSnapShotDataByDTCNumber( l_MemID, l_DTC, l_RecNo, snapShotDataRecordVector ) );

   testing::Mock::AllowLeak( m_MockEventMemory.get() );
}


TEST_F( UTDemEventMemoryManager, DISABLED_getSnapshotDataRecord_ForFailedTestReportConfigured )
{
   // ITC const     itc { 0x00000003U };
   // DTC const     dtc { 0x300012U };
   // uint8_t const memID { 0x01U };
   // uint8_t const f_RecNo { 0U };

   // auto tmp_TestReportFirst  = std::make_shared<TestReport>( itc, TestReportStatus::PASSED );
   // auto tmp_TestReportPreFailed = std::make_shared<TestReport>( itc, TestReportStatus::PREFAILED );
   // auto tmp_TestReportFailed = std::make_shared<TestReport>( itc, TestReportStatus::FAILED );

   // EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( mMockEventMemoryConfiguredSnapshot ) );

   // EXPECT_EQ( DIA_SUCCESS, m_TestObj->processTestReport( tmp_TestReportFirst ) );
   // EXPECT_EQ( DIA_SUCCESS, m_TestObj->processTestReport( tmp_TestReportPreFailed ) );
   // // This call should not be recorded because not bits change
   // EXPECT_EQ( DIA_SUCCESS, m_TestObj->processTestReport( tmp_TestReportFailed ) );

   // std::vector<std::shared_ptr<SnapshotDataRecord>> snapRecords = m_TestObj->getSnapshotDataRecord( memID, dtc );

   // ASSERT_EQ( 1U, snapRecords.size( ) );
   // EXPECT_EQ( 1U, snapRecords[0]->m_SnapshotRecordNumber );

   // testing::Mock::AllowLeak( mMockEventMemoryConfiguredSnapshot.get( ) );
}

// future extension
TEST_F( UTDemEventMemoryManager, DISABLED_persistData )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   // returns DIA_FAILED because PersistenceManage is not mocked yet
   EXPECT_EQ( DIA_FAILED, m_TestObj->persistDataByUID( m_MockEventMemory->getUID() ) );

   // returns DIA_FAILED because PersistenceManage is not mocked yet
   uint16_t const l_MemoryId { m_MockEventMemory->getMemoryID() };

   EXPECT_TRUE( l_MemoryId <= 0xFFu );
   EXPECT_EQ( DIA_FAILED, m_TestObj->persistDataByMemoryId( static_cast<uint8_t>( m_MockEventMemory->getMemoryID() ) ) );
}

// ------------------------------------------------------------------

/// Description:
///    Perform a persistDataByUID where `EventMemoryManager::queryPluginByKey` will pass
///
/// Expected result:
///    DIA_SUCCESS is returned after persistDataByUID
///
TEST_F( UTDemEventMemoryManager, persistDataByUID_queryPluginValid )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );
   EXPECT_CALL( *m_TestObjMock, queryPluginByKey( _, _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *( (MockDemPersistenceManager*) m_MockPersistenceManager ), save( _, _, _ ) ).WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->persistDataByUID( m_MockEventMemory->getUID() ) );
}

// ------------------------------------------------------------------

/// Description:
///    Perform a persistDataByUID where `EventMemoryManager::queryPluginByKey` will fail
///
/// Expected result:
///    DIA_E_STORING_FAILED is returned after persistDataByUID
///
TEST_F( UTDemEventMemoryManager, persistDataByUID_queryPluginFailed )
{
   EXPECT_CALL( *m_TestObjMock, queryPluginByKey( _, _ ) ).WillRepeatedly( Return( DIA_FAILED ) );
   EXPECT_EQ( DIA_E_STORING_FAILED, m_TestObj->persistDataByUID( m_MockEventMemory->getUID() ) );

   ::testing::Mock::AllowLeak( m_TestObjMock.get() );
}

// ------------------------------------------------------------------

/// Description:
///    Perform a persistDataByUID where `PersistenceManager::save` will fail
///
/// Expected result:
///    DIA_E_STORING_FAILED is returned after persistDataByUID
///
TEST_F( UTDemEventMemoryManager, persistDataByUID_saveFailed )
{
   std::unique_ptr<MockDemEventMemoryPersistenceModuleFile> myModule( new MockDemEventMemoryPersistenceModuleFile );

   ASSERT_NE( nullptr, myModule );
   m_MockPersistenceManager->setDemEventMemoryPersistenceModule( std::move( myModule ) );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );
   EXPECT_CALL( *m_TestObjMock, queryPluginByKey( _, _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *( (MockDemPersistenceManager*) m_MockPersistenceManager ), save( _, _, _ ) ).WillOnce( Return( DIA_E_STORING_FAILED ) );

   EXPECT_EQ( DIA_E_STORING_FAILED, m_TestObj->persistDataByUID( m_MockEventMemory->getUID() ) );

   ::testing::Mock::AllowLeak( m_TestObjMock.get() );
}

// ------------------------------------------------------------------

/// Description:
///    Perform a persistDataByMemoryId where save memory will success
///
/// Expected result:
///    DIA_SUCCESS is returned after persistDataByMemoryId
///
TEST_F( UTDemEventMemoryManager, persistDataByMemoryId_IdAll )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );
   EXPECT_CALL( *( (MockDemPersistenceManager*) m_MockPersistenceManager ), save( _, _, _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->persistDataByMemoryId( DEM_MEMORY_SELECT_ALL ) );

   ::testing::Mock::AllowLeak( m_TestObjMock.get() );
}

// ------------------------------------------------------------------

/// Description:
///    Perform a persistDataByMemoryId where save memory will fail
///
/// Expected result:
///    DIA_E_STORING_FAILED is returned after persistDataByMemoryId
///
TEST_F( UTDemEventMemoryManager, persistDataByMemoryId_IdAll_Fail )
{
   std::unique_ptr<MockDemEventMemoryPersistenceModuleFile> myModule( new MockDemEventMemoryPersistenceModuleFile );

   ASSERT_NE( nullptr, myModule );
   EXPECT_CALL( *myModule, persistEventMemory( _, _ ) ).WillRepeatedly( Return( DIA_E_STORING_FAILED ) );
   m_MockPersistenceManager->setDemEventMemoryPersistenceModule( std::move( myModule ) );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );
   EXPECT_CALL( *( (MockDemPersistenceManager*) m_MockPersistenceManager ), save( _, _, _ ) ).WillRepeatedly( Return( DIA_E_STORING_FAILED ) );
   EXPECT_EQ( DIA_E_STORING_FAILED, m_TestObj->persistDataByMemoryId( DEM_MEMORY_SELECT_ALL ) );

   ::testing::Mock::AllowLeak( m_TestObjMock.get() );
}

// ------------------------------------------------------------------

/// Description:
///    Perform a processControlDTCSettingRequest where set control DTC will pass
///
/// Expected result:
///    DIA_SUCCESS is returned after processControlDTCSettingRequest
///
TEST_F( UTDemEventMemoryManager, processControlDTCSettingRequest_Pass )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );
   EXPECT_CALL( *m_MockEventMemory, setControlDTC( _ ) ).WillOnce( testing::Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->processControlDTCSettingRequest( 1 ) );

   ::testing::Mock::AllowLeak( m_TestObjMock.get() );
}

// ------------------------------------------------------------------

/// Description:
///    Perform a processControlDTCSettingRequest where set control DTC will fail
///
/// Expected result:
///    DIA_SUCCESS is returned after processControlDTCSettingRequest
///
TEST_F( UTDemEventMemoryManager, processControlDTCSettingRequest_Fail )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );
   EXPECT_CALL( *m_MockEventMemory, setControlDTC( _ ) ).WillOnce( testing::Return( DIA_FAILED ) );
   EXPECT_EQ( DIA_FAILED, m_TestObj->processControlDTCSettingRequest( 1 ) );

   ::testing::Mock::AllowLeak( m_TestObjMock.get() );
}

// ------------------------------------------------------------------

/// Description:
///    Get the DTC using status Mask when queryPluginByKey return DIA_FAILED
///
/// Expected result:
///    DIA_FAILED is returned after processReadRequest
TEST_F( UTDemEventMemoryManager, processReadRequest_Fail_queryPluginByKey_failed )
{
   uint16_t              memID { 0x01U };
   uint8_t const         dtcGroup { 0x18U };
   std::list<ReadResult> resultList;

   EXPECT_EQ( DIA_SUCCESS, m_TestObjMock->addEventMemory( m_MockEventMemory ) );

   EXPECT_CALL( *m_TestObjMock, queryPluginByKey( _, _ ) ).WillOnce( testing::Return( DIA_FAILED ) );

   EXPECT_EQ( DIA_FAILED, m_TestObjMock->processReadRequest( memID, dtcGroup, resultList ) );
}

// ------------------------------------------------------------------

/// Description:
///    Get supported all DTC when queryPluginByKey return DIA_FAILED
///
/// Expected result:
///    DIA_FAILED is returned after processReadSupportedDTCRequest
TEST_F( UTDemEventMemoryManager, processReadSupportedDTCRequest_Fail_queryPluginByKey_failed )
{
   uint16_t              memID { 0x01U };
   std::list<ReadResult> resultList;

   EXPECT_EQ( DIA_SUCCESS, m_TestObjMock->addEventMemory( m_MockEventMemory ) );

   EXPECT_CALL( *m_TestObjMock, queryPluginByKey( _, _ ) ).WillOnce( testing::Return( DIA_FAILED ) );

   EXPECT_EQ( DIA_FAILED, m_TestObjMock->processReadSupportedDTCRequest( memID, resultList ) );
}

// ------------------------------------------------------------------

/// Description:
///    Get the DTCStatusAvailabilityMask when queryPluginByKey return DIA_FAILED
///
/// Expected result:
///    0xFF is returned after getDTCStatusAvailabilityMask
TEST_F( UTDemEventMemoryManager, getDTCStatusAvailabilityMask_Fail_queryPluginByKey_failed )
{
   uint16_t memID { 0x01U };

   EXPECT_EQ( DIA_SUCCESS, m_TestObjMock->addEventMemory( m_MockEventMemory ) );

   EXPECT_CALL( *m_TestObjMock, queryPluginByKey( _, _ ) ).WillOnce( testing::Return( DIA_FAILED ) );

   EXPECT_EQ( 0xFFU, m_TestObjMock->getDTCStatusAvailabilityMask( memID ) );
}

/// Description:
///    Get the DTCStatusAvailabilityMask when m_pConfig is nullptr.
///
/// Expected result:
///    0xFF is returned after getDTCStatusAvailabilityMask
TEST_F( UTDemEventMemoryManager, getDTCStatusAvailabilityMask_return_defaultValue )
{
   uint16_t memID { 0x01U };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addEventMemory( m_MockEventMemory ) );

   m_MockEventMemory->m_pConfig = nullptr;

   EXPECT_EQ( 0xFFU, m_TestObj->getDTCStatusAvailabilityMask( memID ) );
}

// ------------------------------------------------------------------

} // namespace dem

} // namespace dia
