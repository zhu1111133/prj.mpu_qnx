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

#include "dia_MockDemEventMemory.h"
#include "dia_MockDemEngineManager.h"
#include "dia_MockDemEventMemoryConfiguration.h"
#include "dia_MockDemEventMemoryManager.h"
#include "dia_MockDemTestReport.h"
#define protected   public
#include "dia_DemEngine.h"
#undef protected
#include "dia_InterfaceManager.h"
#include "dia_IDemListener.h"
#include "dia_MockPropertyManager.h"

#include <interfaces/dia_IMockDemEventMemoryListener.h>
#include <dia_utilities.h>

using namespace ::testing;

namespace dia {

namespace dem {

class DemEngineWrapper
   : public DemEngine
{
public:
   void handleGetSnapShotIdentification( uint16_t const f_MemID )
   {
      DemEngine::handleGetSnapShotIdentification( f_MemID );
   }

   void handleControlDTCSetting( uint8_t f_controlType )
   {
      DemEngine::handleControlDTCSetting( f_controlType );
   }

   void handleGetStatusByDTC( uint16_t const f_MemID, uint32_t const f_dtc )
   {
      DemEngine::handleGetStatusByDTC( f_MemID, f_dtc );
   }

   void handleGetStatusByITC( uint16_t const f_MemID, uint32_t const f_itc )
   {
      DemEngine::handleGetStatusByITC( f_MemID, f_itc );
   }

   void handleReadDTCbyStatusMask( uint16_t const f_MemID, uint8_t const f_statusMask )
   {
      DemEngine::handleReadDTCbyStatusMask( f_MemID, f_statusMask );
   }

   void handleReadSupportedDTC( uint16_t const f_memId )
   {
      DemEngine::handleReadSupportedDTC( f_memId );
   }

   void handleReadDTCFaultDetectionCounter( uint16_t const f_memId )
   {
      DemEngine::handleReadDTCFaultDetectionCounter( f_memId );
   }

   void handleGetSnapShotDataByDTCNumber( uint16_t const f_MemID, uint32_t const f_dtcMaskRecord, uint8_t const f_dtcSnapshotRecordNumber )
   {
      DemEngine::handleGetSnapShotDataByDTCNumber( f_MemID, f_dtcMaskRecord, f_dtcSnapshotRecordNumber );
   }

   void handleGetExtendedDataByDTCNumber( uint16_t const f_MemID, uint32_t const f_dtcMaskRecord, uint8_t const f_dtcExtDataRecordNumber )
   {
      DemEngine::handleGetExtendedDataByDTCNumber( f_MemID, f_dtcMaskRecord, f_dtcExtDataRecordNumber );
   }

   void handleGetFDCByDTC( uint32_t const f_dtc )
   {
      DemEngine::handleGetFDCByDTC( f_dtc );
   }

   void handleGetFDCByITC( uint32_t const f_itc )
   {
      DemEngine::handleGetFDCByITC( f_itc );
   }

   void handleReportTestResult( std::shared_ptr<dem::TestReport> f_report_sp )
   {
      DemEngine::handleReportTestResult( f_report_sp );
   }

   void handleFinalize()
   {
      DemEngine::handleFinalize();
   }

   tDiaResult schedulePersistEventMemory( std::vector<uint16_t> const f_memIds )
   {
      return DemEngine::schedulePersistEventMemory( f_memIds );
   }

   void processPersistEventMemory( std::vector<uint16_t> const f_memIds )
   {
      DemEngine::processPersistEventMemory( f_memIds );
   }

   tDiaResult postEvent( std::shared_ptr<ukernel::Event> f_msg_sp )
   {
      return DemEngine::postEvent( f_msg_sp );
   }

//  Commenting as a part of solving [DIA] SCA: CERT ENV33-C
// tDiaResult executeSystemCommand( const std::string& f_CmdString )
// {
//    return DemEngine::executeSystemCommand( f_CmdString );
// }
};

class UTDemEngine2
   : public ::testing::Test,
     public IDemListenerImpl
{
public:
   UTDemEngine2()
   {
   };

   MOCK_METHOD( void, vOnGetSnapShotIdentificationResult, ( std::list<IErrorLogSnapshotIdResult> const& ), ( override ) );
   MOCK_METHOD( void, vOnControlDTCSettingResult, ( uint8_t ), ( override ) );
   MOCK_METHOD( void, vOnGetStatusByDTCResult, ( uint16_t const, uint32_t const, uint8_t const& ), ( override ) );
   MOCK_METHOD( void, vOnGetStatusByITCResult, ( uint32_t const, uint8_t const& ), ( override ) );
   MOCK_METHOD( void, vOnReadDTCbyStatusMaskResult, ( uint16_t, uint8_t, std::list<dem::ReadResult>& ), ( override ) );
   MOCK_METHOD( void, vOnReadSupportedDTCResult, ( uint8_t const, std::list<dem::ReadResult>& ), ( override ) );
   MOCK_METHOD( void, vOnReadDTCFaultDetectionCounterResult, ( std::list<dem::ReadResult>& ), ( override ) );
   MOCK_METHOD( void, vOnGetSnapShotDataByDTCNumberResult, ( uint16_t const, uint32_t const, uint8_t const, std::vector<std::shared_ptr<dem::SnapshotDataRecord>> const& ), ( override ) );
   MOCK_METHOD( void, vOnGetExtDataByDTCNumberResult, ( uint32_t const, uint8_t const, std::vector<std::shared_ptr<dem::ExtendedDataRecord>> const& ), ( override ) );
   MOCK_METHOD( void, vOnError, ( tDiaResult const& ), ( override ) );
   MOCK_METHOD( void, vOnGetFDCByDTCResult, ( uint32_t const, int8_t & ), ( override ) );
   MOCK_METHOD( void, vOnGetFDCByITCResult, ( uint32_t const, int8_t & ), ( override ) );
   MOCK_METHOD( void, vOnEventReportProcessed, ( tDiaResult ), ( override ) );

   void UnsetInterfaceNotifier()
   {
      std::unique_ptr<IDemNotifier> notifier_up { std::make_unique<IDemNotifier>() };

      ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IDemListener, IDemNotifier>( notifier_up.get() );

      IDemListener* testListener_p { nullptr };

      ukernel::queryListener<IDemListener>( &testListener_p );
      ASSERT_EQ( nullptr, testListener_p );
   }

protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<DemEngine>  m_demEngine_sp { nullptr };
   props::MockPropertyManager* m_propertyManager_p { nullptr };
   MockDemEventMemoryManager*  m_demEventMemoryManager_p { nullptr };
   MockDemEngineManager*       m_mockDemEngineManager_p { nullptr };

   // holds Test Data for Memory Configuration
   MockMemoryData                                   m_MemoryData;
   std::shared_ptr<MockDemEventMemory>              m_mockEventMemory_sp { nullptr };
   std::unique_ptr<MockDemEventMemoryConfiguration> m_config_up { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTDemEngine2::SetUp()
{
   m_propertyManager_p = (props::MockPropertyManager*) props::getInstanceOfPropertyManager();

   MockDemEventMemoryManager::useMockSingleton = true;
   m_demEventMemoryManager_p                   = static_cast<MockDemEventMemoryManager*>( UTgetInstanceOfEventMemoryManager() );
   ASSERT_NE( nullptr, m_demEventMemoryManager_p );

   setEventMemoryManagerFunctionPointers( UTgetInstanceOfEventMemoryManager, UTreleaseInstanceOfEventMemoryManager );

   m_config_up          = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0] );
   m_mockEventMemory_sp = std::make_shared<MockDemEventMemory>( std::move( m_config_up ) );
   m_mockEventMemory_sp->mockAddEventRecords(); // add the records at setup

   ASSERT_NE( static_cast<size_t>( 0U ), m_mockEventMemory_sp->mpvecEventRecords.size() );
   EXPECT_EQ( DIA_SUCCESS, m_demEventMemoryManager_p->addEventMemory( m_mockEventMemory_sp ) );

   m_mockDemEngineManager_p = new MockDemEngineManager();
   m_demEngine_sp           = std::make_shared<DemEngine>( "TestDemEngine", m_mockDemEngineManager_p );
   ASSERT_NE( nullptr, m_demEngine_sp );
   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->setup() );

   EXPECT_CALL( *m_demEventMemoryManager_p, queryPluginByKey( _, _ ) )
   .WillRepeatedly(
      DoAll( SetArgReferee<1>( m_mockEventMemory_sp ), Return( DIA_SUCCESS ) )
      );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTDemEngine2::TearDown()
{
   m_demEngine_sp->tearDown();
   m_demEngine_sp = nullptr;
   props::releaseInstanceOfPropertyManager();
   m_propertyManager_p = nullptr;

   UTreleaseInstanceOfEventMemoryManager();
   m_demEventMemoryManager_p                   = nullptr;
   MockDemEventMemoryManager::useMockSingleton = false;

   //clear mock expectations to allow mock object destruction
   EXPECT_TRUE( Mock::VerifyAndClearExpectations( m_mockEventMemory_sp.get() ) );
   m_mockEventMemory_sp = nullptr;

   delete m_mockDemEngineManager_p;
   m_mockDemEngineManager_p = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEngine2, handleFinalize_valid_listeners )
{
   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   engineWrapper_p->handleFinalize();

   ukernel::unsetInterfaceListener<IDemListener>( this );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDemEngine2, postEvent_EngineManager_nullptr )
{
   std::shared_ptr<DemEngine> demEngine_sp { std::make_shared<DemEngine>( "TestDemEngine2", nullptr ) };

   ASSERT_NE( nullptr, demEngine_sp );
   ASSERT_EQ( DIA_SUCCESS, demEngine_sp->setup() );

   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( demEngine_sp.get() ) };

   std::shared_ptr<ukernel::Event> f_msg_sp { nullptr };

   EXPECT_EQ( DIA_E_ERROR, engineWrapper_p->postEvent( f_msg_sp ) );
   demEngine_sp->tearDown();
   demEngine_sp = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Test handleGetSnapShotIdentification (good case with listener and successful result of
///    processSnapShotIdentification).
///
/// Expected result:
///    Listener was called (vOnGetSnapShotIdentificationResult).
TEST_F( UTDemEngine2, test_handleGetSnapShotIdentification_goodCase )
{
   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   uint8_t const     memID { 0x01U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnGetSnapShotIdentificationResult( testing::An<std::list<IErrorLogSnapshotIdResult> const&>() ) ).Times( 1 );
   engineWrapper_p->handleGetSnapShotIdentification( memID );

   ukernel::unsetInterfaceListener<IDemListener>( this );
}

TEST_F( UTDemEngine2, test_handleGetSnapShotIdentification_memoryManager_nullptr )
{
   UTreleaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::preventSingletonCreation = true;

   uint8_t const     memID { 0x01U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnGetSnapShotIdentificationResult( testing::An<std::list<IErrorLogSnapshotIdResult> const&>() ) ).Times( 0 );
   engineWrapper_p->handleGetSnapShotIdentification( memID );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}

/// Description:
///    Test handleGetSnapShotIdentification (bad case with listener but processSnapShotIdentification
///    failed).
///
/// Expected result:
///    Listener was called (vOnError).
TEST_F( UTDemEngine2, test_handleGetSnapShotIdentification_badCase_processSnapShotIdentification_failed )
{
   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   uint8_t const     memID { 0x99U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnError( testing::An<tDiaResult const&>() ) ).Times( 1 );
   engineWrapper_p->handleGetSnapShotIdentification( memID );

   ukernel::unsetInterfaceListener<IDemListener>( this );
}

/// Description:
///    Test handleGetSnapShotIdentification (no listener).
///
/// Expected result:
///    No listener was called.
TEST_F( UTDemEngine2, test_handleGetSnapShotIdentification_no_listener )
{
   uint8_t const     memID { 0x99U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   UnsetInterfaceNotifier();

   EXPECT_CALL( *this, vOnGetSnapShotIdentificationResult( testing::An<std::list<IErrorLogSnapshotIdResult> const&>() ) ).Times( 0 );
   EXPECT_CALL( *this, vOnError( testing::An<tDiaResult const&>() ) ).Times( 0 );
   engineWrapper_p->handleGetSnapShotIdentification( memID );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test handleControlDTCSetting (good case with listener and successful result of
///    processControlDTCSettingRequest).
///
/// Expected result:
///    Listener was called (vOnControlDTCSettingResult).
TEST_F( UTDemEngine2, test_handleControlDTCSetting_goodCase )
{
   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   uint8_t const     memID { 0x01U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnControlDTCSettingResult( _ ) ).Times( 1 );
   engineWrapper_p->handleControlDTCSetting( memID );

   ukernel::unsetInterfaceListener<IDemListener>( this );
}

TEST_F( UTDemEngine2, test_handleControlDTCSetting_memoryManager_nullptr )
{
   UTreleaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::preventSingletonCreation = true;

   uint8_t const memID { 0x01U };

   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnControlDTCSettingResult( _ ) ).Times( 0 );
   engineWrapper_p->handleControlDTCSetting( memID );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}

/// Description:
///    Test handleControlDTCSetting (no listener).
///
/// Expected result:
///    No listener was called.
TEST_F( UTDemEngine2, test_handleControlDTCSetting_no_listener )
{
   uint8_t const     memID { 0x99U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   UnsetInterfaceNotifier();

   EXPECT_CALL( *this, vOnControlDTCSettingResult( _ ) ).Times( 0 );
   EXPECT_CALL( *this, vOnError( testing::An<tDiaResult const&>() ) ).Times( 0 );
   engineWrapper_p->handleControlDTCSetting( memID );
}

/// Description:
///    Test handleGetStatusByDTC (good case with listener and successful result of
///    processGetStatusByDTC).
///
/// Expected result:
///    Listener was called (vOnGetStatusByDTCResult).
TEST_F( UTDemEngine2, test_handleGetStatusByDTC_goodCase )
{
   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   uint16_t const    memID { 0x01U };
   uint32_t const    dtc { 3145745U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnGetStatusByDTCResult( _, _, _ ) ).Times( 1 );
   engineWrapper_p->handleGetStatusByDTC( memID, dtc );

   ukernel::unsetInterfaceListener<IDemListener>( this );
}

TEST_F( UTDemEngine2, test_handleGetStatusByDTC_memoryManager_nullptr )
{
   UTreleaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::preventSingletonCreation = true;

   uint16_t const    memID { 0x01U };
   uint32_t const    dtc { 3145745U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnGetStatusByDTCResult( _, _, _ ) ).Times( 0 );
   engineWrapper_p->handleGetStatusByDTC( memID, dtc );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}

/// Description:
///    Test handleGetStatusByDTC (bad case with listener but processGetStatusByDTC
///    failed).
///
/// Expected result:
///   processGetStatusByDTC failed.
///   No listener called.
TEST_F( UTDemEngine2, test_handleGetStatusByDTC_badCase )
{
   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   uint16_t const    memID { 0x01U };
   uint32_t const    dtc { 23U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnGetStatusByDTCResult( _, _, _ ) ).Times( 0 );
   engineWrapper_p->handleGetStatusByDTC( memID, dtc );

   ukernel::unsetInterfaceListener<IDemListener>( this );
}

/// Description:
///    Test handleGetStatusByDTC (no listener).
///
/// Expected result:
///    No listener was called.
TEST_F( UTDemEngine2, test_handleGetStatusByDTC_no_listener )
{
   uint16_t const    memID { 0x01U };
   uint32_t const    dtc { 3145745U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   UnsetInterfaceNotifier();

   EXPECT_CALL( *this, vOnGetStatusByDTCResult( _, _, _ ) ).Times( 0 );
   EXPECT_CALL( *this, vOnError( testing::An<tDiaResult const&>() ) ).Times( 0 );
   engineWrapper_p->handleGetStatusByDTC( memID, dtc );
}


/// Description:
///    Test handleGetStatusByITC (good case with listener and successful result of
///    processGetStatusByITC).
///
/// Expected result:
///    Listener was called (vOnGetStatusByITCResult).
TEST_F( UTDemEngine2, test_handleGetStatusByITC_goodCase )
{
   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   uint16_t const    memID { 0x01U };
   uint32_t const    itc { 1U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnGetStatusByITCResult( _, _ ) ).Times( 1 );
   engineWrapper_p->handleGetStatusByITC( memID, itc );

   ukernel::unsetInterfaceListener<IDemListener>( this );
}

TEST_F( UTDemEngine2, test_handleGetStatusByITC_memoryManager_nullptr )
{
   UTreleaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::preventSingletonCreation = true;

   uint16_t const    memID { 0x01U };
   uint32_t const    itc { 1U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnGetStatusByITCResult( _, _ ) ).Times( 0 );
   engineWrapper_p->handleGetStatusByITC( memID, itc );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}

/// Description:
///    Test handleGetStatusByITC (bad case with listener but processGetStatusByITC
///    failed).
///
/// Expected result:
///   processGetStatusByITC failed.
///   No listener called.
TEST_F( UTDemEngine2, test_handleGetStatusByITC_badCase )
{
   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   uint16_t const    memID { 0x01U };
   uint32_t const    itc { 23U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnGetStatusByITCResult( _, _ ) ).Times( 0 );
   engineWrapper_p->handleGetStatusByITC( memID, itc );

   ukernel::unsetInterfaceListener<IDemListener>( this );
}

/// Description:
///    Test handleGetStatusByITC (no listener).
///
/// Expected result:
///    No listener was called.
TEST_F( UTDemEngine2, test_handleGetStatusByITC_no_listener )
{
   uint8_t const     memID { 0x01U };
   uint8_t const     itc { 0x01U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   UnsetInterfaceNotifier();

   EXPECT_CALL( *this, vOnGetStatusByITCResult( _, _ ) ).Times( 0 );
   EXPECT_CALL( *this, vOnError( testing::An<tDiaResult const&>() ) ).Times( 0 );
   engineWrapper_p->handleGetStatusByITC( memID, itc );
}

/// Description:
///    Test handleReadDTCbyStatusMask (good case with listener and successful result of
///    processReadRequest).
///
/// Expected result:
///    Listener was called (vOnReadDTCbyStatusMaskResult).
TEST_F( UTDemEngine2, test_handleReadDTCbyStatusMask_goodCase )
{
   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   uint16_t const    memID { 0x01U };
   uint8_t const     statusMask { 1U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnReadDTCbyStatusMaskResult( _, _, _ ) ).Times( 1 );
   engineWrapper_p->handleReadDTCbyStatusMask( memID, statusMask );

   ukernel::unsetInterfaceListener<IDemListener>( this );
}

TEST_F( UTDemEngine2, test_handleReadDTCbyStatusMask_memoryManager_nullptr )
{
   UTreleaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::preventSingletonCreation = true;

   uint16_t const    memID { 0x01U };
   uint8_t const     statusMask { 1U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnReadDTCbyStatusMaskResult( _, _, _ ) ).Times( 0 );
   engineWrapper_p->handleReadDTCbyStatusMask( memID, statusMask );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}

/// Description:
///    Test handleReadDTCbyStatusMask (bad case with listener but processReadRequest
///    failed).
///
/// Expected result:
///   processReadRequest failed.
///   No listener called.
TEST_F( UTDemEngine2, test_handleReadDTCbyStatusMask_badCase )
{
   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   uint16_t const    memID { 34U };
   uint8_t const     statusMask { 23U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnReadDTCbyStatusMaskResult( _, _, _ ) ).Times( 0 );
   EXPECT_CALL( *this, vOnError( testing::An<tDiaResult const&>() ) ).Times( 1 );
   engineWrapper_p->handleReadDTCbyStatusMask( memID, statusMask );

   ukernel::unsetInterfaceListener<IDemListener>( this );
}

/// Description:
///    Test handleReadDTCbyStatusMask (bad case without listener, where processReadRequest
///    failed).
///
/// Expected result:
///   processReadRequest failed.
///   No listener called.
TEST_F( UTDemEngine2, test_handleReadDTCbyStatusMask_badCase_no_listener )
{
   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   uint16_t const    memID { 34U };
   uint8_t const     statusMask { 23U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   UnsetInterfaceNotifier();

   EXPECT_CALL( *this, vOnReadDTCbyStatusMaskResult( _, _, _ ) ).Times( 0 );
   EXPECT_CALL( *this, vOnError( testing::An<tDiaResult const&>() ) ).Times( 0 );
   engineWrapper_p->handleReadDTCbyStatusMask( memID, statusMask );

   ukernel::unsetInterfaceListener<IDemListener>( this );
}

/// Description:
///    Test handleReadDTCbyStatusMask (no listener).
///
/// Expected result:
///    No listener was called.
TEST_F( UTDemEngine2, test_handleReadDTCbyStatusMask_no_listener )
{
   uint16_t const    memID { 0x01U };
   uint8_t const     statusMask { 0x01U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   UnsetInterfaceNotifier();

   EXPECT_CALL( *this, vOnError( testing::An<tDiaResult const&>() ) ).Times( 0 );
   EXPECT_CALL( *this, vOnReadDTCbyStatusMaskResult( _, _, _ ) ).Times( 0 );
   engineWrapper_p->handleReadDTCbyStatusMask( memID, statusMask );
}

/// Description:
///    Test handleReadSupportedDTC (good case with listener and successful result of
///    processReadSupportedDTCRequest).
///
/// Expected result:
///    Listener was called (vOnReadSupportedDTCResult).
TEST_F( UTDemEngine2, test_handleReadSupportedDTC_goodCase )
{
   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   uint16_t const    memID { 0x01U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnReadSupportedDTCResult( _, _ ) ).Times( 1 );
   engineWrapper_p->handleReadSupportedDTC( memID );

   ukernel::unsetInterfaceListener<IDemListener>( this );
}

/// Description:
///    Test handleReadSupportedDTC (bad case with listener but processReadSupportedDTCRequest
///    failed).
///
/// Expected result:
///   processReadSupportedDTCRequest failed.
///   No listener called.
TEST_F( UTDemEngine2, test_handleReadSupportedDTC_badCase )
{
   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   uint16_t const    memID { 0x34U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnReadSupportedDTCResult( _, _ ) ).Times( 0 );
   EXPECT_CALL( *this, vOnError( testing::An<tDiaResult const&>() ) ).Times( 1 );
   engineWrapper_p->handleReadSupportedDTC( memID );

   ukernel::unsetInterfaceListener<IDemListener>( this );
}

/// Description:
///    Test handleReadSupportedDTC (bad case without listener, where processReadSupportedDTCRequest
///    failed).
///
/// Expected result:
///   processReadSupportedDTCRequest failed.
///   No listener called.
TEST_F( UTDemEngine2, test_handleReadSupportedDTC_badCase_no_listener )
{
   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   uint16_t const    memID { 34U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   UnsetInterfaceNotifier();

   EXPECT_CALL( *this, vOnReadSupportedDTCResult( _, _ ) ).Times( 0 );
   EXPECT_CALL( *this, vOnError( testing::An<tDiaResult const&>() ) ).Times( 0 );
   engineWrapper_p->handleReadSupportedDTC( memID );

   ukernel::unsetInterfaceListener<IDemListener>( this );
}

/// Description:
///    Test handleReadSupportedDTC (no listener).
///
/// Expected result:
///    No listener was called.
TEST_F( UTDemEngine2, test_handleReadSupportedDTC_no_listener )
{
   uint16_t const    memID { 0x01U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   UnsetInterfaceNotifier();

   EXPECT_CALL( *this, vOnReadSupportedDTCResult( _, _ ) ).Times( 0 );
   EXPECT_CALL( *this, vOnError( testing::An<tDiaResult const&>() ) ).Times( 0 );
   engineWrapper_p->handleReadSupportedDTC( memID );
}

/// Description:
///    Test handleReadSupportedDTC (event memory manager is nullptr).
///
/// Expected result:
///    Nothing is executed.
TEST_F( UTDemEngine2, test_handleReadSupportedDTC_memoryManager_nullptr )
{
   UTreleaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::preventSingletonCreation = true;

   uint16_t const    memID { 0x01U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnReadSupportedDTCResult( _, _ ) ).Times( 0 );
   EXPECT_CALL( *this, vOnError( testing::An<tDiaResult const&>() ) ).Times( 0 );
   engineWrapper_p->handleReadSupportedDTC( memID );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}

/// Description:
///    Test handleGetSnapShotDataByDTCNumber (good case with listener and successful result of
///    processGetSnapShotDataByDTCNumber).
///
/// Expected result:
///    Listener was called (vOnGetSnapShotDataByDTCNumberResult).
TEST_F( UTDemEngine2, test_handleGetSnapShotDataByDTCNumber_goodCase )
{
   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   uint16_t const    memID { 0x01U };
   uint32_t const    dtcMaskRecord { 3145745U };
   uint8_t const     dtcSnapshotRecordNumber { 1U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *m_demEventMemoryManager_p, processGetSnapShotDataByDTCNumber( _, _, _, _ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *this, vOnGetSnapShotDataByDTCNumberResult( _, _, _, _ ) ).Times( 1 );
   engineWrapper_p->handleGetSnapShotDataByDTCNumber( memID, dtcMaskRecord, dtcSnapshotRecordNumber );

   ukernel::unsetInterfaceListener<IDemListener>( this );
}

TEST_F( UTDemEngine2, test_handleGetSnapShotDataByDTCNumber_memoryManager_nullptr )
{
   UTreleaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::preventSingletonCreation = true;

   uint16_t const    memID { 0x01U };
   uint32_t const    dtcMaskRecord { 3145745U };
   uint8_t const     dtcSnapshotRecordNumber { 1U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnGetSnapShotDataByDTCNumberResult( _, _, _, _ ) ).Times( 0 );
   engineWrapper_p->handleGetSnapShotDataByDTCNumber( memID, dtcMaskRecord, dtcSnapshotRecordNumber );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}

/// Description:
///    Test handleGetSnapShotDataByDTCNumber (good case without listener and successful result of
///    processGetSnapShotDataByDTCNumber).
///
/// Expected result:
///    Listener was tried to be called (vOnGetSnapShotDataByDTCNumberResult).
TEST_F( UTDemEngine2, test_handleGetSnapShotDataByDTCNumber_goodCase_no_listener )
{
   uint16_t const    memID { 0x01U };
   uint32_t const    dtcMaskRecord { 3145745U };
   uint8_t const     dtcSnapshotRecordNumber { 1U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   UnsetInterfaceNotifier();

   EXPECT_CALL( *m_demEventMemoryManager_p, processGetSnapShotDataByDTCNumber( _, _, _, _ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *this, vOnGetSnapShotDataByDTCNumberResult( _, _, _, _ ) ).Times( 0 );
   engineWrapper_p->handleGetSnapShotDataByDTCNumber( memID, dtcMaskRecord, dtcSnapshotRecordNumber );
}

/// Description:
///    Test handleGetSnapShotDataByDTCNumber (bad case with listener but processGetSnapShotDataByDTCNumber
///    failed).
///
/// Expected result:
///   processGetStatusByDTC failed.
///   No listener called.
TEST_F( UTDemEngine2, test_handleGetSnapShotDataByDTCNumber_badCase )
{
   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   uint16_t const    memID { 34U };
   uint32_t const    dtcMaskRecord { 0x01U };
   uint8_t const     dtcSnapshotRecordNumber { 1U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *m_demEventMemoryManager_p, processGetSnapShotDataByDTCNumber( _, _, _, _ ) ).Times( 1 ).WillOnce( Return( DIA_FAILED ) );
   EXPECT_CALL( *this, vOnGetSnapShotDataByDTCNumberResult( _, _, _, _ ) ).Times( 0 );
   engineWrapper_p->handleGetSnapShotDataByDTCNumber( memID, dtcMaskRecord, dtcSnapshotRecordNumber );

   ukernel::unsetInterfaceListener<IDemListener>( this );
}

/// Description:
///    Test handleGetSnapShotDataByDTCNumber (bad case without listener where processGetSnapShotDataByDTCNumber
///    failed).
///
/// Expected result:
///   processGetStatusByDTC failed.
///   No listener called.
TEST_F( UTDemEngine2, test_handleGetSnapShotDataByDTCNumber_badCase_no_listener )
{
//   ukernel::assignNotifier<IDemListener, IDemNotifier>();
//   ukernel::setInterfaceListener<IDemListener>( this );

   uint16_t const    memID { 34U };
   uint32_t const    dtcMaskRecord { 0x01U };
   uint8_t const     dtcSnapshotRecordNumber { 1U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   UnsetInterfaceNotifier();

   EXPECT_CALL( *m_demEventMemoryManager_p, processGetSnapShotDataByDTCNumber( _, _, _, _ ) ).Times( 1 ).WillOnce( Return( DIA_FAILED ) );
   EXPECT_CALL( *this, vOnGetSnapShotDataByDTCNumberResult( _, _, _, _ ) ).Times( 0 );
   engineWrapper_p->handleGetSnapShotDataByDTCNumber( memID, dtcMaskRecord, dtcSnapshotRecordNumber );

//   ukernel::unsetInterfaceListener<IDemListener>( this );
}

/// Description:
///    Test handleGetSnapShotDataByDTCNumber (with listener).
///
/// Expected result:
///    Listener was called.
TEST_F( UTDemEngine2, test_handleGetSnapShotDataByDTCNumber_with_listener )
{
   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   uint16_t const    memID { 0x01U };
   uint32_t const    dtcMaskRecord { 0x01U };
   uint8_t const     dtcSnapshotRecordNumber { 1U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *m_demEventMemoryManager_p, processGetSnapShotDataByDTCNumber( _, _, _, _ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *this, vOnError( testing::An<tDiaResult const&>() ) ).Times( 1 );
   EXPECT_CALL( *this, vOnGetSnapShotDataByDTCNumberResult( _, _, _, _ ) ).Times( 0 );
   engineWrapper_p->handleGetSnapShotDataByDTCNumber( memID, dtcMaskRecord, dtcSnapshotRecordNumber );

   ukernel::unsetInterfaceListener<IDemListener>( this );
}

/// Description:
///    Test handleGetSnapShotDataByDTCNumber (no listener).
///
/// Expected result:
///    No listener was called.
TEST_F( UTDemEngine2, test_handleGetSnapShotDataByDTCNumber_no_listener )
{
   uint16_t const    memID { 0x01U };
   uint32_t const    dtcMaskRecord { 0x01U };
   uint8_t const     dtcSnapshotRecordNumber { 1U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   UnsetInterfaceNotifier();

   EXPECT_CALL( *m_demEventMemoryManager_p, processGetSnapShotDataByDTCNumber( _, _, _, _ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *this, vOnError( testing::An<tDiaResult const&>() ) ).Times( 0 );
   EXPECT_CALL( *this, vOnGetSnapShotDataByDTCNumberResult( _, _, _, _ ) ).Times( 0 );
   engineWrapper_p->handleGetSnapShotDataByDTCNumber( memID, dtcMaskRecord, dtcSnapshotRecordNumber );
}

/// Description:
///    Test handleGetExtendedDataByDTCNumber (good case with listener and successful result of
///    processGetExtDataByDTCNumber).
///
/// Expected result:
///    Listener was called (vOnGetExtDataByDTCNumberResult).
TEST_F( UTDemEngine2, test_handleGetExtendedDataByDTCNumber_goodCase )
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
   {
      ukernel::assignNotifier<IDemListener, IDemNotifier>();
      ukernel::setInterfaceListener<IDemListener>( this );

      uint16_t const    memID { 0x01U };
      uint32_t const    dtcMaskRecord { 3145745U };
      uint8_t const     dtcExtDataRecordNumber { 1U };
      DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

      EXPECT_CALL( *m_demEventMemoryManager_p, processGetExtDataByDTCNumber( _, _, _, _ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );
      EXPECT_CALL( *this, vOnGetExtDataByDTCNumberResult( _, _, _ ) ).Times( 1 );
      engineWrapper_p->handleGetExtendedDataByDTCNumber( memID, dtcMaskRecord, dtcExtDataRecordNumber );

      ukernel::unsetInterfaceListener<IDemListener>( this );
   }
}

TEST_F( UTDemEngine2, test_handleGetExtendedDataByDTCNumber_memoryManager_nullptr )
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
   {
      UTreleaseInstanceOfEventMemoryManager();
      MockDemEventMemoryManager::preventSingletonCreation = true;

      uint16_t const    memID { 0x01U };
      uint32_t const    dtcMaskRecord { 3145745U };
      uint8_t const     dtcExtDataRecordNumber { 1U };
      DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

      EXPECT_CALL( *this, vOnGetExtDataByDTCNumberResult( _, _, _ ) ).Times( 0 );
      engineWrapper_p->handleGetExtendedDataByDTCNumber( memID, dtcMaskRecord, dtcExtDataRecordNumber );

      MockDemEventMemoryManager::preventSingletonCreation = false;
   }
}

/// Description:
///    Test handleGetExtendedDataByDTCNumber (good case without listener and successful result of
///    processGetExtDataByDTCNumber).
///
/// Expected result:
///    vOnGetExtDataByDTCNumberResult is not called.
TEST_F( UTDemEngine2, test_handleGetExtendedDataByDTCNumber_goodCase_no_listener )
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
   {
      uint16_t const    memID { 0x01U };
      uint32_t const    dtcMaskRecord { 3145745U };
      uint8_t const     dtcExtDataRecordNumber { 1U };
      DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

      UnsetInterfaceNotifier();

      EXPECT_CALL( *m_demEventMemoryManager_p, processGetExtDataByDTCNumber( _, _, _, _ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );
      EXPECT_CALL( *this, vOnGetExtDataByDTCNumberResult( _, _, _ ) ).Times( 0 );
      engineWrapper_p->handleGetExtendedDataByDTCNumber( memID, dtcMaskRecord, dtcExtDataRecordNumber );
   }
}

/// Description:
///    Test handleGetExtendedDataByDTCNumber (bad case with listener but processGetExtDataByDTCNumber
///    failed).
///
/// Expected result:
///   processGetStatusByDTC failed.
///   listener called.
TEST_F( UTDemEngine2, test_handleGetExtendedDataByDTCNumber_badCase )
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
   {
      ukernel::assignNotifier<IDemListener, IDemNotifier>();
      ukernel::setInterfaceListener<IDemListener>( this );

      uint16_t const    memID { 34U };
      uint32_t const    dtcMaskRecord { 0x01U };
      uint8_t const     dtcExtDataRecordNumber { 1U };
      DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

      EXPECT_CALL( *m_demEventMemoryManager_p, processGetExtDataByDTCNumber( _, _, _, _ ) ).Times( 1 ).WillOnce( Return( DIA_FAILED ) );
      EXPECT_CALL( *this, vOnGetExtDataByDTCNumberResult( _, _, _ ) ).Times( 0 );
      EXPECT_CALL( *this, vOnError( testing::An<tDiaResult const&>() ) ).Times( 1 );

      engineWrapper_p->handleGetExtendedDataByDTCNumber( memID, dtcMaskRecord, dtcExtDataRecordNumber );

      ukernel::unsetInterfaceListener<IDemListener>( this );
   }
}

/// Description:
///    Test handleGetExtendedDataByDTCNumber (bad case without listener where processGetExtDataByDTCNumber
///    failed).
///
/// Expected result:
///   processGetStatusByDTC failed.
///   listener cannot be called.

TEST_F( UTDemEngine2, test_handleGetExtendedDataByDTCNumber_badCase_no_listener )
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
   {
      uint16_t const    memID { 34U };
      uint32_t const    dtcMaskRecord { 0x01U };
      uint8_t const     dtcExtDataRecordNumber { 1U };
      DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

      UnsetInterfaceNotifier();

      EXPECT_CALL( *m_demEventMemoryManager_p, processGetExtDataByDTCNumber( _, _, _, _ ) ).Times( 1 ).WillOnce( Return( DIA_FAILED ) );
      EXPECT_CALL( *this, vOnGetExtDataByDTCNumberResult( _, _, _ ) ).Times( 0 );
      EXPECT_CALL( *this, vOnError( testing::An<tDiaResult const&>() ) ).Times( 0 );

      engineWrapper_p->handleGetExtendedDataByDTCNumber( memID, dtcMaskRecord, dtcExtDataRecordNumber );
   }
}

/// Description:
///    Test handleGetExtendedDataByDTCNumber (no listener).
///
/// Expected result:
///    No listener was called.
TEST_F( UTDemEngine2, test_handleGetExtendedDataByDTCNumber_no_listener )
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
   {
      uint16_t const    memID { 0x01U };
      uint32_t const    dtcMaskRecord { 0x01U };
      uint8_t const     dtcExtDataRecordNumber { 1U };
      DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

      UnsetInterfaceNotifier();

      EXPECT_CALL( *m_demEventMemoryManager_p, processGetExtDataByDTCNumber( _, _, _, _ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );
      EXPECT_CALL( *this, vOnError( testing::An<tDiaResult const&>() ) ).Times( 0 );
      EXPECT_CALL( *this, vOnGetExtDataByDTCNumberResult( _, _, _ ) ).Times( 0 );
      engineWrapper_p->handleGetExtendedDataByDTCNumber( memID, dtcMaskRecord, dtcExtDataRecordNumber );
   }
}

/// Description:
///    Test handleGetExtendedDataByDTCNumber (with listener).
///
/// Expected result:
///    listener calls vOnError
TEST_F( UTDemEngine2, test_handleGetExtendedDataByDTCNumber_with_listener )
{
   if( FeatureToggle::FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
   {
      ukernel::assignNotifier<IDemListener, IDemNotifier>();
      ukernel::setInterfaceListener<IDemListener>( this );

      uint16_t const    memID { 0x01U };
      uint32_t const    dtcMaskRecord { 0x01U };
      uint8_t const     dtcExtDataRecordNumber { 1U };
      DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

      EXPECT_CALL( *m_demEventMemoryManager_p, processGetExtDataByDTCNumber( _, _, _, _ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );
      EXPECT_CALL( *this, vOnError( testing::An<tDiaResult const&>() ) ).Times( 1 );
      EXPECT_CALL( *this, vOnGetExtDataByDTCNumberResult( _, _, _ ) ).Times( 0 );
      engineWrapper_p->handleGetExtendedDataByDTCNumber( memID, dtcMaskRecord, dtcExtDataRecordNumber );

      ukernel::unsetInterfaceListener<IDemListener>( this );
   }
}

/// Description:
///    Test handleGetFDCByDTC (good case with listener and successful result of
///    processGetFDCByDTC).
///
/// Expected result:
///    Listener was called (vOnGetFDCByDTCResult).
TEST_F( UTDemEngine2, test_handleGetFDCByDTC_goodCase )
{
   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   uint32_t const    dtc { 3145745U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *m_demEventMemoryManager_p, processGetFDCByDTC( _, _ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *this, vOnGetFDCByDTCResult( _, _ ) ).Times( 1 );
   engineWrapper_p->handleGetFDCByDTC( dtc );

   ukernel::unsetInterfaceListener<IDemListener>( this );
}

TEST_F( UTDemEngine2, test_handleGetFDCByDTC_memoryManager_nullptr )
{
   UTreleaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::preventSingletonCreation = true;

   uint32_t const    dtc { 3145745U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnGetFDCByDTCResult( _, _ ) ).Times( 0 );
   engineWrapper_p->handleGetFDCByDTC( dtc );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}

/// Description:
///    Test handleGetFDCByDTC (bad case with listener but processGetFDCByDTC
///    failed).
///
/// Expected result:
///   processGetFDCByDTC failed.
///   No listener called.
TEST_F( UTDemEngine2, test_handleGetFDCByDTC_badCase )
{
   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   uint32_t const    dtc { 0x01U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *m_demEventMemoryManager_p, processGetFDCByDTC( _, _ ) ).Times( 1 ).WillOnce( Return( DIA_FAILED ) );
   EXPECT_CALL( *this, vOnGetFDCByDTCResult( _, _ ) ).Times( 0 );

   engineWrapper_p->handleGetFDCByDTC( dtc );

   ukernel::unsetInterfaceListener<IDemListener>( this );
}

/// Description:
///    Test handleGetFDCByDTC (no listener).
///
/// Expected result:
///    No listener was called.
TEST_F( UTDemEngine2, test_handleGetFDCByDTC_no_listener )
{
   uint16_t const    dtc { 0x01U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   UnsetInterfaceNotifier();

   EXPECT_CALL( *this, vOnGetFDCByDTCResult( _, _ ) ).Times( 0 );

   engineWrapper_p->handleGetFDCByDTC( dtc );
}

/// Description:
///    Test handleGetFDCByITC (good case with listener and successful result of
///    processGetFDCByITC).
///
/// Expected result:
///    Listener was called (vOnGetFDCByITCResult).
TEST_F( UTDemEngine2, test_handleGetFDCByITC_goodCase )
{
   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   uint32_t const    itc { 0x01U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *m_demEventMemoryManager_p, processGetFDCByITC( _, _ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *this, vOnGetFDCByITCResult( _, _ ) ).Times( 1 );
   engineWrapper_p->handleGetFDCByITC( itc );

   ukernel::unsetInterfaceListener<IDemListener>( this );
}

TEST_F( UTDemEngine2, test_handleGetFDCByITC_memoryManager_nullptr )
{
   UTreleaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::preventSingletonCreation = true;

   uint32_t const    itc { 0x01U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnGetFDCByITCResult( _, _ ) ).Times( 0 );
   engineWrapper_p->handleGetFDCByITC( itc );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}

/// Description:
///    Test handleGetFDCByITC (bad case with listener but processGetFDCByITC
///    failed).
///
/// Expected result:
///   processGetFDCByITC failed.
///   No listener called.
TEST_F( UTDemEngine2, test_handleGetFDCByITC_badCase )
{
   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   uint32_t const    itc { 0x23U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *m_demEventMemoryManager_p, processGetFDCByITC( _, _ ) ).Times( 1 ).WillOnce( Return( DIA_FAILED ) );
   EXPECT_CALL( *this, vOnGetFDCByITCResult( _, _ ) ).Times( 0 );
   engineWrapper_p->handleGetFDCByITC( itc );

   ukernel::unsetInterfaceListener<IDemListener>( this );
}

/// Description:
///    Test handleGetFDCByITC (no listener).
///
/// Expected result:
///    No listener was called.
TEST_F( UTDemEngine2, test_handleGetFDCByITC_no_listener )
{
   uint16_t const    itc { 0x01U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   UnsetInterfaceNotifier();

   EXPECT_CALL( *this, vOnGetFDCByDTCResult( _, _ ) ).Times( 0 );
   engineWrapper_p->handleGetFDCByITC( itc );
}

/// Description:
///    Test handleReportTestResult
///
/// Expected result:
///    Listener was called (vOnEventReportProcessed).
TEST_F( UTDemEngine2, test_handleReportTestResult_goodCase )
{
   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   std::shared_ptr<dem::TestReport> report_sp { std::make_shared<dem::TestReport>() };
   DemEngineWrapper*                engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnEventReportProcessed( _ ) ).Times( 1 );
   engineWrapper_p->handleReportTestResult( report_sp );

   ukernel::unsetInterfaceListener<IDemListener>( this );
}

TEST_F( UTDemEngine2, test_handleReportTestResult_memoryManager_nullptr )
{
   UTreleaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::preventSingletonCreation = true;

   std::shared_ptr<dem::TestReport> report_sp { std::make_shared<dem::TestReport>() };
   DemEngineWrapper*                engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnEventReportProcessed( _ ) ).Times( 0 );
   engineWrapper_p->handleReportTestResult( report_sp );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}

TEST_F( UTDemEngine2, test_handleReportTestResult_functionParameter_nullptr )
{
   std::shared_ptr<dem::TestReport> report_sp { nullptr };
   DemEngineWrapper*                engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnEventReportProcessed( _ ) ).Times( 0 );
   engineWrapper_p->handleReportTestResult( report_sp );
}

/// Description:
///    Test handleReportTestResult (no listener).
///
/// Expected result:
///    No listener was called.
TEST_F( UTDemEngine2, test_handleReportTestResult_no_listener )
{
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   std::shared_ptr<dem::TestReport> report_sp { std::make_shared<dem::TestReport>() };

   UnsetInterfaceNotifier();

   EXPECT_CALL( *this, vOnEventReportProcessed( _ ) ).Times( 0 );
   engineWrapper_p->handleReportTestResult( report_sp );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test handleReadDTCFaultDetectionCounter when EventMemoryManager is a nullptr.
///
/// Expected result:
///    Nothing is executed.
TEST_F( UTDemEngine2, test_handleReadDTCFaultDetectionCounter_memoryManager_nullptr )
{
   UTreleaseInstanceOfEventMemoryManager();

   uint16_t const memID { 0x01U };
   bool const     preventSingletonCreation_orig { MockDemEventMemoryManager::preventSingletonCreation };

   MockDemEventMemoryManager::preventSingletonCreation = true;

   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_CALL( *this, vOnReadDTCFaultDetectionCounterResult( _ ) ).Times( 0 );
   EXPECT_CALL( *this, vOnError( testing::An<tDiaResult const&>() ) ).Times( 0 );

   // call the tested function
   engineWrapper_p->handleReadDTCFaultDetectionCounter( memID );

   MockDemEventMemoryManager::preventSingletonCreation = preventSingletonCreation_orig;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test handleReadDTCFaultDetectionCounter when no DemListener is available.
///
/// Expected result:
///    No listener is notified.
TEST_F( UTDemEngine2, test_handleReadDTCFaultDetectionCounter_no_demListener )
{
   uint16_t const    memID { 0x01U };
   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   UnsetInterfaceNotifier();

   EXPECT_CALL( *this, vOnReadDTCFaultDetectionCounterResult( _ ) ).Times( 0 );
   EXPECT_CALL( *this, vOnError( testing::An<tDiaResult const&>() ) ).Times( 0 );

   // call the tested function
   engineWrapper_p->handleReadDTCFaultDetectionCounter( memID );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test handleReadDTCFaultDetectionCounter when a DemListener is available and processReadDTCFaultDetectionCounter succeeds.
///
/// Expected result:
///   Result list is provided to the listener.
TEST_F( UTDemEngine2, test_handleReadDTCFaultDetectionCounter_processReadDTCFaultDetectionCounter_succeeds )
{
   uint16_t const              memID { 0x01U };
   IMockDemEventMemoryListener mockDemEventMemoryListener {};
   DemEngineWrapper*           engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemListener, IDemNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemListener>( this ) );

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemEventMemoryListener, IDemEventMemoryNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemEventMemoryListener>( &mockDemEventMemoryListener ) );

   EXPECT_CALL( *this, vOnReadDTCFaultDetectionCounterResult( _ ) ).Times( 1 );
   EXPECT_CALL( *this, vOnError( testing::An<tDiaResult const&>() ) ).Times( 0 );

   // call the tested function
   engineWrapper_p->handleReadDTCFaultDetectionCounter( memID );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemEventMemoryListener>( &mockDemEventMemoryListener ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemListener>( this ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call get name of DemEngine.
///
/// Expected result:
///    Name of the DemEngine.
TEST_F( UTDemEngine2, getName )
{
   ASSERT_EQ( "TestDemEngine", m_demEngine_sp->getName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call setup a second time (already called in UT SetUp).
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, setup )
{
   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->setup() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call report test result without a queue available.
///
/// Expected result:
///    DIA_E_INVALID_POINTER
TEST_F( UTDemEngine2, reportTestResult_NOK )
{
   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->tearDown() );
   std::shared_ptr<MockDemTestReport> testReport { new MockDemTestReport() };

   EXPECT_CALL( *m_mockDemEngineManager_p, postEvent_impl( _, false ) ).WillOnce( Return( DIA_E_INVALID_POINTER ) );
   ASSERT_EQ( DIA_E_INVALID_POINTER, m_demEngine_sp->reportTestResult( testReport ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test Report will be added to Queue but not handled.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, reportTestResult_OK )
{
   std::shared_ptr<MockDemTestReport> testReport { new MockDemTestReport() };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->reportTestResult( testReport ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test Report will be added to Queue and handled.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, reportTestResult_OK2 )
{
   std::shared_ptr<MockDemTestReport> testReport { new MockDemTestReport() };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->reportTestResult( testReport ) );

   //ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->execute() );
   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test Report will be added to Queue and handled.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, reportTestResult_OK3 )
{
   std::vector<tArgsType> argVector;

   std::shared_ptr<MockDemTestReport> testReport { new MockDemTestReport() };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->reportTestResult( testReport ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Clear DTC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, clearDTC_OK )
{
   std::vector<tArgsType> argVector;

   std::vector<uint16_t> memIDs { 0U };

   EXPECT_CALL( *m_mockDemEngineManager_p, postEvent_impl( _, false ) ).WillOnce( Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->clearDTC( memIDs, 0U ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Clear DTC for all MemIds.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, clearDTCForAllMemoryIds_OK )
{
   std::vector<tArgsType> argVector;

   dem::getInstanceOfEventMemoryManager()->setClearDTCLimitation( false ); // to let processClearRequest go into other branch
   std::vector<uint16_t> memIDs { DEM_MEMORY_SELECT_ALL };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->clearDTC( memIDs, 0U ) );

   dem::getInstanceOfEventMemoryManager()->setClearDTCLimitation( true ); // reset to original value

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Clear DTC with two entries.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, clearDTCTwoEntries_OK )
{
   std::vector<tArgsType> argVector;

   dem::getInstanceOfEventMemoryManager()->setClearDTCLimitation( false ); // to let processClearRequest go into other branch

   std::vector<uint16_t> memIDs { 0U, 1U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->clearDTC( memIDs, 0U ) );

   dem::getInstanceOfEventMemoryManager()->setClearDTCLimitation( true ); // reset to original value

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Clear DTC without any entry.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, clearDTCNoEntry_OK )
{
   std::vector<tArgsType> argVector;

   std::vector<uint16_t> memIDs;

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->clearDTC( memIDs, 0U ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call finalize on DemEngine.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, finalize )
{
   std::vector<tArgsType> argVector;

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->finalize() );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call finalize on DemEngine without EventMemoryManager.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, finalize_noEventMemoryManager )
{
   UTreleaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::preventSingletonCreation = true;

   std::vector<tArgsType> argVector;

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->finalize() );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------------------------------------------- //
//  Commenting as a part of solving [DIA] SCA: CERT ENV33-C
// TEST_F( UTDemEngine2, executeSystemCommand )
// {
//    const std::string cmdString1 = "";
//    const std::string cmdString2 = "TestCmdString";

//    DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

//    ASSERT_NE( nullptr, engineWrapper_p );

//    ASSERT_EQ( DIA_E_EMPTY_STRING, engineWrapper_p->executeSystemCommand( cmdString1 ) );
//    ASSERT_EQ( DIA_SUCCESS, engineWrapper_p->executeSystemCommand( cmdString2 ) );
// }

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call controll DTC setting.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, postControlDtcSetting )
{
   std::vector<tArgsType> args;

   uint8_t               controlType { 0U };
   std::vector<uint32_t> vecOptionRecords;

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postControlDtcSetting( controlType, vecOptionRecords ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get Status by DTC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getStatusByDTC_oldInterface )
{
   std::vector<tArgsType> args;

   uint8_t const memID { 0x01U };
   DTC const     dtc { 0x300012U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetStatusByDtc( memID, dtc ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

/// Description:
///    Get Status by DTC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, postGetStatusByDtc )
{
   std::vector<tArgsType> args;

   uint16_t const memID { 0x01U };
   DTC const      dtc { 0x300012U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetStatusByDtc( memID, dtc ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get Status by DTC with wrong memory ID.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getStatusByDTC_wrongMemID )
{
   std::vector<tArgsType> args;

   uint16_t const memID { 0x42U };
   DTC const      dtc { 0x300012U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetStatusByDtc( memID, dtc ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get Status by DTC without an EventMemoryManager.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getStatusByDTC_noEventMemoryManager )
{
   UTreleaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::preventSingletonCreation = true;

   std::vector<tArgsType> args;

   uint16_t const memID { 0x42U };
   DTC const      dtc { 0x300012U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetStatusByDtc( memID, dtc ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get Status by ITC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getStatusByITC_oldInterface )
{
   std::vector<tArgsType> args;

   uint8_t const memID { 1U };
   ITC const     itc { 1U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetStatusByItc( memID, itc ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

/// Description:
///    Get Status by ITC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, postGetStatusByItc )
{
   std::vector<tArgsType> args;

   uint16_t const memID { 1U };
   ITC const      itc { 1U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetStatusByItc( memID, itc ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}


// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get Status by ITC with wrong memory ID.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getStatusByITC_wrongMemID )
{
   std::vector<tArgsType> args;

   uint16_t const memID { 0x42U };
   ITC const      itc { 1U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetStatusByItc( memID, itc ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get Status by ITC without an EventMemoryManager.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getStatusByITC_noEventMemoryManager )
{
   UTreleaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::preventSingletonCreation = true;

   std::vector<tArgsType> args;

   uint16_t const memID { 0x42U };
   ITC const      itc { 1U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetStatusByItc( memID, itc ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get supported all DTC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getSupportedDTC_processReadSupportedDTCRequest_success )
{
   std::vector<tArgsType> args;
   IDemListener*          listener_p { nullptr };

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemListener, IDemNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemListener>( this ) );

   uint16_t const memID { 1U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postReadSupportedDtc( memID ) );

   ukernel::utils::sleep_ms( 200U );
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemListener>( this ) );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::queryListener<IDemListener>( &listener_p ) ) );
   EXPECT_NE( nullptr, listener_p );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IDemListener, IDemNotifier>( static_cast<IDemNotifier*>( listener_p ) ) ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get supported all DTC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getSupportedDTC_processReadSupportedDTCRequest_success_noListenerAvailable )
{
   std::vector<tArgsType> args;

   uint16_t const memID { 1U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postReadSupportedDtc( memID ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get supported all DTC with wrong memory ID.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getSupportedDTC_processReadSupportedDTCRequest_fail_with_wrongMemID )
{
   std::vector<tArgsType> args;
   IDemListener*          listener_p { nullptr };

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemListener, IDemNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemListener>( this ) );

   uint16_t const memID { 42U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postReadSupportedDtc( memID ) );

   ukernel::utils::sleep_ms( 200U );
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemListener>( this ) );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::queryListener<IDemListener>( &listener_p ) ) );
   EXPECT_NE( nullptr, listener_p );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IDemListener, IDemNotifier>( static_cast<IDemNotifier*>( listener_p ) ) ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get supported all DTC with wrong memory ID and no listener available.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getSupportedDTC_processReadSupportedDTCRequest_fail_with_wrongMemID_noListenerAvailable )
{
   std::vector<tArgsType> args;

   uint16_t const memID { 42U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postReadSupportedDtc( memID ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get supported all DTC without an EventMemoryManager.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getSupportedDTC_noEventMemoryManager )
{
   UTreleaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::preventSingletonCreation = true;

   std::vector<tArgsType> args;

   uint16_t const memID { 1U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postReadSupportedDtc( memID ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get DTC by status mask.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getDTCbyStatusMask_oldInterface )
{
   std::vector<tArgsType> args;

   uint8_t const memID { 1U };
   uint8_t const mask { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postReadDtcByStatusMask( memID, mask ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

/// Description:
///    Get DTC by status mask.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getDTCbyStatusMask_processReadRequest_success )
{
   std::vector<tArgsType> args;
   IDemListener*          listener_p { nullptr };

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemListener, IDemNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemListener>( this ) );

   uint16_t const memID { 1U };
   uint8_t const  mask { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postReadDtcByStatusMask( memID, mask ) );

   ukernel::utils::sleep_ms( 200U );
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemListener>( this ) );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::queryListener<IDemListener>( &listener_p ) ) );
   EXPECT_NE( nullptr, listener_p );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IDemListener, IDemNotifier>( static_cast<IDemNotifier*>( listener_p ) ) ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

/// Description:
///    Get DTC by status mask.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getDTCbyStatusMask_processReadRequest_success_noListenerAvailable )
{
   std::vector<tArgsType> args;

   uint16_t const memID { 1U };
   uint8_t const  mask { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postReadDtcByStatusMask( memID, mask ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get DTC by status mask with wrong memory ID.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getDTCbyStatusMask_processReadRequest_fail_with_wrongMemID )
{
   std::vector<tArgsType> args;
   IDemListener*          listener_p { nullptr };

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemListener, IDemNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemListener>( this ) );

   uint16_t const memID { 42U };
   uint8_t const  mask { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postReadDtcByStatusMask( memID, mask ) );

   ukernel::utils::sleep_ms( 200U );
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemListener>( this ) );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::queryListener<IDemListener>( &listener_p ) ) );
   EXPECT_NE( nullptr, listener_p );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IDemListener, IDemNotifier>( static_cast<IDemNotifier*>( listener_p ) ) ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

/// Description:
///    Get DTC by status mask with wrong memory ID.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getDTCbyStatusMask_processReadRequest_fail_with_wrongMemID_noListenerAvailable )
{
   std::vector<tArgsType> args;

   uint16_t const memID { 42U };
   uint8_t const  mask { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postReadDtcByStatusMask( memID, mask ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get DTC by status mask without an EventMemoryManager.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getDTCbyStatusMask_noEventMemoryManager )
{
   UTreleaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::preventSingletonCreation = true;

   std::vector<tArgsType> args;

   uint16_t const memID { 1U };
   uint8_t const  mask { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postReadDtcByStatusMask( memID, mask ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get number of DTCs by status mask.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getNumberOfDTCByStatusMask_oldInterface )
{
   std::vector<tArgsType> args;

   uint8_t const memID { 1U };
   uint8_t const mask { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postReadNoOfDtcByStatusMask( memID, mask ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

/// Description:
///    Get number of DTCs by status mask.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, postReadNoOfDtcByStatusMask )
{
   std::vector<tArgsType> args;

   uint16_t const memID { 1U };
   uint8_t const  mask { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postReadNoOfDtcByStatusMask( memID, mask ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get number of DTCs by status mask with wrong memory ID.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getNumberOfDTCByStatusMask_wrongMemID )
{
   std::vector<tArgsType> args;

   uint16_t const memID { 42U };
   uint8_t const  mask { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postReadNoOfDtcByStatusMask( memID, mask ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get number of DTCs by status mask without an EventMemoryManager.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getNumberOfDTCByStatusMask_noEventMemoryManager )
{
   UTreleaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::preventSingletonCreation = true;

   std::vector<tArgsType> args;

   uint16_t const memID { 1U };
   uint8_t const  mask { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postReadNoOfDtcByStatusMask( memID, mask ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get SnapShotData by DTC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getSnapShotDataByDTCNumber_oldInterface )
{
   std::vector<tArgsType> args;

   uint8_t const memID { 1U };
   DTC const     dtc { 0x300012U };
   uint8_t const recordNumber { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetSnapShotDataByDtcNumber( memID, dtc, recordNumber ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get SnapShotData by DTC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getSnapShotDataByDTCNumber_success )
{
   std::vector<tArgsType> args;
   IDemListener*          listener_p { nullptr };

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemListener, IDemNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemListener>( this ) );

   uint16_t const memID { 1U };
   DTC const      dtc { 0x300012U };
   uint8_t const  recordNumber { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetSnapShotDataByDtcNumber( memID, dtc, recordNumber ) );

   ukernel::utils::sleep_ms( 200U );
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemListener>( this ) );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::queryListener<IDemListener>( &listener_p ) ) );
   EXPECT_NE( nullptr, listener_p );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IDemListener, IDemNotifier>( static_cast<IDemNotifier*>( listener_p ) ) ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get SnapShotData by DTC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getSnapShotDataByDTCNumber_success_noListenerAvailable )
{
   std::vector<tArgsType> args;

   uint16_t const memID { 1U };
   DTC const      dtc { 0x300012U };
   uint8_t const  recordNumber { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetSnapShotDataByDtcNumber( memID, dtc, recordNumber ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get SnapShotData by DTC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getSnapShotDataByDTCNumber_processGetStatusByDTC_fail_with_invalidMemeId )
{
   std::vector<tArgsType> args;
   IDemListener*          listener_p { nullptr };

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemListener, IDemNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemListener>( this ) );

   uint16_t const memID { 3U };        // Invalid memID
   DTC const      dtc { 0x300012U };
   uint8_t const  recordNumber { 0U };

   EXPECT_CALL( *( (MockDemEventMemoryManager*) m_demEventMemoryManager_p ), processGetSnapShotDataByDTCNumber( An<uint16_t>(), An<uint32_t>(), An<uint8_t>(), An<std::vector<std::shared_ptr<SnapshotDataRecord>>&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetSnapShotDataByDtcNumber( memID, dtc, recordNumber ) );

   ukernel::utils::sleep_ms( 200U );
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemListener>( this ) );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::queryListener<IDemListener>( &listener_p ) ) );
   EXPECT_NE( nullptr, listener_p );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IDemListener, IDemNotifier>( static_cast<IDemNotifier*>( listener_p ) ) ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get SnapShotData by DTC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getSnapShotDataByDTCNumber_processGetStatusByDTC_fail_with_invalidMemeId_noListenerAvailable )
{
   std::vector<tArgsType> args;

   uint16_t const memID { 3U };        // Invalid memID
   DTC const      dtc { 0x300012U };
   uint8_t const  recordNumber { 0U };

   EXPECT_CALL( *( (MockDemEventMemoryManager*) m_demEventMemoryManager_p ), processGetSnapShotDataByDTCNumber( An<uint16_t>(), An<uint32_t>(), An<uint8_t>(), An<std::vector<std::shared_ptr<SnapshotDataRecord>>&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetSnapShotDataByDtcNumber( memID, dtc, recordNumber ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get SnapShotData by DTC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getSnapShotDataByDTCNumber_processGetSnapShotDataByDTCNumber_fail )
{
   std::vector<tArgsType> args;
   IDemListener*          listener_p { nullptr };

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemListener, IDemNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemListener>( this ) );

   uint16_t const memID { 1U };
   DTC const      dtc { 0x300012U };
   uint8_t const  recordNumber { 0U };

   EXPECT_CALL( *( (MockDemEventMemoryManager*) m_demEventMemoryManager_p ), processGetSnapShotDataByDTCNumber( An<uint16_t>(), An<uint32_t>(), An<uint8_t>(), An<std::vector<std::shared_ptr<SnapshotDataRecord>>&>() ) ).WillRepeatedly( testing::Return( DIA_FAILED ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetSnapShotDataByDtcNumber( memID, dtc, recordNumber ) );

   ukernel::utils::sleep_ms( 200U );
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemListener>( this ) );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::queryListener<IDemListener>( &listener_p ) ) );
   EXPECT_NE( nullptr, listener_p );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IDemListener, IDemNotifier>( static_cast<IDemNotifier*>( listener_p ) ) ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get SnapShotData by DTC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getSnapShotDataByDTCNumber_processGetSnapShotDataByDTCNumber_fail_noListenerAvailable )
{
   std::vector<tArgsType> args;

   uint16_t const memID { 1U };
   DTC const      dtc { 0x300012U };
   uint8_t const  recordNumber { 0U };

   EXPECT_CALL( *( (MockDemEventMemoryManager*) m_demEventMemoryManager_p ), processGetSnapShotDataByDTCNumber( An<uint16_t>(), An<uint32_t>(), An<uint8_t>(), An<std::vector<std::shared_ptr<SnapshotDataRecord>>&>() ) ).WillRepeatedly( testing::Return( DIA_FAILED ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetSnapShotDataByDtcNumber( memID, dtc, recordNumber ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get SnapShotData by DTC without an EventMemoryManager.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getSnapShotDataByDTCNumber_noEventMemoryManager )
{
   UTreleaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::preventSingletonCreation = true;

   std::vector<tArgsType> args;

   uint16_t const memID { 1U };
   uint8_t const  mask { 0U };
   uint8_t const  recordNumber { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetSnapShotDataByDtcNumber( memID, mask, recordNumber ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get ExtendedData by DTC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getExtendedDataByDTCNumber_oldInterface )
{
   std::vector<tArgsType> args;

   uint8_t const memID { 1U };
   DTC const     dtc { 0x300012U };
   uint8_t const recordNumber { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetExtendedDataByDtcNumber( memID, dtc, recordNumber ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get ExtendedData by DTC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getExtendedDataByDTCNumber_success )
{
   std::vector<tArgsType> args;
   IDemListener*          listener_p { nullptr };

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemListener, IDemNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemListener>( this ) );

   uint16_t const memID { 1U };
   DTC const      dtc { 0x300012U };
   uint8_t const  recordNumber { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetExtendedDataByDtcNumber( memID, dtc, recordNumber ) );

   ukernel::utils::sleep_ms( 200U );
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemListener>( this ) );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::queryListener<IDemListener>( &listener_p ) ) );
   EXPECT_NE( nullptr, listener_p );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IDemListener, IDemNotifier>( static_cast<IDemNotifier*>( listener_p ) ) ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get ExtendedData by DTC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getExtendedDataByDTCNumber_success_noListenerAvailable )
{
   std::vector<tArgsType> args;

   uint16_t const memID { 1U };
   DTC const      dtc { 0x300012U };
   uint8_t const  recordNumber { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetExtendedDataByDtcNumber( memID, dtc, recordNumber ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get ExtendedData by DTC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getExtendedDataByDTCNumber_processGetStatusByDTC_fail_with_invalidMemeId )
{
   std::vector<tArgsType> args;
   IDemListener*          listener_p { nullptr };

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemListener, IDemNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemListener>( this ) );

   uint16_t const memID { 3U };        // Invalid memID
   DTC const      dtc { 0x300012U };
   uint8_t const  recordNumber { 0U };

   EXPECT_CALL( *( (MockDemEventMemoryManager*) m_demEventMemoryManager_p ), processGetExtDataByDTCNumber( An<uint16_t>(), An<uint32_t>(), An<uint8_t>(), An<std::vector<std::shared_ptr<ExtendedDataRecord>>&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetExtendedDataByDtcNumber( memID, dtc, recordNumber ) );

   ukernel::utils::sleep_ms( 200U );
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemListener>( this ) );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::queryListener<IDemListener>( &listener_p ) ) );
   EXPECT_NE( nullptr, listener_p );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IDemListener, IDemNotifier>( static_cast<IDemNotifier*>( listener_p ) ) ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get ExtendedData by DTC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getExtendedDataByDTCNumber_processGetStatusByDTC_fail_with_invalidMemeId_noListenerAvailable )
{
   std::vector<tArgsType> args;

   uint16_t const memID { 3U };        // Invalid memID
   DTC const      dtc { 0x300012U };
   uint8_t const  recordNumber { 0U };

   EXPECT_CALL( *( (MockDemEventMemoryManager*) m_demEventMemoryManager_p ), processGetExtDataByDTCNumber( An<uint16_t>(), An<uint32_t>(), An<uint8_t>(), An<std::vector<std::shared_ptr<ExtendedDataRecord>>&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetExtendedDataByDtcNumber( memID, dtc, recordNumber ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get ExtendedData by DTC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getExtendedDataByDTCNumber_processGetExtDataByDTCNumber_fail )
{
   std::vector<tArgsType> args;
   IDemListener*          listener_p { nullptr };

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemListener, IDemNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemListener>( this ) );

   uint16_t const memID { 1U };
   DTC const      dtc { 0x300012U };
   uint8_t const  recordNumber { 0U };

   EXPECT_CALL( *( (MockDemEventMemoryManager*) m_demEventMemoryManager_p ), processGetExtDataByDTCNumber( An<uint16_t>(), An<uint32_t>(), An<uint8_t>(), An<std::vector<std::shared_ptr<ExtendedDataRecord>>&>() ) ).WillRepeatedly( testing::Return( DIA_FAILED ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetExtendedDataByDtcNumber( memID, dtc, recordNumber ) );

   ukernel::utils::sleep_ms( 200U );
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemListener>( this ) );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::queryListener<IDemListener>( &listener_p ) ) );
   EXPECT_NE( nullptr, listener_p );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IDemListener, IDemNotifier>( static_cast<IDemNotifier*>( listener_p ) ) ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get ExtendedData by DTC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getExtendedDataByDTCNumber_processGetExtDataByDTCNumber_fail_noListenerAvailable )
{
   std::vector<tArgsType> args;

   uint16_t const memID { 1U };
   DTC const      dtc { 0x300012U };
   uint8_t const  recordNumber { 0U };

   EXPECT_CALL( *( (MockDemEventMemoryManager*) m_demEventMemoryManager_p ), processGetExtDataByDTCNumber( An<uint16_t>(), An<uint32_t>(), An<uint8_t>(), An<std::vector<std::shared_ptr<ExtendedDataRecord>>&>() ) ).WillRepeatedly( testing::Return( DIA_FAILED ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetExtendedDataByDtcNumber( memID, dtc, recordNumber ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get ExtendedData by DTC without an EventMemoryManager.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getExtendedDataByDTCNumber_noEventMemoryManager )
{
   UTreleaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::preventSingletonCreation = true;

   std::vector<tArgsType> args;

   uint16_t const memID { 1U };
   uint8_t const  mask { 0U };
   uint8_t const  recordNumber { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetExtendedDataByDtcNumber( memID, mask, recordNumber ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get SnapShotData by Identification.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getSnapShotIdentification_oldInterface )
{
   std::vector<tArgsType> args;

   uint8_t const memID { 1U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetSnapShotIdentification( memID ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

/// Description:
///    Get SnapShotData by Identification.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, postGetSnapShotIdentification )
{
   std::vector<tArgsType> args;

   uint16_t const memID { 1U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetSnapShotIdentification( memID ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get SnapShotData by Identification with wrong memory ID.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getSnapShotIdentification_wrongMemID )
{
   std::vector<tArgsType> args;

   uint16_t const memID { 42U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetSnapShotIdentification( memID ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get SnapShotData by Identification without an EventMemoryManager.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getSnapShotIdentification_noEventMemoryManager )
{
   UTreleaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::preventSingletonCreation = true;

   std::vector<tArgsType> args;

   uint16_t const memID { 1U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetSnapShotIdentification( memID ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get FDC by DTC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, postGetFdcByDtc )
{
   std::vector<tArgsType> args;

   DTC const dtc { 0x300012U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetFdcByDtc( dtc ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    >Get FDC by DTC without an EventMemoryManager.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getFDCByDTC_noEventMemoryManager )
{
   UTreleaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::preventSingletonCreation = true;

   std::vector<tArgsType> args;

   DTC const dtc { 0x300012U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetFdcByDtc( dtc ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}


// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get FDC by ITC.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, postGetFdcByItc )
{
   std::vector<tArgsType> args;

   ITC const itc { 1U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetFdcByItc( itc ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    >Get FDC by ITC without an EventMemoryManager.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, getFDCByITC_noEventMemoryManager )
{
   UTreleaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::preventSingletonCreation = true;

   std::vector<tArgsType> args;

   ITC const itc { 1U };

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->postGetFdcByItc( itc ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for postReadDTCFaultDetectionCounter.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, postReadDTCFaultDetectionCounter )
{
   uint16_t const memID { 0x01U };

   EXPECT_CALL( *m_mockDemEngineManager_p, postEvent_impl( _, false ) ).WillOnce( Return( DIA_SUCCESS ) );

   // call the tested function and check the result
   EXPECT_EQ( DIA_SUCCESS, m_demEngine_sp->postReadDTCFaultDetectionCounter( memID ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call report a TestResult but passing a nullptr.
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTDemEngine2, reportTestResult_withNullptr )
{
   std::vector<tArgsType> args;

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->reportTestResult( nullptr ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test schedulePersistEventMemory.
///
/// Expected result:
///
TEST_F( UTDemEngine2, test_schedulePersistEventMemory )
{
   std::vector<uint16_t> const memIds { 1U };

   DemEngineWrapper* engineWrapper_p { static_cast<DemEngineWrapper*>( m_demEngine_sp.get() ) };

   ASSERT_EQ( DIA_SUCCESS, engineWrapper_p->schedulePersistEventMemory( memIds ) );

   ASSERT_EQ( DIA_SUCCESS, m_demEngine_sp->stopControl() );
}

// ------------------------------------------------------------------------------------------------

} // namespace dem

} // namespace dia
