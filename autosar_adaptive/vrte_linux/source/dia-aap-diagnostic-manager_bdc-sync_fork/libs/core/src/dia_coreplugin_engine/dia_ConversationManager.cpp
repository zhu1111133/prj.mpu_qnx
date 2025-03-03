/*!
 * \file
 *
 * \brief      Contains the class dia::ConversationManager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <dia_ConfigurationManager.h>
#include <dia_SecurityManager.h>
#include "dia_ConversationManager.h"
#include "dia_EngineUds.h"
#include "dia_EngineManager.h"
#include "dia_EngineServer.h"
#include "dia_Session.h"
#include "dia_IConversationListener.h"
#include "dia_SessionController.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace engine {

constexpr uint8_t TESTER_PRESENT_REQUEST_LENGTH_MIN { 2U }; //Tester Present request length SID + Subfunc

//-----------------------------------------------------------------------------

ConversationManager::ConversationManager( UID f_diagSessionInstanceId, std::string const& f_name )
   : ukernel::Object(),
     ukernel::Listener(),
     ukernel::ObjectWithUID( f_name ),
     ActiveObject( "DIA@CONVMGR#" + std::to_string( f_diagSessionInstanceId ) ),
     ukernel::ITimerListener(),
     ISessionListener(),
     dia_ConversationManagerFSM::FsmBehaviour()
{
   DIA_TR_SCOPE();

   (void) setResponseOnSecondDeclinedRequest();

   // Note that when supporting multiple Conversations, make the following objects multiple.
   m_pConversation = std::make_shared<Conversation>( "TheOneAndOnlyConversationInstance" );
   // Note that m_pConversationSessionListener is already added as listener to the SessionController by calling the following constructor
   m_pConversationSessionListener = std::make_shared<ConversationSessionListener>( "EngineConversationSessionListener" );

   ukernel::assignNotifier<IConversationListener, IConversationNotifier>();

   m_diagSessionInstanceId = f_diagSessionInstanceId;
}

//-----------------------------------------------------------------------------

ConversationManager::~ConversationManager()
{
   DIA_TR_SCOPE();

   EngineServer* engine_p { nullptr };

   auto instanceOfEngineManager_p { getInstanceOfEngineManager() };

   if( nullptr != instanceOfEngineManager_p )
   {
      if( ( DIA_SUCCESS == instanceOfEngineManager_p->queryEngineServer( DIA_UID_ENGINE_CUSTOMER_UDS, &engine_p ) ) && ( nullptr != engine_p ) )
      {
         if( nullptr != engine_p->getSessionController() )
         {
            if( DIA_SUCCESS != engine_p->getSessionController()->removeListener( m_pConversationSessionListener.get() ) )
            {
               DIA_TR_WRN( "removeListener for Conversation failed" );
            }
         }
         else
         {
            DIA_TR_WRN( "SessionController is a nullptr." );
         }
      }
   }
   else
   {
      DIA_TR_WRN( "instanceOfEngineManager_p is a nullptr." );
   }
}

//-----------------------------------------------------------------------------

tDiaResult ConversationManager::setup()
{
   DIA_TR_SCOPE();

   // we setup the engine object only once
   if( m_isSetupDone )
   {
      DIA_TR_INF( "Already set up. Returning ..." );

      return DIA_SUCCESS;
   }

   security::ISecurityManager* interface_p { nullptr };

   DIA_TR_INF( "Processing: queryInterface ..." );

   if( ( DIA_SUCCESS == ukernel::queryInterface<security::ISecurityManager>( &interface_p, m_diagSessionInstanceId ) ) && ( nullptr != interface_p ) )
   {
      DIA_TR_INF( "Processing: queryInterface done." );

      if( DIA_SUCCESS != interface_p->addListener( m_pConversation ) )
      {
         DIA_TR_ERR( "Processing: Interface->addListener failed." );

         return DIA_FAILED;
      }
   }
   else
   {
      DIA_TR_ERR( "Processing: queryInterface failed." );

      return DIA_FAILED;
   }

   if( DIA_SUCCESS != m_pConversation->setup() )
   {
      DIA_TR_ERR( "Conversation.setup() failed, so return DIA_FAILED." );

      return DIA_FAILED;
   }

   // create the state machine object
   if( !( dia_ConversationManagerFSM::Fsm::createFSM( &m_pFSM, this ) ) )
   {
      DIA_TR_ERR( "State machine initialization failed" );

      return DIA_FAILED;
   }

   //
   // create message queue
   //
   m_pMsgQueue = new ukernel::Queue<std::shared_ptr<ukernel::Event>>( "CONVERSATIONMGR_Q", 100 );

   if( ( nullptr == m_pMsgQueue ) || ( DIA_SUCCESS != m_pMsgQueue->open() ) )
   {
      DIA_TR_ERR( "Could not create/open Message-Queue!" );

      return DIA_FAILED;
   }

   // install trace callbacks
   m_pFSM->setOnProcessEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "ConversationManager-FSM: process event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_pFSM->setOnDeferEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "ConversationManager-FSM: defer event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_pFSM->setOnTriggerEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "ConversationManager-FSM: trigger event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );

   // Try to overwrite default thread prio and scheduler policy by values from ConfigItem
   //  - if no values are provided we will use default values defined for all threads
   ukernel::ConfigurationManager const* const pConfigurationManager { ukernel::getInstanceOfConfigurationManager() };

   // Path to ConfigItem
   std::vector<std::string> searchPathMemoryConfig { "UDS", "ConversationManager", "Thread" };

   // query configuration item
   auto const threadInfo_ConfigItem { pConfigurationManager->queryConfigurationItem( searchPathMemoryConfig ) };

   int32_t threadPrio { DIA_DEFAULT_THREAD_PRIORITY };    //!< Priority  which shall be used for thread creation step (can be overwritten via ConfigItem)
   int32_t threadSched { DIA_DEFAULT_THREAD_SCHEDULER };  //!< Scheduler which shall be used for thread creation step (can be overwritten via ConfigItem)

   if( nullptr != threadInfo_ConfigItem )
   {
      threadInfo_ConfigItem->getAttributeByID( "Priority", threadPrio );
      DIA_TR_INF( "Thread Priority  == %d", threadPrio );
      threadInfo_ConfigItem->getAttributeByID( "Scheduler", threadSched );
      DIA_TR_INF( "Thread Scheduler == %d", threadSched );
   }

   m_isSetupDone = true;

   return startThread( threadPrio, threadSched );
}

//-----------------------------------------------------------------------------

tDiaResult ConversationManager::tearDown()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   // close MessageQueue
   if( nullptr != m_pMsgQueue )
   {
      m_pMsgQueue->addElement( nullptr );
      this->join();

      (void) m_pMsgQueue->close();
      delete m_pMsgQueue;
   }
   m_pMsgQueue = nullptr;

   (void) m_pConversation->tearDown();

   security::ISecurityManager* interface_p { nullptr };

   DIA_TR_INF( "Processing: queryInterface ..." );

   if( ( DIA_SUCCESS == ukernel::queryInterface<security::ISecurityManager>( &interface_p, m_diagSessionInstanceId ) ) && ( nullptr != interface_p ) )
   {
      DIA_TR_INF( "Processing: queryInterface done." );

      if( DIA_SUCCESS != interface_p->removeListener( m_pConversation ) )
      {
         DIA_TR_ERR( "Processing: Interface->removeListener failed." );

         retCode = DIA_FAILED;
      }
   }
   else
   {
      DIA_TR_ERR( "Processing: queryInterface failed." );

      retCode = DIA_FAILED;
   }

   return retCode;
}

//-----------------------------------------------------------------------------

void ConversationManager::postDiagnosticRequestStartOfReception( std::shared_ptr<ukernel::Message>& /*f_msg_sp*/ ) const
{
   DIA_TR_SCOPE();

   if( nullptr == m_pConversation )
   {
      DIA_TR_ERR( "m_pConversation is nullptr." );

      return;
   }

   m_pConversation->postReceptionStartEvent();
}

//-----------------------------------------------------------------------------

void ConversationManager::postDiagnosticRequest( std::shared_ptr<ukernel::Message> f_msg_sp )
{
   DIA_TR_SCOPE();

   auto event_sp =
      std::make_shared<ukernel::Event>(
         std::string( "EV_CONVERSATION_MANAGER_EVENT" ),
         [this, f_msg_sp]
         {
            (void) this->handleDiagnosticRequest( f_msg_sp );
         }
         );

   (void) postEvent( event_sp );
}

//-----------------------------------------------------------------------------

void ConversationManager::postDeactivateConversationEvent()
{
   DIA_TR_SCOPE();

   auto event_sp =
      std::make_shared<ukernel::Event>(
         std::string( "EV_CONVERSATION_MANAGER_FSM_EVENT" ),
         [this]()
         {
            if( nullptr != this->m_pFSM )
            {
               this->m_pFSM->acceptEvent( dia_ConversationManagerFSM::evDeactivateConversation, nullptr );
            }
         }
         );

   (void) postEvent( event_sp );
}

//-----------------------------------------------------------------------------

tDiaResult ConversationManager::handleDiagnosticRequest( std::shared_ptr<ukernel::Message> f_msg_sp )
{
   DIA_TR_SCOPE();

   if( nullptr == m_pConversation )
   {
      DIA_TR_ERR( "m_pConversation is nullptr." );

      return DIA_FAILED;
   }

   if( nullptr == f_msg_sp )
   {
      DIA_TR_ERR( "f_msg_sp is nullptr." );

      return DIA_E_INVALID_POINTER;
   }

   // handle TesterPresent
   tDiaResult retCode { handleTesterPresentMessage( f_msg_sp ) };

   if( DIA_E_NOT_AVAILABLE == retCode )
   {
      postReceivedRequestEvent( f_msg_sp );
      retCode = DIA_SUCCESS;
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult ConversationManager::handleDiagnosticResponseACK( const std::shared_ptr<ukernel::Message> /*f_msg_pAck*/, tDiaResult /*f_Ack*/, uint16_t /*f_testerAddress*/ )
{
   DIA_TR_SCOPE();

   if( nullptr == m_pConversation )
   {
      DIA_TR_ERR( "m_pConversation is nullptr." );

      return DIA_FAILED;
   }

   bool    isSessionChange { m_pConversation->getSessionChangeIsActive() };
   uint8_t requestedSession { m_pConversation->getRequestedSession() };

   m_pConversation->checkUpdateP2Timing();
   m_pConversation->resetSessionChangeIsActive();

   if( isSessionChange )
   {
      if( m_IsSetDefaultSessionInternally )
      {
         m_IsSetDefaultSessionInternally = false;
         addSessionListener();
      }
      else
      {
         setNonDefaultSession( ( defsUds::DIA_C_U8_UDS_SESSION_DEFAULT != requestedSession ) ? true : false );
         postConversationUpdateEvent();
      }
   }

   resetRequestStatus();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult ConversationManager::handleCommChannelNotification( udd::udd_IDriver::eNotification f_info, uint16_t f_testerAddress, std::shared_ptr<ukernel::Message> f_msg_sp )
{
   DIA_TR_SCOPE();

   if( nullptr == m_pConversation )
   {
      DIA_TR_ERR( "m_pConversation is nullptr." );

      return DIA_FAILED;
   }

   if( m_pConversation->getRequestStatus() && m_pConversation->getTesterAddress() != f_testerAddress )
   {
      DIA_TR_INF( "Notification Tester has no Conversation. Conversation TesterAddress=0x%x Notification TesterAddress=0x%x", m_pConversation->getTesterAddress(), f_testerAddress );
   }
   else
   {
      switch( f_info )
      {
         case udd::udd_IDriver::eNotification::REQUEST_PROCESSED:
            DIA_TR_INF( "REQUEST_PROCESSED" );

            if( nullptr == f_msg_sp )
            {
               DIA_TR_ERR( "f_msg_sp is nullptr." );

               return DIA_E_INVALID_POINTER;
            }

            m_pConversation->setSessionChangeIsActive( f_msg_sp );

            if( false == f_msg_sp->isInternal() )
            {
               m_pConversation->postRequestProcessedEvent();
            }
            break;

         case udd::udd_IDriver::eNotification::IDLE:
            DIA_TR_INF( "IDLE" );
            m_pConversation->postIdleEvent();
            break;

         case udd::udd_IDriver::eNotification::RECEPTION_CANCELED:
            DIA_TR_INF( "RECEPTION_CANCELED" );
            m_pConversation->postReceptionCanceledEvent();
            break;

         default:
            DIA_TR_INF( "Not supported" );
            break;
      }
   }

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult ConversationManager::handleDeactivated()
{
   DIA_TR_SCOPE();

   const std::shared_ptr<ukernel::Message> msg_sp { m_pMsgWaitingForCancel };

   if( nullptr != msg_sp )
   {
      DIA_TR_INF( "m_pMsgWaitingForCancel is not nullptr. (Canceled)" );
      setWaitingForCancel( nullptr );
      postConversationCancelledEvent( msg_sp );
   }
   else
   {
      DIA_TR_INF( "m_pMsgWaitingForCancel is nullptr." );
      // nothing
   }

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult ConversationManager::handleTesterPresentMessage( std::shared_ptr<ukernel::Message> f_msg_sp )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_E_NOT_AVAILABLE };

   if( nullptr == f_msg_sp )
   {
      DIA_TR_ERR( "f_msg_sp is nullptr." );

      return DIA_E_INVALID_POINTER;
   }

   uint8_t const svcId { f_msg_sp->getDataU8( static_cast<uint32_t>( defsUds::DIA_C_U8_UDS_OFFSET_SID ) ) };

   uint64_t testerAddress { 0U };

   if( DIA_SUCCESS != f_msg_sp->getPropertyUInt64( "TesterAddress", testerAddress ) )
   {
      DIA_TR_ERR( "Cannot get TesterAddress from Message" );

      return DIA_FAILED;
   }
   DIA_TR_INF( "TesterAddress: 0x%x", testerAddress );

   if( defsUds::DIA_C_U8_UDS_SID_TESTER_PRESENT == svcId )
   {
      if( f_msg_sp->size() == static_cast<size_t>( TESTER_PRESENT_REQUEST_LENGTH_MIN ) )  //SID + SubFunc
      {
         uint8_t const subFunction { f_msg_sp->getDataU8( static_cast<uint32_t>( defsUds::DIA_C_U8_UDS_OFFSET_SUBFUNCTION ) ) };

         DIA_TR_INF( "SvcID: %02x / SubFct: %02x", svcId, subFunction );

         bool isFunctionalAddressed { false };
         f_msg_sp->getPropertyBool( "functional_addressed", isFunctionalAddressed );

         if( ( 0x80U == subFunction ) && isFunctionalAddressed )
         {
            DIA_TR_INF( "TP (keepalive, SPR) received" );
            DIA_TR_INF( "Conversation: RequestStatus=%d", m_pConversation->getRequestStatus() );
            DIA_TR_INF( "Conversation: TesterAddress=0x%x", m_pConversation->getTesterAddress() );

            if( testerAddress == m_pConversation->getTesterAddress() )
            {
               m_pConversation->postReceivedTPEvent( f_msg_sp );
            }
            else
            {
               DIA_TR_INF( "TP message is for other tester, Positive response suppressed." );
            }
            retCode = DIA_SUCCESS;
         }
      }

      if( DIA_SUCCESS != retCode )
      {
         DIA_TR_INF( "TP message has to be processed in Engine." );
         // At this point it is clear that no further handler has to be called and the message has to be
         // forwarded to dia_engine for further processing. Therefore returning DIA_E_NOT_AVAILABLE.
      }
   }

   return retCode;
}

//-----------------------------------------------------------------------------

void ConversationManager::vOnSessionChanged( uint8_t const f_newSessionId, uint8_t const /*f_oldSessionId*/ )
{
   DIA_TR_SCOPE();

   removeSessionListener();

   setNonDefaultSession( defsUds::DIA_C_U8_UDS_SESSION_DEFAULT != f_newSessionId );
   postConversationUpdateEvent();
}

//-----------------------------------------------------------------------------

void ConversationManager::addSessionListener()
{
   DIA_TR_SCOPE();
   EngineServer* engineServer_p { nullptr };

   if( ( DIA_SUCCESS == getInstanceOfEngineManager()->queryEngineServer( DIA_UID_ENGINE_CUSTOMER_UDS, &engineServer_p ) ) && ( nullptr != engineServer_p ) )
   {
      if( nullptr != engineServer_p->getSessionController() )
      {
         if( DIA_SUCCESS != engineServer_p->getSessionController()->addListener( this ) )
         {
            DIA_TR_ERR( "addListener failed." );
         }
      }
      else
      {
         DIA_TR_ERR( "getSessionController is nullptr." );
      }
   }
   else
   {
      DIA_TR_ERR( "engineServer_p is nullptr." );
   }
}

//-----------------------------------------------------------------------------

void ConversationManager::removeSessionListener()
{
   DIA_TR_SCOPE();
   EngineServer* engineServer_p { nullptr };

   if( ( DIA_SUCCESS == getInstanceOfEngineManager()->queryEngineServer( DIA_UID_ENGINE_CUSTOMER_UDS, &engineServer_p ) ) && ( nullptr != engineServer_p ) )
   {
      if( nullptr != engineServer_p->getSessionController() )
      {
         if( DIA_SUCCESS != engineServer_p->getSessionController()->removeListener( this ) )
         {
            DIA_TR_ERR( "removeListener failed." );
         }
      }
      else
      {
         DIA_TR_ERR( "getSessionController is nullptr." );
      }
   }
   else
   {
      DIA_TR_ERR( "engineServer_p is nullptr." );
   }
}

//-----------------------------------------------------------------------------

void ConversationManager::setWaitingForCancel( std::shared_ptr<ukernel::Message> f_msg_sp )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "Message=%p", f_msg_sp.get() );

   m_pMsgWaitingForCancel = f_msg_sp;
}

//-----------------------------------------------------------------------------

void ConversationManager::initializeEngineUds()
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

//-----------------------------------------------------------------------------

void ConversationManager::sendBusyRepeatWithCondition( std::shared_ptr<ukernel::Message> f_msg_sp )
{
   DIA_TR_SCOPE();

   if( nullptr == f_msg_sp )
   {
      DIA_TR_WRN( "f_msg_sp is nullptr." );

      return;
   }

   uint8_t sid { f_msg_sp->getDataU8( defsUds::DIA_C_U8_UDS_OFFSET_SID ) };

   if( m_IsResponseOnSecondDeclinedRequest )
   {
      initializeEngineUds();

      if( nullptr != m_engineUds_p )
      {
         DIA_TR_INF( "Send BusyRepeat because ResponseOnSecondDeclinedRequest is true." );
         auto                                  init        = { defsUds::DIA_C_U8_UDS_SID_NEGATIVE_RESPONSE, sid, defsUds::DIA_E_U8_UDS_BUSY_REPEAT };
         std::shared_ptr<std::vector<uint8_t>> response_sp = { std::make_shared<std::vector<uint8_t>>( init ) };

         m_engineUds_p->sendInternalResponse( f_msg_sp, response_sp );
      }
      else
      {
         DIA_TR_WRN( "m_engineUds_p is nullptr." );
      }
   }
   else
   {
      DIA_TR_INF( "No send BusyRepeat because ResponseOnSecondDeclinedRequest is false." );
   }
}

//-----------------------------------------------------------------------------

tDiaResult ConversationManager::setResponseOnSecondDeclinedRequest()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   // Get value from Config
   ukernel::ConfigurationManager* pConfigurationManager = ukernel::getInstanceOfConfigurationManager();
   // Extract the parameters from config
   std::vector<std::string> diagCommonPropsPath { "DCM", "DiagnosticCommonProps" };

   if( nullptr != pConfigurationManager )
   {
      auto diagCommonPropItems = pConfigurationManager->queryConfigurationItem( diagCommonPropsPath );

      if( nullptr != diagCommonPropItems )
      {
         bool attrValResponseOnRejected { true };

         // extract the values from ConfigTree and set it
         retCode = diagCommonPropItems->getAttributeByID( "responseOnSecondDeclinedRequest", attrValResponseOnRejected );

         if( DIA_SUCCESS == retCode )
         {
            m_IsResponseOnSecondDeclinedRequest = attrValResponseOnRejected;
            DIA_TR_INF( "m_IsResponseOnSecondDeclinedRequest: %d  ", m_IsResponseOnSecondDeclinedRequest );
         }
         else
         {
            DIA_TR_WRN( "Could not read value for m_IsResponseOnSecondDeclinedRequest." );
         }
      }
      else
      {
         DIA_TR_WRN( "diagCommonPropsPath is a nullptr." );
      }
   }
   else
   {
      DIA_TR_WRN( "ConfigurationManager is a nullptr." );
   }

   return retCode;
}

//-----------------------------------------------------------------------------

void ConversationManager::resetRequestStatus()
{
   DIA_TR_SCOPE();

   if( true == m_pConversation->getRequestStatus() )
   {
      m_pConversation->setRequestStatus( false );
      DIA_TR_INF( "set Conversation.RequestStatus to false." );
   }
   else
   {
      DIA_TR_INF( "Conversation.RequestStatus is already false." );
   }
}

//-----------------------------------------------------------------------------

void ConversationManager::setRequestStatus()
{
   DIA_TR_SCOPE();

   if( false == m_pConversation->getRequestStatus() )
   {
      m_pConversation->setRequestStatus( true );
      DIA_TR_INF( "set Conversation.RequestStatus to true." );
   }
   else
   {
      DIA_TR_INF( "Conversation.RequestStatus is already true." );
   }
}

//-----------------------------------------------------------------------------

void ConversationManager::postReceivedRequestEvent( std::shared_ptr<ukernel::Message> f_msg_sp )
{
   DIA_TR_SCOPE();

   ukernel::Message* msg_p { new ukernel::Message( f_msg_sp ) };
   auto              event_sp {
      std::make_shared<ukernel::Event>(
         std::string( "EV_CONVERSATION_MANAGER_FSM_EVENT" ),
         [this, msg_p]
            {
               if( nullptr != this->m_pFSM )
               {
                  this->m_pFSM->acceptEvent( dia_ConversationManagerFSM::evReceivedRequest, static_cast<void*>( msg_p ) );
               }
               // Note that ConversationManagerFSM has defer event, so can't delete msg_p here.
               // msg_p will be released when it was finished using.
            }
         )
   };

   (void) postEvent( event_sp );
}

//-----------------------------------------------------------------------------

void ConversationManager::postConversationUpdateEvent()
{
   DIA_TR_SCOPE();

   auto event_sp {
      std::make_shared<ukernel::Event>(
         std::string( "EV_CONVERSATION_MANAGER_FSM_EVENT" ),
         [this]()
            {
               if( nullptr != this->m_pFSM )
               {
                  this->m_pFSM->acceptEvent( dia_ConversationManagerFSM::evConversationUpdate, nullptr );
               }
            }
         )
   };

   (void) postEvent( event_sp );
}

//-----------------------------------------------------------------------------

void ConversationManager::postConversationCancelledEvent( std::shared_ptr<ukernel::Message> f_msg_sp )
{
   DIA_TR_SCOPE();

   ukernel::Message* msg_p { new ukernel::Message( f_msg_sp ) };
   auto              event_p {
      std::make_shared<ukernel::Event>(
         std::string( "EV_CONVERSATION_MANAGER_FSM_EVENT" ),
         [this, msg_p]
            {
               if( nullptr != this->m_pFSM )
               {
                  this->m_pFSM->acceptEvent( dia_ConversationManagerFSM::evConversationCancelled, static_cast<void*>( msg_p ) );
               }
               // Note that msg_p will be released when it was finished using.
            }
         )
   };

   (void) postEvent( event_p );
}

//-----------------------------------------------------------------------------

tDiaResult ConversationManager::postEvent( std::shared_ptr<ukernel::Event>& f_event_sp )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   if( nullptr != f_event_sp )
   {
      DIA_TR_INF( "Event name=%s", f_event_sp->getName() );

      if( nullptr != m_pMsgQueue )
      {
         retCode = m_pMsgQueue->addElement( f_event_sp );
      }
      else
      {
         DIA_TR_ERR( "m_pMsgQueue is nullptr" );
         retCode = DIA_E_INVALID_POINTER;
      }

      if( DIA_SUCCESS != retCode )
      {
         DIA_TR_WRN( "-- adding element to queue failed!" );
      }
   }
   else
   {
      DIA_TR_ERR( "f_event_sp is nullptr." );
   }

   return retCode;
}

//-----------------------------------------------------------------------------

void ConversationManager::vThreadEntrypointObject()
{
   DIA_TR_SCOPE();
   bool isDone { false };

   do
   {
      std::shared_ptr<ukernel::Event> event_sp { nullptr };

      if( ( nullptr != m_pMsgQueue ) && ( DIA_SUCCESS == m_pMsgQueue->getElement( event_sp ) ) )
      {
         DIA_TR_INF( "event_sp = %s", event_sp ? event_sp->getName().c_str() : "null" );

         if( nullptr != event_sp )
         {
            (void) event_sp->process();
            DIA_TR_INF( "Message Processed !!" );
         }
         else
         {
            isDone = true;
         }
      }
      else
      {
         isDone = true;
      }
   } while( !isDone );

   DIA_TR_INF( "Thread is getting terminated" );
}

//-----------------------------------------------------------------------------

void ConversationManager::vOnTimerElapsed( ukernel::TimerID /*f_Id*/ )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

void ConversationManager::vFsmAssignConversation( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   // nothing
}

//-----------------------------------------------------------------------------

void ConversationManager::vFsmCheckConversations( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   // nothing
}

//-----------------------------------------------------------------------------

void ConversationManager::vFsmEstablishConversation( void* f_arg_p )
{
   DIA_TR_SCOPE();

   ukernel::Message* msg_p { static_cast<ukernel::Message*>( f_arg_p ) };

   if( nullptr == msg_p )
   {
      DIA_TR_ERR( "msg_p is nullptr." );

      return;
   }

   uint64_t testerAddress { 0U };
   uint64_t testerPriority { 0U };

   if( DIA_SUCCESS != msg_p->getPropertyUInt64( "TesterAddress", testerAddress ) )
   {
      DIA_TR_WRN( "Cannot get TesterAddress from Message" );
   }
   DIA_TR_INF( "Request TesterAddress=0x%x", testerAddress );

   if( DIA_SUCCESS != msg_p->getPropertyUInt64( "TesterPriority", testerPriority ) )
   {
      DIA_TR_WRN( "Cannot get TesterPriority from Message" );
   }
   DIA_TR_INF( "Request TesterPriority=%u", testerPriority );

   m_pConversation->setTesterAddress( static_cast<uint16_t>( testerAddress ) );
   m_pConversation->setTesterPriority( static_cast<uint8_t>( testerPriority ) );
}

//-----------------------------------------------------------------------------

void ConversationManager::vFsmPrioritizeConversation( void* f_arg_p )
{
   DIA_TR_SCOPE();

   if( nullptr == f_arg_p )
   {
      DIA_TR_ERR( "f_arg_p is nullptr." );

      return;
   }

   auto msg_sp { std::make_shared<ukernel::Message>( *( static_cast<ukernel::Message*>( f_arg_p ) ) ) };

   if( nullptr == msg_sp || nullptr == msg_sp.get() )
   {
      DIA_TR_ERR( "msg_sp is nullptr." );

      return;
   }

   DIA_TR_VRB( "Check f_arg_p=%p, msg_sp.get()=%p", f_arg_p, msg_sp.get() );
   uint64_t testerPriority { 0U };

   if( DIA_SUCCESS != msg_sp->getPropertyUInt64( "TesterPriority", testerPriority ) )
   {
      DIA_TR_WRN( "Cannot get TesterPriority from Message" );
   }

   DIA_TR_INF( "Request TesterPriority=%u", testerPriority );

   if( m_pConversation->getTesterPriority() <= testerPriority )
   {
      DIA_TR_INF( "Current message win, Request message is rejected." );
      setWaitingForCancel( nullptr );
   }
   else
   {
      DIA_TR_INF( "Current message is cancelled." );
      setWaitingForCancel( msg_sp );

      ukernel::Message* usedMsg_p { static_cast<ukernel::Message*>( f_arg_p ) };
      DIA_TR_VRB( "delete usedMsg_p" );
      delete usedMsg_p;
      usedMsg_p = nullptr;
   }
}

//-----------------------------------------------------------------------------

void ConversationManager::vFsmProcessRequest( void* f_arg_p )
{
   DIA_TR_SCOPE();

   if( nullptr == f_arg_p )
   {
      DIA_TR_ERR( "f_arg_p is nullptr." );

      return;
   }

   auto msg_sp { std::make_shared<ukernel::Message>( *( static_cast<ukernel::Message*>( f_arg_p ) ) ) };

   if( nullptr == msg_sp || nullptr == msg_sp.get() )
   {
      DIA_TR_ERR( "msg_sp is nullptr." );

      return;
   }

   DIA_TR_VRB( "Check f_arg_p=%p, msg_sp.get()=%p", f_arg_p, msg_sp.get() );

   setRequestStatus();
   m_pConversation->postReceivedRequestEvent( msg_sp );

   ukernel::Message* usedMsg_p { static_cast<ukernel::Message*>( f_arg_p ) };

   DIA_TR_VRB( "delete usedMsg_p" );
   delete usedMsg_p;
}

//-----------------------------------------------------------------------------

void ConversationManager::vFsmRejectRequestDueToPrioritization( void* f_arg_p )
{
   DIA_TR_SCOPE();

   if( nullptr == f_arg_p )
   {
      DIA_TR_ERR( "f_arg_p is nullptr." );

      return;
   }

   auto msg_sp { std::make_shared<ukernel::Message>( *( static_cast<ukernel::Message*>( f_arg_p ) ) ) };

   if( nullptr == msg_sp || nullptr == msg_sp.get() )
   {
      DIA_TR_ERR( "msg_sp is nullptr." );

      return;
   }

   DIA_TR_VRB( "Check f_arg_p=%p, msg_sp.get()=%p", f_arg_p, msg_sp.get() );

   sendBusyRepeatWithCondition( msg_sp );

   ukernel::Message* usedMsg_p { static_cast<ukernel::Message*>( f_arg_p ) };

   DIA_TR_VRB( "delete usedMsg_p" );
   delete usedMsg_p;
}

//-----------------------------------------------------------------------------

void ConversationManager::vFsmRejectRequestSilently( void* f_arg_p )
{
   DIA_TR_SCOPE();

   if( nullptr != f_arg_p )
   {
      ukernel::Message* usedMsg_p { static_cast<ukernel::Message*>( f_arg_p ) };
      DIA_TR_VRB( "delete usedMsg_p" );
      delete usedMsg_p;
   }
}

//-----------------------------------------------------------------------------

void ConversationManager::vFsmRequestCancellation( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   m_pConversation->postCancelEvent();
}

//-----------------------------------------------------------------------------

void ConversationManager::vFsmResetSessionToDefault( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   initializeEngineUds();

   if( nullptr != m_engineUds_p )
   {
      m_IsSetDefaultSessionInternally = m_engineUds_p->resetSessionToDefault();
   }
}

//-----------------------------------------------------------------------------

void ConversationManager::vFsmResetToNext( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   (void) handleDeactivated();
}

//-----------------------------------------------------------------------------

bool ConversationManager::areNoConversationsActive( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();

   // Note that MAX_CONVERSATION is one, so this function return always true
   return true;
}

//-----------------------------------------------------------------------------

bool ConversationManager::areNonDefaultConversationsActive( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   bool active { getNonDefaultSession() };

   DIA_TR_INF( "Return value=%d", active );

   return active;
}

//-----------------------------------------------------------------------------

bool ConversationManager::isClientAlreadyAssigned( void* f_arg_p )
{
   DIA_TR_SCOPE();
   bool isAssigned { false };

   ukernel::Message* msg_p { static_cast<ukernel::Message*>( f_arg_p ) };

   if( nullptr == msg_p )
   {
      DIA_TR_ERR( "msg_p is nullptr." );
   }
   else
   {
      uint64_t testerAddress { 0U };

      if( DIA_SUCCESS != msg_p->getPropertyUInt64( "TesterAddress", testerAddress ) )
      {
         DIA_TR_WRN( "Cannot get TesterAddress from Message" );
      }
      else
      {
         DIA_TR_INF( "Request TesterAddress=0x%x", testerAddress );

         if( m_pConversation->getTesterAddress() == static_cast<uint16_t>( testerAddress ) )
         {
            isAssigned = true;
            DIA_TR_INF( "Conversation is already assigned." );
         }
         else
         {
            DIA_TR_INF( "Conversation is not assigned: Conversation TesterAddress=0x%x", m_pConversation->getTesterAddress() );
         }
      }
   }
   DIA_TR_INF( "Return value=%d", isAssigned );

   return isAssigned;
}

//-----------------------------------------------------------------------------

bool ConversationManager::isConversationBusy( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   bool isBusy { m_pConversation->getRequestStatus() };

   DIA_TR_INF( "Return value=%d", isBusy );

   return isBusy;
}

//-----------------------------------------------------------------------------

bool ConversationManager::isConversationReplacementRequired( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   bool isReplacement { ( nullptr != m_pMsgWaitingForCancel ) ? true : false };

   DIA_TR_INF( "Return value=%d", isReplacement );

   return isReplacement;
}

//-----------------------------------------------------------------------------

bool ConversationManager::isMaxNumberOfConversationsReached( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   // Note that MAX_CONVERSATION is one, so this function judges as reach in case of busy
   bool isReached { isConversationBusy( nullptr ) };

   DIA_TR_INF( "Return value=%d", isReached );

   return isReached;
}

//-----------------------------------------------------------------------------

bool ConversationManager::isS3TimerRequired( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   bool isRequired { m_pConversation->getS3TimerRequired() };

   DIA_TR_INF( "Return value=%d", isRequired );

   return isRequired;
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
