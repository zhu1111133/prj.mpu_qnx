//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================


#include "dia_EngineManager.h"
#include <dia_DemFeatureToggle.h>
#include <dia_Factory.h>
#include <dia_MicroCore.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <udd_IDriverMock.h>

#define private   public
#include <dia_DemSnapshotDataCollectionStrategyVRTE.h>
#undef private

// mocks
#include <dia_ConfigurationManager.h>
#include <dia_DemEventRecord.h>
#include <dia_DemSnapshotData.h>
#include <dia_DemSnapshotDataRecord.h>
#include <dia_IDemInterfaceMock.h>
#include <dia_Message.h>
#include <dia_MultipleReadDataByIDHandler.h>


using ::testing::Return;
using ::testing::ReturnRef;
bool                   getInstance { true };
bool                   glb_SetInterfaceResultFail { false };
dia::DemInterfaceMock* dia::DemInterfaceMock::instance { nullptr };

namespace dia {

namespace engine {

//! extern dia_DiagSessionUds getInstanceOfDiagSessionUDS definition. Declaration in dia_EngineUds.h -> can be moved to a dia_DiagSessionUds.cpp
//! file
EngineManager* EngineManager::mpInstance { nullptr };
EngineManager* getInstanceOfEngineManager()
{
   return EngineManager::getInstance();
}

} // namespace engine

namespace ukernel {

MicroCore* MicroCore::mpInstance { nullptr };

MicroCore* getInstanceOfMicroCore()
{
   if( getInstance )
   {
      return MicroCore::getInstance();
   }
   else
   {
      return nullptr;
   }
}

void releaseInstanceOfMicroCore()
{
   if( getInstance )
   {
      MicroCore::deleteInstance();
   }

   return;
}

// Event
Event::~Event() noexcept
{
}

Event::Event( std::string const f_name )
   : ObjectWithUID( std::move( f_name ) )
{
}

Event::Event( std::string const f_name, /*std::shared_ptr<EventHandler>*/ EventHandler* f_handler_p )
   : ObjectWithUID( std::move( f_name ) ),
     m_handler_p{ f_handler_p }
{
}

Event::Event( std::string const f_name, std::shared_ptr<Functor> f_functor_sp )
   : ObjectWithUID( std::move( f_name ) ),
     m_functor_sp{ f_functor_sp }
{
}

Event::Event( std::string const f_name, CbFuncEvent f_cbFunc )
   : ObjectWithUID( std::move( f_name ) ),
     m_CbFunc{ f_cbFunc }
{
}

tDiaResult Event::execute()
{
   return process();
}

tDiaResult Event::process()
{
   DIA_TR_SCOPE();

   if( nullptr != m_handler_p )
   {
      DIA_TR_INF( "Calling Event Handler ..." );

      return m_handler_p->handleEvent( shared_from_this() );
   }

   if( m_functor_sp )
   {
      DIA_TR_INF( "Calling Functor Object ..." );

      return ( *m_functor_sp ) ();
   }

   if( m_CbFunc )
   {
      DIA_TR_INF( "Calling Callback Function ..." );
      m_CbFunc();

      return DIA_SUCCESS;
   }

   DIA_TR_INF( "Event Ignored ..." );

   return DIA_E_INVALID_POINTER;
}

} // namespace ukernel


class DemSnapshotDataCollectionStrategyVRTE_UT
   : public ::testing::Test
{
public:
   DemSnapshotDataCollectionStrategyVRTE_UT()
   {
   }

   ~DemSnapshotDataCollectionStrategyVRTE_UT()
   {
   }

   ukernel::MicroCore*         m_microCoreMock_p;
   dia::engine::EngineManager* m_mockEngineManager_p;

   void SetUp() override
   {
      m_microCoreMock_p = ukernel::getInstanceOfMicroCore();
      ASSERT_NE( nullptr, m_microCoreMock_p );
      m_mockEngineManager_p = dia::engine::getInstanceOfEngineManager();
      ASSERT_NE( nullptr, m_mockEngineManager_p );
   }

   void TearDown() override
   {
      ukernel::releaseInstanceOfMicroCore();
      m_microCoreMock_p                      = nullptr;
      dia::engine::EngineManager::mpInstance = nullptr;
      testing::Mock::AllowLeak( m_mockEngineManager_p );
   }
};

// ----------------------------------------------------------------------------

///<dt>Description</dt><dd>Test collectSnapshotData functionality.</dd>
///<dt>Expected result</dt><dd>return DIA_FAILED.</dd>
TEST_F( DemSnapshotDataCollectionStrategyVRTE_UT, collectSnapshotData_Failed_Usecase1 )
{
   const dem::EventRecord                              eventRecord;
   std::list<std::shared_ptr<dem::SnapshotDataRecord>> recordList;

   auto pTestObj { dem::getInstanceOfSnapshotDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );

   uint32_t result { pTestObj->collectSnapshotData( eventRecord, recordList ) };

   ASSERT_EQ( DIA_FAILED, result );
   pTestObj->resetInstance();
}

// ----------------------------------------------------------------------------

///<dt>Description</dt><dd>Test fillPaddingValue functionality.</dd>
///<dt>Expected result</dt><dd>m_Data size should be 1</dd>
TEST_F( DemSnapshotDataCollectionStrategyVRTE_UT, fillPaddingValue )
{
   std::unique_ptr<dem::SnapshotData> testFreezeFrame_up { std::make_unique<dem::SnapshotData>( 0x1234U ) };

   ASSERT_NE( nullptr, testFreezeFrame_up );

   auto pTestObj { dem::getInstanceOfSnapshotDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );

   ASSERT_EQ( 0U, testFreezeFrame_up->m_Data.size() );
   pTestObj->fillPaddingValue( testFreezeFrame_up );
   ASSERT_EQ( 1U, testFreezeFrame_up->m_Data.size() );

   pTestObj->resetInstance();
}

// ----------------------------------------------------------------------------

///<dt>Description</dt><dd>Test handleQueue functionality.</dd>
///<dt>Expected result</dt><dd>return DIA_E_NOT_AVAILABLE.</dd>
TEST_F( DemSnapshotDataCollectionStrategyVRTE_UT, handleQueue )
{
   auto pTestObj { dem::getInstanceOfSnapshotDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, pTestObj->handleQueue() );

   pTestObj->resetInstance();
}

// ----------------------------------------------------------------------------

///<dt>Description</dt><dd>Test createAndHandleMsgFromDIDs functionality.</dd>
///<dt>Expected result</dt><dd>return DIA_E_INVALID_POINTER.</dd>
TEST_F( DemSnapshotDataCollectionStrategyVRTE_UT, createAndHandleMsgFromDIDs )
{
   std::set<uint16_t> const dataIdentifierSet;

   auto pTestObj { dem::getInstanceOfSnapshotDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );

   EXPECT_EQ( DIA_E_INVALID_POINTER, pTestObj->createAndHandleMsgFromDIDs( dataIdentifierSet ) );

   pTestObj->resetInstance();
}

// ----------------------------------------------------------------------------

///<dt>Description</dt><dd>Call method to satisfy code coverage.</dd>
///<dt>Expected result</dt><dd>No return values.</dd>
TEST_F( DemSnapshotDataCollectionStrategyVRTE_UT, SatisfyCoverageForMethodNotContributingAnyUnitTestValue )
{
   dem::releaseInstanceOfSnapshotDataCollectionStrategyVRTE();
}

// ----------------------------------------------------------------------------

///<dt>Description</dt><dd>Test collectSnapshotData functionality.</dd>
///<dt>Expected result</dt><dd>return DIA_FAILED.</dd>
TEST_F( DemSnapshotDataCollectionStrategyVRTE_UT, collectSnapshotData_Failed_Usecase2 )
{
   const dem::EventRecord eventRecord;
   auto                   spRecord { std::make_shared<dem::SnapshotDataRecord>( 1U ) };

   ASSERT_NE( nullptr, spRecord );

   std::list<std::shared_ptr<dem::SnapshotDataRecord>> listRecords;

   listRecords.push_back( spRecord );
   auto pTestObj { dem::SnapshotDataCollectionStrategyVRTE::getInstance() };

   ASSERT_NE( nullptr, pTestObj );

   uint32_t result { pTestObj->collectSnapshotData( eventRecord, listRecords ) };

   ASSERT_EQ( DIA_FAILED, result );
   pTestObj->resetInstance();
}

// ----------------------------------------------------------------------------

///<dt>Description</dt><dd>Test collectSnapshotData functionality.</dd>
///<dt>Expected result</dt><dd>return DIA_FAILED.</dd>
TEST_F( DemSnapshotDataCollectionStrategyVRTE_UT, collectSnapshotData_Failed_Usecase3 )
{
   const dem::EventRecord                   eventRecord;
   std::shared_ptr<dem::SnapshotDataRecord> spRecord { nullptr };

   ASSERT_EQ( nullptr, spRecord );

   getInstance = false;

   std::list<std::shared_ptr<dem::SnapshotDataRecord>> recordList;

   recordList.push_back( spRecord );

   auto pTestObj { dem::getInstanceOfSnapshotDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );

   uint32_t result { pTestObj->collectSnapshotData( eventRecord, recordList ) };

   ASSERT_EQ( DIA_FAILED, result );

   getInstance = true;
   pTestObj->resetInstance();
}

// ----------------------------------------------------------------------------

///<dt>Description</dt><dd>Test collectSnapshotData functionality.</dd>
///<dt>Expected result</dt><dd>return DIA_FAILED.</dd>
TEST_F( DemSnapshotDataCollectionStrategyVRTE_UT, collectSnapshotData_Failed_Usecase4 )
{
   const dem::EventRecord eventRecord;
   auto                   spRecord { std::make_shared<dem::SnapshotDataRecord>( 1U ) };

   ASSERT_NE( nullptr, spRecord );

   std::unique_ptr<dem::SnapshotData> pTestFreezeFrame1 { nullptr };

   spRecord->m_SnapshotDataRepo.push_back( std::move( pTestFreezeFrame1 ) );

   std::list<std::shared_ptr<dem::SnapshotDataRecord>> recordList;

   recordList.push_back( spRecord );

   auto pTestObj { dem::getInstanceOfSnapshotDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );

   uint32_t result { pTestObj->collectSnapshotData( eventRecord, recordList ) };

   ASSERT_EQ( DIA_FAILED, result );

   pTestObj->resetInstance();
}

// ----------------------------------------------------------------------------

///<dt>Description</dt><dd>Test collectSnapshotData functionality for single DID.</dd>
///<dt>Expected result</dt><dd>return DIA_SUCCESS.</dd>
TEST_F( DemSnapshotDataCollectionStrategyVRTE_UT, collectSnapshotData_Success_SingleDids_Usecase1 )
{
   const dem::EventRecord eventRecord;
   auto                   spRecord { std::make_shared<dem::SnapshotDataRecord>( 1U ) };

   ASSERT_NE( nullptr, spRecord );

   std::unique_ptr<dem::SnapshotData> pTestFreezeFrame1 { std::make_unique<dem::SnapshotData>( 0x1234U ) };

   ASSERT_NE( nullptr, pTestFreezeFrame1 );

   pTestFreezeFrame1->m_Data.push_back( 0x01U );
   pTestFreezeFrame1->m_Data.push_back( 0x02U );

   spRecord->m_SnapshotDataRepo.push_back( std::move( pTestFreezeFrame1 ) );

   std::list<std::shared_ptr<dem::SnapshotDataRecord>> recordList;

   recordList.push_back( spRecord );

   ukernel::Factory* pFactory { new ukernel::Factory() };

   ASSERT_NE( nullptr, pFactory );

   EXPECT_CALL( *m_microCoreMock_p, getFactory() ).Times( 2 ).WillOnce( Return( pFactory ) ).WillOnce( Return( pFactory ) );

   auto pTestObj { dem::getInstanceOfSnapshotDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );

   pTestObj->resetInstance();
   uint32_t result1 { pTestObj->collectSnapshotData( eventRecord, recordList ) };

   // handleQueue failed since no backend
   ASSERT_EQ( DIA_SUCCESS, result1 );
   ASSERT_EQ( DIA_SUCCESS, pTestObj->setup() );

   pTestObj->resetInstance();
   delete pFactory;
   pFactory = nullptr;
}

// ----------------------------------------------------------------------------

///<dt>Description</dt><dd>Test collectSnapshotData functionality for multiple DIDs.</dd>
///<dt>Expected result</dt><dd>return DIA_SUCCESS.</dd>
TEST_F( DemSnapshotDataCollectionStrategyVRTE_UT, collectSnapshotData_Success_MultipleDids_Usecase1 )
{
   const dem::EventRecord eventRecord;
   auto                   spRecord { std::make_shared<dem::SnapshotDataRecord>( 1U ) };

   ASSERT_NE( nullptr, spRecord );

   std::unique_ptr<dem::SnapshotData> pTestFreezeFrame1 { std::make_unique<dem::SnapshotData>( 0x1234U ) };

   ASSERT_NE( nullptr, pTestFreezeFrame1 );

   pTestFreezeFrame1->m_Data.push_back( 0x01U );
   pTestFreezeFrame1->m_Data.push_back( 0x02U );

   std::unique_ptr<dem::SnapshotData> pTestFreezeFrame2 { std::make_unique<dem::SnapshotData>( 0x5678U ) };

   ASSERT_NE( nullptr, pTestFreezeFrame2 );

   pTestFreezeFrame2->m_Data.push_back( 0x03U );
   pTestFreezeFrame2->m_Data.push_back( 0x04U );

   spRecord->m_SnapshotDataRepo.push_back( std::move( pTestFreezeFrame1 ) );
   spRecord->m_SnapshotDataRepo.push_back( std::move( pTestFreezeFrame2 ) );

   std::list<std::shared_ptr<dem::SnapshotDataRecord>> recordList;

   recordList.push_back( spRecord );

   ukernel::Factory* pFactory { new ukernel::Factory() };

   ASSERT_NE( nullptr, pFactory );

   EXPECT_CALL( *m_microCoreMock_p, getFactory() ).Times( 2 ).WillOnce( Return( pFactory ) ).WillOnce( Return( pFactory ) );

   auto pTestObj { dem::getInstanceOfSnapshotDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );

   pTestObj->resetInstance();
   uint32_t result { pTestObj->collectSnapshotData( eventRecord, recordList ) };

   ASSERT_EQ( DIA_SUCCESS, result );

   pTestObj->resetInstance();

   delete pFactory;
   pFactory = nullptr;
}

// ----------------------------------------------------------------------------

///<dt>Description</dt><dd>Test collectSnapshotData functionality in case of message and handlers are nullptr.</dd>
///<dt>Expected result</dt><dd>return DIA_E_NOT_FOUND.</dd>
TEST_F( DemSnapshotDataCollectionStrategyVRTE_UT, onMultipleDidResponseMethod_nullptr )
{
   auto pTestObj { dem::SnapshotDataCollectionStrategyVRTE::getInstance() };

   ASSERT_NE( nullptr, pTestObj );

   std::shared_ptr<ukernel::Message> msgTx { std::make_shared<ukernel::Message>() };

   ASSERT_NE( nullptr, msgTx );

   engine::MultipleReadDataByIDHandler multiHandler;

   uint32_t result { pTestObj->onMultipleDidResponseMethod( multiHandler, msgTx ) };

   ASSERT_EQ( DIA_E_NOT_FOUND, result );
   pTestObj->resetInstance();
}

// ----------------------------------------------------------------------------

///<dt>Description</dt><dd>Test collectSnapshotData functionality for multiple DIDs.</dd>
///<dt>Expected result</dt><dd>return DIA_SUCCESS.</dd>
TEST_F( DemSnapshotDataCollectionStrategyVRTE_UT, collectSnapshotData_Success_MultipleDids_Usecase1_onResponseNoWorkItem )
{
   const dem::EventRecord eventRecord;
   auto                   spRecord { std::make_shared<dem::SnapshotDataRecord>( 1U ) };

   ASSERT_NE( nullptr, spRecord );

   dia::ukernel::ConfigurationManager* pConfigurationManager { dia::ukernel::ConfigurationManager::getInstance() };

   ASSERT_NE( nullptr, pConfigurationManager );

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices                                          diaVrtepluginRbdiagUdsservice;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices*> diaVrtepluginRbdiagUdsservices;
   auto                                                                                        daemonConfigItemMock = std::make_shared<dia::ukernel::ConfigurationItem>();
   auto                                                                                        flatBufferPtr        = std::make_shared<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>();
   ARADIAGDFlatBuffer::SnapshotDataDid                                                         snapshotDataDidObj;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::SnapshotDataDid*>                snapshotDataDids;

   diaVrtepluginRbdiagUdsservices.push_back( &diaVrtepluginRbdiagUdsservice );
   snapshotDataDids.push_back( &snapshotDataDidObj );
   EXPECT_CALL( *pConfigurationManager, queryConfigurationItem( _ ) ).WillOnce( Return( daemonConfigItemMock ) );
   EXPECT_CALL( snapshotDataDidObj, did ).Times( 2 ).WillRepeatedly( Return( 22136 ) );
   EXPECT_CALL( snapshotDataDidObj, length ).Times( 2 ).WillRepeatedly( Return( 15 ) );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, snapshotDataDids ).WillOnce( Return( &snapshotDataDids ) );
   EXPECT_CALL( *flatBufferPtr, dia_vrteplugin_rbdiag_udsservices ).Times( 2 ).WillRepeatedly( Return( &diaVrtepluginRbdiagUdsservices ) );
   EXPECT_CALL( *daemonConfigItemMock, getAttributeByIDDiaDaemonPointer( _, _ ) ).WillOnce( [flatBufferPtr] (auto f_arg0, auto& f_arg1)
      {
         EXPECT_EQ( f_arg0, "FlatBufferPointer" );
         f_arg1 = flatBufferPtr;

         return dia::DIA_SUCCESS;
      } );

   std::unique_ptr<dem::SnapshotData> pTestFreezeFrame1 { std::make_unique<dem::SnapshotData>( 0x1234U ) };

   ASSERT_NE( nullptr, pTestFreezeFrame1 );

   pTestFreezeFrame1->m_Data.push_back( 0x01U );
   pTestFreezeFrame1->m_Data.push_back( 0x02U );

   std::unique_ptr<dem::SnapshotData> pTestFreezeFrame2 { std::make_unique<dem::SnapshotData>( 0x5678U ) };

   ASSERT_NE( nullptr, pTestFreezeFrame2 );

   pTestFreezeFrame2->m_Data.push_back( 0x03U );
   pTestFreezeFrame2->m_Data.push_back( 0x04U );

   spRecord->m_SnapshotDataRepo.push_back( std::move( pTestFreezeFrame1 ) );
   spRecord->m_SnapshotDataRepo.push_back( std::move( pTestFreezeFrame2 ) );

   std::list<std::shared_ptr<dem::SnapshotDataRecord>> recordList;

   recordList.push_back( spRecord );

   ukernel::Factory* pFactory { new ukernel::Factory() };

   ASSERT_NE( nullptr, pFactory );

   EXPECT_CALL( *m_microCoreMock_p, getFactory() ).Times( 2 ).WillRepeatedly( Return( pFactory ) );

   auto pTestObj { dem::getInstanceOfSnapshotDataCollectionStrategyVRTE() };

   ASSERT_NE( nullptr, pTestObj );

   pTestObj->resetInstance();
   uint32_t result { pTestObj->collectSnapshotData( eventRecord, recordList ) };

   ASSERT_EQ( DIA_SUCCESS, result );

   std::shared_ptr<ukernel::Message> msgTx { std::make_shared<ukernel::Message>() };

   ASSERT_NE( nullptr, msgTx );

   engine::MultipleReadDataByIDHandler* multiHandler { new engine::MultipleReadDataByIDHandler() };

   ASSERT_NE( nullptr, multiHandler );

   std::list<engine::MultipleReadDataByIDHandler::DIDWorkItem*> const workItems;

   EXPECT_CALL( *multiHandler, getProcessedWorkItems() ).Times( 1 ).WillOnce( ReturnRef( workItems ) );

   const std::map<UID, dia::engine::Engine*> engines {};

   EXPECT_CALL( *m_mockEngineManager_p, getEngines() ).Times( 2 ).WillRepeatedly( ReturnRef( engines ) );

   uint32_t result2 { pTestObj->onMultipleDidResponseMethod( *multiHandler, msgTx ) };

   ASSERT_EQ( DIA_SUCCESS, result2 );

   pTestObj->resetInstance();

   delete multiHandler;
   multiHandler = nullptr;

   delete pFactory;
   pFactory = nullptr;

   dia::ukernel::ConfigurationManager::deleteInstance();
   pConfigurationManager = nullptr;
}

} // namespace dia
