/*!
 * \file
 *
 * \brief      Configuration for a server engine
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include <dia_EngineUds.h>
//#include "dia_EngineUds.h"

// C++ standard library headers
#include <string>

// 3rd library headers

// project headers
#include <dia_core.h>

#include "dia_IConversationListener.h"
#include "dia_SessionController.h"
#include "dia_EngineManager.h"
#include "dia_EngineServer.h"
#include "dia_ServiceDispatcher.h"
#include "dia_MessageBufferUDS.h"
#include <dia_ThreadMonitor.h>
#include <dia_defsProps.h>
#include <dia_PropertyManager.h>
#include <dia_Queue.h>
#include <dia_InterfaceManager.h>
#include <dia_SecurityManager.h>
#include <dia_EngineBodyUDS.h>
#include <dia_ConfigurationManager.h>

#include <dia_defsUds.h>
#include <dia_MessageBufferUDSWrapper.h>
#include <dia_Profiler.h>

namespace dia {

namespace engine {

// static const attributes
const std::string EngineUds::s_threadName = "DIA_UDS-Worker";

constexpr uint16_t UDS_REQUEST_QUEUE_SIZE = 100U;

t_EngineUdsFP g_getInstanceOfEngineUdsFP;
t_voidFP      g_releaseInstanceOfEngineUdsFP;

void setEngineUdsFunctionPointers
(
   t_EngineUdsFP getInstanceOfEngineUds,
   t_voidFP      releaseInstanceOfEngineUds
)
{
   g_getInstanceOfEngineUdsFP     = getInstanceOfEngineUds;
   g_releaseInstanceOfEngineUdsFP = releaseInstanceOfEngineUds;
}

EngineUds::EngineUds( const char* f_pName, EngineServerConfiguration& f_Config )
   : ukernel::Object(),
     ukernel::Listener(),
     EngineServer( f_pName, f_Config ),
     engine::DiagSession(),
     ukernel::MessageHandler()
{
   m_conversationManager_sp = std::make_shared<ConversationManager>( getInstanceId(), "TheOneAndOnlyConversationManagerInstance" );
}

// -----------------------------------------------------------------------------

tDiaResult EngineUds::setup()
{
   DIA_TR_SCOPE();
   EngineServer::setup();

   // create the state machine object
   m_body_p = EngineBodyUDS::getInstance();

   if( nullptr != m_body_p )
   {
      m_body_p->vInit();
   }

   if( nullptr == m_conversationManager_sp )
   {
      DIA_TR_ERR( "m_conversationManager_sp is nullptr" );

      return DIA_E_INVALID_POINTER;
   }
   else if( DIA_SUCCESS != m_conversationManager_sp->setup() )
   {
      DIA_TR_ERR( "ConversationManager.setup() failed, so return DIA_FAILED." );

      return DIA_FAILED;
   }
   else
   {
      DIA_TR_INF( "returned DIA_SUCCESS" );
   }

   if( DIA_SUCCESS != ukernel::ConfigurationManagerHelper::readConfigValue( { "UDS", "Engine" }, "MaxTimeWaitConfAndQuit", m_maxTimeWaitConfAndQuit ) )
   {
      DIA_TR_INF( "No 'MaxTimeWaitConfAndQuit' configuration item provided." );
   }
   DIA_TR_INF( "MaxTimeWaitConfAndQuit == %u", m_maxTimeWaitConfAndQuit );

   if( DIA_SUCCESS != ukernel::ConfigurationManagerHelper::readConfigValue( { "UDS", "Engine" }, "MaxTimeValidationAndConfirmation", m_maxTimeValidationAndConfirmation ) )
   {
      DIA_TR_INF( "No 'MaxTimeValidationAndConfirmation' configuration item provided." );
   }
   DIA_TR_INF( "MaxTimeValidationAndConfirmation == %u", m_maxTimeValidationAndConfirmation );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

tDiaResult EngineUds::tearDown()
{
   DIA_TR_SCOPE();

   if( nullptr == m_conversationManager_sp )
   {
      DIA_TR_ERR( "m_conversationManager_sp is nullptr" );

      return DIA_E_INVALID_POINTER;
   }
   else if( DIA_SUCCESS != m_conversationManager_sp->tearDown() )
   {
      DIA_TR_ERR( "ConversationManager.tearDown() failed." );

      return DIA_FAILED;
   }
   else
   {
      EngineBodyUDS::deleteInstance();
   }

   return DIA_SUCCESS;
}

EngineUds::~EngineUds()
{
   m_body_p = nullptr;
}

tDiaResult EngineUds::postEvent( ukernel::Event* f_pEvent )
{
   DIA_TR_SCOPE();

   vEmit( f_pEvent );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

MessageBufferUDS& EngineUds::oDiagMsgBuffer() const
{
   DIA_TR_SCOPE();

   // Declare pointer to UDS Msg Buffer
   MessageBufferUDS* diagMsgBufferUds_p { nullptr };

   // check for Null pointer
   if( nullptr != m_diagMsgBuffer_p )
   {
      DIA_DBG_TR_INF( "m_poDiagMsgBuffer is not nullptr" );

      // Not Null so perform the cast
      diagMsgBufferUds_p = static_cast<MessageBufferUDS*>( m_diagMsgBuffer_p );
   }

   if( nullptr == diagMsgBufferUds_p )
   {
      DIA_TR_FAT( "poDiagMsgBufferUds is nullptr" );
      DIA_ASSERT_ALWAYS();
      // this code should never execute and it's here to get round a lint warning
      // a better solution would be to change the function to return a pointer
      // but there are 3100 references in about 200 files so let's do it this way
      // anyone offended by this solution is free edit the 3000 references
      static MessageBufferUDS s_diagMsgBufferUds( nullptr, 0, nullptr );

      return s_diagMsgBufferUds;
   }

   return *diagMsgBufferUds_p;
}

// ----------------------------------------------------------------------------


const MessageBufferUDS* EngineUds::poUdsMsgBuffer() const
{
   DIA_TR_SCOPE();

   // dynamic cast will automatically return 0 if downcast fails

   // no need to explicitly check null-ness of poDiagMsgBuffer
   return static_cast<const MessageBufferUDS*>( m_diagMsgBuffer_p );
}

// ----------------------------------------------------------------------------

void EngineUds::vLookupSrvcHandler() const
{
   DIA_TR_SCOPE();

   // access was granted or the decision has to be taken in the service handler

   // try to find the handler in the map based repository

   EngineManager* engineMgr_p { getInstanceOfEngineManager() };

   if( nullptr != engineMgr_p )
   {
      EngineServer* engine_p { nullptr };

      if( ( DIA_SUCCESS == engineMgr_p->queryEngineServer( m_engineId, &engine_p ) ) && ( nullptr != engine_p ) )
      {
         // get dispatcher of active Session
         ServiceDispatcher* actSessionDispatcher_p { engine_p->getDispatcher() };

         if( ( nullptr != actSessionDispatcher_p ) && ( nullptr != m_diagMsgBuffer_p ) )
         {
            tDiaResult lookupResult { actSessionDispatcher_p->lookup( oDiagMsgBuffer() ) };

            if( DIA_SUCCESS != lookupResult )
            {
               // --- get all dispatchers if the message is internal and flag no validation is set
               // --- check return value and if failed try next handler
               if( oDiagMsgBuffer().isInternal() && oDiagMsgBuffer().isValidationSuppressed() )
               {
                  std::vector<ServiceDispatcher*> dispatcherList { engine_p->getDispatchers() };

                  // search for a dispatcher in other sessions but stop on first occurrence
                  for( auto& item : dispatcherList )
                  {
                     DIA_TR_INF( "Testing %u", item->getID() );

                     tDiaResult lookupResultLoop { item->lookup( oDiagMsgBuffer() ) };

                     if( DIA_SUCCESS == lookupResultLoop )
                     {
                        DIA_TR_WRN( "Got the correct session :)" );
                        break;
                     }
                  }
               }
               else
               {
                  DIA_TR_INF( " pActSessionDispatcher->lookup failed" );
               }
            }
         }
      }
   }
}

// ----------------------------------------------------------------------------

void EngineUds::vNullResponse( MessageBuffer const* const /*f_msgBuffer_p*/ )
{
   DIA_TR_SCOPE();

   auto               engineMgr_p = engine::getInstanceOfEngineManager();
   engine::EngineUds* engineUds_p { nullptr };

   if( ( nullptr != engineMgr_p ) && ( DIA_SUCCESS == engineMgr_p->queryEngineUdsServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engineUds_p ) ) && ( nullptr != engineUds_p ) )
   {
      // here we know that everything is fine with the configuration, so we can stop the timer
      tDiaResult const result { engineUds_p->stopTimer() };

      if( DIA_SUCCESS != result )
      {
         DIA_TR_ERR( "setTime() failed" );
      }
      // post message to the session queue
      engineUds_p->vEmit( new ukernel::EventConfTxOk() );
   }
}

//----------------------------------------------------------------------------

void EngineUds::onDiagnosisResponse( engine::MessageBuffer const* const f_msgBuffer_p )
{
   DIA_TR_SCOPE();

   if( nullptr == f_msgBuffer_p )
   {
      DIA_TR_WRN( " f_pMsgBuffer is a nullptr" );

      return;
   }

   auto               engineMgr_p = engine::getInstanceOfEngineManager();
   engine::EngineUds* engineUds_p { nullptr };

   if( nullptr != engineMgr_p )
   {
      engineMgr_p->queryEngineUdsServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engineUds_p );
   }
   else
   {
      DIA_TR_WRN( "engineMgr_p is nullptr." );
   }

   if( nullptr == engineUds_p )
   {
      DIA_TR_WRN( " Unable to get pointer to UDS engine" );

      return;
   }

   std::shared_ptr<ukernel::Message> const message_sp { f_msgBuffer_p->getMessage() };
   std::shared_ptr<ukernel::Message>       messageTx_sp { nullptr };

   if( nullptr == message_sp )
   {
      DIA_TR_WRN( "message_sp is nullptr" );

      return;
   }

   // we create a copy of the RX message first, add meta-info and then assign the data to be sent
   messageTx_sp = std::make_shared<ukernel::Message>( message_sp );

   messageTx_sp->assignData( f_msgBuffer_p->makeShared() );

   DIA_TR_INF( "Is message internal: %s", messageTx_sp->isInternal() ? "yes" : "no" );

   if( messageTx_sp->isInternal() )
   {
      // here we know that everything is fine with the configuration, so we can stop the timer
      (void) engineUds_p->stopTimer();
   }

   // for session control responses we need to attach additional timing information. if no timing information is
   // attached P2 timing will use default values.
   if( ( messageTx_sp->size() > 1U ) && ( messageTx_sp->getDataU8( 0U ) == uint8_t( 0x50U ) ) )
   {
      EngineServer* engineServer_p { nullptr };

      if( ( engineMgr_p->queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engineServer_p ) == DIA_SUCCESS ) && ( nullptr != engineServer_p ) )
      {
         Session* session_p { nullptr };
         //! we are sending a positive response for session control. 2nd byte represents the diagnostic session ID
         auto sessionID = messageTx_sp->getDataU8( 1U );

         if( ( nullptr != engineServer_p->getSessionController() ) && ( DIA_SUCCESS == engineServer_p->getSessionController()->querySession( &session_p, sessionID ) ) && ( nullptr != session_p ) )
         {
            auto     sessionTimingParameters = session_p->getSessionTimingParameter();
            uint64_t testerAddress { 0U };

            if( DIA_SUCCESS != messageTx_sp->getPropertyUInt64( static_cast<std::string>( "TesterAddress" ), testerAddress ) )
            {
               DIA_TR_WRN( "Cannot get TesterAddress from Message" );

               return;
            }

            auto conversationManager_sp { engineUds_p->getConversationManager() };

            if( nullptr != conversationManager_sp )
            {
               auto conversation_sp { conversationManager_sp->getConversation( testerAddress ) };

               if( nullptr != conversation_sp )
               {
                  conversation_sp->setUpdateP2Timing( sessionTimingParameters.getP2ValueReducedByThreshold(), sessionTimingParameters.getP2ExtValueReducedByThreshold() );
               }
               else
               {
                  DIA_TR_WRN( "Cannot find a conversation assigned to tester 0x%x", testerAddress );
               }
            }
            else
            {
               DIA_TR_ERR( "ConversationManager is nullptr" );
            }
         }
         else if( nullptr != session_p )
         {
            DIA_TR_ERR( "Unable to attach session timing information (ID = 0x02x)", session_p->getID() );
         }
         else
         {
            DIA_TR_ERR( "Unable to attach session timing information because session_p is nullptr" );
         }
      }
   }

   if( nullptr != engineUds_p->m_commChannel_p )
   {
      bool const needToSuppressResponse = f_msgBuffer_p->needToSuppressResponse();
      DIA_TR_INF( "needToSuppressResponse: %s", ( needToSuppressResponse ) ? "yes" : "no" );

      // in case the response is to be suppressed, send evConfTxOk to UDS engine by calling EngineUds::vNullResponse, but nevertheless
      // we need to provide this information to the communication channel as well, as the communication channel itself might have some
      // business logic that needs to be triggered
      messageTx_sp->setPropertyBool( static_cast<std::string>( "SuppressResponse" ), needToSuppressResponse );

      (void) engineUds_p->m_commChannel_p->sendAsync(
         0 /*uid*/,
         messageTx_sp,
         [engineUds_p] ( const std::shared_ptr<ukernel::Message> msgAck, tDiaResult ack, uint16_t testerAddress ) -> tDiaResult
            {
               return engineUds_p->onDiagnosticResponseACK( msgAck, ack, testerAddress );
            }
         );
   }
   else
   {
      DIA_TR_WRN( " No pointer to communication channel or messageTx_sp is nullptr" );
   }
}

// ----------------------------------------------------------------------------

void EngineUds::vEmit( ukernel::Event* event_p ) const
{
   DIA_TR_SCOPE();

   if( nullptr == event_p )
   {
      return;
   }

   uint16_t testerAddress { 0U };

   if( ukernel::event::tenEventId::enEvIdReqRx == event_p->getEventID() )
   {
      EventReqRx* eventReqRx_p { reinterpret_cast<EventReqRx*>( event_p ) };

      if( nullptr != eventReqRx_p->poMsgBuffer() )
      {
         testerAddress = eventReqRx_p->poMsgBuffer()->getTesterAddress();
      }
   }

   DIA_TR_INF( "Event id=%d, name='%s', testerAddress=0x%x", event_p->getEventID(), event_p->getName(), testerAddress );

   // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
   auto engineManager_p = engine::getInstanceOfEngineManager();

   if( nullptr != engineManager_p )
   {
      // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
      auto myEvent = std::make_shared<ukernel::Event>(
         std::string( "EV_UDS_WORKER_PROCESS_EVENT" ),
         [this, event_p]() mutable
            {
               DIA_TR_LAMBDA_INF( "UDS_WORKER (InstanceID: %u): PROCESS EVENT", this->getInstanceId() );
               DIA_TR_LAMBDA_INF( "Accept Event Id=%d, name='%s' size=%d", event_p->getEventID(), event_p->getName(), sizeof( ukernel::Event* ) );

               bool needToDestroy { true };

               if( ( event_p->getEventID() == ukernel::event::tenEventId::enEvIdReqRx ) || ( event_p->getEventID() == ukernel::event::tenEventId::enEvIdIntMsgRx ) )
               {
                  needToDestroy = false;
               }

               if( nullptr != this->m_body_p )
               {
                  DIA_TR_LAMBDA_INF( "Forward Message to FSM ..." );
                  this->m_body_p->vAcceptEvent( *event_p );
                  DIA_TR_LAMBDA_INF( "Message Processed !!" );
               }

               if( needToDestroy )
               {
                  // enEvIdReqRx and enEvIdIntMsgRx events are handled separately, because they might get deferred
                  delete event_p;
                  event_p = nullptr;
               }
            }
         );
      engineManager_p->postEvent( testerAddress, myEvent );
   }
}

// ----------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
tDiaResult EngineUds::onDiagnosticRequestStartOfReception( std::shared_ptr<ukernel::Message> f_message_sp ) const
{
   DIA_TR_SCOPE();
   tDiaResult retVal { DIA_SUCCESS };

   // Notify ConversationManager
   if( nullptr != m_conversationManager_sp )
   {
      retVal = m_conversationManager_sp->postDiagnosticRequestStartOfReception( f_message_sp );
      DIA_TR_INF( "postDiagnosticRequestStartOfReception returned %u", retVal );
   }
   else
   {
      DIA_TR_ERR( "m_conversationManager_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult EngineUds::onDiagnosticRequest( std::shared_ptr<ukernel::Message> f_message_sp )
{
   if( nullptr == f_message_sp )
   {
      DIA_TR_WRN( "f_message_sp is nullptr." );

      return DIA_E_INVALID_POINTER;
   }

   tDiaResult retVal { DIA_SUCCESS };

   // Notify ConversationManager
   if( nullptr != m_conversationManager_sp )
   {
      m_conversationManager_sp->postDiagnosticRequest( f_message_sp );
   }
   else
   {
      DIA_TR_ERR( "m_conversationManager_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

// ----------------------------------------------------------------------------

tDiaResult EngineUds::startDiagnosticRequest( std::shared_ptr<ukernel::Message> f_message_sp )
{
   DIA_TR_SCOPE();

   if( nullptr == f_message_sp )
   {
      return DIA_E_INVALID_POINTER;
   }

//   DIA_TR_MIN("UDS-Engine: UDS msg RX: Length: %d Data: %s", f_Length, ukernel::utils::bin2str(f_Data,f_Length,' ', ukernel::utils::defaultMaxNumberOfBytesToBeTraced).c_str());
//   DIA_TRC_QNX_EVENT(DIA_TRC_QNX_EVENT_RXINDICATION, "CommChannelDoIP::vRxIndication");

   tDiaResult retCode { iterateThroughHandlers( f_message_sp ) };

   if( DIA_E_NOT_AVAILABLE == retCode )
   {
      DIA_TR_INF( "No handler in the chain of responsibility has handled the message. post message to the UDS worker thread's queue" );

      /*lint -save -e429 Lifetime is controlled by FSM of diagnostic engine (it is deleted by DiagSessionUds)*/
      auto pMsgBufferUDS = new MessageBufferUDS( f_message_sp, EngineUds::onDiagnosisResponse );

      DIA_TR_INF( "Request-Mnemonics: %s ", MessageBufferUDSWrapper( pMsgBufferUDS ).getTranslation() );

      if( MessageBufferUDSWrapper( pMsgBufferUDS ).getTranslation() == "DSC 0x03" )
      {
         DIA_METERING_POINT( dia::ukernel::METERPT_HANDLE_UDS_REQUEST_ON_DIAG_REQUEST, METERPT_UDS_REQUEST_NAME_DSC );
      }

      vEmit( new EventReqRx( pMsgBufferUDS ) );
   }
   else if( DIA_SUCCESS != retCode ) // delete MsgBuffer when handleResult is not successful, when successful, the msgBuffer is used further
   {
      DIA_TR_WRN( "Failure detected while handling incoming request. Stop processing." );
   }
   else
   {
      DIA_TR_INF( "DIA_SUCCESS" );
   }

   return retCode;
}

// ----------------------------------------------------------------------------

tDiaResult EngineUds::onDiagnosticResponseACK( std::shared_ptr<ukernel::Message> const f_messageAck_sp, tDiaResult f_ack, uint16_t f_testerAddress )
{
   DIA_TR_SCOPE();

   tDiaResult retVal { DIA_SUCCESS };

   if( nullptr != m_conversationManager_sp )
   {
      // Notify ConversationManager
      retVal = m_conversationManager_sp->handleDiagnosticResponseACK( f_messageAck_sp, f_ack, f_testerAddress );
   }
   else
   {
      DIA_TR_ERR( "m_conversationManager_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   if( DIA_SUCCESS == f_ack )
   {
      vEmit( new ukernel::EventConfTxOk() );
   }
   else
   {
      vEmit( new ukernel::EventConfTxNotOk() );
   }

   return retVal;
}

tDiaResult EngineUds::onCommChannelNotification( udd::udd_IDriver::eNotification f_info, uint16_t f_testerAddress, std::shared_ptr<ukernel::Message> f_message_sp )
{
   DIA_TR_SCOPE();

   tDiaResult retVal { DIA_SUCCESS };

   if( nullptr != m_conversationManager_sp )
   {
      // Notify ConversationManager
      retVal = m_conversationManager_sp->handleCommChannelNotification( f_info, f_testerAddress, f_message_sp );
   }
   else
   {
      DIA_TR_ERR( "m_conversationManager_sp is nullptr" );
      retVal = DIA_E_INVALID_POINTER;
   }

   return retVal;
}

bool EngineUds::resetSessionToDefault( uint16_t const f_testerAddress, uint8_t const f_testerPriority )
{
   DIA_TR_SCOPE();

   return setDefaultSession( f_testerAddress, f_testerPriority );
}

tDiaResult EngineUds::cancelDiagnosticRequest( uint16_t const f_testerAddress )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "f_testerAddress=0x%x", f_testerAddress );

   // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
   auto engineManager_p = engine::getInstanceOfEngineManager();

   if( nullptr == engineManager_p )
   {
      DIA_TR_WRN( "engineManager_p is nullptr." );

      return DIA_E_INVALID_POINTER;
   }

   tDiaResult retCode { DIA_SUCCESS };

   if( 0U != f_testerAddress )
   {
      retCode = engineManager_p->removeAllEventsFromQueue( f_testerAddress );
   }

   if( ( 0U == f_testerAddress ) || ( DIA_E_NOT_FOUND == retCode ) )
   {
      retCode = iterateHandlersForCancellation( f_testerAddress );

      if( DIA_E_NOT_AVAILABLE == retCode )
      {
         vEmit( new ukernel::EventCancel( f_testerAddress ) );
      }
   }

   return retCode;
}

void EngineUds::sendInternalResponse( std::shared_ptr<ukernel::Message> f_message_sp, std::shared_ptr<std::vector<uint8_t>> f_response_sp )
{
   DIA_TR_SCOPE();

   if( nullptr == f_message_sp )
   {
      DIA_TR_WRN( "f_message_sp is nullptr." );

      return;
   }

   if( nullptr == f_response_sp )
   {
      DIA_TR_WRN( "f_response_sp is nullptr." );

      return;
   }

   uint64_t testerAddress { 0U };

   if( DIA_SUCCESS != f_message_sp->getPropertyUInt64( "TesterAddress", testerAddress ) )
   {
      DIA_TR_WRN( "Cannot get TesterAddress from Message" );

      return;
   }

   if( nullptr != m_commChannel_p )
   {
      // create copy of message to avoid racing effects
      // Hint: This constructor does not copy the data element. Instead the data element will be filled with the content of f_response_sp.
      // This makes this operation more performant.
      std::shared_ptr<ukernel::Message> messageTx_sp { std::make_shared<ukernel::Message>( f_message_sp, f_response_sp ) };

      messageTx_sp->setPropertyBool( "CallingSendInternalResponse", true );
      (void) m_commChannel_p->sendAsync( 0 /*uid*/, messageTx_sp, nullptr );
   }
   else
   {
      DIA_TR_WRN( "Unable to send response! No CommChannel available" );
   }
}

bool EngineUds::setDefaultSession( uint16_t const f_testerAddress, uint8_t const f_testerPriority )
{
   DIA_TR_SCOPE();

   bool          needToSend { true };
   EngineServer* engineServer_p { nullptr };
   bool          sendEvent { false };

   // check: if we are in default session we can skip the session change
   auto engineMgr_p = getInstanceOfEngineManager();

   if( nullptr != engineMgr_p )
   {
      if( ( engineMgr_p->queryEngineServer( DIA_UID_ENGINE_CUSTOMER_UDS, &engineServer_p ) == DIA_SUCCESS ) && ( nullptr != engineServer_p ) )
      {
         auto session_p { engineServer_p->getActiveSession() };

         if( nullptr != session_p )
         {
            if( ( getDefaultSessionId() == session_p->getID() ) )
            {
               needToSend = false;
            }
            DIA_TR_INF( "needToSend = %d", needToSend );
         }
      }
   }

   if( true == needToSend )
   {
      std::vector<uint8_t> udsMsg = { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, getDefaultSessionId() };
      DIA_TR_INF( "Switching to default session 0x%02x", udsMsg[1] );
      auto message_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( udsMsg ) );

      message_sp->setProtocol( "UDS" );
      message_sp->setInternal();
      message_sp->setSuppressValidation( true );
      message_sp->setPropertyUInt64( "TesterAddress", static_cast<uint64_t>( f_testerAddress ) );
      message_sp->setPropertyUInt64( "TesterPriority", static_cast<uint64_t>( f_testerPriority ) );

      //message_sp->setPropertyUInt64( "MaximumMessageLength", m_pConversationManager->getConversation()->getMaximumMessageLength()); // Not needed since this is an internal message
      auto msgBufferUds_p = new MessageBufferUDS( message_sp, EngineUds::onDiagnosisResponse );

      // create and send a ReqRx event to uds engine
      vEmit( new EventReqRx( msgBufferUds_p ) );
      vEmit( new ukernel::EventIdle() );
      sendEvent = true;
   }

   return sendEvent;
}

tDiaResult EngineUds::setEngine( Engine* engine_p )
{
   DIA_TR_SCOPE();
   tDiaResult res { DIA_FAILED };

   if( nullptr != m_body_p )
   {
      m_body_p->setEngine( engine_p );
      res = DIA_SUCCESS;
   }

   return res;
}

} // namespace engine

} // namespace dia
