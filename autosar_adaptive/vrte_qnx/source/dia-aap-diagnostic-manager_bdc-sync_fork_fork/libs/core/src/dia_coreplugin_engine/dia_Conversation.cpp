/*!
 * \file
 *
 * \brief      Contains the class dia::Conversation
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_ConfigurationManager.h>
#include <dia_PropertyManager.h>
#include <dia_ServiceDetail.h>
#include "dia_Conversation.h"
#include "dia_IConversationListener.h"
#include "dia_InterfaceManager.h"
#include "dia_EngineManager.h"
#include "dia_EngineServer.h"
#include "dia_EngineUds.h"
#include "dia_EngineFeatureToggle.h"

// 3rd library headers

// C++ standard library headers

namespace dia {

namespace engine {

constexpr uint16_t P2_DEFAULT_VALUE_REDUCED_BY_THRESHOLD { 44U };
constexpr uint32_t P2_EXT_DEFAULT_VALUE_REDUCED_BY_THRESHOLD { 4555U };
constexpr uint16_t DIA_C_CONVERSATION_INFINITE_RESPONSE_PENDING_NRC { 0xFFU };
constexpr uint8_t  DIA_C_U8_PREV_PENDING_RESP_CHECK { 1U };
constexpr uint8_t  TESTER_PRESENT_REQUEST_LENGTH_MIN { 2U };  //Tester Present request length SID + Subfunc

//! defined here to get rid of dependency to engine plugin
constexpr uint16_t DIA_C_U16_P2_COUNTER_DEFAULT { 6U };

// ------------------------------------------------------------------------------------------------

void Conversation::setActivityStatus( bool const f_value )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "value: %d", f_value );
   IConversationListener* listener_p { nullptr };

   if( ( DIA_SUCCESS == ukernel::queryListener<IConversationListener>( &listener_p ) ) && ( nullptr != listener_p ) )
   {
      listener_p->vOnConversationStatusUpdate( *this, f_value, m_activityStatus );
   }

   m_activityStatus = f_value;
}

// ------------------------------------------------------------------------------------------------

void Conversation::vOnSecurityLevelChange( security::SecurityLevel const& f_secLevel, security::SecurityLevelStatus f_newStatus, security::SecurityLevelStatus f_oldStatus )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "new status: %d / old status: %d", f_newStatus, f_oldStatus );

   try
   {
      m_securityLevel_sp = f_secLevel.shared_from_this();
      IConversationListener* listener_p { nullptr };

      if( ( DIA_SUCCESS == ukernel::queryListener<IConversationListener>( &listener_p ) ) && ( nullptr != listener_p ) )
      {
         listener_p->vOnConversationSecurityLevelUpdate( *this, m_securityLevel_sp, f_oldStatus );
      }
   } catch( ... )
   {
      DIA_TR_ERR( "f_secLevel must be stored as std::shared ptr" );
   }
}

// ------------------------------------------------------------------------------------------------

Conversation::Conversation( std::string const& f_name )
   : ukernel::Object(),
     ukernel::Listener(),
     ObjectWithUID( f_name ),
     ukernel::ITimerListener(),
     dia_ConversationFSM::FsmBehaviour(),
     security::ISecurityLevelListener(),
     m_p2CounterMax{ DIA_C_U16_P2_COUNTER_DEFAULT },
     m_p2ValueReducedByThreshold{ P2_DEFAULT_VALUE_REDUCED_BY_THRESHOLD },
     m_p2ExtValueReducedByThreshold{ P2_EXT_DEFAULT_VALUE_REDUCED_BY_THRESHOLD },
     m_p2ValueReducedByThresholdUpdate{ P2_DEFAULT_VALUE_REDUCED_BY_THRESHOLD },
     m_p2ExtValueReducedByThresholdUpdate{ P2_EXT_DEFAULT_VALUE_REDUCED_BY_THRESHOLD }
{
   DIA_TR_SCOPE();
   (void) setP2CounterMax( FeatureToggle::FEATURE_P2COUNTERMAX_FROM_CONFIG );
}

// ------------------------------------------------------------------------------------------------

Conversation::~Conversation()
{
   DIA_TR_SCOPE();
}

// ------------------------------------------------------------------------------------------------

tDiaResult Conversation::setP2CounterMax( bool const f_readFromConfig )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   if( f_readFromConfig )
   {
      // Get value from Config
      ukernel::ConfigurationManager* configurationManager_p { ukernel::getInstanceOfConfigurationManager() };

      if( nullptr != configurationManager_p )
      {
         // Extract the parameters from config
         std::vector<std::string> diagCommonPropsPath { "DCM", "DiagnosticCommonProps" };
         auto                     diagCommonPropItems = configurationManager_p->queryConfigurationItem( diagCommonPropsPath );

         if( nullptr != diagCommonPropItems )
         {
            // extract the values from ConfigTree and set it
            retCode = diagCommonPropItems->getAttributeByID( static_cast<std::string>( "MaxNumberOfResponsePending" ), m_p2CounterMax );

            if( DIA_SUCCESS == retCode )
            {
               DIA_TR_INF( "m_p2CounterMax: %u  ", m_p2CounterMax );
            }
            else
            {
               DIA_TR_WRN( "Could not read value for m_p2CounterMax." );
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
   }
   else
   {
      uint16_t propValP2CounterMax { 0U };

      retCode = dia::props::getProperty( dia::props::DIA_PROP_MAX_RESPONSE_PENDING_NRC, propValP2CounterMax );

      if( DIA_SUCCESS == retCode )
      {
         m_p2CounterMax = propValP2CounterMax;
      }
      else
      {
         DIA_TR_WRN( "Failed to retrieve DIA_PROP_MAX_RESPONSE_PENDING_NRC (errCode = 0x%08X)", retCode );
      }
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Conversation::setup()
{
   DIA_TR_SCOPE();

   // we setup the engine object only once
   if( m_isSetupDone )
   {
      DIA_TR_INF( "Already set up. Returning ..." );

      return DIA_SUCCESS;
   }

   // create the state machine object
   if( !( dia_ConversationFSM::Fsm::createFSM( &m_fsm_p, this ) ) )
   {
      DIA_TR_ERR( "State machine initialization failed" );

      return DIA_FAILED;
   }

   tDiaResult const propertyGet { dia::props::getProperty( dia::props::DIA_PROP_UDS_S3_SESSION_TIMEOUT, m_s3Timeout ) };

   if( DIA_SUCCESS != propertyGet )
   {
      DIA_TR_INF( "Failed to retrieve DIA_PROP_UDS_S3_SESSION_TIMEOUT (errCode = 0x%08X). Using hardcoded default of 5000ms.", propertyGet );
      m_s3Timeout = 5000U;
   }

   if( DIA_SUCCESS == m_timerS3.createTimer() )
   {
      m_timerS3.addTimerListener( this );
   }
   else
   {
      DIA_TR_ERR( "Unable to set S3 timer !!" );

      return DIA_FAILED;
   }

   if( DIA_SUCCESS == m_timerP2.createTimer() )
   {
      m_timerP2.addTimerListener( this );
   }
   else
   {
      DIA_TR_ERR( "Unable to set P2 timer!!" );

      m_timerS3.deleteTimer();
      m_timerS3.removeTimerListener( this );

      return DIA_FAILED;
   }

   // install trace callbacks
   m_fsm_p->setOnProcessEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "Conversation-FSM: process event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_fsm_p->setOnDeferEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "Conversation-FSM: defer event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_fsm_p->setOnTriggerEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "Conversation-FSM: trigger event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );

   m_isSetupDone = true;

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Conversation::tearDown()
{
   DIA_TR_SCOPE();

   m_timerS3.deleteTimer();
   m_timerS3.removeTimerListener( this );

   m_timerP2.deleteTimer();
   m_timerP2.removeTimerListener( this );

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

void Conversation::postReceivedRequestEvent( std::shared_ptr<ukernel::Message> f_msg_sp )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Generating event dia_ConversationFSM::evReceivedRequest" );
   ukernel::Message* msg_p { new ukernel::Message( f_msg_sp ) };
   auto              event_sp =
      std::make_shared<ukernel::Event>(
         std::string( "EV_CONVERSATION_FSM_EVENT_RECEIVED_REQUEST" ),
         [this, msg_p]()
         {
            this->acceptEvent( dia_ConversationFSM::FsmEvent::evReceivedRequest, static_cast<void*>( msg_p ) );
            // Note that ConversationFSM has no defer event, so delete msg_p here.
            DIA_TR_LAMBDA_VRB( "delete msg_p for dia_ConversationFSM::evReceivedRequest" );
            delete msg_p;
         }
         );

   (void) postEvent( event_sp );
}

// ------------------------------------------------------------------------------------------------

void Conversation::postRequestProcessedEvent()
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Generating event dia_ConversationFSM::evRequestProcessed" );
   auto event_sp =
      std::make_shared<ukernel::Event>(
         std::string( "EV_CONVERSATION_FSM_EVENT_REQUEST_PROCESSED" ),
         [this]()
         {
            this->acceptEvent( dia_ConversationFSM::FsmEvent::evRequestProcessed, nullptr );
         }
         );

   (void) postEvent( event_sp );
}

// ------------------------------------------------------------------------------------------------

void Conversation::postIdleEvent()
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Generating event dia_ConversationFSM::evIdle" );
   auto event_sp =
      std::make_shared<ukernel::Event>(
         std::string( "EV_CONVERSATION_FSM_EVENT_IDLE" ),
         [this]()
         {
            this->acceptEvent( dia_ConversationFSM::FsmEvent::evIdle, nullptr );
         }
         );

   (void) postEvent( event_sp );
}

// ------------------------------------------------------------------------------------------------

void Conversation::setIsFunctionalTesterPresentMessageWithSuppressPosRespBit( bool f_value )
{
   m_isFunctionalTesterPresentMessageWithSuppressPosRespBit = f_value;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Conversation::postReceptionStartEvent()
{
   DIA_TR_SCOPE();

   if( ( nullptr != m_fsm_p ) && ( nullptr != m_fsm_p->getStateName() ) && ( std::string( "ResponsePending" ) == m_fsm_p->getStateName() ) &&
       !m_isFunctionalTesterPresentMessageWithSuppressPosRespBit )
   {
      DIA_TR_INF( "ReceptionStart event is not allowed in ResponsePending state" );

      return DIA_E_RESPONSE_PENDING;
   }

   // reset m_isFunctionalTesterPresentMessageWithSuppressPosRespBit to default value
   m_isFunctionalTesterPresentMessageWithSuppressPosRespBit = false;

   DIA_TR_INF( "Generating event dia_ConversationFSM::evReceptionStart" );
   auto event_sp = std::make_shared<ukernel::Event>( std::string( "EV_CONVERSATION_FSM_EVENT_RECEPTION_START" ),
                                                     [this]( )
         {
            this->acceptEvent( dia_ConversationFSM::FsmEvent::evReceptionStart, nullptr );
         } );

   (void) postEvent( event_sp );

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------
void Conversation::postReceptionCanceledEvent()
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Generating event dia_ConversationFSM::evReceptionCanceled" );
   auto event_sp = std::make_shared<ukernel::Event>( std::string( "EV_CONVERSATION_FSM_EVENT_RECEPTION_CANCELED" ), [this]( )
         {
            this->acceptEvent( dia_ConversationFSM::FsmEvent::evReceptionCanceled, nullptr );
         } );

   (void) postEvent( event_sp );
}

// ------------------------------------------------------------------------------------------------

void Conversation::postCancelEvent()
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Generating event dia_ConversationFSM::evCancelRequest" );
   auto event_sp =
      std::make_shared<ukernel::Event>(
         std::string( "EV_CONVERSATION_FSM_EVENT_CANCEL_REQUEST" ),
         [this]()
         {
            this->acceptEvent( dia_ConversationFSM::FsmEvent::evCancelRequest, nullptr );
         }
         );

   (void) postEvent( event_sp );
}

void Conversation::postReceivedTPEvent( std::shared_ptr<ukernel::Message> f_msg_sp )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Generating event dia_ConversationFSM::evReceivedTP" );
   ukernel::Message* msg_p { new ukernel::Message( f_msg_sp ) };
   auto              event_sp =
      std::make_shared<ukernel::Event>(
         std::string( "EV_CONVERSATION_FSM_EVENT_RECEIVED_TP" ),
         [this, msg_p]()
         {
            this->acceptEvent( dia_ConversationFSM::FsmEvent::evReceivedTP, static_cast<void*>( msg_p ) );
            // Note that ConversationFSM has no defer event, so delete msg_p here.
            DIA_TR_VRB( "delete msg_p for dia_ConversationFSM::evReceivedTP" );
            delete msg_p;
         }
         );

   (void) postEvent( event_sp );
}

// ------------------------------------------------------------------------------------------------

void Conversation::vOnTimerElapsed( ukernel::TimerID f_id )
{
   DIA_TR_SCOPE();

   dia_ConversationFSM::FsmEvent fsmEvent { dia_ConversationFSM::FsmEvent::evUnknown };

   if( f_id == m_timerS3.getID() )
   {
      DIA_TR_INF( "Generating event dia_ConversationFSM::evTimeoutS3" );
      fsmEvent = dia_ConversationFSM::FsmEvent::evTimeoutS3;

      IConversationListener* listener_p { nullptr };

      if( ( DIA_SUCCESS == ukernel::queryListener<IConversationListener>( &listener_p ) ) && ( nullptr != listener_p ) )
      {
         listener_p->vOnConversationS3TimerElapsed( *this );
      }
   }
   else
   {
      DIA_TR_INF( "Generating event dia_ConversationFSM::evTimeoutP2" );
      fsmEvent = dia_ConversationFSM::FsmEvent::evTimeoutP2;
   }

   auto event_sp =
      std::make_shared<ukernel::Event>(
         std::string( "EV_CONVERSATION_FSM_EVENT" ),
         [this, fsmEvent]()
         {
            this->acceptEvent( fsmEvent, nullptr );
         }
         );

   (void) postEvent( event_sp );
}

// ------------------------------------------------------------------------------------------------

void Conversation::initializeEngineUds()
{
   DIA_TR_SCOPE();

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

tDiaResult Conversation::postEvent( std::shared_ptr<ukernel::Event>& f_event_sp )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   initializeEngineUds();

   if( ( nullptr != m_engineUds_p ) && ( nullptr != m_engineUds_p->getConversationManager() ) )
   {
      retCode = m_engineUds_p->getConversationManager()->postEvent( getTesterAddress(), f_event_sp );
   }
   else
   {
      DIA_TR_WRN( "m_engineUds_p is nullptr." );
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

void Conversation::acceptEvent( dia_ConversationFSM::FsmEvent f_event, void* f_arg_p )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Accept Event for Tester: 0x%04x   Id=%d ('%s')", m_testerAddress, f_event, dia_ConversationFSM::getEventName( f_event ) );

   if( nullptr != m_fsm_p )
   {
      const char* stateBefore_p { m_fsm_p->getStateName() };
      m_fsm_p->acceptEvent( f_event, f_arg_p );
      const char* stateAfter_p { m_fsm_p->getStateName() };

      if( ( nullptr != stateBefore_p ) && ( nullptr != stateAfter_p ) )
      {
         DIA_TR_INF( "State transition from \"%s\" to \"%s\"", stateBefore_p, stateAfter_p );
      }
   }
   else
   {
      DIA_TR_WRN( "Event not accepted. No FSM !" );
   }
}

// ------------------------------------------------------------------------------------------------

void Conversation::vFsmInitialize( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
}

// ------------------------------------------------------------------------------------------------

void Conversation::vFsmIncrP2Counter( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   m_p2Counter++;
}

// ------------------------------------------------------------------------------------------------

void Conversation::vFsmResetP2Counter( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   m_p2Counter = 0U;

   // Resetting property to avoid false triggering for next request
   if( nullptr != m_messageRx_sp )
   {
      m_messageRx_sp->setPropertyBool( static_cast<std::string>( "ResponsePendingSent" ), false );
   }
}

// ------------------------------------------------------------------------------------------------

void Conversation::vFsmStartTimerP2( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "m_timerP2.setTime( %d, %d )", m_p2ValueReducedByThreshold, m_p2ExtValueReducedByThreshold );
   (void) m_timerP2.setTime( m_p2ValueReducedByThreshold, m_p2ExtValueReducedByThreshold );
}

// ------------------------------------------------------------------------------------------------

void Conversation::vFsmStopTimerP2( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "m_timerP2.setTime( 0, 0 )" );
   (void) m_timerP2.setTime( 0U, 0U );
}

// ------------------------------------------------------------------------------------------------

void Conversation::vFsmStartProcessing( void* f_arg_p )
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

   if( static_cast<size_t>( 0U ) == msg_sp->size() )
   {
      DIA_TR_ERR( "vFsmStartProcessing: unable to start processing. no data." );

      return;
   }

   m_messageRx_sp    = msg_sp;
   m_activeServiceId = m_messageRx_sp->getDataU8( defsUds::DIA_C_U8_UDS_OFFSET_SID );
   m_isProcessing    = true;

   initializeEngineUds();

   if( nullptr == m_engineUds_p )
   {
      DIA_TR_WRN( "m_engineUds_p is nullptr" );

      return;
   }

   if( false == m_activityStatus )
   {
      setActivityStatus( true );
   }

   tDiaResult result { m_engineUds_p->startDiagnosticRequest( m_messageRx_sp ) };

   // Hint: In case that no handler in the chain of responsibility has handled the message, DiagSessionUds::startDiagnosticRequest() returns DIA_E_NOT_AVAILABLE.
   // This is neither an error nor a warning in this case, therefore it will be filtered out in the next line.
   if( ( DIA_SUCCESS != result ) && ( DIA_E_NOT_AVAILABLE != result ) )
   {
      DIA_TR_WRN( "DiagSessionUds.startDiagnosticRequest() returned with Error: %x", result );
   }
}

// ------------------------------------------------------------------------------------------------

void Conversation::vFsmRequestProcessed( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   m_activeServiceId = 0x00U;
   m_isProcessing    = false;
   m_messageRx_sp    = nullptr;
}

// ------------------------------------------------------------------------------------------------

void Conversation::vFsmResetConversationStatus( void* /*f_arg_p*/ )
{
   setRequestStatus( false );
   setActivityStatus( false );
}

// ------------------------------------------------------------------------------------------------

void Conversation::vFsmStopProcessing( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();

   initializeEngineUds();

   if( nullptr != m_engineUds_p )
   {
      (void) m_engineUds_p->cancelDiagnosticRequest( m_testerAddress );
   }
}

// ------------------------------------------------------------------------------------------------

void Conversation::vFsmSendBusyRepeatWithCondition( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();

   bool isResponseOnSecondDeclinedRequest { true };

   initializeEngineUds();

   if( ( nullptr != m_engineUds_p ) && ( nullptr != m_engineUds_p->getConversationManager() ) )
   {
      isResponseOnSecondDeclinedRequest = m_engineUds_p->getConversationManager()->getResponseOnSecondDeclinedRequest();
   }

   if( isResponseOnSecondDeclinedRequest )
   {
      if( 0U == m_activeServiceId )
      {
         DIA_TR_ERR( "No service information available !" );
      }
      else
      {
         DIA_TR_INF( "Send BusyRepeat because ResponseOnSecondDeclinedRequest is true." );

         auto init        = { defsUds::DIA_C_U8_UDS_SID_NEGATIVE_RESPONSE, m_activeServiceId, defsUds::DIA_E_U8_UDS_BUSY_REPEAT };
         auto response_sp = std::make_shared<std::vector<uint8_t>>( init );
         sendInternalResponse( m_messageRx_sp, response_sp );
      }
   }
   else
   {
      DIA_TR_INF( "No send BusyRepeat because ResponseOnSecondDeclinedRequest is false." );
   }
}

// ------------------------------------------------------------------------------------------------

void Conversation::vFsmSendGeneralReject( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "ID of active service: 0x%02x (%s)", m_activeServiceId, ukernel::ServiceDetail().getServiceDetailItem( m_activeServiceId ).Mnemonic );

   if( 0U == m_activeServiceId )
   {
      DIA_TR_ERR( "No service information available !" );

      return;
   }

   DIA_TR_INF( "SendGeneralReject" );

   auto init        = { defsUds::DIA_C_U8_UDS_SID_NEGATIVE_RESPONSE, m_activeServiceId, defsUds::DIA_E_U8_UDS_GENERAL_REJECT };
   auto response_sp = std::make_shared<std::vector<uint8_t>>( init );

   sendInternalResponse( m_messageRx_sp, response_sp );
}

// ------------------------------------------------------------------------------------------------

void Conversation::vFsmSendResponsePending( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "ID of active service: 0x%02x (%s)", m_activeServiceId, ukernel::ServiceDetail().getServiceDetailItem( m_activeServiceId ).Mnemonic );

   if( 0U == m_activeServiceId )
   {
      DIA_TR_ERR( "No service information available !" );

      return;
   }

   DIA_TR_INF( "SendResponsePending : m_p2Counter: %d ", m_p2Counter );

   //The property is updated only on the first pending response sent to tester.
   if( DIA_C_U8_PREV_PENDING_RESP_CHECK == m_p2Counter )
   {
      m_messageRx_sp->setPropertyBool( static_cast<std::string>( "ResponsePendingSent" ), true );
   }

   auto init        = { defsUds::DIA_C_U8_UDS_SID_NEGATIVE_RESPONSE, m_activeServiceId, defsUds::DIA_E_U8_UDS_RESPONSE_PENDING };
   auto response_sp = std::make_shared<std::vector<uint8_t>>( init );

   sendInternalResponse( m_messageRx_sp, response_sp );
}

// ------------------------------------------------------------------------------------------------

bool Conversation::bFsmIsP2CounterMaxExceeded( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();

   bool maxExceeded { false };

   // When the counter value is 0XFF then the number of pending responses is infinite, so the maxExceeded is always set to false
   if( DIA_C_CONVERSATION_INFINITE_RESPONSE_PENDING_NRC != m_p2CounterMax )
   {
      maxExceeded = ( m_p2Counter >= m_p2CounterMax );

      if( maxExceeded )
      {
         DIA_TR_INF( "-- m_p2Counter > m_p2CounterMax" );
      }
   }

   return maxExceeded;
}

// ------------------------------------------------------------------------------------------------

bool Conversation::bFsmIsS3TimerRequired( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();

   m_fsmIsS3TimerRequired = ( m_requestedSession != getDefaultSessionId() );

   DIA_TR_INF( "returning %d", m_fsmIsS3TimerRequired );

   return m_fsmIsS3TimerRequired;
}

// ------------------------------------------------------------------------------------------------

bool Conversation::bFsmIsS3TimerAffected( void* f_arg_p )
{
   DIA_TR_SCOPE();

   bool bDoesNotAffectTheS3Timer { false };

   if( nullptr != m_messageRx_sp )
   {
      ( void ) m_messageRx_sp->getPropertyBool( static_cast<std::string>( "bDoesNotAffectTheS3Timer" ), bDoesNotAffectTheS3Timer );
   }
   else if( nullptr != f_arg_p )
   {
      ukernel::Message& msg { *static_cast<ukernel::Message*>( f_arg_p ) };

      if( DIA_SUCCESS != msg.getPropertyBool( static_cast<std::string>( "bDoesNotAffectTheS3Timer" ), bDoesNotAffectTheS3Timer ) )
      {
         DIA_TR_INF( "bDoesNotAffectTheS3Timer is not present on request!" );
      }
   }
   else
   {
      DIA_TR_WRN( "Could not deduce if the S3Timer is affected!" );
   }

   bool retVal { false == bDoesNotAffectTheS3Timer };

   DIA_TR_INF( "returning %d", retVal );

   return retVal;
}

// ------------------------------------------------------------------------------------------------

bool Conversation::bFsmIsEcuResetActive( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();

   bool             bEcuResetIsActive { false };
   tDiaResult const propertyGet { dia::props::getProperty( dia::props::DIA_PROP_ECU_RESET_ACTIVE, bEcuResetIsActive ) };

   if( propertyGet != DIA_SUCCESS )
   {
      DIA_TR_ERR( "Failed to retrieve DIA_PROP_ECU_RESET_ACTIVE (errCode = 0x%08X).", propertyGet );
   }
   else
   {
      DIA_TR_INF( "bEcuResetIsActive = %u", bEcuResetIsActive );
   }

   return bEcuResetIsActive;
}

// ------------------------------------------------------------------------------------------------

bool Conversation::bFsmIsS3TimerStarted( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();

   return m_timerS3.isArmed();
}

// ------------------------------------------------------------------------------------------------

void Conversation::vFsmStartTimerS3( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   (void) m_timerS3.setTime( m_s3Timeout, 0U );
}

// ------------------------------------------------------------------------------------------------

void Conversation::vFsmStopTimerS3( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
   (void) m_timerS3.setTime( 0U, 0U );
}

// ------------------------------------------------------------------------------------------------

void Conversation::vFsmSetSuppressResponse( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();

   if( nullptr != m_messageRx_sp )
   {
      DIA_TR_INF( "set canceled_request to message." );
      m_messageRx_sp->setPropertyBool( static_cast<std::string>( "CanceledRequest" ), true );
   }
}

// ------------------------------------------------------------------------------------------------

void Conversation::vFsmActivated( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();
}

// ------------------------------------------------------------------------------------------------

void Conversation::vFsmDeactivated( void* /*f_arg_p*/ )
{
   DIA_TR_SCOPE();

   initializeEngineUds();

   if( ( nullptr != m_engineUds_p ) && ( nullptr != m_engineUds_p->getConversationManager() ) )
   {
      (void) m_engineUds_p->getConversationManager()->postDeactivateConversationEvent( this );
   }
   setRequestStatus( false );
}

// ------------------------------------------------------------------------------------------------

bool Conversation::isResponsePendingNRCSent() const
{
   DIA_TR_SCOPE();
   bool retval { false };

   DIA_TR_INF( "m_p2Counter : %d", m_p2Counter );

   if( m_p2Counter > 0U ) // When NRC 0x78 is sent for pending response, then this counter holds the no of times it is sent
   {
      retval = true;
   }

   return retval;
}

// ------------------------------------------------------------------------------------------------

void Conversation::sendInternalResponse( std::shared_ptr<ukernel::Message> f_msg_sp, std::shared_ptr<std::vector<uint8_t>> f_responseData_sp )
{
   DIA_TR_SCOPE();

   if( nullptr == f_msg_sp )
   {
      DIA_TR_WRN( "f_msg_sp is nullptr." );

      return;
   }

   initializeEngineUds();

   if( nullptr != m_engineUds_p )
   {
      m_engineUds_p->sendInternalResponse( f_msg_sp, f_responseData_sp );
   }
}

// ------------------------------------------------------------------------------------------------

void Conversation::resetSessionChangeIsActive()
{
   DIA_TR_SCOPE();

   if( m_sessionChangeIsActive )
   {
      m_sessionChangeIsActive = false;
      DIA_DBG_TR_INF( "m_sessionChangeIsActive set to false" );
   }
}

// ------------------------------------------------------------------------------------------------

void Conversation::checkUpdateP2Timing()
{
   DIA_TR_SCOPE();

   if( true == m_needToUpdateP2Timing )
   {
      m_p2ValueReducedByThreshold    = m_p2ValueReducedByThresholdUpdate;
      m_p2ExtValueReducedByThreshold = m_p2ExtValueReducedByThresholdUpdate;
      m_needToUpdateP2Timing         = false;

      DIA_TR_INF( "Updating P2 timing (P2=%dms, P2*=%dms)", m_p2ValueReducedByThreshold, m_p2ExtValueReducedByThreshold );
   }
}

// ------------------------------------------------------------------------------------------------

void Conversation::setSessionChangeIsActive( std::shared_ptr<ukernel::Message> f_msgTx_sp )
{
   DIA_TR_SCOPE();

   if( nullptr == f_msgTx_sp )
   {
      DIA_TR_WRN( "f_msgTx_sp is nullptr." );

      return;
   }

   if( f_msgTx_sp->size() > static_cast<size_t>( 0U ) )
   {
      uint8_t svcId { f_msgTx_sp->getDataU8( static_cast<uint32_t>( defsUds::DIA_C_U8_UDS_OFFSET_SID ) ) };
      svcId = static_cast<uint8_t>( svcId & ~defsUds::DIA_C_U8_UDS_SID_POSITIVE_RESPONSE_MASK );

      if( defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL == svcId )
      {
         if( f_msgTx_sp->size() > static_cast<size_t>( defsUds::DIA_C_U8_UDS_OFFSET_SUBFUNCTION ) )
         {
            m_requestedSession      = f_msgTx_sp->getDataU8( defsUds::DIA_C_U8_UDS_OFFSET_SUBFUNCTION );
            m_sessionChangeIsActive = true;

            DIA_TR_INF( " m_requestedSession      = %u", m_requestedSession );
            DIA_TR_INF( " m_sessionChangeIsActive = %d", m_sessionChangeIsActive );
         }
      }
   }
}

// ------------------------------------------------------------------------------------------------

void Conversation::setUpdateP2Timing( uint16_t f_p2ValueReducedByThreshold, uint32_t f_p2ExtValueReducedByThreshold )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "P2=%dms, P2*=%dms", f_p2ValueReducedByThreshold, f_p2ExtValueReducedByThreshold );

   m_p2ValueReducedByThresholdUpdate    = f_p2ValueReducedByThreshold;
   m_p2ExtValueReducedByThresholdUpdate = f_p2ExtValueReducedByThreshold;
   m_needToUpdateP2Timing               = true;
}

// ------------------------------------------------------------------------------------------------

} // namespace engine

} // namespace dia
