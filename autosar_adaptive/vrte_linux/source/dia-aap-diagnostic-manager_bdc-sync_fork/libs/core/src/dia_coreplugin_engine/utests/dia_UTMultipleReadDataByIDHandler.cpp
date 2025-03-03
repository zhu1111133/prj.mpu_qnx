/*!
 * \file
 *
 * \brief      Unit test to MultipleReadDataByIDHandler
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 */
#include <iostream>
#include <limits.h>
#include <thread>
#include <chrono>
#include <memory>
#include <vector>
#ifdef NDEBUG
   #undef NDEBUG
   #include <assert.h>   // reinclude the header to update the definition of assert()
   #define NDEBUG
#else
   #include <assert.h>   // reinclude the header to update the definition of assert()
#endif


#include "gtest/gtest.h"

#include <dia_core.h>
#define protected   public
#define private     public
#include <dia_MultipleReadDataByIDHandler.h>
#undef private
#undef protected
#include <dia_EngineUds.h>
#include "dia_EngineManager.h"
#include <dia_MessageBufferUDS.h>
#include <dia_MicroCore.h>
#include <dia_ConfigurationManager.h>
#include <dia_Message.h>
#include <dia_utilities.h>
#include "dia_MockEngineUds.h"
#include "dia_MockMultipleReadFSM.h"
#include <dia_MockFactory.h>
#include "dia_MockCommChannel.h"
#include "dia_MockUddDriverFacade.h"
#include <dia_MockEngineServerConfiguration.h>
#include "dia_MockEngineManager.h"

#include <dia_utilities.h>

using namespace ::testing;
using ::testing::_;
using ::testing::Matcher;
using ::testing::Return;
using ::testing::SaveArg;


namespace dia {

namespace engine {

// ----------------------------------------------------------------------------

/*!
 * \class   tclMultipleReadDataByIDHandler
 *
 * \brief   derived class from MultipleReadDataByIDHandler to make
 *          it possible to call protected member methods for testing.
 *
 * \see     MultipleReadDataByIDHandler
 *
 * \ingroup dia_coreplugin_engine_UT
 *
 */
class tclMultipleReadDataByIDHandlerAdapter
   : public MultipleReadDataByIDHandler
{
public:
   tclMultipleReadDataByIDHandlerAdapter()
   {
   }

   // -------------------------------------------------------------------------

   tclMultipleReadDataByIDHandlerAdapter( std::shared_ptr<MessageHandler> f_NextHandler )
      : MultipleReadDataByIDHandler( f_NextHandler )
   {
   }

   // -------------------------------------------------------------------------

   tDiaResult setup()
   {
      return MultipleReadDataByIDHandler::setup();
   }

   // -------------------------------------------------------------------------

   tDiaResult tearDown()
   {
      return MultipleReadDataByIDHandler::tearDown();
   }

   // -------------------------------------------------------------------------

   void clearWorkItems()
   {
      MultipleReadDataByIDHandler::clearWorkItems();
   }

   // -------------------------------------------------------------------------

   void clearProcessedWorkItems()
   {
      MultipleReadDataByIDHandler::clearProcessedWorkItems();
   }

   // -------------------------------------------------------------------------

   void vFsmCancelProcessing( void* f_pArg ) override
   {
      MultipleReadDataByIDHandler::vFsmCancelProcessing( f_pArg );
   }

   // -------------------------------------------------------------------------

   void vFsmEvaluateResponse( void* f_pArg ) override
   {
      MultipleReadDataByIDHandler::vFsmEvaluateResponse( f_pArg );
   }

   // -------------------------------------------------------------------------

   void vFsmPrepareProcessing( void* f_pArg ) override
   {
      MultipleReadDataByIDHandler::vFsmPrepareProcessing( f_pArg );
   }

   // -------------------------------------------------------------------------

   void vFsmProcessDID( void* f_pArg ) override
   {
      MultipleReadDataByIDHandler::vFsmProcessDID( f_pArg );
   }

   // -------------------------------------------------------------------------

   void vFsmReset( void* f_pArg ) override
   {
      MultipleReadDataByIDHandler::vFsmReset( f_pArg );
   }

   // -------------------------------------------------------------------------

   void vFsmSendResponse( void* f_pArg ) override
   {
      MultipleReadDataByIDHandler::vFsmSendResponse( f_pArg );
   }

   // -------------------------------------------------------------------------

   void vFsmSetErrCode_Timeout( void* f_pArg ) override
   {
      MultipleReadDataByIDHandler::vFsmSetErrCode_Timeout( f_pArg );
   }

   // -------------------------------------------------------------------------

   void vFsmSetNextDID( void* f_pArg ) override
   {
      MultipleReadDataByIDHandler::vFsmSetNextDID( f_pArg );
   }

   // -------------------------------------------------------------------------

   void vFsmStartProcessingTimer( void* f_pArg ) override
   {
      MultipleReadDataByIDHandler::vFsmStartProcessingTimer( f_pArg );
   }

   // -------------------------------------------------------------------------

   void vFsmStopProcessingTimer( void* f_pArg ) override
   {
      MultipleReadDataByIDHandler::vFsmStopProcessingTimer( f_pArg );
   }

   // -------------------------------------------------------------------------

   bool bIsProcessingComplete( void* f_pArg ) override
   {
      return MultipleReadDataByIDHandler::bIsProcessingComplete( f_pArg );
   }

   // -------------------------------------------------------------------------

   // To access private and protected member variables.
   void addWorkItem( uint16_t f_Did )
   {
      m_WorkItems.push_back( new DIDWorkItem( f_Did ) );
   }

   // -------------------------------------------------------------------------

   void addProcessedWorkItem( uint16_t f_Did )
   {
      m_ProcessedWorkItems.push_back( new DIDWorkItem( f_Did ) );
   }

   // -------------------------------------------------------------------------

   void addProcessedWorkItem( uint16_t f_Did, std::vector<uint8_t>& f_rResponse )
   {
      DIDWorkItem* workItem { new DIDWorkItem( f_Did ) };

      std::copy( f_rResponse.begin(), f_rResponse.end(), back_inserter( workItem->m_Response ) );

      m_ProcessedWorkItems.push_back( workItem );
   }

   // -------------------------------------------------------------------------

   void setDIDResponseVec( std::vector<uint8_t>& f_rDidResponseVec )
   {
      std::copy( f_rDidResponseVec.begin(), f_rDidResponseVec.end(), back_inserter( m_DIDResponseVec ) );
   }

   // -------------------------------------------------------------------------

   std::vector<uint8_t> getDIDResponseVec()
   {
      return m_DIDResponseVec;
   }

   // -------------------------------------------------------------------------

   void setActiveWorkItem( DIDWorkItem* const f_pWorkItem )
   {
      m_pActiveWorkItem = f_pWorkItem;
   }

   // -------------------------------------------------------------------------

   DIDWorkItem* getActiveWorkItem()
   {
      return m_pActiveWorkItem;
   }

   // -------------------------------------------------------------------------

   void setActiveMessageBuffer( std::shared_ptr<ukernel::Message> f_spActiveMessageBuffer )
   {
      m_pActiveMessageBuffer = f_spActiveMessageBuffer;
   }

   // -------------------------------------------------------------------------

   std::shared_ptr<ukernel::Message> getActiveMessageBuffer()
   {
      return m_pActiveMessageBuffer;
   }

   // -------------------------------------------------------------------------

   void setNumOfDIDs( uint16_t f_NumOfDIDs )
   {
      m_NumOfDIDs = f_NumOfDIDs;
   }

   // -------------------------------------------------------------------------

   uint16_t getNumOfDIDs()
   {
      return m_NumOfDIDs;
   }

   // -------------------------------------------------------------------------

   void setErrorCode( tDiaResult f_ErrorCode )
   {
      m_ErrorCode = f_ErrorCode;
   }

   // -------------------------------------------------------------------------

   tDiaResult getErrorCode()
   {
      return m_ErrorCode;
   }

   // -------------------------------------------------------------------------

   void setFsm( dia_MultipleReadFSM::Fsm* f_pFsm )
   {
      m_pFSM = f_pFsm;
   }

   // -------------------------------------------------------------------------

   dia_MultipleReadFSM::Fsm* getFsm()
   {
      return m_pFSM;
   }

   // -------------------------------------------------------------------------

   void setIsSetupDone( bool f_isSetupDone )
   {
      m_isSetupDone = f_isSetupDone;
   }

   // -------------------------------------------------------------------------

   uint16_t getMaxDidToRead()
   {
      return m_MaxDidToRead;
   }

   // -------------------------------------------------------------------------

   void setMaxDidToRead( uint16_t f_MaxDidToRead )
   {
      m_MaxDidToRead = f_MaxDidToRead;
   }

   // -------------------------------------------------------------------------

   void setSyncObj( ukernel::Lock* f_pSyncObj )
   {
      m_pSyncObj = f_pSyncObj;
   }

   // -------------------------------------------------------------------------

   ukernel::Lock* getSyncObj()
   {
      return m_pSyncObj;
   }

   // -------------------------------------------------------------------------

   std::string getCustomResponseMethodName()
   {
      return m_CustomResponseMethodName;
   }

   // -------------------------------------------------------------------------

   void setCustomResponseMethodName( std::string f_CustomResponseMethodName )
   {
      m_CustomResponseMethodName = f_CustomResponseMethodName;
   }
};

using CbFuncAck = std::function<tDiaResult ( const std::shared_ptr<ukernel::Message> msgAck, tDiaResult ack, uint16_t testerAddress )>;

class dia_UTMultipleReadDataByIDHandler
   : public ::testing::Test
{
public:
   void setupMicroCore();
   void releaseMicroCore();

public:
   tDiaResult fakeQueryCommChannel( UID /*f_UID*/, udd::CommChannel** f_pChannel )
   {
      DIA_TR_INF( "dia_UTMultipleReadDataByIDHandler::fakeQueryCommChannel" );
      tDiaResult retCode { DIA_FAILED };

      if( nullptr != f_pChannel )
      {
         *f_pChannel = m_pTestChannelObj;
         retCode = DIA_SUCCESS;
      }

      return retCode;
   }

   tDiaResult fakesendAsync( UID /*f_Uid*/, std::shared_ptr<ukernel::Message> f_msgTx, CbFuncAck f_CbFuncTxACK )
   {
      DIA_TR_INF( "dia_UTMultipleReadDataByIDHandler::fakesendAsync" );

      if( f_msgTx && f_msgTx->getData() )
      {
         auto        dataVector = *f_msgTx->getData();
         std::string debugString { ukernel::utils::bin2str( dataVector, ' ', 100 ) };
         DIA_TR_INF( "f_msgTx(%d elements) => HexDump: %s", dataVector.size(), debugString );

         if( ( 3U == dataVector.size() ) && ( 0x7FU == dataVector[0U] ) && ( 0x22U == dataVector[1U] ) )
         {
            m_receivedNRC = dataVector[2U];
         }
         else
         {
            m_receivedNRC = 0x00U;
         }
      }

      // call DiagSessionUds::onDiagnosticResponseACK
      (void) f_CbFuncTxACK( nullptr, DIA_SUCCESS, static_cast<uint16_t>( 0x767U ) );

      return DIA_SUCCESS;
   }

   static tDiaResult onMultipleDidResponseMethod( MultipleReadDataByIDHandler& f_Handler, std::shared_ptr<ukernel::Message>& f_spMsg );
   static tDiaResult onMultipleDidResponseMethodEmpty( MultipleReadDataByIDHandler& f_Handler, std::shared_ptr<ukernel::Message>& f_spMsg );

protected:
   void SetUp() override;
   void TearDown() override;

public:
   static bool m_HasCustomResponseMethodBeenCalled;

protected:
   tclMultipleReadDataByIDHandlerAdapter* m_pTestObj { nullptr };
   ukernel::MicroCore*                    m_pMicroCoreObj { nullptr };
   udd::MockCommChannel*                  m_pTestChannelObj { nullptr };
   engine::MockEngineServerConfiguration  m_mockEngineServerConfiguration;
   MockEngineManager*                     m_mockEngineManager_p { nullptr };
   std::shared_ptr<dia_MockEngineUds>     m_mockEngineUdsServer_sp { nullptr };

   uint16_t m_receivedNRC { 0x00U };
};

bool dia_UTMultipleReadDataByIDHandler::m_HasCustomResponseMethodBeenCalled { false };

// ----------------------------------------------------------------------------

tDiaResult dia_UTMultipleReadDataByIDHandler::onMultipleDidResponseMethodEmpty( MultipleReadDataByIDHandler& /*f_Handler*/, std::shared_ptr<ukernel::Message>& /*f_spMsg*/ )
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

tDiaResult dia_UTMultipleReadDataByIDHandler::onMultipleDidResponseMethod( MultipleReadDataByIDHandler& f_Handler, std::shared_ptr<ukernel::Message>& f_spMsg )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "This is the custom response method." );

   std::shared_ptr<const std::vector<uint8_t>> data { f_spMsg->getData() };

   EXPECT_NE( static_cast<size_t>( 0U ), f_spMsg->size() );
   EXPECT_EQ( static_cast<size_t>( 31U ), data->size() );

   // Get working items
   std::list<MultipleReadDataByIDHandler::DIDWorkItem*> const& workItems { f_Handler.getProcessedWorkItems() };

   // This values are set in the UT -- changes needs to be adjusted here aswell
   EXPECT_EQ( static_cast<size_t>( 3U ), workItems.size() );

   auto it { workItems.begin() };

   // std::vector<uint8_t> response1 { 0x62U, 0x01U, 0x02U, 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h' };
   auto nx { std::next( it, 0 ) };

   assert( ( ( *nx ) != nullptr ) && "nx  should never be nullptr!" );
   EXPECT_EQ( ukernel::utils::U8_2_U16( 0x01U, 0x02U ), ( *nx )->m_DID );
   EXPECT_EQ( static_cast<size_t>( 11U ), ( *nx )->m_Response.size() );
   EXPECT_EQ( 0x62U, ( *nx )->m_Response[0] );
   EXPECT_EQ( 0x01U, ( *nx )->m_Response[1] );
   EXPECT_EQ( 0x02U, ( *nx )->m_Response[2] );
   EXPECT_EQ( 'a', ( *nx )->m_Response[3] );
   EXPECT_EQ( 'b', ( *nx )->m_Response[4] );
   EXPECT_EQ( 'c', ( *nx )->m_Response[5] );
   EXPECT_EQ( 'd', ( *nx )->m_Response[6] );
   EXPECT_EQ( 'e', ( *nx )->m_Response[7] );
   EXPECT_EQ( 'f', ( *nx )->m_Response[8] );
   EXPECT_EQ( 'g', ( *nx )->m_Response[9] );
   EXPECT_EQ( 'h', ( *nx )->m_Response[10] );

   // std::vector<uint8_t> response2 { 0x62U, 0x03U, 0x04U, 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p' };
   nx = std::next( it, 1 );
   assert( ( ( *nx ) != nullptr ) && "nx  should never be nullptr!" );
   EXPECT_EQ( ukernel::utils::U8_2_U16( 0x03U, 0x04U ), ( *nx )->m_DID );
   EXPECT_EQ( static_cast<size_t>( 11U ), ( *nx )->m_Response.size() );
   EXPECT_EQ( 0x62U, ( *nx )->m_Response[0] );
   EXPECT_EQ( 0x03U, ( *nx )->m_Response[1] );
   EXPECT_EQ( 0x04U, ( *nx )->m_Response[2] );
   EXPECT_EQ( 'i', ( *nx )->m_Response[3] );
   EXPECT_EQ( 'j', ( *nx )->m_Response[4] );
   EXPECT_EQ( 'k', ( *nx )->m_Response[5] );
   EXPECT_EQ( 'l', ( *nx )->m_Response[6] );
   EXPECT_EQ( 'm', ( *nx )->m_Response[7] );
   EXPECT_EQ( 'n', ( *nx )->m_Response[8] );
   EXPECT_EQ( 'o', ( *nx )->m_Response[9] );
   EXPECT_EQ( 'p', ( *nx )->m_Response[10] );

   // std::vector<uint8_t> response3 { 0x62U, 0x05U, 0x06U, 'q', 'r', 's', 't', 'u', 'v', 'w', 'x' };
   nx = std::next( it, 2 );
   assert( ( ( *nx ) != nullptr ) && "nx  should never be nullptr!" );
   EXPECT_EQ( ukernel::utils::U8_2_U16( 0x05U, 0x06U ), ( *nx )->m_DID );
   EXPECT_EQ( static_cast<size_t>( 11U ), ( *nx )->m_Response.size() );
   EXPECT_EQ( 0x62U, ( *nx )->m_Response[0] );
   EXPECT_EQ( 0x05U, ( *nx )->m_Response[1] );
   EXPECT_EQ( 0x06U, ( *nx )->m_Response[2] );
   EXPECT_EQ( 'q', ( *nx )->m_Response[3] );
   EXPECT_EQ( 'r', ( *nx )->m_Response[4] );
   EXPECT_EQ( 's', ( *nx )->m_Response[5] );
   EXPECT_EQ( 't', ( *nx )->m_Response[6] );
   EXPECT_EQ( 'u', ( *nx )->m_Response[7] );
   EXPECT_EQ( 'v', ( *nx )->m_Response[8] );
   EXPECT_EQ( 'w', ( *nx )->m_Response[9] );
   EXPECT_EQ( 'x', ( *nx )->m_Response[10] );

   dia_UTMultipleReadDataByIDHandler::m_HasCustomResponseMethodBeenCalled = true;

   // just a test method
   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

void dia_UTMultipleReadDataByIDHandler::SetUp()
{
   DIA_TR_SCOPE();

   m_receivedNRC = 0x7FU;

   dia_UTMultipleReadDataByIDHandler::m_HasCustomResponseMethodBeenCalled = false;

   ukernel::ConfigurationManager* pConfigurationManager { ukernel::getInstanceOfConfigurationManager() };
   auto                           cfgItemDCM { std::make_unique<ukernel::ConfigurationItem>( "DCM" ) };
   auto                           cfgItemServiceTable { std::make_unique<ukernel::ConfigurationItem>( "ServiceTable" ) };
   auto                           cfgItemReadDataByIdentifier { std::make_unique<ukernel::ConfigurationItem>( std::to_string( dia::engine::defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER ) ) };

   cfgItemReadDataByIdentifier->setAttributeByID( "ServiceId", static_cast<uint8_t>( dia::engine::defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER ) );
   cfgItemReadDataByIdentifier->setAttributeByID( "maxDidToRead", static_cast<uint16_t>( 5U ) );
   cfgItemServiceTable->addChild( cfgItemReadDataByIdentifier );
   cfgItemDCM->addChild( cfgItemServiceTable );

   std::unique_ptr<ukernel::Configuration> upCfg { std::make_unique<ukernel::Configuration>( "dia_UTMultipleReadDataByIDHandler_Test" ) };

   upCfg->addConfigItem( cfgItemDCM );
   pConfigurationManager->addConfiguration( "dia_UTMultipleReadDataByIDHandler_Test_Config", std::move( upCfg ) );

   m_pTestObj = new tclMultipleReadDataByIDHandlerAdapter();
   ASSERT_NE( nullptr, m_pTestObj );

   udd::MockDriverFacade::useMockSingleton = true;

   m_pTestChannelObj = new udd::MockCommChannel();
   ASSERT_NE( nullptr, m_pTestChannelObj );

   m_mockEngineUdsServer_sp = std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration );
   ASSERT_NE( nullptr, m_mockEngineUdsServer_sp );
   m_mockEngineManager_p = (MockEngineManager*) getInstanceOfEngineManager();

   ASSERT_NE( nullptr, m_mockEngineManager_p );

   m_mockEngineUdsServer_sp->setCommunicationChannel( m_pTestChannelObj );
}

// ----------------------------------------------------------------------------

void dia_UTMultipleReadDataByIDHandler::TearDown()
{
   DIA_TR_SCOPE();

   // In MultipleReadDataByIDHandler::tearDown(), delete and core dump, so set the dummy value.
   if( nullptr == m_pTestObj->getActiveWorkItem() )
   {
      MultipleReadDataByIDHandler::DIDWorkItem* pWorkItem { new MultipleReadDataByIDHandler::DIDWorkItem( 0 ) };
      m_pTestObj->setActiveWorkItem( pWorkItem );
   }

   delete m_pTestObj;
   m_pTestObj = nullptr;

   delete m_pTestChannelObj;
   m_pTestChannelObj = nullptr;

   testing::Mock::AllowLeak( m_mockEngineManager_p );

   udd::MockDriverFacade::useMockSingleton                                = false;
   dia_UTMultipleReadDataByIDHandler::m_HasCustomResponseMethodBeenCalled = false;
}

// ----------------------------------------------------------------------------

void dia_UTMultipleReadDataByIDHandler::setupMicroCore()
{
   ukernel::MockFactory* factory { static_cast<ukernel::MockFactory*>( ukernel::getInstanceOfFactory() ) };

   ASSERT_NE( nullptr, factory );

   m_pMicroCoreObj = ukernel::createInstanceOfMicroCore( *factory );
   ASSERT_NE( nullptr, m_pMicroCoreObj );

   // uCore needs some time to startup, otherwise a fast shutdown will cause errors
   std::this_thread::sleep_for( std::chrono::milliseconds( 250 ) );
}

// ----------------------------------------------------------------------------

void dia_UTMultipleReadDataByIDHandler::releaseMicroCore()
{
   ukernel::releaseInstanceOfMicroCore();
   ukernel::releaseInstanceOfFactory();

   m_pMicroCoreObj = nullptr;
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, setup_without_ServiceTable )
{
   ukernel::releaseInstanceOfConfigurationManager();

   tclMultipleReadDataByIDHandlerAdapter* testObj { new tclMultipleReadDataByIDHandlerAdapter() };

   EXPECT_EQ( DIA_C_U16_MAX_DID_TO_READ_DEFAULT, testObj->getMaxDidToRead() );

   delete testObj;
   testObj = nullptr;
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, handleSingleDIDMessage_nullptr )
{
   std::shared_ptr<ukernel::Message> msg { nullptr };

   EXPECT_EQ( DIA_E_INVALID_POINTER, m_pTestObj->handleSingleDIDMessage( msg ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleSingleDIDMessage on this Plugin.
///
/// Expected result:
///    Test functions return DIA_E_NOT_AVAILABLE.
TEST_F( dia_UTMultipleReadDataByIDHandler, handleSingleDIDMessage_SingleDID_without_ProtocolUID )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_pTestObj->handleSingleDIDMessage( msg ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleSingleDIDMessage on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( dia_UTMultipleReadDataByIDHandler, handleSingleDIDMessage_SingleDID_SID_0x22 )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg->setProtocol( "UDS" );

   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->handleSingleDIDMessage( msg ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleSingleDIDMessage on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( dia_UTMultipleReadDataByIDHandler, handleSingleDIDMessage_SingleDID_SID_0x22_with_FSM_is_nullptr )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg->setProtocol( "UDS" );

   dia_MultipleReadFSM::Fsm* currentFsm { m_pTestObj->getFsm() };

   m_pTestObj->setFsm( nullptr );

   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->handleSingleDIDMessage( msg ) );

   m_pTestObj->setFsm( currentFsm );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleSingleDIDMessage on this Plugin.
///
/// Expected result:
///    Test functions return DIA_E_NOT_AVAILABLE.
TEST_F( dia_UTMultipleReadDataByIDHandler, handleSingleDIDMessage_SingleDID_SID_not_0x22 )
{
   std::vector<uint8_t> buffer { 0x10U, 0x01U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg->setProtocol( "UDS" );

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_pTestObj->handleSingleDIDMessage( msg ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleSingleDIDMessage on this Plugin.
///
/// Expected result:
///    Test functions return DIA_E_NOT_AVAILABLE.
TEST_F( dia_UTMultipleReadDataByIDHandler, handleSingleDIDMessage_MultipleDID )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x22, 0x01U, 0x02U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg->setProtocol( "UDS" );

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_pTestObj->handleSingleDIDMessage( msg ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleSingleDIDMessage on this Plugin.
///
/// Expected result:
///    Test functions return DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT.
TEST_F( dia_UTMultipleReadDataByIDHandler, handleSingleDIDMessage_SingleDID_SID_0x22_extract_DID_Failed )
{
   udd::MockCommChannel* pTestChannelObj { nullptr };

   pTestChannelObj = new udd::MockCommChannel();
   ASSERT_NE( nullptr, pTestChannelObj );

   engine::dia_MockEngineUds* mockEngineUds_p { new dia_MockEngineUds( "UT", m_mockEngineServerConfiguration ) };

   mockEngineUds_p->setCommunicationChannel( pTestChannelObj );

   // check callback forwarded to sendAsync() at fakesendAsync()
   EXPECT_CALL( *pTestChannelObj, sendAsync( _, An<std::shared_ptr<ukernel::Message>>(), An<CbFuncAck>() ) ).WillRepeatedly( Invoke( this, &dia_UTMultipleReadDataByIDHandler::fakesendAsync ) );

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg->setProtocol( "UDS" );

   uint16_t maxDidToRead { m_pTestObj->getMaxDidToRead() };

   // for coverage
   m_pTestObj->setMaxDidToRead( 0 );

   EXPECT_EQ( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT, m_pTestObj->handleSingleDIDMessage( msg ) );

   m_pTestObj->setMaxDidToRead( maxDidToRead );

   delete pTestChannelObj;
   pTestChannelObj = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleSingleDIDMessage on this Plugin.
///
/// Expected result:
///    Test functions return DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT.
TEST_F( dia_UTMultipleReadDataByIDHandler, handleSingleDIDMessage_SingleDID_SID_0x22_extract_DID_Failed_with_DiagSessionUds_is_nullptr )
{
   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = true;

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg->setProtocol( "UDS" );

   uint16_t maxDidToRead { m_pTestObj->getMaxDidToRead() };

   //for coverage
   m_pTestObj->setMaxDidToRead( 0 );

   EXPECT_EQ( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT, m_pTestObj->handleSingleDIDMessage( msg ) );

   m_pTestObj->setMaxDidToRead( maxDidToRead );

   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleSingleDIDMessage on this Plugin.
///
/// Expected result:
///    Test functions return DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT.
TEST_F( dia_UTMultipleReadDataByIDHandler, handleSingleDIDMessage_SingleDID_SID_0x22_extract_DID_Failed_with_CommChannel_is_nullptr )
{
   engine::dia_MockEngineUds* mockEngineUds_p { new dia_MockEngineUds( "UT", m_mockEngineServerConfiguration ) };

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg->setProtocol( "UDS" );

   uint16_t maxDidToRead { m_pTestObj->getMaxDidToRead() };

   //for coverage
   m_pTestObj->setMaxDidToRead( 0 );
   mockEngineUds_p->setCommunicationChannel( nullptr );

   EXPECT_EQ( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT, m_pTestObj->handleSingleDIDMessage( msg ) );

   m_pTestObj->setMaxDidToRead( maxDidToRead );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleMessage on this Plugin.
///
/// Expected result:
///    Test functions return DIA_E_INVALID_POINTER.
TEST_F( dia_UTMultipleReadDataByIDHandler, handleMessage_nullptr )
{
   std::shared_ptr<ukernel::Message> msg { nullptr };

   EXPECT_EQ( DIA_E_INVALID_POINTER, m_pTestObj->handleMessage( msg ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleMessage on this Plugin.
///
/// Expected result:
///    Test functions return DIA_E_NOT_AVAILABLE.
TEST_F( dia_UTMultipleReadDataByIDHandler, handleMessage_SingleDID_without_ProtocolUID )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_pTestObj->handleMessage( msg ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleMessage on this Plugin.
///
/// Expected result:
///    Test functions return DIA_E_NOT_AVAILABLE.
TEST_F( dia_UTMultipleReadDataByIDHandler, handleMessage_SingleDID_SID_0x22 )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg->setProtocol( "UDS" );

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_pTestObj->handleMessage( msg ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleMessage on this Plugin.
///
/// Expected result:
///    Test functions return DIA_E_NOT_AVAILABLE.
TEST_F( dia_UTMultipleReadDataByIDHandler, handleMessage_SingleDID_SID_not_0x22 )
{
   std::vector<uint8_t> buffer { 0x10U, 0x01U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg->setProtocol( "UDS" );

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_pTestObj->handleMessage( msg ) );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, handleMessage_MultipleDIDs_InvalidLength )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0xffU };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_pTestObj->handleMessage( msg ) );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, handleMessage_MultipleDIDs_WrongSID )
{
   std::vector<uint8_t> buffer { 0x2EU, 0x01U, 0x02U, 0x03U, 0x04U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_pTestObj->handleMessage( msg ) );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, handleMessage_MultipleDIDs_3DID )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg->setProtocol( "UDS" );

   dia_MultipleReadFSM::dia_MockFsm* pMockFsm { new dia_MultipleReadFSM::dia_MockFsm() };
   dia_MultipleReadFSM::Fsm*         currentFsm { m_pTestObj->getFsm() };

   m_pTestObj->setFsm( pMockFsm );
   EXPECT_CALL( *pMockFsm, acceptEvent( Matcher<dia_MultipleReadFSM::FsmEvent>( dia_MultipleReadFSM::evStartProcessing ), _ ) ).Times( 1 );

   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->handleMessage( msg ) );

   m_pTestObj->setFsm( currentFsm );
   delete pMockFsm;
   pMockFsm = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleMessage on this Plugin.
///
/// Expected result:
///    Test functions return DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT.
TEST_F( dia_UTMultipleReadDataByIDHandler, handleMessage_MultipleDIDs_3DID_CustomResponseMethodName_is_empty )
{
   udd::MockCommChannel* pTestChannelObj { nullptr };

   pTestChannelObj = new udd::MockCommChannel();
   ASSERT_NE( nullptr, pTestChannelObj );

   engine::dia_MockEngineUds* mockEngineUds_p { new dia_MockEngineUds( "UT", m_mockEngineServerConfiguration ) };

   mockEngineUds_p->setCommunicationChannel( pTestChannelObj );

   // check callback forwarded to sendAsync() at fakesendAsync()
   EXPECT_CALL( *pTestChannelObj, sendAsync( _, An<std::shared_ptr<ukernel::Message>>(), An<CbFuncAck>() ) ).WillRepeatedly( Invoke( this, &dia_UTMultipleReadDataByIDHandler::fakesendAsync ) );

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg->setProtocol( "UDS" );

   uint16_t    maxDidToRead { m_pTestObj->getMaxDidToRead() };
   std::string CustomResponseMethodName { m_pTestObj->getCustomResponseMethodName() };

   //for coverage
   m_pTestObj->setMaxDidToRead( 0 );
   m_pTestObj->setCustomResponseMethodName( "" );

   EXPECT_EQ( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT, m_pTestObj->handleMessage( msg ) );

   m_pTestObj->setMaxDidToRead( maxDidToRead );
   m_pTestObj->setCustomResponseMethodName( CustomResponseMethodName );

   delete pTestChannelObj;
   pTestChannelObj = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleMessage on this Plugin.
///
/// Expected result:
///    Test functions return DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT.
TEST_F( dia_UTMultipleReadDataByIDHandler, handleMessage_MultipleDIDs_3DID_CustomResponseMethodName_is_empty_and_pCommChannel_is_nullptr )
{
   engine::dia_MockEngineUds* mockEngineUds_p { new dia_MockEngineUds( "UT", m_mockEngineServerConfiguration ) };

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg->setProtocol( "UDS" );

   uint16_t    maxDidToRead { m_pTestObj->getMaxDidToRead() };
   std::string CustomResponseMethodName { m_pTestObj->getCustomResponseMethodName() };

   //for coverage
   m_pTestObj->setMaxDidToRead( 0 );
   m_pTestObj->setCustomResponseMethodName( "" );
   mockEngineUds_p->setCommunicationChannel( nullptr );

   EXPECT_EQ( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT, m_pTestObj->handleMessage( msg ) );

   m_pTestObj->setMaxDidToRead( maxDidToRead );
   m_pTestObj->setCustomResponseMethodName( CustomResponseMethodName );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleMessage on this Plugin.
///
/// Expected result:
///    Test functions return DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT.
TEST_F( dia_UTMultipleReadDataByIDHandler, handleMessage_MultipleDIDs_3DID_CustomResponseMethodName_is_empty_and_DiagSessionUds_is_nullptr )
{
   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = true;

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg->setProtocol( "UDS" );

   uint16_t    maxDidToRead { m_pTestObj->getMaxDidToRead() };
   std::string CustomResponseMethodName { m_pTestObj->getCustomResponseMethodName() };

   //for coverage
   m_pTestObj->setMaxDidToRead( 0 );
   m_pTestObj->setCustomResponseMethodName( "" );

   EXPECT_EQ( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT, m_pTestObj->handleMessage( msg ) );

   m_pTestObj->setMaxDidToRead( maxDidToRead );
   m_pTestObj->setCustomResponseMethodName( CustomResponseMethodName );

   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = false;
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, MultipleReadDataByIDHandler_constructor_success )
{
   // The success case of the constructor is executed in SetUp().
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, MultipleReadDataByIDHandler_constructor_with_argument_success )
{
   std::shared_ptr<ukernel::MessageHandler> messageHandler( nullptr );
   tclMultipleReadDataByIDHandlerAdapter*   multiDidHandler { new tclMultipleReadDataByIDHandlerAdapter( messageHandler ) };

   if( nullptr != multiDidHandler )
   {
      delete multiDidHandler;
      multiDidHandler = nullptr;
   }
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, MultipleReadDataByIDHandler_deconstructor_success )
{
   // The success case of the deconstructor is executed in TearDown().
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, getWorkItems_success )
{
   m_pTestObj->addWorkItem( 1U );
   m_pTestObj->addWorkItem( 2U );
   m_pTestObj->addWorkItem( 3U );

   const std::list<MultipleReadDataByIDHandler::DIDWorkItem*>& workItems { m_pTestObj->getWorkItems() };

   EXPECT_EQ( 3, workItems.size() );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, getProcessedWorkItems_success )
{
   m_pTestObj->addProcessedWorkItem( 1U );
   m_pTestObj->addProcessedWorkItem( 2U );
   m_pTestObj->addProcessedWorkItem( 3U );
   m_pTestObj->addProcessedWorkItem( 4U );

   const std::list<MultipleReadDataByIDHandler::DIDWorkItem*>& processedWorkItems { m_pTestObj->getProcessedWorkItems() };

   EXPECT_EQ( 4, processedWorkItems.size() );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, handleMessage_success )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg->setProtocol( "UDS" );

   dia_MultipleReadFSM::dia_MockFsm* pMockFsm { new dia_MultipleReadFSM::dia_MockFsm() };
   dia_MultipleReadFSM::Fsm*         currentFsm { m_pTestObj->getFsm() };

   m_pTestObj->setFsm( pMockFsm );
   EXPECT_CALL( *pMockFsm, acceptEvent( Matcher<dia_MultipleReadFSM::FsmEvent>( dia_MultipleReadFSM::evStartProcessing ), _ ) ).Times( 1 );

   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->handleMessage( msg ) );

   m_pTestObj->setFsm( currentFsm );
   delete pMockFsm;
   pMockFsm = nullptr;
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, handleMessage_not_uds_protocol )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg->setProtocol( "UNKNOWN" );

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_pTestObj->handleMessage( msg ) );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, handleMessage_not_ReadDataByIdentifier )
{
   std::vector<uint8_t> buffer { 0x27U, 0x01U, 0x02U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_pTestObj->handleMessage( msg ) );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, handleMessage_message_length_less_than_3 )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg->setProtocol( "UDS" );

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_pTestObj->handleMessage( msg ) );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, handleMessage_did_greater_than_maxDidToRead )
{
   uint16_t             maxDidToRead { m_pTestObj->getMaxDidToRead() };
   std::vector<uint8_t> buffer { 0x22U };

   for( uint16_t n { 0U }; n < maxDidToRead; ++n )
   {
      buffer.push_back( static_cast<uint8_t>( 2U * n ) );
      buffer.push_back( static_cast<uint8_t>( 2U * n + 1 ) );
   }
   auto msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   msg->setProtocol( "UDS" );

   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->handleMessage( msg ) );

   buffer.push_back( static_cast<uint8_t>( 2U * maxDidToRead ) );
   buffer.push_back( static_cast<uint8_t>( 2U * maxDidToRead + 1 ) );

   auto msg2 = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   msg2->setProtocol( "UDS" );

   EXPECT_EQ( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT, m_pTestObj->handleMessage( msg2 ) );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, handleMessage_did_equal_to_maxDidToRead_emptyResponse )
{
   setupMicroCore();

   ////////////////////////////////////////////////////////////////////////////
   // set custom response method
   std::string const methodName { "MyResponseMethodEmpty" };

   // uCore
   ukernel::MicroCore* const pMicroCore { ukernel::getInstanceOfMicroCore() };

   ASSERT_NE( nullptr, pMicroCore );

   // Get reference to Factory
   ukernel::Factory* pFactory { pMicroCore->getFactory() };

   ASSERT_NE( nullptr, pFactory );

   tDiaResult const retCodeCallCustom { pFactory->addFactoryMethodGeneric( methodName, dia_UTMultipleReadDataByIDHandler::onMultipleDidResponseMethodEmpty ) };

   EXPECT_EQ( DIA_SUCCESS, retCodeCallCustom );

   auto customMethod { pFactory->hasFactoryMethodGeneric( methodName ) };

   EXPECT_TRUE( customMethod );
   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->setCustomResponseMethod( methodName ) );
   ////////////////////////////////////////////////////////////////////////////

   uint16_t             maxDidToRead { m_pTestObj->getMaxDidToRead() };
   std::vector<uint8_t> buffer { 0x22U };

   buffer.reserve( maxDidToRead + 2U );

   for( uint16_t n { 0U }; n <= maxDidToRead; ++n )
   {
      buffer.push_back( static_cast<uint8_t>( 2U * n ) );
      buffer.push_back( static_cast<uint8_t>( 2U * n + 1 ) );
   }
   auto msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   msg->setProtocol( "UDS" );

   EXPECT_EQ( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT, m_pTestObj->handleMessage( msg ) );

   releaseMicroCore();
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, handleMessage_did_greater_than_maxDidToRead_emptyResponse )
{
   setupMicroCore();

   ////////////////////////////////////////////////////////////////////////////
   // set custom response method
   std::string const methodName { "MyResponseMethodEmpty" };

   // uCore
   ukernel::MicroCore* const pMicroCore { ukernel::getInstanceOfMicroCore() };

   ASSERT_NE( nullptr, pMicroCore );

   // Get reference to Factory
   ukernel::Factory* pFactory { pMicroCore->getFactory() };

   ASSERT_NE( nullptr, pFactory );

   tDiaResult const retCodeCallCustom { pFactory->addFactoryMethodGeneric( methodName, dia_UTMultipleReadDataByIDHandler::onMultipleDidResponseMethodEmpty ) };

   EXPECT_EQ( DIA_SUCCESS, retCodeCallCustom );

   auto customMethod { pFactory->hasFactoryMethodGeneric( methodName ) };

   EXPECT_TRUE( customMethod );
   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->setCustomResponseMethod( methodName ) );
   ////////////////////////////////////////////////////////////////////////////

   uint16_t             maxDidToRead { m_pTestObj->getMaxDidToRead() };
   std::vector<uint8_t> buffer { 0x22U };

   for( uint16_t n { 0U }; n <= maxDidToRead; ++n )
   {
      buffer.push_back( static_cast<uint8_t>( 2U * n ) );
      buffer.push_back( static_cast<uint8_t>( 2U * n + 1 ) );
   }
   auto msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   msg->setProtocol( "UDS" );

   EXPECT_EQ( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT, m_pTestObj->handleMessage( msg ) );

   releaseMicroCore();
}

// ----------------------------------------------------------------------------

// TODO: MicroCore needs to be nullptr.
// TEST_F(dia_UTMultipleReadDataByIDHandler, handleMessage_MicroCore_is_null)
// {
//    std::vector<uint8_t> buffer{ 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U };
//    auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );
//    msg->setProtocol( "UDS" );

//    EXPECT_EQ(DIA_FAILED, m_pTestObj->handleMessage(msg));
// }

// TODO: Factory needs to be nullptr.
// TEST_F(dia_UTMultipleReadDataByIDHandler, handleMessage_Factory_is_null)
// {
// }

TEST_F( dia_UTMultipleReadDataByIDHandler, handleMessage_FSM_is_null )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg->setProtocol( "UDS" );

   dia_MultipleReadFSM::Fsm* currentFsm { m_pTestObj->getFsm() };

   m_pTestObj->setFsm( nullptr );

   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->handleMessage( msg ) );

   m_pTestObj->setFsm( currentFsm );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, vOnTimerElapsed_success )
{
   dia_MultipleReadFSM::dia_MockFsm* pMockFsm { new dia_MultipleReadFSM::dia_MockFsm() };
   dia_MultipleReadFSM::Fsm*         currentFsm { m_pTestObj->getFsm() };

   m_pTestObj->setFsm( pMockFsm );
   EXPECT_CALL( *pMockFsm, acceptEvent( Matcher<dia_MultipleReadFSM::FsmEvent>( dia_MultipleReadFSM::evTimeout ), _ ) ).Times( 1 );

   m_pTestObj->vOnTimerElapsed( 0U );

   m_pTestObj->setFsm( currentFsm );
   delete pMockFsm;
   pMockFsm = nullptr;
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, vOnTimerElapsed_FSM_is_null )
{
   dia_MultipleReadFSM::Fsm* currentFsm { m_pTestObj->getFsm() };

   m_pTestObj->setFsm( nullptr );

   m_pTestObj->vOnTimerElapsed( 0U );

   m_pTestObj->setFsm( currentFsm );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, onDIDResponse_success )
{
   static uint8_t    buffer[7] = { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   MessageBufferUDS* pMsg { new MessageBufferUDS( &buffer[0], uint16_t( sizeof buffer ), 0, engine::MessageBuffer::holds_request, tCookieType( m_pTestObj ) ) };

   dia_MultipleReadFSM::dia_MockFsm* pMockFsm { new dia_MultipleReadFSM::dia_MockFsm() };
   dia_MultipleReadFSM::Fsm*         currentFsm { m_pTestObj->getFsm() };

   m_pTestObj->setFsm( pMockFsm );
   EXPECT_CALL( *pMockFsm, acceptEvent( Matcher<dia_MultipleReadFSM::FsmEvent>( dia_MultipleReadFSM::evResponseReceived ), _ ) ).Times( 1 );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = m_mockEngineUdsServer_sp.get();

            return DIA_SUCCESS;
         } );
   ukernel::Event* pEvent { nullptr };

   EXPECT_CALL( *m_mockEngineUdsServer_sp, vEmit( _ ) ).Times( 1 ).WillOnce( testing::SaveArg<0>( &pEvent ) );

   m_pTestObj->onDIDResponse( pMsg );

   delete pEvent;
   pEvent = nullptr;
   m_pTestObj->setFsm( currentFsm );
   delete pMockFsm;
   pMockFsm = nullptr;
   delete pMsg;
   pMsg = nullptr;
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, onDIDResponse_args_message_buffer_is_null )
{
   m_pTestObj->onDIDResponse( nullptr );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, onDIDResponse_instanse_is_null )
{
   static uint8_t    buffer[7] = { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   MessageBufferUDS* pMsg { new MessageBufferUDS( &buffer[0], uint16_t( sizeof buffer ), 0 ) };

   m_pTestObj->onDIDResponse( pMsg );

   delete pMsg;
   pMsg = nullptr;
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, onDIDResponse_syncobj_is_null )
{
   static uint8_t    buffer[7] = { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   MessageBufferUDS* pMsg { new MessageBufferUDS( &buffer[0], uint16_t( sizeof buffer ), 0, engine::MessageBuffer::holds_request, tCookieType( m_pTestObj ) ) };

   ukernel::Lock* pSyncObj = m_pTestObj->getSyncObj();

   m_pTestObj->setSyncObj( nullptr );

   m_pTestObj->onDIDResponse( pMsg );

   m_pTestObj->setSyncObj( pSyncObj );
   delete pMsg;
   pMsg = nullptr;
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, onDIDResponse_FSM_is_null )
{
   static uint8_t    buffer[7] = { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   MessageBufferUDS* pMsg { new MessageBufferUDS( &buffer[0], uint16_t( sizeof buffer ), 0, engine::MessageBuffer::holds_request, tCookieType( m_pTestObj ) ) };

   dia_MultipleReadFSM::Fsm* currentFsm { m_pTestObj->getFsm() };

   m_pTestObj->setFsm( nullptr );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = m_mockEngineUdsServer_sp.get();

            return DIA_SUCCESS;
         } );
   ukernel::Event* pEvent;

   EXPECT_CALL( *m_mockEngineUdsServer_sp, vEmit( _ ) ).Times( 1 ).WillOnce( testing::SaveArg<0>( &pEvent ) );

   m_pTestObj->onDIDResponse( pMsg );

   delete pEvent;
   pEvent = nullptr;
   m_pTestObj->setFsm( currentFsm );
   delete pMsg;
   pMsg = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call onDIDResponse on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( dia_UTMultipleReadDataByIDHandler, onDIDResponse_DiagSessionUDS_is_null )
{
   static uint8_t    buffer[7] = { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   MessageBufferUDS* pMsg { new MessageBufferUDS( &buffer[0], uint16_t( sizeof buffer ), 0, engine::MessageBuffer::holds_request, tCookieType( m_pTestObj ) ) };

   dia_MultipleReadFSM::dia_MockFsm* pMockFsm { new dia_MultipleReadFSM::dia_MockFsm() };
   dia_MultipleReadFSM::Fsm*         currentFsm { m_pTestObj->getFsm() };

   m_pTestObj->setFsm( pMockFsm );
   EXPECT_CALL( *pMockFsm, acceptEvent( Matcher<dia_MultipleReadFSM::FsmEvent>( dia_MultipleReadFSM::evResponseReceived ), _ ) ).Times( 1 );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = nullptr;

            return DIA_SUCCESS;
         } );
   ukernel::Event* pEvent { nullptr };

   EXPECT_CALL( *m_mockEngineUdsServer_sp, vEmit( _ ) ).Times( 0 ).WillOnce( testing::SaveArg<0>( &pEvent ) );

   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = true;

   m_pTestObj->onDIDResponse( pMsg );

   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = false;

   delete pEvent;
   pEvent = nullptr;
   m_pTestObj->setFsm( currentFsm );
   delete pMockFsm;
   pMockFsm = nullptr;
   delete pMsg;
   pMsg = nullptr;
}

TEST_F( dia_UTMultipleReadDataByIDHandler, setup_success )
{
   // Teardown the setuped item in the constructor.
   m_pTestObj->tearDown();

   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->setup() );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, setup_setup_is_not_done )
{
   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->setup() );
}

// Skip: The return value of createFSM() cannot be set to DIA_FAILE.
// TEST_F(dia_UTMultipleReadDataByIDHandler, setup_FSM_is_not_create)
// {
// }

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, tearDown_success )
{
   // Skipping because it is executed by TearDown() of gtest.
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, clearWorkItems_success )
{
   m_pTestObj->addWorkItem( 1U );
   m_pTestObj->addWorkItem( 2U );
   m_pTestObj->addWorkItem( 3U );

   const std::list<MultipleReadDataByIDHandler::DIDWorkItem*>& workItems { m_pTestObj->getWorkItems() };

   EXPECT_EQ( 3, workItems.size() );

   m_pTestObj->clearWorkItems();
   EXPECT_EQ( 0, workItems.size() );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, clearProcessedWorkItems_success )
{
   m_pTestObj->addProcessedWorkItem( 1U );
   m_pTestObj->addProcessedWorkItem( 2U );
   m_pTestObj->addProcessedWorkItem( 3U );
   m_pTestObj->addProcessedWorkItem( 4U );

   const std::list<MultipleReadDataByIDHandler::DIDWorkItem*>& processedWorkItems { m_pTestObj->getProcessedWorkItems() };

   EXPECT_EQ( 4, processedWorkItems.size() );

   m_pTestObj->clearProcessedWorkItems();
   EXPECT_EQ( 0, processedWorkItems.size() );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmCancelProcessing_success )
{
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = m_mockEngineUdsServer_sp.get();

            return DIA_SUCCESS;
         } );
   ukernel::Event* pEvent { nullptr };

   EXPECT_CALL( *m_mockEngineUdsServer_sp, vEmit( _ ) ).Times( 1 ).WillOnce( testing::SaveArg<0>( &pEvent ) );

   m_pTestObj->vFsmCancelProcessing( nullptr );

   delete pEvent;
   pEvent = nullptr;
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmCancelProcessing_DiagSessionUds_is_nullptr )
{
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = nullptr;

            return DIA_SUCCESS;
         } );

   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = true;

   EXPECT_CALL( *m_mockEngineUdsServer_sp, vEmit( _ ) ).Times( 0 );

   m_pTestObj->vFsmCancelProcessing( nullptr );

   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = false;
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmEvaluateResponse_success )
{
   std::vector<uint8_t> DIDResponseVec { 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };

   m_pTestObj->setDIDResponseVec( DIDResponseVec );

   m_pTestObj->addWorkItem( 1U );
   m_pTestObj->addWorkItem( 2U );
   m_pTestObj->addWorkItem( 3U );
   m_pTestObj->vFsmPrepareProcessing( nullptr ); // set to m_pActiveWorkItem

   const std::list<MultipleReadDataByIDHandler::DIDWorkItem*>& processedWorkItems { m_pTestObj->getProcessedWorkItems() };
   uint16_t                                                    processedWorkItemsSize { static_cast<uint16_t>( processedWorkItems.size() ) };

   m_pTestObj->vFsmEvaluateResponse( nullptr );
   EXPECT_EQ( processedWorkItemsSize + 1, processedWorkItems.size() );
   EXPECT_EQ( nullptr, m_pTestObj->getActiveWorkItem() );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmEvaluateResponse_response_less_than_1 )
{
   std::vector<uint8_t> DIDResponseVec { 0x01U };

   m_pTestObj->setDIDResponseVec( DIDResponseVec );

   const std::list<MultipleReadDataByIDHandler::DIDWorkItem*>& processedWorkItems { m_pTestObj->getProcessedWorkItems() };
   uint16_t                                                    processedWorkItemsSize { static_cast<uint16_t>( processedWorkItems.size() ) };

   m_pTestObj->vFsmEvaluateResponse( nullptr );
   EXPECT_EQ( processedWorkItemsSize, processedWorkItems.size() );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmEvaluateResponse_ActiveWorkItem_is_null )
{
   std::vector<uint8_t> DIDResponseVec { 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };

   m_pTestObj->setDIDResponseVec( DIDResponseVec );

   const std::list<MultipleReadDataByIDHandler::DIDWorkItem*>& processedWorkItems { m_pTestObj->getProcessedWorkItems() };
   uint16_t                                                    processedWorkItemsSize { static_cast<uint16_t>( processedWorkItems.size() ) };

   m_pTestObj->vFsmEvaluateResponse( nullptr );
   EXPECT_EQ( processedWorkItemsSize, processedWorkItems.size() );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmPrepareProcessing_success )
{
   m_pTestObj->addWorkItem( 1U );
   m_pTestObj->addWorkItem( 2U );
   m_pTestObj->addWorkItem( 3U );

   const std::list<MultipleReadDataByIDHandler::DIDWorkItem*>& workItems { m_pTestObj->getWorkItems() };
   uint16_t                                                    workItemsSize { static_cast<uint16_t>( workItems.size() ) };

   m_pTestObj->vFsmPrepareProcessing( nullptr );
   EXPECT_EQ( workItemsSize - 1, workItems.size() );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmPrepareProcessing_workitems_is_empty )
{
   MultipleReadDataByIDHandler::DIDWorkItem* pWorkItem { new MultipleReadDataByIDHandler::DIDWorkItem( 0 ) };

   m_pTestObj->setActiveWorkItem( pWorkItem );
   EXPECT_EQ( pWorkItem, m_pTestObj->getActiveWorkItem() );

   m_pTestObj->vFsmPrepareProcessing( nullptr );
   EXPECT_EQ( nullptr, m_pTestObj->getActiveWorkItem() );

   delete pWorkItem;
   pWorkItem = nullptr;
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmProcessDID_success )
{
   m_pTestObj->addWorkItem( 1U );
   m_pTestObj->addWorkItem( 2U );
   m_pTestObj->addWorkItem( 3U );
   m_pTestObj->vFsmPrepareProcessing( nullptr ); // set to m_pActiveWorkItem

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = m_mockEngineUdsServer_sp.get();

            return DIA_SUCCESS;
         } );
   ukernel::Event* pEvent { nullptr };

   EXPECT_CALL( *m_mockEngineUdsServer_sp, vEmit( _ ) ).Times( 1 ).WillOnce( testing::SaveArg<0>( &pEvent ) );

   m_pTestObj->vFsmProcessDID( nullptr );

   delete pEvent;
   pEvent = nullptr;
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmProcessDID_ActiveWorkItem_is_null )
{
   // m_pActiveWorkItem is null
   m_pTestObj->vFsmProcessDID( nullptr );
   EXPECT_EQ( nullptr, m_pTestObj->getActiveWorkItem() );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmReset_success )
{
   m_pTestObj->setNumOfDIDs( 3U );
   m_pTestObj->setErrorCode( DIA_FAILED );

   m_pTestObj->addWorkItem( 1U );
   m_pTestObj->addWorkItem( 2U );
   m_pTestObj->addWorkItem( 3U );
   const std::list<MultipleReadDataByIDHandler::DIDWorkItem*>& workItems { m_pTestObj->getProcessedWorkItems() };

   m_pTestObj->addProcessedWorkItem( 1U );
   m_pTestObj->addProcessedWorkItem( 2U );
   m_pTestObj->addProcessedWorkItem( 3U );
   m_pTestObj->addProcessedWorkItem( 4U );
   const std::list<MultipleReadDataByIDHandler::DIDWorkItem*>& processedWorkItems { m_pTestObj->getProcessedWorkItems() };

   m_pTestObj->vFsmReset( nullptr );
   EXPECT_EQ( nullptr, m_pTestObj->getActiveWorkItem() );
   EXPECT_EQ( 0, m_pTestObj->getNumOfDIDs() );
   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->getErrorCode() );
   EXPECT_EQ( 0, workItems.size() );
   EXPECT_EQ( 0, processedWorkItems.size() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmSendResponse on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmSendResponse_success )
{
   udd::MockCommChannel* pTestChannelObj { nullptr };

   pTestChannelObj = new udd::MockCommChannel();
   ASSERT_NE( nullptr, pTestChannelObj );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = m_mockEngineUdsServer_sp.get();

            return DIA_SUCCESS;
         } );

   m_mockEngineUdsServer_sp->setCommunicationChannel( pTestChannelObj );

   // check callback forwarded to sendAsync() at fakesendAsync()
   EXPECT_CALL( *pTestChannelObj, sendAsync( _, An<std::shared_ptr<ukernel::Message>>(), An<CbFuncAck>() ) ).WillRepeatedly( Invoke( this, &dia_UTMultipleReadDataByIDHandler::fakesendAsync ) );

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   m_pTestObj->setActiveMessageBuffer( msg );

   std::vector<uint8_t> response1 { 0x62U, 0x01U, 0x02U, 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h' };
   std::vector<uint8_t> response2 { 0x62U, 0x03U, 0x04U, 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p' };
   std::vector<uint8_t> response3 { 0x62U, 0x05U, 0x06U, 'q', 'r', 's', 't', 'u', 'v', 'w', 'x' };

   m_pTestObj->addProcessedWorkItem( 0x0102U, response1 );
   m_pTestObj->addProcessedWorkItem( 0x0304U, response2 );
   m_pTestObj->addProcessedWorkItem( 0x0506U, response3 );

   m_pTestObj->setErrorCode( DIA_SUCCESS );

   m_pTestObj->vFsmSendResponse( nullptr );

   delete pTestChannelObj;
   pTestChannelObj = nullptr;
}


// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmSendResponse on this Plugin, expect NRC14
///
/// Expected result:
///    Should increase code coverage.
TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmSendResponse_LongResponse_OK )
{
   udd::MockCommChannel* testChannelObj_p { new udd::MockCommChannel() };

   ASSERT_NE( nullptr, testChannelObj_p );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = m_mockEngineUdsServer_sp.get();

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } );

   m_mockEngineUdsServer_sp->setCommunicationChannel( testChannelObj_p );

   // check callback forwarded to sendAsync() at fakesendAsync()
   EXPECT_CALL( *testChannelObj_p, sendAsync( _, An<std::shared_ptr<ukernel::Message>>(), An<CbFuncAck>() ) ).WillRepeatedly( Invoke( this, &dia_UTMultipleReadDataByIDHandler::fakesendAsync ) );

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   m_pTestObj->setActiveMessageBuffer( msg_sp );

   int32_t const        responseSize { 0xFFFF };
   std::vector<uint8_t> response( responseSize, 0x55 );;

   response[0] = 0x62U;
   response[1] = 0x01U;
   response[2] = 0x02U;

   m_pTestObj->setErrorCode( DIA_SUCCESS );
   m_pTestObj->addProcessedWorkItem( 0x0102U, response );
   m_pTestObj->vFsmSendResponse( nullptr );

   EXPECT_EQ( 0x00U, m_receivedNRC );

   delete testChannelObj_p;
   testChannelObj_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmSendResponse on this Plugin, expect NRC14
///
/// Expected result:
///    Should increase code coverage.
///
/// Disabled because not testable at the moment. A vector cannot be > 0xFFFFFFFF.
TEST_F( dia_UTMultipleReadDataByIDHandler, DISABLED_vFsmSendResponse_NRC_0x14_ResponseTooLong )
{
   udd::MockCommChannel* testChannelObj_p { new udd::MockCommChannel() };

   ASSERT_NE( nullptr, testChannelObj_p );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = m_mockEngineUdsServer_sp.get();

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } );

   m_mockEngineUdsServer_sp->setCommunicationChannel( testChannelObj_p );

   // check callback forwarded to sendAsync() at fakesendAsync()
   EXPECT_CALL( *testChannelObj_p, sendAsync( _, An<std::shared_ptr<ukernel::Message>>(), An<CbFuncAck>() ) ).WillRepeatedly( Invoke( this, &dia_UTMultipleReadDataByIDHandler::fakesendAsync ) );

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   m_pTestObj->setActiveMessageBuffer( msg_sp );

   int32_t const        responseSize { 0xFFFFU + 1U };
   std::vector<uint8_t> response( responseSize, 0x55 );;

   response[0] = 0x62U;
   response[1] = 0x01U;
   response[2] = 0x02U;

   m_pTestObj->setErrorCode( DIA_SUCCESS );
   m_pTestObj->addProcessedWorkItem( 0x0102U, response );
   m_pTestObj->vFsmSendResponse( nullptr );

   EXPECT_EQ( 0x14U, m_receivedNRC );

   delete testChannelObj_p;
   testChannelObj_p = nullptr;
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmSendResponse_ActiveMessageBuffer_is_null )
{
   // m_pActiveMessageBuffer is nullptr.
   m_pTestObj->vFsmSendResponse( nullptr );
   EXPECT_EQ( nullptr, m_pTestObj->getActiveWorkItem() );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmSendResponse_ErrorCode_is_not_DIA_SUCCESS )
{
   setupMicroCore();

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = m_mockEngineUdsServer_sp.get();

            return DIA_SUCCESS;
         } );
   m_pTestObj->setActiveMessageBuffer( msg );

   m_pTestObj->setErrorCode( DIA_FAILED );

   m_pTestObj->vFsmSendResponse( nullptr );

   releaseMicroCore();
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmSendResponse_ProcessedWorkItem_is_zero )
{
   std::vector<uint8_t> buffer { 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = m_mockEngineUdsServer_sp.get();

            return DIA_SUCCESS;
         } );
   m_pTestObj->setActiveMessageBuffer( msg );

   m_pTestObj->setErrorCode( DIA_SUCCESS );

   m_pTestObj->vFsmSendResponse( nullptr );
}

// ----------------------------------------------------------------------------

// TEST_F(dia_UTMultipleReadDataByIDHandler, vFsmSendResponse_response_is_0x7f)
// {
//     // This test case is covered by other cases.
// }

TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmSendResponse_detected_NRC )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = m_mockEngineUdsServer_sp.get();

            return DIA_SUCCESS;
         } );
   m_pTestObj->setActiveMessageBuffer( msg );

   std::vector<uint8_t> response1 { 0x7fU, 0x22U, 0x14U };
   std::vector<uint8_t> response2 { 0x67U, 0x03U, 0x04U, 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p' };
   std::vector<uint8_t> response3 { 0x62U, 0x05U, 0x06U, 'q', 'r', 's', 't', 'u', 'v', 'w', 'x' };

   m_pTestObj->addProcessedWorkItem( 0x0102U, response1 );
   m_pTestObj->addProcessedWorkItem( 0x0304U, response2 );
   m_pTestObj->addProcessedWorkItem( 0x0506U, response3 );

   m_pTestObj->setErrorCode( DIA_SUCCESS );

   m_pTestObj->vFsmSendResponse( nullptr );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmSendResponse_all_response_is_NRC )
{
   setupMicroCore();

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = m_mockEngineUdsServer_sp.get();

            return DIA_SUCCESS;
         } );
   m_pTestObj->setActiveMessageBuffer( msg );

   std::vector<uint8_t> response1 { 0x7fU, 0x22U, 0x14U };
   std::vector<uint8_t> response2 { 0x7fU, 0x22U, 0x31U };
   std::vector<uint8_t> response3 { 0x7fU, 0x22U, 0x33U };

   m_pTestObj->addProcessedWorkItem( 0x0102U, response1 );
   m_pTestObj->addProcessedWorkItem( 0x0304U, response2 );
   m_pTestObj->addProcessedWorkItem( 0x0506U, response3 );

   m_pTestObj->setErrorCode( DIA_SUCCESS );

   m_pTestObj->vFsmSendResponse( nullptr );

   releaseMicroCore();
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmSetErrCode_Timeout_success )
{
   m_pTestObj->setErrorCode( DIA_SUCCESS );

   m_pTestObj->vFsmSetErrCode_Timeout( nullptr );
   EXPECT_EQ( DIA_E_TIMEOUT, m_pTestObj->getErrorCode() );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmSetNextDID_success )
{
   m_pTestObj->addWorkItem( 1U );
   m_pTestObj->addWorkItem( 2U );
   m_pTestObj->addWorkItem( 3U );

   m_pTestObj->vFsmSetNextDID( nullptr );
   MultipleReadDataByIDHandler::DIDWorkItem* workItem { m_pTestObj->getActiveWorkItem() };

   EXPECT_EQ( 1, workItem->m_DID );
   const std::list<MultipleReadDataByIDHandler::DIDWorkItem*> workItems { m_pTestObj->getWorkItems() };

   EXPECT_EQ( 2, ( workItems.front() )->m_DID );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmSetNextDID_WorkItemWorkItem_is_zero )
{
   m_pTestObj->vFsmSetNextDID( nullptr );
   MultipleReadDataByIDHandler::DIDWorkItem* workItem { m_pTestObj->getActiveWorkItem() };

   EXPECT_EQ( workItem, nullptr );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmStartProcessingTimer_success )
{
   m_pTestObj->vFsmStartProcessingTimer( nullptr );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmStopProcessingTimer_success )
{
   m_pTestObj->vFsmStopProcessingTimer( nullptr );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, bIsProcessingComplete_success )
{
   m_pTestObj->setNumOfDIDs( 3U );
   m_pTestObj->addProcessedWorkItem( 1U );
   m_pTestObj->addProcessedWorkItem( 2U );
   m_pTestObj->addProcessedWorkItem( 3U );

   EXPECT_EQ( true, m_pTestObj->bIsProcessingComplete( nullptr ) );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, bIsProcessingComplete_not_complete )
{
   m_pTestObj->setNumOfDIDs( 3U );
   m_pTestObj->addProcessedWorkItem( 1U );
   m_pTestObj->addProcessedWorkItem( 2U );

   EXPECT_FALSE( m_pTestObj->bIsProcessingComplete( nullptr ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Verify that setCustomResponseMethod fails if we want to set an empty string.
///
/// Expected result:
///    Return DIA_E_INVALID_POINTER
TEST_F( dia_UTMultipleReadDataByIDHandler, setCustomResponseMethod_emptyString )
{
   std::string const methodNameEmpty {};

   EXPECT_EQ( DIA_E_INVALID_POINTER, m_pTestObj->setCustomResponseMethod( methodNameEmpty ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Verify that setCustomResponseMethod fails if we have no uCore available.
///
/// Expected result:
///    Return DIA_E_INVALID_POINTER
TEST_F( dia_UTMultipleReadDataByIDHandler, setCustomResponseMethod_wrongStringNoUCore )
{
   std::string const methodNameWrong { "IDoNotExist" };

   // no uCore
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_pTestObj->setCustomResponseMethod( methodNameWrong ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Verify that setCustomResponseMethod fails if we use a wrong string.
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( dia_UTMultipleReadDataByIDHandler, setCustomResponseMethod_wrongString )
{
   std::string const methodNameWrong { "IDoNotExist" };

   setupMicroCore();
   EXPECT_EQ( DIA_FAILED, m_pTestObj->setCustomResponseMethod( methodNameWrong ) );
   releaseMicroCore();
}

// ----------------------------------------------------------------------------

/// Description:
///    Verify that setCustomResponseMethod works with a valid callback method.
///
/// Expected result:
///    Return DIA_SUCCESS
TEST_F( dia_UTMultipleReadDataByIDHandler, setCustomResponseMethod )
{
   setupMicroCore();

   std::string const methodName { "MyResponseMethod" };

   // uCore
   ukernel::MicroCore* const pMicroCore { ukernel::getInstanceOfMicroCore() };

   ASSERT_NE( nullptr, pMicroCore );

   // Get reference to Factory
   ukernel::Factory* pFactory { pMicroCore->getFactory() };

   ASSERT_NE( nullptr, pFactory );

   tDiaResult const retCodeCallCustom { pFactory->addFactoryMethodGeneric( methodName, dia_UTMultipleReadDataByIDHandler::onMultipleDidResponseMethod ) };

   EXPECT_EQ( DIA_SUCCESS, retCodeCallCustom );

   auto customMethod { pFactory->hasFactoryMethodGeneric( methodName ) };

   EXPECT_TRUE( customMethod );

   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->setCustomResponseMethod( methodName ) );
   releaseMicroCore();
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, vFsmSendResponseCustomResponse_success )
{
   setupMicroCore();

   ////////////////////////////////////////////////////////////////////////////
   // set custom response method
   std::string const methodName { "MyResponseMethod" };

   // uCore
   ukernel::MicroCore* const pMicroCore { ukernel::getInstanceOfMicroCore() };

   ASSERT_NE( nullptr, pMicroCore );

   // Get reference to Factory
   ukernel::Factory* pFactory { pMicroCore->getFactory() };

   ASSERT_NE( nullptr, pFactory );

   tDiaResult const retCodeCallCustom { pFactory->addFactoryMethodGeneric( methodName, dia_UTMultipleReadDataByIDHandler::onMultipleDidResponseMethod ) };

   EXPECT_EQ( DIA_SUCCESS, retCodeCallCustom );

   auto customMethod { pFactory->hasFactoryMethodGeneric( methodName ) };

   EXPECT_TRUE( customMethod );
   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->setCustomResponseMethod( methodName ) );

   ////////////////////////////////////////////////////////////////////////////
   // this will call custom function to deliver result

   std::vector<uint8_t> buffer { 0x32U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   m_pTestObj->setActiveMessageBuffer( msg );

   std::vector<uint8_t> response1 { 0x62U, 0x01U, 0x02U, 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h' };
   std::vector<uint8_t> response2 { 0x62U, 0x03U, 0x04U, 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p' };
   std::vector<uint8_t> response3 { 0x62U, 0x05U, 0x06U, 'q', 'r', 's', 't', 'u', 'v', 'w', 'x' };

   m_pTestObj->addProcessedWorkItem( 0x0102U, response1 );
   m_pTestObj->addProcessedWorkItem( 0x0304U, response2 );
   m_pTestObj->addProcessedWorkItem( 0x0506U, response3 );

   m_pTestObj->setErrorCode( DIA_SUCCESS );

   m_pTestObj->vFsmSendResponse( nullptr );

   EXPECT_TRUE( dia_UTMultipleReadDataByIDHandler::m_HasCustomResponseMethodBeenCalled );

   releaseMicroCore();
}

TEST_F( dia_UTMultipleReadDataByIDHandler, cancelMessage_success )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   m_pTestObj->setActiveMessageBuffer( msg );

   dia_MultipleReadFSM::dia_MockFsm* pMockFsm { new dia_MultipleReadFSM::dia_MockFsm() };
   dia_MultipleReadFSM::Fsm*         currentFsm { m_pTestObj->getFsm() };

   m_pTestObj->setFsm( pMockFsm );
   EXPECT_CALL( *pMockFsm, acceptEvent( Matcher<dia_MultipleReadFSM::FsmEvent>( dia_MultipleReadFSM::evCancel ), _ ) ).Times( 1 );

   EXPECT_EQ( DIA_SUCCESS, m_pTestObj->cancelMessage() );

   m_pTestObj->setFsm( currentFsm );
   delete pMockFsm;
   pMockFsm = nullptr;
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, cancelMessage_FSM_is_null )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   m_pTestObj->setActiveMessageBuffer( msg );

   dia_MultipleReadFSM::Fsm* currentFsm { m_pTestObj->getFsm() };

   m_pTestObj->setFsm( nullptr );

   EXPECT_EQ( DIA_FAILED, m_pTestObj->cancelMessage() );

   m_pTestObj->setFsm( currentFsm );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, cancelMessage_ActiveMessageBuffer_is_null )
{
   // m_pActiveMessageBuffer is nullptr.
   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_pTestObj->cancelMessage() );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTMultipleReadDataByIDHandler, handleMessage_invalid_did )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U };
   auto                 msg { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg->setProtocol( "UDS" );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = m_mockEngineUdsServer_sp.get();

            return DIA_SUCCESS;
         } );

   EXPECT_CALL( *m_pTestChannelObj, sendAsync( _, _, _ ) ).Times( 1 );

   EXPECT_EQ( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT, m_pTestObj->handleMessage( msg ) );
}

// ----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
