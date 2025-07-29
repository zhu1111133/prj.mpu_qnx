//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//=============================================================================

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#define private   public
#include <dia_DemExtendedDataCollectionStrategyVRTE.h>
#undef private

#include "mocks/dia_MockDemEventRecord.h"
#include "mocks/dia_MockDemExtendedDataRecord.h"
#include "mocks/dia_MockDemIDem.h"
#include "mocks/dia_MockDiagSession.h"
#include "mocks/dia_MockEvent.h"
#include "mocks/dia_MockMessage.h"
#include "mocks/dia_MockMessageBuffer.h"
#include "mocks/dia_MockMessageBufferUDS.h"
#include "mocks/dia_MockUddIDriver.h"

#include "mocks/dia_MockLogger.h"
#include "mocks/dia_MockMessageHandler.h"
#include "mocks/dia_MockEngineServerConfiguration.h"
#include "mocks/dia_MockServiceAccessInfo.h"
#include "mocks/dia_MockInterfaceManager.h"

#include "mocks/dia_EngineManager.h"
#include "mocks/dia_EngineUds.h"

using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::ReturnPointee;
using ::testing::Mock;
using ::testing::_;
using ::testing::Matcher;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Eq;
using ::testing::SetArgReferee;
using ::testing::SetArgumentPointee;
using ::testing::An;
using ::testing::Test;


namespace dia {

namespace engine {

EngineManager* EngineManager::mpInstance { nullptr };
EngineManager* getInstanceOfEngineManager()
{
   return EngineManager::getInstance();
}

} // namespace engine

class DemExtendedDataCollectionStrategyVRTE_UT
   : public ::testing::Test
{
public:
   static void SetUpTestCase()
   {
      mockDemEventRecordptr            = new MockDemEventRecord();
      mockExtendedDataRecordptr        = new MockExtendedDataRecord();
      mockEventptr                     = new MockEvent();
      mockMessagePtr                   = new MockMessage();
      mockMessageBufferPtr             = new MockMessageBuffer( 0U, 0U );
      mockMessageBufferUDSPtr          = new MockMessageBufferUDS();
      mockMessageHandlerptr            = new MockMessageHandler();
      mockEngineServerConfigurationptr = new MockEngineServerConfiguration();
      mockServiceAccessInfoptr         = new MockServiceAccessInfo();
      mockInterfaceManagerptr          = new MockInterfaceManager();
      mockLoggerptr                    = new MockLogger();

      ASSERT_NE( nullptr, mockDemEventRecordptr );
      ASSERT_NE( nullptr, mockExtendedDataRecordptr );
      ASSERT_NE( nullptr, mockEventptr );
      ASSERT_NE( nullptr, mockMessagePtr );
      ASSERT_NE( nullptr, mockMessageBufferPtr );
      ASSERT_NE( nullptr, mockMessageBufferUDSPtr );
      ASSERT_NE( nullptr, mockMessageHandlerptr );
      ASSERT_NE( nullptr, mockEngineServerConfigurationptr );
      ASSERT_NE( nullptr, mockServiceAccessInfoptr );
      ASSERT_NE( nullptr, mockInterfaceManagerptr );
      ASSERT_NE( nullptr, mockLoggerptr );
   }

   static void TearDownTestCase()
   {
      delete mockDemEventRecordptr;
      delete mockExtendedDataRecordptr;
      delete mockEventptr;
      delete mockMessagePtr;
      delete mockMessageBufferPtr;
      delete mockMessageBufferUDSPtr;
      delete mockMessageHandlerptr;
      delete mockEngineServerConfigurationptr;
      delete mockServiceAccessInfoptr;
      delete mockInterfaceManagerptr;
      delete mockLoggerptr;
   }

   void SetUp() override
   {
   }

   void TearDown() override
   {
      Mock::VerifyAndClearExpectations( mockDemEventRecordptr );
      Mock::VerifyAndClearExpectations( mockExtendedDataRecordptr );
      Mock::VerifyAndClearExpectations( mockEventptr );
      Mock::VerifyAndClearExpectations( mockMessagePtr );
      Mock::VerifyAndClearExpectations( mockMessageBufferPtr );
      Mock::VerifyAndClearExpectations( mockMessageBufferUDSPtr );
      Mock::VerifyAndClearExpectations( mockMessageHandlerptr );
      Mock::VerifyAndClearExpectations( mockEngineServerConfigurationptr );
      Mock::VerifyAndClearExpectations( mockServiceAccessInfoptr );
      Mock::VerifyAndClearExpectations( mockInterfaceManagerptr );
      Mock::VerifyAndClearExpectations( mockLoggerptr );
      dia::engine::EngineManager::mpInstance = nullptr;
   }

   dia::engine::EngineUds                      mockEngineUdsServer;
   std::unique_ptr<dia::engine::EngineManager> mockEngineManager_up { dia::engine::getInstanceOfEngineManager() };


   dia::tDiaResult fakeQueryEngineServerSuccess( dia::UID f_uid, dia::engine::EngineUds** f_engine_pp )
   {
      (void) f_uid;

      if( nullptr != f_engine_pp )
      {
         *f_engine_pp = &mockEngineUdsServer;

         return dia::DIA_SUCCESS;
      }

      return dia::DIA_FAILED;
   }

   dia::tDiaResult fakeQueryEngineServerFail( dia::UID f_uid, dia::engine::EngineUds** f_engine_pp )
   {
      (void) f_uid;

      if( nullptr != f_engine_pp )
      {
         *f_engine_pp = nullptr;
      }

      return dia::DIA_FAILED;
   }
};

// ----------------------------------------------------------------------------

///<dt>Description</dt><dd>Test getInstanceOfExtendedDataCollectionStrategyVRTE functionality.</dd>
///<dt>Expected result</dt><dd>return ExtendedDataCollectionStrategyVRTE ptr.</dd>
TEST_F( DemExtendedDataCollectionStrategyVRTE_UT, getInstanceOfExtendedDataCollectionStrategyVRTE_pass )
{
   auto pTestObj { dem::getInstanceOfExtendedDataCollectionStrategyVRTE() };

   ASSERT_EQ( DIA_SUCCESS, pTestObj->setup() );

   ASSERT_NE( nullptr, pTestObj );

   ASSERT_TRUE( pTestObj->m_SetupIsDone );
}

// ----------------------------------------------------------------------------

///<dt>Description</dt><dd>Call method to satisfy code coverage.</dd>
///<dt>Expected result</dt><dd>No return values.</dd>
TEST_F( DemExtendedDataCollectionStrategyVRTE_UT, SatisfyCoverageForMethodNotContributingAnyUnitTestValue )
{
   dem::releaseInstanceOfExtendedDataCollectionStrategyVRTE();
}

///<dt>Description</dt><dd>Test collectExtendedData functionality.</dd>
///<dt>Expected result</dt><dd>return DIA_FAILED.</dd>
TEST_F( DemExtendedDataCollectionStrategyVRTE_UT, collectExtendedData_Failed_Usecase1 )
{
   std::shared_ptr<EventMemory>                        ptr1;
   std::shared_ptr<EventRecordConfiguration>           ptr2;
   const dem::EventRecord                              eventRecord( ptr1, ptr2 );
   std::list<std::shared_ptr<dem::ExtendedDataRecord>> recordList;

   auto pTestObj { dem::getInstanceOfExtendedDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );

   EXPECT_CALL( *mockLoggerptr, extractFunctionName( _, _ ) ).Times( 5 ).WillOnce( Return( "collectExtendedData" ) )
   .WillOnce( Return( "collectExtendedData" ) )
   .WillOnce( Return( "handleQueue" ) )
   .WillOnce( Return( "handleQueue" ) )
   .WillOnce( Return( "handleQueue" ) );

   uint32_t result { pTestObj->collectExtendedData( eventRecord, recordList ) };

   ASSERT_EQ( DIA_FAILED, result );
   pTestObj->resetInstance();
}

///<dt>Description</dt><dd>Test collectExtendedData functionality.</dd>
///<dt>Expected result</dt><dd>return DIA_E_NOT_AVAILABLE.</dd>
TEST_F( DemExtendedDataCollectionStrategyVRTE_UT, collectExtendedData_Failed_Usecase2 )
{
   std::shared_ptr<EventMemory>              ptr1;
   std::shared_ptr<EventRecordConfiguration> ptr2;
   const dem::EventRecord                    eventRecord( ptr1, ptr2 );

   std::shared_ptr<dem::ExtendedDataRecord> spRecord { nullptr };

   std::list<std::shared_ptr<dem::ExtendedDataRecord>> recordList;

   recordList.push_back( spRecord );

   auto pTestObj { dem::getInstanceOfExtendedDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );

   EXPECT_CALL( *mockLoggerptr, extractFunctionName( _, _ ) ).Times( 5 ).WillOnce( Return( "collectExtendedData" ) )
   .WillOnce( Return( "collectExtendedData" ) )
   .WillOnce( Return( "handleQueue" ) )
   .WillOnce( Return( "handleQueue" ) )
   .WillOnce( Return( "handleQueue" ) );

   uint32_t result { pTestObj->collectExtendedData( eventRecord, recordList ) };

   ASSERT_EQ( DIA_E_NOT_AVAILABLE, result );
   pTestObj->resetInstance();
}

///<dt>Description</dt><dd>Test collectExtendedData functionality.</dd>
///<dt>Expected result</dt><dd>return DIA_E_NOT_AVAILABLE.</dd>
TEST_F( DemExtendedDataCollectionStrategyVRTE_UT, collectExtendedData_Failed_Usecase3 )
{
   std::shared_ptr<EventMemory>              ptr1;
   std::shared_ptr<EventRecordConfiguration> ptr2;
   const dem::EventRecord                    eventRecord( ptr1, ptr2 );

   std::shared_ptr<dem::ExtendedDataRecord> spRecord { std::make_shared<dem::ExtendedDataRecord>( 1U ) };

   std::list<std::shared_ptr<dem::ExtendedDataRecord>> recordList;

   recordList.push_back( spRecord );

   auto pTestObj { dem::getInstanceOfExtendedDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );

   EXPECT_CALL( *mockExtendedDataRecordptr, getExtendedRecordNumber() ).Times( 1 ).WillOnce( Return( 1U ) );

   EXPECT_CALL( *mockEngineManager_up, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineUds**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &DemExtendedDataCollectionStrategyVRTE_UT::fakeQueryEngineServerFail ) );

   EXPECT_CALL( *mockLoggerptr, extractFunctionName( _, _ ) ).Times( 6 ).WillOnce( Return( "collectExtendedData" ) )
   .WillOnce( Return( "collectExtendedData" ) )
   .WillOnce( Return( "handleQueue" ) )
   .WillOnce( Return( "handleQueue" ) )
   .WillOnce( Return( "handleQueue" ) )
   .WillOnce( Return( "handleQueue" ) );

   uint32_t result { pTestObj->collectExtendedData( eventRecord, recordList ) };

   ASSERT_EQ( DIA_E_NOT_AVAILABLE, result );
   pTestObj->resetInstance();
}

///<dt>Description</dt><dd>Test collectExtendedData functionality.</dd>
///<dt>Expected result</dt><dd>return DIA_SUCCESS.</dd>
TEST_F( DemExtendedDataCollectionStrategyVRTE_UT, collectExtendedData_Success_Usecase1 )
{
   std::shared_ptr<EventMemory>              ptr1;
   std::shared_ptr<EventRecordConfiguration> ptr2;
   const dem::EventRecord                    eventRecord( ptr1, ptr2 );

   std::shared_ptr<dem::ExtendedDataRecord> spRecord { std::make_shared<dem::ExtendedDataRecord>( 1U ) };

   std::list<std::shared_ptr<dem::ExtendedDataRecord>> recordList;

   recordList.push_back( spRecord );

   auto pTestObj { dem::getInstanceOfExtendedDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );

   EXPECT_CALL( *mockExtendedDataRecordptr, getExtendedRecordNumber() ).Times( 1 ).WillOnce( Return( 1U ) );

   EXPECT_CALL( *mockEngineManager_up, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineUds**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &DemExtendedDataCollectionStrategyVRTE_UT::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( mockEngineUdsServer, vEmit( _ ) ).Times( 1 );

   EXPECT_CALL( *mockLoggerptr, extractFunctionName( _, _ ) ).Times( 5 ).WillOnce( Return( "collectExtendedData" ) )
   .WillOnce( Return( "collectExtendedData" ) )
   .WillOnce( Return( "handleQueue" ) )
   .WillOnce( Return( "handleQueue" ) )
   .WillOnce( Return( "handleQueue" ) );

   uint32_t result { pTestObj->collectExtendedData( eventRecord, recordList ) };

   ASSERT_EQ( DIA_SUCCESS, result );
   pTestObj->resetInstance();
}

///<dt>Description</dt><dd>Test onReadExtDataRecResponse functionality.</dd>
///<dt>Expected result</dt><dd>MessageBuffer nullptr check.</dd>
TEST_F( DemExtendedDataCollectionStrategyVRTE_UT, onReadExtDataRecResponse_Fail_usecase1 )
{
   MockMessageBuffer* msgBuffer { nullptr };

   auto pTestObj { dem::getInstanceOfExtendedDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );

   EXPECT_CALL( *mockLoggerptr, extractFunctionName( _, _ ) ).Times( 1 ).WillOnce( Return( "collectExtendedData" ) );

   pTestObj->onReadExtDataRecResponse( msgBuffer );
}

///<dt>Description</dt><dd>Test onReadExtDataRecResponse functionality.</dd>
///<dt>Expected result</dt><dd>m_Queue empty check.</dd>
TEST_F( DemExtendedDataCollectionStrategyVRTE_UT, onReadExtDataRecResponse_Fail_usecase2 )
{
   MockMessageBuffer* msgBuffer = new MockMessageBuffer( 0U, 0U );

   auto pTestObj { dem::getInstanceOfExtendedDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );

   EXPECT_CALL( *mockLoggerptr, extractFunctionName( _, _ ) ).Times( 1 ).WillOnce( Return( "dummy" ) );

   pTestObj->onReadExtDataRecResponse( msgBuffer );
}

///<dt>Description</dt><dd>Test onReadExtDataRecResponse functionality.</dd>
///<dt>Expected result</dt><dd>m_Queue empty check.</dd>
TEST_F( DemExtendedDataCollectionStrategyVRTE_UT, onReadExtDataRecResponse_Fail_usecase3 )
{
   MockMessageBuffer* msgBuffer = new MockMessageBuffer( 0U, 0U );

   std::shared_ptr<EventMemory>                        ptr1;
   std::shared_ptr<EventRecordConfiguration>           ptr2;
   const dem::EventRecord                              eventRecord( ptr1, ptr2 );
   std::list<std::shared_ptr<dem::ExtendedDataRecord>> recordList;

   auto pTestObj { dem::getInstanceOfExtendedDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );

   uint32_t result { pTestObj->collectExtendedData( eventRecord, recordList ) };

   ASSERT_EQ( DIA_FAILED, result );

   EXPECT_CALL( *mockInterfaceManagerptr, getInstanceOfInterfaceManager() ).Times( 1 ).WillOnce( Return( mockInterfaceManagerptr ) );

   EXPECT_CALL( *mockLoggerptr, extractFunctionName( _, _ ) ).Times( 3 ).WillRepeatedly( Return( "dummy" ) );

   pTestObj->onReadExtDataRecResponse( msgBuffer );
}

///<dt>Description</dt><dd>Test onReadExtDataRecResponse functionality.</dd>
///<dt>Expected result</dt><dd> padding added.</dd>
TEST_F( DemExtendedDataCollectionStrategyVRTE_UT, onReadExtDataRecResponse_usecase1 )
{
   MockMessageBuffer* msgBuffer = new MockMessageBuffer( 0U, 0U );

   std::shared_ptr<EventMemory>              ptr1;
   std::shared_ptr<EventRecordConfiguration> ptr2;
   const dem::EventRecord                    eventRecord( ptr1, ptr2 );

   std::unique_ptr<dem::ExtendedData> pTestFreezeFrame { nullptr };

   std::shared_ptr<dem::ExtendedDataRecord> spRecord { std::make_shared<dem::ExtendedDataRecord>( 1U ) };

   spRecord->m_ExtendedDataRepo.push_back( std::move( pTestFreezeFrame ) );

   std::list<std::shared_ptr<dem::ExtendedDataRecord>> recordList;

   recordList.push_back( spRecord );

   auto pTestObj { dem::getInstanceOfExtendedDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );

   EXPECT_CALL( *mockExtendedDataRecordptr, getExtendedRecordNumber() ).Times( 2 ).WillRepeatedly( Return( 1U ) );

   EXPECT_CALL( *mockEngineManager_up, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineUds**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &DemExtendedDataCollectionStrategyVRTE_UT::fakeQueryEngineServerSuccess ) );

   EXPECT_CALL( mockEngineUdsServer, vEmit( _ ) ).Times( 1 );

   uint32_t result { pTestObj->collectExtendedData( eventRecord, recordList ) };

   ASSERT_EQ( DIA_SUCCESS, result );

   EXPECT_CALL( *mockInterfaceManagerptr, getInstanceOfInterfaceManager() ).Times( 1 ).WillOnce( Return( mockInterfaceManagerptr ) );

   EXPECT_CALL( *mockLoggerptr, extractFunctionName( _, _ ) ).Times( 4 ).WillRepeatedly( Return( "dummy" ) );

   pTestObj->onReadExtDataRecResponse( msgBuffer );
}

///<dt>Description</dt><dd>Test onReadExtDataRecResponse functionality.</dd>
///<dt>Expected result</dt><dd> padding added.</dd>
TEST_F( DemExtendedDataCollectionStrategyVRTE_UT, onReadExtDataRecResponse_usecase2 )
{
   std::shared_ptr<EventMemory>              ptr1;
   std::shared_ptr<EventRecordConfiguration> ptr2;
   const dem::EventRecord                    eventRecord( ptr1, ptr2 );

   std::unique_ptr<dem::ExtendedData> pTestFreezeFrame { std::make_unique<dem::ExtendedData>() };

   ASSERT_NE( nullptr, pTestFreezeFrame );

   std::shared_ptr<dem::ExtendedDataRecord> spRecord { std::make_shared<dem::ExtendedDataRecord>( 1U ) };

   spRecord->m_ExtendedDataRepo.push_back( std::move( pTestFreezeFrame ) );

   std::list<std::shared_ptr<dem::ExtendedDataRecord>> recordList;

   recordList.push_back( spRecord );

   auto pTestObj { dem::getInstanceOfExtendedDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );

   EXPECT_CALL( *mockExtendedDataRecordptr, getExtendedRecordNumber() ).Times( 2 ).WillRepeatedly( Return( 1U ) );

   EXPECT_CALL( *mockEngineManager_up, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineUds**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &DemExtendedDataCollectionStrategyVRTE_UT::fakeQueryEngineServerSuccess ) );

   EXPECT_CALL( mockEngineUdsServer, vEmit( _ ) ).Times( 1 );

   uint32_t result { pTestObj->collectExtendedData( eventRecord, recordList ) };

   ASSERT_EQ( DIA_SUCCESS, result );

   EXPECT_CALL( *mockMessageBufferPtr, u32GetDataLength() ).Times( 3 ).WillRepeatedly( Return( 3U ) );

   EXPECT_CALL( *mockMessageBufferPtr, getDataU8( _ ) ).Times( 1 ).WillOnce( Return( 0x01U ) );

   EXPECT_CALL( *mockInterfaceManagerptr, getInstanceOfInterfaceManager() ).Times( 1 ).WillOnce( Return( mockInterfaceManagerptr ) );

   EXPECT_CALL( *mockLoggerptr, extractFunctionName( _, _ ) ).Times( 3 ).WillRepeatedly( Return( "dummy" ) );

   pTestObj->onReadExtDataRecResponse( mockMessageBufferPtr );
}

///<dt>Description</dt><dd>Test onReadExtDataRecResponse functionality.</dd>
///<dt>Expected result</dt><dd>padding added.</dd>
TEST_F( DemExtendedDataCollectionStrategyVRTE_UT, onReadExtDataRecResponse_usecase3 )
{
   std::shared_ptr<EventMemory>              ptr1;
   std::shared_ptr<EventRecordConfiguration> ptr2;
   const dem::EventRecord                    eventRecord( ptr1, ptr2 );

   std::unique_ptr<dem::ExtendedData> pTestFreezeFrame { std::make_unique<dem::ExtendedData>() };

   ASSERT_NE( nullptr, pTestFreezeFrame );

   pTestFreezeFrame->m_Data.push_back( 0x03U );


   std::shared_ptr<dem::ExtendedDataRecord> spRecord { std::make_shared<dem::ExtendedDataRecord>( 1U ) };

   spRecord->m_ExtendedDataRepo.push_back( std::move( pTestFreezeFrame ) );

   std::list<std::shared_ptr<dem::ExtendedDataRecord>> recordList;

   recordList.push_back( spRecord );

   auto pTestObj { dem::getInstanceOfExtendedDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );

   EXPECT_CALL( *mockExtendedDataRecordptr, getExtendedRecordNumber() ).Times( 2 ).WillRepeatedly( Return( 1U ) );
   EXPECT_CALL( *mockEngineManager_up, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineUds**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &DemExtendedDataCollectionStrategyVRTE_UT::fakeQueryEngineServerSuccess ) );

   EXPECT_CALL( mockEngineUdsServer, vEmit( _ ) ).Times( 1 );

   uint32_t result { pTestObj->collectExtendedData( eventRecord, recordList ) };

   ASSERT_EQ( DIA_SUCCESS, result );

   EXPECT_CALL( *mockMessageBufferPtr, u32GetDataLength() ).Times( 1 ).WillOnce( Return( 1U ) );

   EXPECT_CALL( *mockInterfaceManagerptr, getInstanceOfInterfaceManager() ).Times( 1 ).WillOnce( Return( mockInterfaceManagerptr ) );

   EXPECT_CALL( *mockLoggerptr, extractFunctionName( _, _ ) ).Times( 3 ).WillRepeatedly( Return( "dummy" ) );

   pTestObj->onReadExtDataRecResponse( mockMessageBufferPtr );
}

///<dt>Description</dt><dd>Test onReadExtDataRecResponse functionality.</dd>
///<dt>Expected result</dt><dd>collectExtendedData return DIA_SUCCESS.</dd>
TEST_F( DemExtendedDataCollectionStrategyVRTE_UT, onReadExtDataRecResponse_usecase4 )
{
   MockMessageBuffer* msgBuffer = new MockMessageBuffer( 0U, 0U );

   std::shared_ptr<EventMemory>              eventMemory_sp;
   std::shared_ptr<EventRecordConfiguration> eventRecordConfiguration_sp;
   const dem::EventRecord                    eventRecord( eventMemory_sp, eventRecordConfiguration_sp );

   std::shared_ptr<dem::ExtendedDataRecord> extendedDataRecord_sp { std::make_shared<dem::ExtendedDataRecord>( 1U ) };

   std::list<std::shared_ptr<dem::ExtendedDataRecord>> recordList;

   recordList.push_back( extendedDataRecord_sp );

   auto pTestObj { dem::getInstanceOfExtendedDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );

   EXPECT_CALL( *mockExtendedDataRecordptr, getExtendedRecordNumber() ).Times( 2 ).WillRepeatedly( Return( 1U ) );

   EXPECT_CALL( *mockEngineManager_up, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineUds**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &DemExtendedDataCollectionStrategyVRTE_UT::fakeQueryEngineServerSuccess ) );

   EXPECT_CALL( mockEngineUdsServer, vEmit( _ ) ).Times( 1 );

   uint32_t result { pTestObj->collectExtendedData( eventRecord, recordList ) };

   ASSERT_EQ( DIA_SUCCESS, result );

   EXPECT_CALL( *mockInterfaceManagerptr, getInstanceOfInterfaceManager() ).Times( 1 ).WillOnce( Return( mockInterfaceManagerptr ) );

   EXPECT_CALL( *mockLoggerptr, extractFunctionName( _, _ ) ).Times( 4 ).WillRepeatedly( Return( "dummy" ) );

   pTestObj->onReadExtDataRecResponse( msgBuffer );
}

///<dt>Description</dt><dd>Test onReadExtDataRecResponse functionality.</dd>
///<dt>Expected result</dt><dd> collectExtendedData return DIA_SUCCESS and DIA_FAILED.</dd>
TEST_F( DemExtendedDataCollectionStrategyVRTE_UT, onReadExtDataRecResponse_usecase5 )
{
   MockMessageBuffer* msgBuffer = new MockMessageBuffer( 0U, 0U );

   std::shared_ptr<EventMemory>              eventMemory_sp;
   std::shared_ptr<EventRecordConfiguration> eventRecordConfiguration_sp;
   const dem::EventRecord                    eventRecord1( eventMemory_sp, eventRecordConfiguration_sp );

   std::unique_ptr<dem::ExtendedData> testExtendedData_up { nullptr };

   std::shared_ptr<dem::ExtendedDataRecord> extendedDataRecord_sp { std::make_shared<dem::ExtendedDataRecord>( 1U ) };

   extendedDataRecord_sp->m_ExtendedDataRepo.push_back( std::move( testExtendedData_up ) );

   std::list<std::shared_ptr<dem::ExtendedDataRecord>> recordList;

   recordList.push_back( extendedDataRecord_sp );

   auto pTestObj { dem::getInstanceOfExtendedDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );

   EXPECT_CALL( *mockExtendedDataRecordptr, getExtendedRecordNumber() ).Times( 2 ).WillRepeatedly( Return( 1U ) );

   EXPECT_CALL( *mockEngineManager_up, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineUds**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &DemExtendedDataCollectionStrategyVRTE_UT::fakeQueryEngineServerSuccess ) );

   EXPECT_CALL( mockEngineUdsServer, vEmit( _ ) ).Times( 1 );

   uint32_t result1 { pTestObj->collectExtendedData( eventRecord1, recordList ) };

   ASSERT_EQ( DIA_SUCCESS, result1 );

   uint32_t result2 { pTestObj->collectExtendedData( eventRecord1, recordList ) };

   ASSERT_EQ( DIA_FAILED, result2 );

   EXPECT_CALL( *mockInterfaceManagerptr, getInstanceOfInterfaceManager() ).Times( 2 ).WillRepeatedly( Return( mockInterfaceManagerptr ) );

   EXPECT_CALL( *mockLoggerptr, extractFunctionName( _, _ ) ).Times( 5 ).WillRepeatedly( Return( "dummy" ) );

   MockIDem demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );

   pTestObj->onReadExtDataRecResponse( msgBuffer );
}

///<dt>Description</dt><dd>Test collectExtendedData functionality.</dd>
///<dt>Expected result</dt><dd> return DIA_FAILED.</dd>
TEST_F( DemExtendedDataCollectionStrategyVRTE_UT, collectExtendedData )
{
   std::shared_ptr<EventMemory>              eventMemory_sp;
   std::shared_ptr<EventRecordConfiguration> eventRecordConfiguration_sp;
   const dem::EventRecord                    eventRecord( eventMemory_sp, eventRecordConfiguration_sp );

   std::shared_ptr<dem::ExtendedDataRecord> extendedDataRecord_sp { std::make_shared<dem::ExtendedDataRecord>( 1U ) };

   std::list<std::shared_ptr<dem::ExtendedDataRecord>> recordList;

   recordList.push_back( extendedDataRecord_sp );

   auto pTestObj { dem::getInstanceOfExtendedDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );
   pTestObj->tearDown();

   uint32_t result { pTestObj->collectExtendedData( eventRecord, recordList ) };

   ASSERT_EQ( DIA_FAILED, result );
}

///<dt>Description</dt><dd>Test handleQueue functionality.</dd>
///<dt>Expected result</dt><dd> return DIA_E_NOT_AVAILABLE.</dd>
TEST_F( DemExtendedDataCollectionStrategyVRTE_UT, handleQueue )
{
   auto pTestObj { dem::getInstanceOfExtendedDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );

   uint32_t result { pTestObj->handleQueue() };

   ASSERT_EQ( DIA_E_NOT_AVAILABLE, result );
}

} // namespace dia
