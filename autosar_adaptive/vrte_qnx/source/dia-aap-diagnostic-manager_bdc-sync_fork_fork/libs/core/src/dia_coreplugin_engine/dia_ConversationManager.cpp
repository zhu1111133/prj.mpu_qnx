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
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_ConversationManager.h"
#include "dia_defsUds.h"
#include "dia_EngineManager.h"
#include "dia_EngineServer.h"
#include "dia_EngineUds.h"
#include "dia_IConversationListener.h"
#include "dia_Session.h"
#include "dia_SessionController.h"
#include <dia_ConfigurationManager.h>
#include <dia_EngineFeatureToggle.h>
#include <dia_PropertyManager.h>
#include <dia_SecurityManager.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace engine {

constexpr uint8_t TESTER_PRESENT_REQUEST_LENGTH_MIN { 2U }; //Tester Present request length SID + Subfunc

// ------------------------------------------------------------------------------------------------

ConversationManager::ConversationManager( UID f_diagSessionInstanceId, std::string const& f_name )
   : ukernel::Object(),
     ukernel::Listener(),
     ukernel::ObjectWithUID( f_name ),
     ActiveObject( "DIA@CONVMGR#" + std::to_string( f_diagSessionInstanceId ) ),
     ukernel::ITimerListener(),
     ISessionListener(),
     dia_ConversationManagerFSM::FsmBehaviour(),
     m_msgQueue( "CONVERSATIONMGR_Q", 100 )
{
   DIA_TR_SCOPE();

   (void) setResponseOnSecondDeclinedRequest();

   // create all possible conversations
   createAllConversations();

   // Note that m_conversationSessionListener_sp is already added as listener to the SessionController by calling the following constructor
   m_conversationSessionListener_sp = std::make_shared<ConversationSessionListener>( "EngineConversationSessionListener" );

   ukernel::assignNotifier<IConversationListener, IConversationNotifier>();

   m_diagSessionInstanceId = f_diagSessionInstanceId;
}

// ------------------------------------------------------------------------------------------------

ConversationManager::~ConversationManager()
{
   DIA_TR_SCOPE();

   EngineServer* engine_p { nullptr };

   auto instanceOfEngineManager_p = getInstanceOfEngineManager();

   if( nullptr != instanceOfEngineManager_p )
   {
      if( ( DIA_SUCCESS == instanceOfEngineManager_p->queryEngineServer( DIA_UID_ENGINE_CUSTOMER_UDS, &engine_p ) ) && ( nullptr != engine_p ) )
      {
         if( nullptr != engine_p->getSessionController() )
         {
            if( DIA_SUCCESS != engine_p->getSessionController()->removeListener( m_conversationSessionListener_sp.get() ) )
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

// ------------------------------------------------------------------------------------------------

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

      for(const auto& conversation_sp : m_conversationsRepo)
      {
         if( ( nullptr == conversation_sp ) || ( DIA_SUCCESS != interface_p->addListener( conversation_sp ) ) )
         {
            DIA_TR_ERR( "Processing: Interface->addListener failed." );

            return DIA_FAILED;
         }
      }
   }
   else
   {
      DIA_TR_ERR( "Processing: queryInterface failed." );

      return DIA_FAILED;
   }

   for(const auto& conversation_sp : m_conversationsRepo)
   {
      if( ( nullptr == conversation_sp ) || ( DIA_SUCCESS != conversation_sp->setup() ) )
      {
         DIA_TR_ERR( "Conversation.setup() failed, so return DIA_FAILED." );

         return DIA_FAILED;
      }
   }

   // create the state machine object
   if( !( dia_ConversationManagerFSM::Fsm::createFSM( &m_fsm_p, this ) ) )
   {
      DIA_TR_ERR( "State machine initialization failed" );

      return DIA_FAILED;
   }

   //
   // create message queue
   //
   if( DIA_SUCCESS != m_msgQueue.open() )
   {
      DIA_TR_ERR( "Could not open Message-Queue!" );

      return DIA_FAILED;
   }

   // install trace callbacks
   m_fsm_p->setOnProcessEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "ConversationManager-FSM: process event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_fsm_p->setOnDeferEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "ConversationManager-FSM: defer event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_fsm_p->setOnTriggerEventCallback(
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
   auto const threadInfo_ConfigItem = pConfigurationManager->queryConfigurationItem( searchPathMemoryConfig );

   int32_t threadPrio { DIA_DEFAULT_THREAD_PRIORITY };    //!< Priority  which shall be used for thread creation step (can be overwritten via ConfigItem)
   int32_t threadSched { DIA_DEFAULT_THREAD_SCHEDULER };  //!< Scheduler which shall be used for thread creation step (can be overwritten via ConfigItem)

   if( nullptr != threadInfo_ConfigItem )
   {
      threadInfo_ConfigItem->getAttributeByID( static_cast<std::string>( "Priority" ), threadPrio );
      DIA_TR_INF( "Thread Priority  == %d", threadPrio );
      threadInfo_ConfigItem->getAttributeByID( static_cast<std::string>( "Scheduler" ), threadSched );
      DIA_TR_INF( "Thread Scheduler == %d", threadSched );
   }

   m_isSetupDone = true;

   return startThread( threadPrio, threadSched );
}

// ------------------------------------------------------------------------------------------------

tDiaResult ConversationManager::tearDown()
{
   DIA_TR_SCOPE();

   // close MessageQueue
   std::shared_ptr<ukernel::Event> nullEvent_sp { nullptr };
   auto                            nullElement = std::make_pair( static_cast<uint16_t>( 0U ), nullEvent_sp );

   m_msgQueue.addElement( nullElement );
   this->join();
   (void) m_msgQueue.close();

   for( const auto& conversation_sp : m_conversationsRepo )
   {
      if( nullptr != conversation_sp )
      {
         (void) conversation_sp->tearDown();
      }
   }

   security::ISecurityManager* interface_p { nullptr };

   DIA_TR_INF( "Processing: queryInterface ..." );

   if( ( DIA_SUCCESS != ukernel::queryInterface<security::ISecurityManager>( &interface_p, m_diagSessionInstanceId ) ) || ( nullptr == interface_p ) )
   {
      DIA_TR_ERR( "Processing: queryInterface failed." );

      return DIA_FAILED;
   }

   DIA_TR_INF( "Processing: queryInterface done." );

   for( const auto& conversation_sp : m_conversationsRepo )
   {
      if( ( nullptr == conversation_sp ) || ( DIA_SUCCESS != interface_p->removeListener( conversation_sp ) ) )
      {
         DIA_TR_ERR( "Processing: Interface->removeListener failed." );

         return DIA_FAILED;
      }
   }

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------
void ConversationManager::createAllConversations()
{
   DIA_TR_SCOPE();

   constexpr uint8_t MAX_CONVERSATIONS_DEFAULT { 1U };

   uint8_t maxConversations { MAX_CONVERSATIONS_DEFAULT };

   if( ( DIA_SUCCESS != ukernel::ConfigurationManagerHelper::readConfigValue( { "ConversationConfiguration" }, "MaxConversations", maxConversations ) ) || ( 0U == maxConversations ) )
   {
      // reset to default value (one conversation) if the read from config fails or the configured value is 0
      maxConversations = MAX_CONVERSATIONS_DEFAULT;

      DIA_TR_WRN( "Invalid or no 'MaxConversations' configuration item provided, default value(%u) will be used", maxConversations );
   }
   else
   {
      DIA_TR_INF( "maxConversations read from config: %d  ", maxConversations );
   }

   // create all conversations
   for( uint8_t idx { 0U }; idx < maxConversations; ++idx )
   {
      m_conversationsRepo.push_back( std::make_shared<Conversation>( std::to_string( idx + 1U ) ) );
   }

   // The following code sets the value for MaxTesterConnections. This is not really code which belongs to connections,
   // but in the past it was also located here.
   // \todo: Clarify if it is necessary to set maxTesterConnections, because this is not used in the code.
   // If yes, maybe find a better location to do so.
   constexpr uint8_t MAX_TESTER_CONNECTIONS_DEFAULT { 1U };

   uint8_t maxTesterConnections { MAX_TESTER_CONNECTIONS_DEFAULT };

   if( ( DIA_SUCCESS != ukernel::ConfigurationManagerHelper::readConfigValue( { "DoIp" }, "MaxTesterConnections", maxTesterConnections ) ) || ( 0U == maxTesterConnections ) )
   {
      // reset to default value (one conversation) if the read from config fails or the configured value is 0
      maxTesterConnections = MAX_TESTER_CONNECTIONS_DEFAULT;

      DIA_TR_WRN( "Invalid or no 'MaxTesterConnections' configuration item provided, default value(%u) will be used", maxTesterConnections );
   }
   else
   {
      DIA_TR_INF( "maxTesterConnections read from config: %u  ", maxTesterConnections );
   }

   (void) props::setProperty( dia::props::DIA_PROP_MAX_TESTER_CONNECTIONS, maxTesterConnections );
}

// ------------------------------------------------------------------------------------------------

tDiaResult ConversationManager::postDiagnosticRequestStartOfReception( std::shared_ptr<ukernel::Message> f_msg_sp ) const
{
   DIA_TR_SCOPE();

   uint64_t const testerAddress { getTesterAddressFromMessage( f_msg_sp.get() ) };

   if( 0U == testerAddress )
   {
      return DIA_SUCCESS;
   }

   DIA_TR_INF( "testerAddress in message is 0x%04llx", testerAddress );

   //! \todo: start of reception stops S3 timer. We need to ensure that a start of reception of a different tester does not stop the S3 timer
   //! of the tester which is associated with the conversation.
   //! This code might need to be changed when proper start of reception handling is implemented.

   auto conversation_sp { findConversationByTesterAddress( testerAddress ) };

   if( nullptr != conversation_sp )
   {
      conversation_sp->setIsFunctionalTesterPresentMessageWithSuppressPosRespBit( isFunctionalTesterPresentMessageWithSuppressPosRespBit( f_msg_sp ) );

      return conversation_sp->postReceptionStartEvent();
   }

   return DIA_E_INVALID_POINTER;
}

// ------------------------------------------------------------------------------------------------

std::shared_ptr<Conversation> ConversationManager::findConversationByTesterAddress( uint64_t f_testerAddress ) const
{
   DIA_TR_SCOPE();

   auto conversation_It { std::find_if( m_conversationsRepo.begin(), m_conversationsRepo.end(), [f_testerAddress](const std::shared_ptr<Conversation>& f_conversation_sp)
            {
               return ( nullptr != f_conversation_sp ) && ( f_testerAddress == f_conversation_sp->getTesterAddress() );
            } ) };

   if( conversation_It == m_conversationsRepo.end() )
   {
      DIA_TR_INF( "Tester 0x%x has no Conversation assigned.", f_testerAddress );

      return nullptr;
   }

   return *conversation_It;
}

// ------------------------------------------------------------------------------------------------

bool ConversationManager::isConversationValid( uint16_t const f_testerAddress ) const
{
   DIA_TR_SCOPE();

   std::shared_ptr<Conversation> conversation_sp { getConversation( f_testerAddress ) };

   if( nullptr == conversation_sp )
   {
      DIA_TR_INF( "No conversation found for TesterAddress=0x%x", f_testerAddress );

      return false;
   }

   if( !conversation_sp->getActivityStatus() )
   {
      DIA_TR_INF( "The conversation with TesterAddress=0x%x is no longer valid", f_testerAddress );

      return false;
   }

   return true;
}

// ------------------------------------------------------------------------------------------------

uint64_t ConversationManager::getTesterAddressFromMessage( ukernel::Message* f_msg_p ) const
{
   DIA_TR_SCOPE();

   if( nullptr == f_msg_p )
   {
      DIA_TR_ERR( "f_msg_p is nullptr" );

      return 0U;
   }

   uint64_t testerAddress { 0U };

   if( DIA_SUCCESS != f_msg_p->getPropertyUInt64( static_cast<std::string>( "TesterAddress" ), testerAddress ) )
   {
      DIA_TR_WRN( "Cannot get TesterAddress from Message" );
   }

   return testerAddress;
}

// ------------------------------------------------------------------------------------------------

void ConversationManager::postDiagnosticRequest( std::shared_ptr<ukernel::Message> f_msg_sp )
{
   DIA_TR_SCOPE();

   auto event_sp =
      std::make_shared<ukernel::Event>(
         std::string( "EV_CONVERSATION_MANAGER_EVENT" ),
         [this, f_msg_sp]()
         {
            (void) this->handleDiagnosticRequest( f_msg_sp );
         }
         );

   (void) postEvent( static_cast<uint16_t>( getTesterAddressFromMessage( f_msg_sp.get() ) ), event_sp );
}

// ------------------------------------------------------------------------------------------------

void ConversationManager::postDeactivateConversationEvent( Conversation* f_conv_p )
{
   DIA_TR_SCOPE();

   if( nullptr != f_conv_p )
   {
      auto event_sp =
         std::make_shared<ukernel::Event>(
            std::string( "EV_CONVERSATION_MANAGER_FSM_EVENT" ),
            [this, f_conv_p]()
            {
               if( nullptr != this->m_fsm_p )
               {
                  this->m_fsm_p->acceptEvent( dia_ConversationManagerFSM::evDeactivateConversation, static_cast<void*>( f_conv_p ) );
               }
            }
            );

      (void) postEvent( f_conv_p->getTesterAddress(), event_sp );
   }
   else
   {
      DIA_TR_INF( "f_conv_p is nullptr" );
   }
}

// ------------------------------------------------------------------------------------------------

tDiaResult ConversationManager::handleDiagnosticRequest( std::shared_ptr<ukernel::Message> f_msg_sp )
{
   DIA_TR_SCOPE();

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

// ------------------------------------------------------------------------------------------------

tDiaResult ConversationManager::handleDiagnosticResponseACK( const std::shared_ptr<ukernel::Message> /*f_msg_pAck*/, tDiaResult /*f_Ack*/, uint16_t f_testerAddress )
{
   DIA_TR_SCOPE();

   auto conversation_sp { findConversationByTesterAddress( f_testerAddress ) };

   if( nullptr == conversation_sp )
   {
      DIA_TR_WRN( "Cannot find a conversation assigned to tester 0x%x", f_testerAddress );

      return DIA_FAILED;
   }

   bool    isSessionChange { conversation_sp->getSessionChangeIsActive() };
   uint8_t requestedSession { conversation_sp->getRequestedSession() };

   conversation_sp->checkUpdateP2Timing();
   conversation_sp->resetSessionChangeIsActive();

   if( isSessionChange )
   {
      setNonDefaultSession( getDefaultSessionId() != requestedSession );

      if( m_IsSetDefaultSessionInternally )
      {
         m_IsSetDefaultSessionInternally = false;
         addSessionListener();
      }
      else
      {
         postConversationUpdateEvent();
      }
   }

   resetRequestStatus( *conversation_sp.get() );

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult ConversationManager::handleCommChannelNotification( udd::udd_IDriver::eNotification f_info, uint16_t f_testerAddress, std::shared_ptr<ukernel::Message> f_msg_sp )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_FAILED };

   if( m_conversationsRepo.empty() )
   {
      DIA_TR_ERR( "m_conversationsRepo is empty." );

      return retCode;
   }

   for(const auto& conversation_sp : m_conversationsRepo)
   {
      if( nullptr == conversation_sp )
      {
         DIA_TR_ERR( "conversation is nullptr." );

         continue;
      }

      retCode = DIA_SUCCESS;

      if( conversation_sp->getTesterAddress() != f_testerAddress )
      {
         DIA_TR_DBG( "Notification Tester has no Conversation. Conversation TesterAddress=0x%x Notification TesterAddress=0x%x", conversation_sp->getTesterAddress(), f_testerAddress );
         continue;
      }

      switch( f_info )
      {
         case udd::udd_IDriver::eNotification::REQUEST_PROCESSED:
            DIA_TR_INF( "REQUEST_PROCESSED" );

            if( nullptr == f_msg_sp )
            {
               DIA_TR_ERR( "f_msg_sp is nullptr." );

               return DIA_E_INVALID_POINTER;
            }

            conversation_sp->setSessionChangeIsActive( f_msg_sp );

            if( false == f_msg_sp->isInternal() )
            {
               conversation_sp->postRequestProcessedEvent();
            }
            break;

         case udd::udd_IDriver::eNotification::IDLE:
            DIA_TR_INF( "IDLE" );
            conversation_sp->postIdleEvent();
            break;

         case udd::udd_IDriver::eNotification::RECEPTION_CANCELED:
            DIA_TR_INF( "RECEPTION_CANCELED" );
            conversation_sp->postReceptionCanceledEvent();
            break;

         case udd::udd_IDriver::eNotification::CANCEL:
            DIA_TR_INF( "CANCELED" );
            conversation_sp->postCancelEvent();
            break;

         default:
            DIA_TR_INF( "Not supported" );
            break;
      }

      break;
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

tDiaResult ConversationManager::handleDeactivated()
{
   DIA_TR_SCOPE();

   const std::shared_ptr<ukernel::Message> msg_sp { m_msgWaitingForCancel_sp };

   if( nullptr != msg_sp )
   {
      DIA_TR_INF( "m_msgWaitingForCancel_sp is not nullptr. (Canceled)" );
      setWaitingForCancel( nullptr );
      setConversationToBeReplaced( nullptr );
      postConversationCancelledEvent( msg_sp );
   }
   else
   {
      DIA_TR_INF( "m_msgWaitingForCancel_sp is nullptr." );
      // nothing
   }

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

std::shared_ptr<Conversation> ConversationManager::getConversation( uint64_t f_testerAddress ) const
{
   DIA_TR_SCOPE();

   return findConversationByTesterAddress( f_testerAddress );
}

// ------------------------------------------------------------------------------------------------

bool ConversationManager::isFunctionalTesterPresentMessageWithSuppressPosRespBit( std::shared_ptr<ukernel::Message> f_msg_sp ) const
{
   DIA_TR_SCOPE();

   bool retVal { false };

   if( nullptr == f_msg_sp )
   {
      DIA_TR_ERR( "f_msg_sp is nullptr." );

      return retVal;
   }

   uint8_t const svcId { f_msg_sp->getDataU8( static_cast<uint32_t>( defsUds::DIA_C_U8_UDS_OFFSET_SID ) ) };

   if( defsUds::DIA_C_U8_UDS_SID_TESTER_PRESENT == svcId )
   {
      if( f_msg_sp->size() == static_cast<size_t>( TESTER_PRESENT_REQUEST_LENGTH_MIN ) )  //SID + SubFunc
      {
         uint8_t const subFunction { f_msg_sp->getDataU8( static_cast<uint32_t>( defsUds::DIA_C_U8_UDS_OFFSET_SUBFUNCTION ) ) };

         DIA_TR_INF( "SvcID: %02x / SubFct: %02x", svcId, subFunction );

         bool isFunctionalAddressed { false };
         f_msg_sp->getPropertyBool( static_cast<std::string>( "FunctionalAddressed" ), isFunctionalAddressed );

         if( ( 0x80U == subFunction ) && isFunctionalAddressed )
         {
            retVal = true;
         }
      }
   }

   return retVal;
}

// ------------------------------------------------------------------------------------------------

tDiaResult ConversationManager::handleTesterPresentMessage( std::shared_ptr<ukernel::Message> f_msg_sp )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_E_NOT_AVAILABLE };

   if( nullptr == f_msg_sp )
   {
      DIA_TR_ERR( "f_msg_sp is nullptr." );

      return DIA_E_INVALID_POINTER;
   }

   uint64_t testerAddress { 0U };

   if( DIA_SUCCESS != f_msg_sp->getPropertyUInt64( static_cast<std::string>( "TesterAddress" ), testerAddress ) )
   {
      DIA_TR_ERR( "Cannot get TesterAddress from Message" );

      return DIA_FAILED;
   }
   DIA_TR_INF( "TesterAddress: 0x%x", testerAddress );

   if( isFunctionalTesterPresentMessageWithSuppressPosRespBit( f_msg_sp ) )
   {
      DIA_TR_INF( "TP (keepalive, SPR) received" );

      // send tester present event
      vTesterPresentNotify();

      auto conversation_sp { findConversationByTesterAddress( testerAddress ) };

      if( nullptr != conversation_sp )
      {
         DIA_TR_INF( "Conversation: RequestStatus=%d", conversation_sp->getRequestStatus() );
         DIA_TR_INF( "Conversation: TesterAddress=0x%x", conversation_sp->getTesterAddress() );

         conversation_sp->postReceivedTPEvent( f_msg_sp );
      }
      else
      {
         DIA_TR_INF( "TP message is for other tester, Positive response suppressed." );
      }
      retCode = DIA_SUCCESS;
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

void ConversationManager::vOnSessionChanged( uint8_t const f_newSessionId, uint8_t const /*f_oldSessionId*/ )
{
   DIA_TR_SCOPE();

   removeSessionListener();

   setNonDefaultSession( getDefaultSessionId() != f_newSessionId );
   postConversationUpdateEvent();
}

// ------------------------------------------------------------------------------------------------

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

// ------------------------------------------------------------------------------------------------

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

// ------------------------------------------------------------------------------------------------

void ConversationManager::setWaitingForCancel( std::shared_ptr<ukernel::Message> f_msg_sp )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "Message=%p", f_msg_sp.get() );

   m_msgWaitingForCancel_sp = f_msg_sp;
}

// ------------------------------------------------------------------------------------------------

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

// ------------------------------------------------------------------------------------------------

void ConversationManager::sendBusyRepeatWithCondition( std::shared_ptr<ukernel::Message> f_msg_sp )
{
   DIA_TR_SCOPE();

   if( nullptr == f_msg_sp )
   {
      DIA_TR_WRN( "f_msg_sp is nullptr." );

      return;
   }

   uint8_t sid { f_msg_sp->getDataU8( defsUds::DIA_C_U8_UDS_OFFSET_SID ) };

   if( m_isResponseOnSecondDeclinedRequest )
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

// ------------------------------------------------------------------------------------------------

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
         retCode = diagCommonPropItems->getAttributeByID( static_cast<std::string>( "ResponseOnSecondDeclinedRequest" ), attrValResponseOnRejected );

         if( DIA_SUCCESS == retCode )
         {
            m_isResponseOnSecondDeclinedRequest = attrValResponseOnRejected;
            DIA_TR_INF( "m_isResponseOnSecondDeclinedRequest: %d  ", m_isResponseOnSecondDeclinedRequest );
         }
         else
         {
            DIA_TR_WRN( "Could not read value for m_isResponseOnSecondDeclinedRequest." );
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

// ------------------------------------------------------------------------------------------------

void ConversationManager::resetRequestStatus( Conversation& f_conversation )
{
   DIA_TR_SCOPE();

   if( true == f_conversation.getRequestStatus() )
   {
      f_conversation.setRequestStatus( false );
      DIA_TR_INF( "set Conversation.RequestStatus to false." );
   }
   else
   {
      DIA_TR_INF( "Conversation.RequestStatus is already false." );
   }
}

// ------------------------------------------------------------------------------------------------

void ConversationManager::setRequestStatus( Conversation& f_conversation )
{
   DIA_TR_SCOPE();

   if( false == f_conversation.getRequestStatus() )
   {
      f_conversation.setRequestStatus( true );
      DIA_TR_INF( "set Conversation.RequestStatus to true." );
   }
   else
   {
      DIA_TR_INF( "Conversation.RequestStatus is already true." );
   }
}

// ------------------------------------------------------------------------------------------------

void ConversationManager::postReceivedRequestEvent( std::shared_ptr<ukernel::Message> f_msg_sp )
{
   DIA_TR_SCOPE();

   ukernel::Message* msg_p { new ukernel::Message( f_msg_sp ) };
   auto              event_sp =
      std::make_shared<ukernel::Event>(
         std::string( "EV_CONVERSATION_MANAGER_FSM_EVENT" ),
         [this, msg_p]()
         {
            if( nullptr != this->m_fsm_p )
            {
               this->m_fsm_p->acceptEvent( dia_ConversationManagerFSM::evReceivedRequest, static_cast<void*>( msg_p ) );
            }
            // Note that ConversationManagerFSM has defer event, so can't delete msg_p here.
            // msg_p will be released when it was finished using.
         }
         );

   (void) postEvent( static_cast<uint16_t>( getTesterAddressFromMessage( f_msg_sp.get() ) ), event_sp );
}

// ------------------------------------------------------------------------------------------------

void ConversationManager::postConversationUpdateEvent()
{
   DIA_TR_SCOPE();

   auto event_sp =
      std::make_shared<ukernel::Event>(
         std::string( "EV_CONVERSATION_MANAGER_FSM_EVENT" ),
         [this]()
         {
            if( nullptr != this->m_fsm_p )
            {
               this->m_fsm_p->acceptEvent( dia_ConversationManagerFSM::evConversationUpdate, nullptr );
            }
         }
         );

   (void) postEvent( 0U, event_sp );
}

// ------------------------------------------------------------------------------------------------

void ConversationManager::postConversationCancelledEvent( std::shared_ptr<ukernel::Message> f_msg_sp )
{
   DIA_TR_SCOPE();

   ukernel::Message* msg_p { new ukernel::Message( f_msg_sp ) };
   auto              event_p =
      std::make_shared<ukernel::Event>(
         std::string( "EV_CONVERSATION_MANAGER_FSM_EVENT" ),
         [this, msg_p]()
         {
            if( nullptr != this->m_fsm_p )
            {
               this->m_fsm_p->acceptEvent( dia_ConversationManagerFSM::evConversationCancelled, static_cast<void*>( msg_p ) );
            }
            // Note that msg_p will be released when it was finished using.
         }
         );

   (void) postEvent( static_cast<uint16_t>( getTesterAddressFromMessage( f_msg_sp.get() ) ), event_p );
}

// ------------------------------------------------------------------------------------------------

tDiaResult ConversationManager::postEvent( uint16_t f_testerAddress, std::shared_ptr<ukernel::Event>& f_event_sp )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   if( nullptr != f_event_sp )
   {
      DIA_TR_INF( "Event name=%s", f_event_sp->getName() );

      auto a = std::make_pair( f_testerAddress, f_event_sp );
      retCode = m_msgQueue.addElement( a );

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

// ------------------------------------------------------------------------------------------------

tDiaResult ConversationManager::removeAllEventsFromQueue( uint16_t const f_testerAddress )
{
   auto lambda1 = [f_testerAddress] (std::pair<uint16_t, std::shared_ptr<ukernel::Event>> const& f_element) -> bool
                  {
                     return( f_testerAddress == f_element.first );
                  };

   return( m_msgQueue.removeElements( lambda1 ) );
}

// ------------------------------------------------------------------------------------------------

void ConversationManager::vThreadEntrypointObject()
{
   DIA_TR_SCOPE();
   bool isDone { false };

   do
   {
      std::shared_ptr<ukernel::Event> nullEvent_sp { nullptr };
      auto                            element = std::make_pair( static_cast<uint16_t>( 0U ), nullEvent_sp );

      if( DIA_SUCCESS == m_msgQueue.getElement( element ) )
      {
         std::shared_ptr<ukernel::Event> event_sp { element.second };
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

// ------------------------------------------------------------------------------------------------

void ConversationManager::vOnTimerElapsed( ukernel::TimerID /*f_Id*/ )
{
   DIA_TR_SCOPE();
}

// ------------------------------------------------------------------------------------------------

void ConversationManager::vFsmAssignConversation( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   // nothing
}

// ------------------------------------------------------------------------------------------------

void ConversationManager::vFsmCheckConversations( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   // nothing
}

// ------------------------------------------------------------------------------------------------

void ConversationManager::vFsmCancelDefaultConversations( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();

   // cancel all conversations which are in Default sesion
   std::for_each( m_conversationsRepo.cbegin(), m_conversationsRepo.cend(), [](std::shared_ptr<Conversation> const& f_conv_sp)
         {
            if( nullptr == f_conv_sp )
            {
               DIA_TR_WRN( "Found a nullptr conversation in m_conversationsRepo!" );

               return;
            }

            if( ( f_conv_sp->getActivityStatus() ) && ( getDefaultSessionId() == f_conv_sp->getRequestedSession() ) )
            {
               DIA_TR_INF( "Cancel default conversation with testerAddress=0x%x", f_conv_sp->getTesterAddress() );

               f_conv_sp->postCancelEvent();
            }
         } );
}

// ------------------------------------------------------------------------------------------------

void ConversationManager::vFsmEstablishConversation( void* f_arg_p )
{
   DIA_TR_SCOPE();

   ukernel::Message* msg_p { static_cast<ukernel::Message*>( f_arg_p ) };

   uint64_t testerAddress { getTesterAddressFromMessage( msg_p ) };

   if( 0U == testerAddress )
   {
      return;
   }

   DIA_TR_INF( "Request TesterAddress=0x%x", testerAddress );

   uint64_t testerPriority { 0U };

   if( DIA_SUCCESS != msg_p->getPropertyUInt64( static_cast<std::string>( "TesterPriority" ), testerPriority ) )
   {
      DIA_TR_WRN( "Cannot get TesterPriority from Message" );
   }
   DIA_TR_INF( "Request TesterPriority=%u", testerPriority );

   uint64_t diagnosticServerAddress { 0U };

   if( DIA_SUCCESS != msg_p->getPropertyUInt64( static_cast<std::string>( "TargetAddress" ), diagnosticServerAddress ) )
   {
      DIA_TR_WRN( "Cannot get DiagnosticServerAddress from Message" );
   }

   DIA_TR_INF( "Request DiagnosticServerAddress=0x%x", diagnosticServerAddress );

   for(const auto& conversation_sp : m_conversationsRepo)
   {
      if( nullptr == conversation_sp )
      {
         DIA_TR_WRN( "conversation_sp is nullptr!" );
         continue;
      }

      if( false == conversation_sp->getRequestStatus() )
      {
         // coverity[autosar_cpp14_a4_7_1_violation] testerAddress never stores a value larger than uint16
         conversation_sp->setTesterAddress( static_cast<uint16_t>( testerAddress ) );
         // coverity[autosar_cpp14_a4_7_1_violation] diagnosticServerAddress never stores a value larger than uint16
         conversation_sp->setDiagnosticServerAddress( static_cast<uint16_t>( diagnosticServerAddress ) );
         // coverity[autosar_cpp14_a4_7_1_violation] testerPriority never stores a value larger than uint8_t
         conversation_sp->setTesterPriority( static_cast<uint8_t>( testerPriority ) );
         break;
      }
   }
}

// ------------------------------------------------------------------------------------------------

// coverity[autosar_cpp14_a8_4_11_violation:FALSE] -> False positive - PWI #52378
void ConversationManager::handlePrioritizeConversation( std::shared_ptr<Conversation>& f_conversation_sp, void* f_arg_p )
{
   DIA_TR_SCOPE();

   auto msg_sp { std::make_shared<ukernel::Message>( *( static_cast<ukernel::Message*>( f_arg_p ) ) ) };

   if( nullptr == msg_sp.get() )
   {
      DIA_TR_ERR( "msg_sp is nullptr." );

      return;
   }

   DIA_TR_VRB( "Check f_arg_p=%p, msg_sp.get()=%p", f_arg_p, msg_sp.get() );
   uint64_t testerPriority { 0U };

   if( DIA_SUCCESS != msg_sp->getPropertyUInt64( static_cast<std::string>( "TesterPriority" ), testerPriority ) )
   {
      DIA_TR_WRN( "Cannot get TesterPriority from Message" );
   }

   DIA_TR_INF( "Request TesterPriority=%u", testerPriority );

   if( f_conversation_sp->getTesterPriority() <= testerPriority )
   {
      DIA_TR_INF( "Current message win, Request message is rejected." );
      setWaitingForCancel( nullptr );
      setConversationToBeReplaced( nullptr );
   }
   else
   {
      DIA_TR_INF( "Current message is cancelled." );
      setWaitingForCancel( msg_sp );
      setConversationToBeReplaced( f_conversation_sp );

      ukernel::Message* usedMsg_p { static_cast<ukernel::Message*>( f_arg_p ) };
      DIA_TR_VRB( "delete usedMsg_p" );
      delete usedMsg_p;
   }
}

// ------------------------------------------------------------------------------------------------

void ConversationManager::vFsmPrioritizeConversation( void* f_arg_p )
{
   DIA_TR_SCOPE();

   if( nullptr == f_arg_p )
   {
      DIA_TR_ERR( "f_arg_p is nullptr." );

      return;
   }

   if( m_isNonDefaultSession )
   {
      auto conversation_It { std::find_if( m_conversationsRepo.begin(), m_conversationsRepo.end(), [](const std::shared_ptr<Conversation>& f_conversation_sp)
               {
                  return ( nullptr != f_conversation_sp ) && ( true == f_conversation_sp->getActivityStatus() );
               } ) };

      if( conversation_It != m_conversationsRepo.end() )
      {
         handlePrioritizeConversation( *conversation_It, f_arg_p );
      }
   }
   else
   {
      std::shared_ptr<Conversation>& lowestPriorityConversation_sp { *std::max_element( m_conversationsRepo.begin(), m_conversationsRepo.end(),
                                                                                        [](const std::shared_ptr<Conversation>& a, const std::shared_ptr<Conversation>& b)
               {
                  return a->getTesterPriority() < b->getTesterPriority();
               }
                                                                                        ) };

      handlePrioritizeConversation( lowestPriorityConversation_sp, f_arg_p );
   }
}

// ------------------------------------------------------------------------------------------------

void ConversationManager::vFsmProcessRequest( void* f_arg_p )
{
   DIA_TR_SCOPE();

   if( nullptr == f_arg_p )
   {
      DIA_TR_ERR( "f_arg_p is nullptr." );

      return;
   }

   auto msg_sp = std::make_shared<ukernel::Message>( *( static_cast<ukernel::Message*>( f_arg_p ) ) );

   uint64_t testerAddress { getTesterAddressFromMessage( msg_sp.get() ) };

   if( 0U == testerAddress )
   {
      return;
   }

   auto conversation_sp { findConversationByTesterAddress( testerAddress ) };

   if( nullptr != conversation_sp )
   {
      setRequestStatus( *conversation_sp.get() );
      conversation_sp->postReceivedRequestEvent( msg_sp );
   }
   else
   {
      DIA_TR_ERR( "Tester 0x%x has no Conversation assigned.", testerAddress );
   }

   ukernel::Message* usedMsg_p { static_cast<ukernel::Message*>( f_arg_p ) };

   DIA_TR_VRB( "delete usedMsg_p" );
   delete usedMsg_p;
}

// ------------------------------------------------------------------------------------------------

void ConversationManager::vFsmRejectRequestDueToPrioritization( void* f_arg_p )
{
   DIA_TR_SCOPE();

   if( nullptr == f_arg_p )
   {
      DIA_TR_ERR( "f_arg_p is nullptr." );

      return;
   }

   auto msg_sp = std::make_shared<ukernel::Message>( *( static_cast<ukernel::Message*>( f_arg_p ) ) );

   if( nullptr == msg_sp.get() )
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

// ------------------------------------------------------------------------------------------------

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

// ------------------------------------------------------------------------------------------------

void ConversationManager::vFsmRequestCancellation( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();

   if( nullptr != m_conversationToBeReplaced_sp )
   {
      m_conversationToBeReplaced_sp->postCancelEvent();
   }
}

// ------------------------------------------------------------------------------------------------

void ConversationManager::vFsmResetSessionToDefault( void* f_arg_p )
{
   DIA_TR_SCOPE();

   Conversation* conv_p { static_cast<Conversation*>( f_arg_p ) };

   if( nullptr == conv_p )
   {
      DIA_TR_ERR( "conv_p is nullptr." );

      return;
   }

   initializeEngineUds();

   if( nullptr != m_engineUds_p )
   {
      uint16_t const testerAddress { conv_p->getTesterAddress() };
      uint8_t const  testerPriority { conv_p->getTesterPriority() };

      m_IsSetDefaultSessionInternally = m_engineUds_p->resetSessionToDefault( testerAddress, testerPriority );
   }
}

// ------------------------------------------------------------------------------------------------

void ConversationManager::vFsmResetToNext( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   (void) handleDeactivated();
}

// ------------------------------------------------------------------------------------------------

bool ConversationManager::areNoConversationsActive( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();

   for(const auto& conversation_sp : m_conversationsRepo)
   {
      if( ( nullptr != conversation_sp ) && ( true == conversation_sp->getActivityStatus() ) )
      {
         return false;
      }
   }

   return true;
}

// ------------------------------------------------------------------------------------------------

bool ConversationManager::areNonDefaultConversationsActive( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   bool active { getNonDefaultSession() };

   DIA_TR_INF( "Return value=%d", active );

   return active;
}

// ------------------------------------------------------------------------------------------------

bool ConversationManager::isClientAlreadyAssigned( void* f_arg_p )
{
   DIA_TR_SCOPE();

   ukernel::Message* msg_p { static_cast<ukernel::Message*>( f_arg_p ) };

   uint64_t testerAddress { getTesterAddressFromMessage( msg_p ) };

   if( 0U == testerAddress )
   {
      return false;
   }

   DIA_TR_INF( "Request TesterAddress=0x%x", testerAddress );

   auto conversation_sp { findConversationByTesterAddress( testerAddress ) };

   if( nullptr != conversation_sp )
   {
      DIA_TR_INF( "Client is already assigned." );

      return true;
   }

   return false;
}

// ------------------------------------------------------------------------------------------------

bool ConversationManager::isConversationBusy( void* f_arg_p )
{
   DIA_TR_SCOPE();

   ukernel::Message* msg_p { static_cast<ukernel::Message*>( f_arg_p ) };

   uint64_t testerAddress { getTesterAddressFromMessage( msg_p ) };

   if( 0U == testerAddress )
   {
      return false;
   }

   auto conversation_sp { findConversationByTesterAddress( testerAddress ) };

   bool isBusy { false };

   if( nullptr == conversation_sp )
   {
      DIA_TR_WRN( "Tester 0x%x has no Conversation assigned.", testerAddress );

      return isBusy;
   }

   isBusy = conversation_sp->getRequestStatus();

   DIA_TR_INF( "Return value=%d", isBusy );

   return isBusy;
}

// ------------------------------------------------------------------------------------------------

bool ConversationManager::isConversationReplacementRequired( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   bool isReplacement { nullptr != m_msgWaitingForCancel_sp };

   DIA_TR_INF( "Return value=%d", isReplacement );

   return isReplacement;
}

// ------------------------------------------------------------------------------------------------

bool ConversationManager::isMaxNumberOfConversationsReached( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();

   for(const auto& conversation_sp : m_conversationsRepo)
   {
      if( nullptr == conversation_sp )
      {
         DIA_TR_WRN( "conversation_sp is nullptr!" );
         continue;
      }

      if( false == conversation_sp->getRequestStatus() )
      {
         return false;
      }
   }

   DIA_TR_INF( "Max number of conversations is reached." );

   return true;
}

// ------------------------------------------------------------------------------------------------

bool ConversationManager::isS3TimerRequired( void* f_arg_p )
{
   DIA_TR_SCOPE();

   Conversation* conv_p { static_cast<Conversation*>( f_arg_p ) };

   if( nullptr == conv_p )
   {
      DIA_TR_ERR( "conv_p is nullptr." );

      return false;
   }

   bool isRequired { conv_p->getS3TimerRequired() };

   DIA_TR_INF( "Return value=%d", isRequired );

   return isRequired;
}

// ------------------------------------------------------------------------------------------------

void ConversationManager::vTesterPresentNotify()
{
   DIA_TR_SCOPE();
   dia::vrteplugin::extended::udsservices::ITesterPresentListener* listener_p { nullptr };

   if( ukernel::queryInterface<dia::vrteplugin::extended::udsservices::ITesterPresentListener>( &listener_p ) == DIA_SUCCESS && ( nullptr != listener_p ) )
   {
      listener_p->onTesterPresent();
   }
   else
   {
      if( nullptr == listener_p )
      {
         DIA_TR_INF( "listener_p is null" );
      }

      if( ukernel::queryInterface<dia::vrteplugin::extended::udsservices::ITesterPresentListener>( &listener_p ) != DIA_SUCCESS )
      {
         DIA_TR_INF( "queryInterface returned DIA_FAILURE" );
      }
   }
}

// ------------------------------------------------------------------------------------------------

} // namespace engine

} // namespace dia
