/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <utility>


#include <dia_Message.h>
#include <dia_MessageBuffer.h>
#include <dia_MessageBufferUDS.h>
#include <dia_MessageHandler.h>
#include <dia_MultipleReadDataByIDHandler.h>
#include "dia_defsUds.h"
#include "dia_EngineManager.h"

#include <dia_Session.h>
#include <dia_EngineUds.h>
#include "udd_IDriver.h"
#include <dia_ConfigurationManager.h>
#include <dia_LockScope.h>

#define DIA_U16_READDATA_BY_ID_REQUEST_LENGTH   ( (uint16_t) ( 1 /* SID */ + 2 /* DID */ ) )
#define DIA_U16_SIZEOF_DID                      ( (uint16_t) 2 )

namespace dia {

namespace engine {

using namespace defsUds;

// -------------------------------------------------------------------------

MultipleReadDataByIDHandler::DIDWorkItem::DIDWorkItem( uint16_t f_Did, bool f_IsInternal, bool f_IsValidationSuppressed )
   : m_DID( f_Did ),
     m_isInternal( f_IsInternal ),
     m_isValidationSuppressed( f_IsValidationSuppressed )
{
   DIA_TR_SCOPE();
}

// -------------------------------------------------------------------------

MultipleReadDataByIDHandler::MultipleReadDataByIDHandler( uint32_t f_ProcessingTimeout )
   : ukernel::Object(),
     ukernel::Listener(),
     ukernel::MessageHandler(),
     dia_MultipleReadFSM::FsmBehaviour(),
     ukernel::ITimerListener(),
     m_ProcessingTimeout( f_ProcessingTimeout )
{
   DIA_TR_SCOPE();
   (void) MultipleReadDataByIDHandler::setup();
}

// -------------------------------------------------------------------------

MultipleReadDataByIDHandler::MultipleReadDataByIDHandler()
   : ukernel::Object(),
     ukernel::Listener(),
     ukernel::MessageHandler(),
     dia_MultipleReadFSM::FsmBehaviour(),
     ukernel::ITimerListener()
{
   DIA_TR_SCOPE();
   (void) MultipleReadDataByIDHandler::setup();
}

// -------------------------------------------------------------------------

MultipleReadDataByIDHandler::MultipleReadDataByIDHandler( std::shared_ptr<MessageHandler> f_NextHandler )
   : ukernel::Object(),
     ukernel::Listener(),
     MessageHandler( f_NextHandler ),
     dia_MultipleReadFSM::FsmBehaviour(),
     ukernel::ITimerListener()
{
   DIA_TR_SCOPE();
   (void) MultipleReadDataByIDHandler::setup();
}

// -------------------------------------------------------------------------

MultipleReadDataByIDHandler::~MultipleReadDataByIDHandler()
{
   (void) MultipleReadDataByIDHandler::tearDown();
}

// -------------------------------------------------------------------------

tDiaResult MultipleReadDataByIDHandler::setup()
{
   DIA_TR_SCOPE();

   // we setup the engine object only once
   if( m_isSetupDone )
   {
      DIA_TR_INF( "MultipleReadDataByIDHandler::setup: already setup. returning ..." );

      return DIA_SUCCESS;
   }

   m_isSetupDone = true;

   m_pSyncObj = new ukernel::Lock( "MultipleReadDataByIDHandler_LK" );

   m_Timer.createTimer();

   // create the state machine object
   if( !dia_MultipleReadFSM::Fsm::createFSM( &m_pFSM, this ) )
   {
      DIA_TR_INF( "MultipleReadDataByIDHandler::setup: failed -- %p", this );

      return DIA_FAILED;
   }

   // Get maximum number of allowed DIDs from the config
   ukernel::ConfigurationManager* pConfigurationManager { ukernel::getInstanceOfConfigurationManager() };
   std::vector<std::string>       serviceTablePath { "DCM", "ServiceTable" };
   auto                           servicetableCfgItems = pConfigurationManager->queryConfigurationItem( serviceTablePath );

   if( nullptr != servicetableCfgItems )
   {
      auto serviceInfoCfg = servicetableCfgItems->getChildren( std::to_string( DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER ) );

      if( nullptr != serviceInfoCfg )
      {
         uint16_t   maxDidToRead { 0U };
         tDiaResult result { serviceInfoCfg->getAttributeByID( "MaxDidToRead", maxDidToRead ) };

         if( DIA_SUCCESS == result )
         {
            DIA_TR_INF( "maxDidToRead: %u", maxDidToRead );
            m_MaxDidToRead = maxDidToRead;
         }
      }
   }
   else
   {
      DIA_TR_INF( "Config item ServiceTable not found" );
   }

   // install trace callbacks
   m_pFSM->setOnProcessEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "MultipleRead-FSM: process event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   // Defer is currently not used in the fsm, therefore this part can not be covered with a UT.
   // You could activate the code when defer would be used in the future.
   //m_pFSM->setOnDeferEventCallback(
   //   []( const std::string& evName, const std::string& stateName )
   //      {
   //         DIA_TR_LAMBDA_INF( "MultipleRead-FSM: defer event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
   //      }
   //   );
   m_pFSM->setOnTriggerEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "MultipleRead-FSM: trigger event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );

   return DIA_SUCCESS;
}

// -------------------------------------------------------------------------

tDiaResult MultipleReadDataByIDHandler::tearDown()
{
   DIA_TR_SCOPE();

   clearWorkItems();
   clearProcessedWorkItems();

   m_Timer.deleteTimer();
   m_Timer.removeTimerListener( this );

   delete m_pFSM;
   m_pFSM = nullptr;

   m_activeMessageBuffer_sp = nullptr;

   delete m_pActiveWorkItem;
   m_pActiveWorkItem = nullptr;

   if( nullptr != m_pSyncObj )
   {
      delete m_pSyncObj;
      m_pSyncObj = nullptr;
   }

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

void MultipleReadDataByIDHandler::initializeEngineUds()
{
   if( nullptr != m_engineUds_p )
   {
      return;
   }

   auto engineMgr_p = engine::getInstanceOfEngineManager();

   if( nullptr != engineMgr_p )
   {
      engineMgr_p->queryEngineUdsServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &m_engineUds_p );
   }
   else
   {
      DIA_TR_WRN( "engineMgr_p is nullptr." );
   }
}

// -------------------------------------------------------------------------

tDiaResult MultipleReadDataByIDHandler::handleSingleDIDMessage( std::shared_ptr<ukernel::Message> f_msg_sp )
{
   DIA_TR_SCOPE();
   ukernel::LockScope oLock( *m_pSyncObj );

   if( nullptr == f_msg_sp )
   {
      DIA_TR_INF( "invalid pointer!" );

      return DIA_E_INVALID_POINTER;
   }

   tDiaResult retCode { DIA_FAILED };

   if( ukernel::getHashCodeFromString( "UDS" ) == f_msg_sp->getProtocolUID() )
   {
      uint16_t const offset { 1U };

      if( f_msg_sp->getDataU8( static_cast<uint16_t>( offset - 1U ) ) == engine::defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER )
      {
         uint32_t dataLength { static_cast<uint32_t>( f_msg_sp->size() ) };

         // must contain one DID
         if( dataLength == static_cast<uint32_t>( offset + DIA_U16_SIZEOF_DID ) )
         {
            uint32_t dataLengthStripped { static_cast<uint32_t>( dataLength - offset ) };

            if( ( ( dataLengthStripped % sizeof( uint16_t ) ) == 0U ) &&
                ( ( dataLengthStripped / sizeof( uint16_t ) ) <= m_MaxDidToRead ) )
            {
               clearWorkItems();
               clearProcessedWorkItems();

               // populate the workitem list (one entry per DID)
               uint16_t numOfDIDs { static_cast<uint16_t>( dataLengthStripped / sizeof( uint16_t ) ) };
               int      j { 0 };

               for( uint16_t i { 0U }; i < numOfDIDs; ++i, j += 2 )
               {
                  uint16_t nextOffset { static_cast<uint16_t>( offset + j ) };
                  uint16_t did { 0U };
                  did = static_cast<uint16_t>( f_msg_sp->getDataU8( nextOffset ) << 8 );
                  did = static_cast<uint16_t>( did | f_msg_sp->getDataU8( ++nextOffset ) );

                  bool const isInternal { f_msg_sp->isInternal() };
                  bool const isValidationSuppressed { f_msg_sp->isValidationSuppressed() };

                  DIA_TR_INF( " SingleDidMessage: internal == %u   isValidationSuppressed == %u", isInternal, isValidationSuppressed );

                  DIDWorkItem* pWorkItem { new DIDWorkItem( did, isInternal, isValidationSuppressed ) };

                  DIA_TR_INF( "created workitem for DID 0x%04x", did );
                  m_WorkItems.push_back( pWorkItem );
               } //lint !e429 custodial pointer is freed by framework after message was processed

               if( m_WorkItems.size() == 1 )
               {
                  retCode = DIA_SUCCESS;
               }
               else
               {
                  DIA_TR_INF( " WorkItem is empty." );
               }
            }
            else
            {
               DIA_TR_INF( "Failed to extract DIDs" );

               std::vector<uint8_t> negResponse { DIA_C_U8_UDS_SID_NEGATIVE_RESPONSE, DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER, DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT };
               f_msg_sp->assignData( std::make_shared<std::vector<uint8_t>>( negResponse ) );

               initializeEngineUds();

               if( nullptr != m_engineUds_p )
               {
                  DIA_DBG_TR_INF( "Got instance to UDS." );
                  udd::udd_IDriver* pCommChannel { m_engineUds_p->getCommunicationChannel() };

                  if( nullptr != pCommChannel )
                  {
                     DIA_DBG_TR_INF( "Got communication channel." );
                     (void) pCommChannel->sendAsync( 0 /*uid*/, f_msg_sp, [this]( const std::shared_ptr<ukernel::Message> msgAck, tDiaResult ack, uint16_t testerAddress ) -> tDiaResult
                           {
                              return m_engineUds_p->onDiagnosticResponseACK( msgAck, ack, testerAddress );
                           } );
                  }
                  else
                  {
                     DIA_TR_ERR( "Unable to send response! No CommChannel available." );
                  }
               }
               else
               {
                  DIA_TR_ERR( "Unable to send response! No access to engine" );
               }

               return DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;
            }
         }
         else
         {
            DIA_TR_INF( "No single DID detected" );
         }
      }
      else
      {
         DIA_TR_INF( "Ignored request as SID != 0x22" );
      }
   }
   else
   {
      DIA_TR_WRN( "invalid protocol detected (only UDS supported" );
   }

   if( DIA_SUCCESS == retCode )
   {
      DIA_TR_INF( "Message handling done." );
      // number of DIDs we have extracted from the UDS service request
      m_NumOfDIDs = static_cast<uint16_t>( m_WorkItems.size() );
      // store the original message as it contains the callback method used to deliver the final result
      m_activeMessageBuffer_sp = f_msg_sp;

      if( nullptr != m_pFSM )
      {
         DIA_DBG_TR_INF( "Accept Event" );
         m_pFSM->acceptEvent( dia_MultipleReadFSM::evStartProcessing, 0 );
      }
   }
   else
   {
      DIA_DBG_TR_INF( "Call handle message" );
      // \todo: message is not processed by the whole message handler queue. It is bypassing the chain of responsibilty of UDS engine.
      // Note that this is not the UDS engine chain, but an own chain which is currently empty. The code looks as if it is ok, but it is not.
      retCode = MessageHandler::iterateThroughHandlers( f_msg_sp );
   }

   return retCode;
}

// -------------------------------------------------------------------------

tDiaResult MultipleReadDataByIDHandler::handleMessage( std::shared_ptr<ukernel::Message> f_msg_sp )
{
   DIA_TR_SCOPE();
   ukernel::LockScope oLock( *m_pSyncObj );

   if( nullptr == f_msg_sp )
   {
      DIA_TR_INF( "invalid pointer!" );

      return DIA_E_INVALID_POINTER;
   }

   tDiaResult retCode { DIA_FAILED };

   if( ukernel::getHashCodeFromString( "UDS" ) == f_msg_sp->getProtocolUID() )
   {
      uint16_t const offset { 1U };

      if( f_msg_sp->getDataU8( static_cast<uint16_t>( offset - 1U ) ) == engine::defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER )
      {
         uint32_t dataLength { static_cast<uint32_t>( f_msg_sp->size() ) };

         // must contain more than one DID
         if( dataLength > static_cast<uint32_t>( offset + DIA_U16_SIZEOF_DID ) )
         {
            uint32_t dataLengthStripped { static_cast<uint32_t>( dataLength - offset ) };

            if( ( ( dataLengthStripped % sizeof( uint16_t ) ) == 0 ) &&
                ( ( dataLengthStripped / sizeof( uint16_t ) ) <= m_MaxDidToRead ) )
            {
               clearWorkItems();
               clearProcessedWorkItems();

               // populate the workitem list (one entry per DID)
               uint16_t numOfDIDs { static_cast<uint16_t>( dataLengthStripped / sizeof( uint16_t ) ) };
               int      j { 0 };

               for( uint16_t i { 0U }; i < numOfDIDs; ++i, j += 2 )
               {
                  uint16_t nextOffset { static_cast<uint16_t>( offset + j ) };
                  uint16_t did { 0U };
                  did = static_cast<uint16_t>( f_msg_sp->getDataU8( nextOffset ) << 8 );
                  did = static_cast<uint16_t>( did | f_msg_sp->getDataU8( ++nextOffset ) );

                  bool const isInternal { f_msg_sp->isInternal() };
                  bool const isValidationSuppressed { f_msg_sp->isValidationSuppressed() };

                  DIA_TR_INF( " MultiDidMessage: internal == %u   isValidationSuppressed == %u", isInternal, isValidationSuppressed );

                  DIDWorkItem* pWorkItem { new DIDWorkItem( did, isInternal, isValidationSuppressed ) };

                  DIA_TR_INF( "created workitem for DID 0x%04x", did );
                  m_WorkItems.push_back( pWorkItem );
               } //lint !e429 custodial pointer is freed by framework after message was processed

               if( m_WorkItems.size() > 1 )
               {
                  retCode = DIA_SUCCESS;
               }
               else
               {
                  DIA_TR_INF( " WorkItem is empty." );
               }
            }
            else
            {
               DIA_TR_INF( "Failed to extract DIDs" );

               std::vector<uint8_t> negResponse { DIA_C_U8_UDS_SID_NEGATIVE_RESPONSE, DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER, DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT };
               f_msg_sp->assignData( std::make_shared<std::vector<uint8_t>>( negResponse ) );

               // check if we have a custom response method registered
               if( !m_CustomResponseMethodName.empty() )
               {
                  DIA_TR_INF( "We will use custom response method." );

                  // uCore
                  ukernel::MicroCore* const pMicroCore { ukernel::getInstanceOfMicroCore() };

                  if( nullptr != pMicroCore )
                  {
                     // Get reference to Factory
                     ukernel::Factory& factory { pMicroCore->getFactoryRef() };

                     DIA_TR_INF( "Call custom response method." );
                     auto const retCodeCallCustom { factory.callFactoryMethodGeneric<tDiaResult>( m_CustomResponseMethodName, *this, f_msg_sp ) };

                     if( ( DIA_SUCCESS != retCodeCallCustom.first ) && ( DIA_SUCCESS != retCodeCallCustom.second ) )
                     {
                        DIA_TR_ERR( "Call of custom response method failed with FIRST == 0x%x -- SECOND == 0x%x", retCodeCallCustom.first, retCodeCallCustom.second );
                     }
                  }
                  else
                  {
                     DIA_TR_WRN( "pMicroCore is a nullptr" );
                  }
               }
               else
               {
                  DIA_TR_INF( "No custom response method registered." );
                  initializeEngineUds();

                  if( nullptr != m_engineUds_p )
                  {
                     DIA_DBG_TR_INF( "Got instance to UDS." );
                     udd::udd_IDriver* pCommChannel { m_engineUds_p->getCommunicationChannel() };

                     if( nullptr != pCommChannel )
                     {
                        DIA_DBG_TR_INF( "Got communication channel." );
                        (void) pCommChannel->sendAsync( 0 /*uid*/, f_msg_sp, [this]( const std::shared_ptr<ukernel::Message> msgAck, tDiaResult ack, uint16_t testerAddress ) -> tDiaResult
                              {
                                 return m_engineUds_p->onDiagnosticResponseACK( msgAck, ack, testerAddress );
                              } );
                     }
                     else
                     {
                        DIA_TR_ERR( "Unable to send response! No CommChannel available." );
                     }
                  }
                  else
                  {
                     DIA_TR_ERR( "Unable to send response! No access to engine" );
                  }
               }

               return DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;
            }
         }
         else
         {
            DIA_TR_INF( "No multiple DIDs detected" );
         }
      }
      else
      {
         DIA_TR_INF( "Ignored request as SID != 0x22" );
      }
   }
   else
   {
      DIA_TR_WRN( "invalid protocol detected (only UDS supported" );
   }

   if( DIA_SUCCESS == retCode )
   {
      DIA_TR_INF( "Message handling done." );
      // number of DIDs we have extracted from the UDS service request
      m_NumOfDIDs = static_cast<uint16_t>( m_WorkItems.size() );
      // store the original message as it contains the callback method used to deliver the final result
      m_activeMessageBuffer_sp = f_msg_sp;

      if( nullptr != m_pFSM )
      {
         DIA_DBG_TR_INF( "Accept Event" );
         m_pFSM->acceptEvent( dia_MultipleReadFSM::evStartProcessing, 0 );
      }
   }
   else
   {
      DIA_DBG_TR_INF( "Call handle message" );
      retCode = MessageHandler::handleMessage( f_msg_sp );
   }

   return retCode;
}

//-------------------------------------------------------------------------

void MultipleReadDataByIDHandler::vOnTimerElapsed( ukernel::TimerID /*id*/ )
{
   DIA_TR_INF( "MultipleReadDataByIDHandler::vOnTimerElapsed" );
   ukernel::LockScope oLock( *m_pSyncObj );

   if( nullptr != m_pFSM )
   {
      m_pFSM->acceptEvent( dia_MultipleReadFSM::evTimeout, 0 );
   }
}

// -------------------------------------------------------------------------

void MultipleReadDataByIDHandler::clearWorkItems()
{
   DIA_TR_SCOPE();

   if( !m_WorkItems.empty() )
   {
      DIA_TR_WRN( "Clearing worker but contains elements!! Size == %u", m_WorkItems.size() );

      for( std::list<DIDWorkItem*>::iterator iter = m_WorkItems.begin(); iter != m_WorkItems.end(); ++iter )
      {
         DIA_TR_WRN( "    -- DID == 0x%X (%u)", ( *iter )->m_DID, ( *iter )->m_DID );
         std::string tmpData {};

         for( auto const& element : ( *iter )->m_Response )
         {
            tmpData.append( std::to_string( element ) );
         }
         DIA_TR_WRN( "    -- DATA == %s", tmpData );

         delete( *iter );
      }
   }

   m_WorkItems.clear();
}

// -------------------------------------------------------------------------

void MultipleReadDataByIDHandler::clearProcessedWorkItems()
{
   DIA_TR_SCOPE();

   std::list<DIDWorkItem*>::iterator iter = m_ProcessedWorkItems.begin();

   for( ; iter != m_ProcessedWorkItems.end(); ++iter )
   {
      delete( *iter );
   }
   m_ProcessedWorkItems.clear();
}

// -------------------------------------------------------------------------

void MultipleReadDataByIDHandler::onDIDResponse( engine::MessageBuffer const* const f_pMsgBuffer )
{
   DIA_TR_SCOPE();

   if( nullptr == f_pMsgBuffer )
   {
      DIA_TR_WRN( "f_pMsgBuffer is a nullptr." );

      return;
   }

   MultipleReadDataByIDHandler* pObj = reinterpret_cast<MultipleReadDataByIDHandler*>( f_pMsgBuffer->getCookie() );

   if( nullptr == pObj )
   {
      return;
   }

   if( nullptr == pObj->m_pSyncObj )
   {
      return;
   }
   ukernel::LockScope oLock( *pObj->m_pSyncObj );

   pObj->m_DIDResponseVec.clear();

   for( uint32_t j { 0U }; j < f_pMsgBuffer->u32GetDataLength(); ++j )
   {
      pObj->m_DIDResponseVec.push_back( f_pMsgBuffer->getDataU8( j ) );
   }
#if defined ( DIA_ENABLE_DBG_TRACE )
   std::string tmpData {};

   for( uint32_t j { 0U }; j < f_pMsgBuffer->u32GetDataLength(); ++j )
   {
      tmpData += std::to_string( j );
   }
   DIA_DBG_TR_INF( "   DATA %s", tmpData );
#endif // #if defined (DIA_ENABLE_DBG_TRACE)

   if( nullptr != pObj->m_pFSM )
   {
      pObj->m_pFSM->acceptEvent( dia_MultipleReadFSM::evResponseReceived, /*data*/ 0 );
   }

   // sent trigger to the UDS state machine that the response was sent

   pObj->initializeEngineUds();

   if( nullptr != pObj->m_engineUds_p )
   {
      pObj->m_engineUds_p->vEmit( new ukernel::EventConfTxOk() );
   }
   else
   {
      DIA_TR_ERR( "Failed: m_engineUds_p is nullptr" );
   }
}

// -------------------------------------------------------------------------

void MultipleReadDataByIDHandler::vFsmCancelProcessing( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   initializeEngineUds();

   if( nullptr != m_engineUds_p )
   {
      m_engineUds_p->vEmit( new ukernel::EventCancel( getActiveTesterAddress() ) );
   }
   else
   {
      DIA_TR_ERR( "Failed: m_engineUds_p is nullptr" );
   }
}

// -------------------------------------------------------------------------

void MultipleReadDataByIDHandler::vFsmEvaluateResponse( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( 2 <= m_DIDResponseVec.size() )
   {
      if( nullptr != m_pActiveWorkItem )
      {
         m_pActiveWorkItem->m_Response = m_DIDResponseVec; //std::move(pDIDResponse);
         m_ProcessedWorkItems.push_back( m_pActiveWorkItem );
         m_pActiveWorkItem = nullptr;
      }
   }
}

// -------------------------------------------------------------------------

void MultipleReadDataByIDHandler::vFsmPrepareProcessing( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( !m_WorkItems.empty() )
   {
      m_pActiveWorkItem = m_WorkItems.front();
      m_WorkItems.pop_front();
   }
   else
   {
      m_pActiveWorkItem = nullptr;
   }
}

// -------------------------------------------------------------------------

void MultipleReadDataByIDHandler::vFsmProcessDID( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( nullptr != m_pActiveWorkItem )
   {
      initializeEngineUds();

      if( nullptr != m_engineUds_p )
      {
         uint16_t const did { m_pActiveWorkItem->m_DID };

         auto data_sp = std::make_shared<std::vector<uint8_t>>();
         data_sp->push_back( engine::defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER );
         data_sp->push_back( static_cast<uint8_t>( did >> 8U ) );
         data_sp->push_back( static_cast<uint8_t>( did ) );
         auto msg_sp = std::make_shared<ukernel::Message>( m_activeMessageBuffer_sp, data_sp );

         // we will take over parameter from DIDWorkerItem
         msg_sp->setInternal( m_pActiveWorkItem->m_isInternal );
         msg_sp->setSuppressValidation( m_pActiveWorkItem->m_isValidationSuppressed );
         msg_sp->setCookie( tCookieType( this ) );

         MessageBufferUDS* msgBuffer_p { new MessageBufferUDS( msg_sp, MultipleReadDataByIDHandler::onDIDResponse ) };
         msgBuffer_p->setState( MessageBuffer::holds_request );

         m_engineUds_p->vEmit( new EventReqRx( msgBuffer_p ) );
      }
      else
      {
         DIA_TR_ERR( "Failed: m_engineUds_p is nullptr" );
      }

      DIA_TR_INF( "Forwarded message to UDS engine" );
   } //lint !e429 custodial pointer is freed by framework after message was processed
   else
   {
      DIA_TR_ERR( "No message found to be forwarded to UDS engine" );
   }
}

// -------------------------------------------------------------------------

void MultipleReadDataByIDHandler::vFsmReset( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   m_activeMessageBuffer_sp = nullptr;
   m_ErrorCode              = DIA_SUCCESS;
   m_NumOfDIDs              = 0u;

   clearWorkItems();
   clearProcessedWorkItems();
}

// -------------------------------------------------------------------------

void MultipleReadDataByIDHandler::vFsmSendResponse( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( !m_activeMessageBuffer_sp )
   {
      return;
   }

   // we create a copy of the RX message first, add meta-info and then assign the data to be sent
   std::shared_ptr<ukernel::Message> msgTx { std::make_shared<ukernel::Message>( m_activeMessageBuffer_sp ) };

   // uCore
   ukernel::MicroCore* const pMicroCore { ukernel::getInstanceOfMicroCore() };
   ukernel::Factory*         pFactory { nullptr };

   if( nullptr != pMicroCore )
   {
      // Get reference to Factory
      pFactory = pMicroCore->getFactory();
   }

   if( DIA_SUCCESS != m_ErrorCode )
   {
      if( nullptr != pFactory )
      {
         std::vector<uint8_t> negResponse = { 0x7FU, 0x22U, pFactory->makeNRC( m_ErrorCode ) }; // NR_SI RDBI xx
         msgTx->assignData( std::make_shared<std::vector<uint8_t>>( negResponse ) );
      }
      else
      {
         std::vector<uint8_t> negResponse = { 0x7FU, 0x22U, DIA_E_U8_UDS_GENERAL_PROGRAMMING_FAILURE }; // NR_SI RDBI GPF
         msgTx->assignData( std::make_shared<std::vector<uint8_t>>( negResponse ) );
      }
   }
   else
   {
      uint16_t             countPosResponses { 0U };
      uint8_t              detectedNRC { 0U };
      std::vector<uint8_t> responseData { 0x62U }; // RDBI + 0x40 ( positive answer)

      DIA_TR_INF( "Evaluate processed work items" );

      for( auto iter = m_ProcessedWorkItems.begin(); iter != m_ProcessedWorkItems.end(); ++iter )
      {
         DIDWorkItem* pWorkItem { *iter };

         if( nullptr != pWorkItem )
         {
            DIA_TR_INF( "  - evaluate work item (0x%04x)", pWorkItem->m_DID );

            uint16_t offset { 0U };

            if( 0x7FU != pWorkItem->m_Response[offset] )
            {
               DIA_TR_INF( "    + positive response received" );
               uint8_t didHiByte { (uint8_t) ( pWorkItem->m_DID >> 8U ) };
               uint8_t didLoByte { (uint8_t) ( pWorkItem->m_DID ) };

               if( pWorkItem->m_Response[offset] != 0x62U )
               {
                  continue;
               }

               if( pWorkItem->m_Response[offset + 1U] != didHiByte )
               {
                  continue;
               }

               if( pWorkItem->m_Response[offset + 2U] != didLoByte )
               {
                  continue;
               }
               responseData.push_back( didHiByte );
               responseData.push_back( didLoByte );

               for( size_t i { static_cast<uint32_t>( offset ) + 3U }; i < pWorkItem->m_Response.size(); ++i )
               {
                  responseData.push_back( pWorkItem->m_Response[i] );
               }
               ++countPosResponses;
            }
            else if( pWorkItem->m_Response.size() == 3U )
            {
               DIA_TR_INF( "    + negative response 0x%02x received", pWorkItem->m_Response[offset + 2] );

               if( ( 0x00U == detectedNRC ) && ( engine::defsUds::DIA_E_U8_UDS_OUT_OF_RANGE != pWorkItem->m_Response[offset + 2U] ) )
               {
                  detectedNRC = pWorkItem->m_Response[offset + 2U];
                  break;
               }
            }
            else
            {
               DIA_TR_ERR( "Unknown response." );
               detectedNRC = DIA_E_U8_UDS_GENERAL_PROGRAMMING_FAILURE;
            }
         }

         // check if response exceeds configured maximum message length
         uint64_t maxMsgLen { UINT32_MAX };

         if( DIA_SUCCESS != msgTx->getPropertyUInt64( static_cast<std::string>( "MaximumMessageLength" ), maxMsgLen ) )
         {
            DIA_TR_WRN( "Cannot get MaximumMessageLength from Message. Using value %u as maximum message length", maxMsgLen );
         }

         if( maxMsgLen < responseData.size() )
         {
            detectedNRC = engine::defsUds::DIA_E_U8_UDS_RESPONSE_TOO_LONG;
            DIA_TR_WRN( "Response too long, returning NRC 0x14 (responseData.size() = 0x%0x", responseData.size() );
            break;
         }
      }

      // we need NRC response without NRC31
      if( 0x00U != detectedNRC )
      {
         std::vector<uint8_t> negResponse = { DIA_C_U8_UDS_SID_NEGATIVE_RESPONSE, DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER, detectedNRC };
         msgTx->assignData( std::make_shared<std::vector<uint8_t>>( negResponse ) );
      }
      else
      {
         // we need at least one positive response from all processed DIDs
         if( countPosResponses > 0 )
         {
            msgTx->assignData( std::make_shared<std::vector<uint8_t>>( responseData ) );
         }
         else
         {
            if( nullptr != pFactory )
            {
               std::vector<uint8_t> negResponse = { DIA_C_U8_UDS_SID_NEGATIVE_RESPONSE, DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER, pFactory->makeNRC( DIA_E_OUT_OF_RANGE ) };
               msgTx->assignData( std::make_shared<std::vector<uint8_t>>( negResponse ) );
            }
            else
            {
               std::vector<uint8_t> negResponse = { DIA_C_U8_UDS_SID_NEGATIVE_RESPONSE, DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER, DIA_E_U8_UDS_OUT_OF_RANGE };
               msgTx->assignData( std::make_shared<std::vector<uint8_t>>( negResponse ) );
            }
         }
      }
   }

   // check if we have a custom response method registered
   if( !m_CustomResponseMethodName.empty() )
   {
      DIA_TR_INF( "We will use custom response method." );

      if( nullptr != pFactory )
      {
         DIA_TR_INF( "Calling custom response method ..." );
         std::pair<tDiaResult, tDiaResult> const retCodeCallCustom { pFactory->callFactoryMethodGeneric<tDiaResult>( m_CustomResponseMethodName, *this, msgTx ) };
         DIA_TR_INF( " ... done!" );

         if( ( DIA_SUCCESS != retCodeCallCustom.first ) || ( DIA_SUCCESS != retCodeCallCustom.second ) )
         {
            DIA_TR_ERR( "Call of custom response method failed with FIRST == 0x%x -- SECOND == 0x%x", retCodeCallCustom.first, retCodeCallCustom.second );
         }
      }
      else
      {
         DIA_TR_WRN( "pFactory is a nullptr" );
      }
   }
   else
   {
      initializeEngineUds();

      if( nullptr != m_engineUds_p )
      {
         udd::udd_IDriver* pCommChannel { m_engineUds_p->getCommunicationChannel() };

         if( nullptr != pCommChannel )
         {
            (void) pCommChannel->sendAsync( 0 /*uid*/, msgTx, [this]( const std::shared_ptr<ukernel::Message> msgAck, tDiaResult ack, uint16_t testerAddress ) -> tDiaResult
                  {
                     return m_engineUds_p->onDiagnosticResponseACK( msgAck, ack, testerAddress );
                  } );
         }
         else
         {
            DIA_TR_ERR( "Unable to send response! No CommChannel available" );
         }
      }
      else
      {
         DIA_TR_ERR( "Unable to send response! No access to engine" );
      }
   }

   m_activeMessageBuffer_sp = nullptr;
}

// -------------------------------------------------------------------------

void MultipleReadDataByIDHandler::vFsmSetErrCode_Timeout( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   m_ErrorCode = DIA_E_TIMEOUT;
}

// -------------------------------------------------------------------------

void MultipleReadDataByIDHandler::vFsmSetNextDID( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( !m_WorkItems.empty() )
   {
      m_pActiveWorkItem = m_WorkItems.front();
      m_WorkItems.pop_front();
   }
   else
   {
      m_pActiveWorkItem = nullptr;
   }
}

// -------------------------------------------------------------------------

void MultipleReadDataByIDHandler::vFsmStartProcessingTimer( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   m_Timer.addTimerListener( this );
   (void) m_Timer.setTime( 0, 0 );
   (void) m_Timer.setTime( m_ProcessingTimeout, 0 );
}

// -------------------------------------------------------------------------

void MultipleReadDataByIDHandler::vFsmStopProcessingTimer( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   (void) m_Timer.setTime( 0, 0 );
   m_Timer.removeTimerListener( this );
}

// -------------------------------------------------------------------------

bool MultipleReadDataByIDHandler::bIsProcessingComplete( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   return( m_NumOfDIDs == m_ProcessedWorkItems.size() );
}

// -------------------------------------------------------------------------

tDiaResult MultipleReadDataByIDHandler::setCustomResponseMethod( std::string f_Name )
{
   // will be returned if cannot find the method
   tDiaResult retCode { DIA_FAILED };

   // uCore
   ukernel::MicroCore* const pMicroCore { ukernel::getInstanceOfMicroCore() };

   if( nullptr != pMicroCore )
   {
      // Get reference to Factory
      ukernel::Factory& factory { pMicroCore->getFactoryRef() };

      if( !f_Name.empty() )
      {
         bool const retCodeCallCustom { factory.hasFactoryMethodGeneric( f_Name ) };

         if( retCodeCallCustom )
         {
            DIA_TR_INF( "Setting new custom response method's name == %s.", f_Name );
            m_CustomResponseMethodName = f_Name;
            retCode                    = DIA_SUCCESS;
         }
         else
         {
            DIA_TR_WRN( "Method %s is not registered.", f_Name.c_str() );
         }
      }
      else
      {
         DIA_TR_INF( "Name of Custom Method is empty." );
      }
   }
   else
   {
      DIA_TR_WRN( "pMicroCore is a nullptr." );
      retCode = DIA_E_INVALID_POINTER;
   }

   return retCode;
}

// -------------------------------------------------------------------------

tDiaResult MultipleReadDataByIDHandler::cancelMessage( uint16_t const f_msgIdentifier )
{
   DIA_TR_SCOPE();
   ukernel::LockScope oLock( *m_pSyncObj );

   if( nullptr == m_activeMessageBuffer_sp )
   {
      DIA_DBG_TR_INF( "Call cancelMessage of handler chain" );

      return MessageHandler::cancelMessage( f_msgIdentifier );
   }

   // f_msgIdentifier is actually a tester address so check it against the internal one
   if( f_msgIdentifier != getActiveTesterAddress() )
   {
      DIA_TR_INF( "Received cancel message for a different tester address" );

      return DIA_E_NOT_AVAILABLE;
   }

   if( nullptr != this->m_pFSM )
   {
      m_pFSM->acceptEvent( dia_MultipleReadFSM::evCancel, nullptr );

      return DIA_SUCCESS;
   }

   return DIA_FAILED;
}

// -------------------------------------------------------------------------

uint16_t MultipleReadDataByIDHandler::getActiveTesterAddress() const
{
   DIA_TR_SCOPE();

   uint64_t activeTesterAddress { 0U };

   if( ( nullptr == m_activeMessageBuffer_sp ) || ( DIA_SUCCESS != m_activeMessageBuffer_sp->getPropertyUInt64( "TesterAddress", activeTesterAddress ) ) )
   {
      DIA_TR_WRN( "Failed to get TesterAddress from m_activeMessageBuffer_sp" );
   }

   // coverity[autosar_cpp14_a4_7_1_violation] testerAddress never stores a value larger than uint16
   return static_cast<uint16_t>( activeTesterAddress );
}

// -------------------------------------------------------------------------

} // namespace engine

} // namespace dia
