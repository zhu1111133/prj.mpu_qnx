/*!
 * \file       dia_ResponseOnEventScheduler.cpp
 *
 * \brief      ROE Scheduler base class
 *
 * \details    ROE Scheduler base class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_ResponseOnEventScheduler.h"

#include <dia_Timer.h>
#include <dia_EngineManager.h>
#include <dia_MessageBufferUDS.h>
#include <dia_EngineUds.h>
#include <dia_CommChannelDoIP.h>
#include <dia_ConversationManager.h>

#include "dia_ResponseOnEventTimer.h"
#include "dia_ResponseOnEventManager.h"

namespace dia {

namespace roe {

//------------------------------------------------------------------------------

tDiaResult ResponseOnEventScheduler::setup()
{
   DIA_TR_SCOPE();

   dia_ResponseOnEventSchedulerFSM::Fsm* fsm_p { nullptr };
   const bool                            bCreateFsmResult { dia_ResponseOnEventSchedulerFSM::Fsm::createFSM( &fsm_p, this ) };

   if( false == bCreateFsmResult )
   {
      DIA_TR_ERR( "Failed to create the FSM" );

      return DIA_FAILED;
   }

   m_fsm_up.reset( fsm_p );

   return DIA_SUCCESS;
}

//------------------------------------------------------------------------------

tDiaResult ResponseOnEventScheduler::postEvent( std::shared_ptr<ukernel::Event>&& f_event_sp )
{
   DIA_TR_SCOPE();

   engine::EngineManager* engineManager_p { engine::getInstanceOfEngineManager() };

   if( nullptr != engineManager_p )
   {
      return engineManager_p->postEvent( std::move( f_event_sp ) );
   }
   else
   {
      DIA_TR_ERR( "Failed to get the engine manager" );
   }

   return DIA_FAILED;
}

tDiaResult ResponseOnEventScheduler::postEvent( dia_ResponseOnEventSchedulerFSM::FsmEvent f_event, void* f_arg_p ) const
{
   DIA_TR_SCOPE();
   DIA_ASSERT( nullptr != m_fsm_up );

   std::shared_ptr<ukernel::Event> event_sp { std::make_shared<ukernel::Event>( "DIA_ROE_EVENT",
                                                                                [this, f_event, f_arg_p]( void )
            {
               if( nullptr != m_fsm_up )
               {
                  m_fsm_up->acceptEvent( f_event, f_arg_p );
               }
               else
               {
                  DIA_TR_ERR( "[DIA_ROE_EVENT] Found nullptr FSM on event dispatch!" );
               }
            } )
   };

   return postEvent( std::move( event_sp ) );
}

tDiaResult ResponseOnEventScheduler::postStartEvent()
{
   DIA_TR_SCOPE();

   if( true == m_isRunning.exchange( true ) )
   {
      DIA_TR_WRN( "Scheduler already started!" );

      return DIA_SUCCESS;
   }

   const tDiaResult result { postEvent( dia_ResponseOnEventSchedulerFSM::FsmEvent::evStart, nullptr ) };

   if( DIA_SUCCESS != result )
   {
      m_isRunning = false;
      DIA_TR_ERR( "Failed to post the start event!" );
   }

   return result;
}

tDiaResult ResponseOnEventScheduler::postStopEvent()
{
   DIA_TR_SCOPE();

   if( false == m_isRunning.exchange( false ) )
   {
      DIA_TR_WRN( "Scheduler already stopped!" );

      return DIA_SUCCESS;
   }

   const tDiaResult result { postEvent( dia_ResponseOnEventSchedulerFSM::FsmEvent::evStop, nullptr ) };

   if( DIA_SUCCESS != result )
   {
      m_isRunning = true;
      DIA_TR_ERR( "Failed to post the stop event!" );
   }

   return result;
}

tDiaResult ResponseOnEventScheduler::postClearEvent() const
{
   DIA_TR_SCOPE();

   const tDiaResult result { postEvent( dia_ResponseOnEventSchedulerFSM::FsmEvent::evClear, nullptr ) };

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Failed to post the clear event!" );
   }

   return result;
}

//-----------------------------------------------------------------------------

dia::engine::EngineUds* ResponseOnEventScheduler::queryEngineUds()
{
   dia::engine::EngineUds* engineUds_p { nullptr };

   dia::engine::EngineManager* engineMgr_p { engine::getInstanceOfEngineManager() };

   if( ( nullptr == engineMgr_p ) ||
       ( DIA_SUCCESS != engineMgr_p->queryEngineUdsServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engineUds_p ) ) )
   {
      DIA_TR_ERR( "Failed to query the engine uds instance" );

      return nullptr;
   }

   return engineUds_p;
}

tDiaResult ResponseOnEventScheduler::postEventOnConversationManagerThread( std::shared_ptr<ukernel::Event>& f_event_sp )
{
   DIA_TR_SCOPE();

   dia::engine::EngineUds* engineUds_p { queryEngineUds() };

   if( nullptr == engineUds_p )
   {
      DIA_TR_ERR( "Error: engineUds_p is nullptr!" );

      return DIA_FAILED;
   }

   std::shared_ptr<dia::engine::ConversationManager> conversationManager_sp { engineUds_p->getConversationManager() };

   if( nullptr != conversationManager_sp )
   {
      return conversationManager_sp->postEvent( f_event_sp );
   }
   else
   {
      DIA_TR_ERR( "Failed to get the conversation manager" );
   }

   return DIA_FAILED;
}

//FSM actions ------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void ResponseOnEventScheduler::vFsmStartScheduler( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   const tDiaResult result { m_timer.addTimerListener( this ) };

   if( DIA_SUCCESS != result )
   {
      m_isRunning = false;
      DIA_TR_ERR( "Failed to start the timer!" );
   }
   else
   {
      DIA_TR_INF( "Successfully started the scheduler!" );
   }
}

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void ResponseOnEventScheduler::vFsmStopScheduler( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   const tDiaResult result { m_timer.removeTimerListener( this ) };

   if( DIA_SUCCESS != result )
   {
      m_isRunning = true;
      DIA_TR_ERR( "Failed to stop the timer!" );
   }
   else
   {
      m_isRunning = false;
      DIA_TR_INF( "Successfully stopped the scheduler!" );
   }
}

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void ResponseOnEventScheduler::vFsmMarkAsPendingStart( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( true == m_isPendingStart.exchange( true ) )
   {
      DIA_TR_WRN( "Scheduler is already pending start!" );
   }
}

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void ResponseOnEventScheduler::vFsmUnmarkAsPendingStart( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( false == m_isPendingStart.exchange( false ) )
   {
      DIA_TR_WRN( "Scheduler was not pending start!" );
   }
}

//FSM guards -------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
bool ResponseOnEventScheduler::bHasAnyEvents( void* /*pArg*/ )
{
   return 0U < getNumberOfConfiguredEvents();
}

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
bool ResponseOnEventScheduler::bIsMarkedAsPendingStart( void* /*pArg*/ )
{
   return m_isPendingStart;
}

//------------------------------------------------------------------------------

tDiaResult ResponseOnEventScheduler::processServiceToRespondTo( ResponseOnEventServiceToRespondToRecord const& f_serviceToRespondTo )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ResponseOnEventManager> roeManager_sp { getInstanceOfResponseOnEventManager() };

   if( nullptr == roeManager_sp )
   {
      DIA_TR_ERR( "[Unexpected] The ROE manager is nullptr!" );

      return DIA_FAILED;
   }

   const TesterSA destinationAddress { roeManager_sp->getLastStartedByTesterSA() };

   // 1. check that there is a valid DoIp channel for the destination address
   tDiaResult result { checkDoIpChannelExists( destinationAddress ) };

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "An error occurred during the validating of the DoIp channel for tester address %hu!, retCode: %d", destinationAddress, result );

      return result;
   }

   // 2. check that a conversation can be established (not busy)
   result = checkConversationIsPossible();

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "An error occurred during the checking if the engine is busy! retCode: %d", result );

      return result;
   }

   return triggerServiceToRespondTo( f_serviceToRespondTo );
}

std::shared_ptr<ukernel::Message> ResponseOnEventScheduler::buildSTRTMessage( ResponseOnEventServiceToRespondToRecord const& f_serviceToRespondTo )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ResponseOnEventManager> roeManager_sp { getInstanceOfResponseOnEventManager() };

   if( nullptr == roeManager_sp )
   {
      DIA_TR_ERR( "[Unexpected] The ROE manager is nullptr!" );

      return nullptr;
   }

   std::vector<uint8_t> txBuffer {};

   txBuffer.resize( 1U + f_serviceToRespondTo.getParametersCount() );

   size_t i { 0U };

   // SID
   txBuffer[i] = f_serviceToRespondTo.getSID();

   // Parameters
   for( const uint8_t paramByte : f_serviceToRespondTo.getParameters() )
   {
      ++i;
      txBuffer[i] = paramByte;
   }

   std::shared_ptr<ukernel::Message> message_sp { std::make_shared<ukernel::Message>() };

   if( nullptr == message_sp )
   {
      DIA_TR_ERR( "Failed to allocate Message!" );

      return nullptr;
   }

   message_sp->setProtocol( std::string( "UDS" ) );
   // RULECHECKER_comment(1, 1, check_cast_pointer_to_integer, "legacy code, to be further analyzed, see PWI #38711", true);
   message_sp->setCookie( dia::tCookieType( this ) );
   message_sp->setPropertyUInt64( std::string( "TesterAddress" ), static_cast<uint64_t>( roeManager_sp->getLastStartedByTesterSA() ) );
   message_sp->setPropertyUInt64( std::string( "TesterPriority" ), static_cast<uint64_t>( roeManager_sp->getLastStartedByTesterPriority() ) );
   message_sp->setPropertyBool( std::string( "bDoesNotAffectTheS3Timer" ), true );

   const tDiaResult assignResult { message_sp->assignData( std::make_shared<std::vector<uint8_t>>( txBuffer ) ) };

   if( DIA_SUCCESS != assignResult )
   {
      DIA_TR_ERR( "Failed to assign data into the message object!" );

      return nullptr;
   }

   return message_sp;
}

tDiaResult ResponseOnEventScheduler::triggerServiceToRespondTo( ResponseOnEventServiceToRespondToRecord const& f_serviceToRespondTo )
{
   DIA_TR_SCOPE();

   std::shared_ptr<ukernel::Message> message_sp { buildSTRTMessage( f_serviceToRespondTo ) };

   if( nullptr == message_sp )
   {
      DIA_TR_ERR( "Failed to create Message!" );

      return DIA_FAILED;
   }

   dia::engine::EngineUds* engineUds_p { queryEngineUds() };

   if( nullptr == engineUds_p )
   {
      DIA_TR_ERR( "Error: engineUds_p is nullptr!" );

      return DIA_FAILED;
   }

   return engineUds_p->onDiagnosticRequest( std::move( message_sp ) );
}

//------------------------------------------------------------------------------

tDiaResult ResponseOnEventScheduler::checkDoIpChannelExists( TesterSA f_testerAddress )
{
   DIA_TR_SCOPE();

   doip::CommChannelDoIP* commChannelDoIP { doip::getInstanceOfCommChannelDoIP() };

   if( nullptr == commChannelDoIP )
   {
      DIA_TR_ERR( "CommChannelDoIP is null!" );

      return DIA_FAILED;
   }

   // check if there is a connected channel for our tester address
   const bool bIsConnected { commChannelDoIP->isConnected( f_testerAddress ) };

   return bIsConnected ? DIA_SUCCESS : DIA_E_NOT_AVAILABLE;
}

tDiaResult ResponseOnEventScheduler::checkConversationIsPossible()
{
   DIA_TR_SCOPE();

   dia::engine::EngineUds* engineUds_p { queryEngineUds() };

   if( nullptr == engineUds_p )
   {
      DIA_TR_ERR( "Error: engineUds_p is nullptr!" );

      return DIA_FAILED;
   }

   std::shared_ptr<engine::Conversation> conversation_sp = engineUds_p->getConversation();

   if( nullptr == conversation_sp )
   {
      DIA_TR_ERR( "Conversaton is null!" );

      return DIA_FAILED;
   }

   if( true == conversation_sp->getRequestStatus() )
   {
      return DIA_E_NOT_AVAILABLE;
   }

   return DIA_SUCCESS;
}

//------------------------------------------------------------------------------

} // roe

} // dia
