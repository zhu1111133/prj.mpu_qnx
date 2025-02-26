//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include "ClientAuthenticationState.h"

#include <dia/vrteplugin/rbdiag/udsservices/authentication/IAuthenticationManager.h>
#include <dia_defsUds.h>
#include <dia_EngineManager.h>
#include <dia_InterfaceManager.h>
#include <array>
#include <dia_Session.h>
#include <dia_trace.h>

#include <cstring>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

namespace authentication {

namespace {

const char* AuthenticatedStateName   = "Authenticated";
const char* DeauthenticatedStateName = "Deauthenticated";

} // namespace


ClientAuthenticationState::ClientAuthenticationState( uint16_t f_clientAddress, uint32_t f_authenticationTimeoutInMs )
   : IClientAuthenticationState(),
     ukernel::ITimerListener(),
     engine::IConversationListenerImpl(),
     ClientAuthenticationStateFsm::FsmBehaviour(),
     m_clientAddress{ f_clientAddress },
     m_authenticationTimeoutInMs{ f_authenticationTimeoutInMs }
{
   // create the state machine object
   m_fsm_p = ClientAuthenticationStateFsm::Fsm::createFSM( this );

   m_fsm_p->setOnProcessEventCallback(
      []( const std::string& evName, const std::string& stateName )
                  {
                     DIA_TR_LAMBDA_INF( "ClientAuthenticationStateFsm: process event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
                  }
      );
   m_fsm_p->setOnTriggerEventCallback(
      []( const std::string& evName, const std::string& stateName )
                  {
                     DIA_TR_LAMBDA_INF( "ClientAuthenticationStateFsm: trigger event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
                  }
      );

   // initialize the conversation status.
   initConversationStatus();

   // create the client inactivity timer.
   initClientInactivityTimer();

   // create the override default roles timer.
   initOverrideDefaultRolesTimer();

   // register listener for conversation
   if( DIA_SUCCESS != ukernel::setInterfaceListener<engine::IConversationListener>( this ) )
   {
      DIA_TR_ERR( " ukernel::setInterfaceListener returned with error. " );
   }
   m_fsmInitialized = true;
}

ClientAuthenticationState::~ClientAuthenticationState()
{
   DIA_TR_SCOPE();

   if( ( DIA_SUCCESS != m_clientInactivityTimer.removeTimerListener( this ) ) || ( DIA_SUCCESS != m_clientInactivityTimer.deleteTimer() ) )
   {
      DIA_TR_ERR( " Client inactivity timer: removeTimerListener or deleteTimer returned with error. " );
   }

   if( ( DIA_SUCCESS != m_overrideDefaultRoleTimer.removeTimerListener( this ) ) || ( DIA_SUCCESS != m_overrideDefaultRoleTimer.deleteTimer() ) )
   {
      DIA_TR_ERR( " Override default roles timer: removeTimerListener or deleteTimer returned with error. " );
   }
}

void ClientAuthenticationState::initConversationStatus()
{
   DIA_TR_SCOPE();

   auto               engineMgr_p = engine::getInstanceOfEngineManager();
   engine::EngineUds* engineUds_p { nullptr };

   if( ( nullptr != engineMgr_p ) && ( DIA_SUCCESS == engineMgr_p->queryEngineUdsServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engineUds_p ) ) && ( nullptr != engineUds_p ) )
   {
      if( ( nullptr != engineUds_p->getConversationManager() ) && ( nullptr != engineUds_p->getConversationManager()->getConversation( m_clientAddress ) ) )
      {
         m_currentActivityStatus = engineUds_p->getConversationManager()->getConversation( m_clientAddress )->getActivityStatus();
      }
   }
}

void ClientAuthenticationState::initClientInactivityTimer()
{
   DIA_TR_SCOPE();

   auto retVal = m_clientInactivityTimer.createTimer();

   if( DIA_SUCCESS != retVal )
   {
      DIA_TR_ERR( " Unable to create client inactivity timer. " );

      return;
   }

   retVal = m_clientInactivityTimer.addTimerListener( this );

   if( DIA_SUCCESS != retVal )
   {
      DIA_TR_ERR( " Unable to set listner for client inactivity timer. " );

      return;
   }
}

void ClientAuthenticationState::initOverrideDefaultRolesTimer()
{
   DIA_TR_SCOPE();
   auto retVal = m_overrideDefaultRoleTimer.createTimer();

   if( DIA_SUCCESS != retVal )
   {
      DIA_TR_ERR( " Unable to create timer for maintaining overriden default roles. " );

      return;
   }

   retVal = m_overrideDefaultRoleTimer.addTimerListener( this );

   if( DIA_SUCCESS != retVal )
   {
      DIA_TR_ERR( " Unable to set listener timer maintaining overriden default roles. " );

      return;
   }
}

tDiaResult ClientAuthenticationState::hasRole( DiagnosticAuthRoleType f_role ) const
{
   DIA_TR_SCOPE();

   // Roles are set as long as the tester is authenticated. Therefore, the authentication state is not checked here.
   if( ( f_role & m_roles ) != 0UL )
   {
      DIA_TR_INF( "requested role available and tester is authenticated" );

      return DIA_SUCCESS;
   }

   if( ( m_overriddenDefaultRoles & f_role ) != 0UL )
   {
      DIA_TR_INF( "requested role available in overridden default roles" );

      return DIA_SUCCESS;
   }

   return DIA_FAILED;
}

void ClientAuthenticationState::setRolesAndAuthenticate( DiagnosticAuthRoleType f_roles )
{
   DIA_TR_SCOPE();

   m_roles = f_roles;
   revokeOverriddenDefaultRoles();
   m_dynamicAccessList.clear(); // if an already authenticated client is authenticated again by the application
   m_fsm_p->acceptEvent( ClientAuthenticationStateFsm::FsmEvent::evAuthenticate, nullptr );
}

void ClientAuthenticationState::executeDeauthentication()
{
   DIA_TR_SCOPE();

   m_fsm_p->acceptEvent( ClientAuthenticationStateFsm::FsmEvent::evDeauthenticate, nullptr );
}

DiagnosticAuthState ClientAuthenticationState::getState() const
{
   DIA_TR_SCOPE();

   DiagnosticAuthState state { DiagnosticAuthState::kDeAuthenticated };

   const char* stateName = m_fsm_p->getStateName();

   if( std::strncmp( stateName, AuthenticatedStateName, 255U ) == 0 )
   {
      state = DiagnosticAuthState::kAuthenticated;
   }

   if( std::strncmp( stateName, DeauthenticatedStateName, 255U ) == 0 )
   {
      state = DiagnosticAuthState::kDeAuthenticated;
   }

   return state;
}

void ClientAuthenticationState::vOnConversationStatusUpdate( const engine::Conversation& f_conversation, bool f_newStatus, bool )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "m_clientAddress=0x%x conversation tester address=0x%x conversation status=%d", m_clientAddress, f_conversation.getTesterAddress(), f_newStatus );

   // The activity status change can also occur due to replacement of conversation by a higher priority client.
   // Core will notify the conversation before the replacement is done so that we have a chance to start the timer.
   if( m_clientAddress == f_conversation.getTesterAddress() )
   {
      m_currentActivityStatus = f_newStatus;
      m_fsm_p->acceptEvent( ClientAuthenticationStateFsm::FsmEvent::evActivityStatusChanged, nullptr );
   }
}

void ClientAuthenticationState::vOnConversationS3TimerElapsed( const engine::Conversation& f_conversation )
{
   DIA_TR_SCOPE();

   if( m_clientAddress == f_conversation.getTesterAddress() )
   {
      m_fsm_p->acceptEvent( ClientAuthenticationStateFsm::FsmEvent::evS3TimerElapsed, nullptr );
   }
}

// FSM actions
void ClientAuthenticationState::deauthenticateClient( void* )
{
   DIA_TR_SCOPE();

   m_roles = 0U;
   m_dynamicAccessList.clear();
}

void ClientAuthenticationState::notifyAuthenticationStateChange( void* )
{
   DIA_TR_SCOPE();

   // Changes in the authentication state should only be sent once the fsm is initialized.
   // Since this is an entry function of Fsm, it is called during initialization of Fsm.
   // This is to be ignored.
   if( !m_fsmInitialized )
   {
      return;
   }

   // Get instance of authentication manager and notify change
   IAuthenticationManager* authenticationManager_p { nullptr };

   if( ( DIA_SUCCESS == ukernel::queryInterface<IAuthenticationManager>( &authenticationManager_p ) ) && ( nullptr != authenticationManager_p ) )
   {
      authenticationManager_p->notifyState( m_clientAddress, getState() );
   }
}

void ClientAuthenticationState::vOnTimerElapsed( ukernel::TimerID f_id )
{
   DIA_TR_SCOPE();

   if( f_id == m_clientInactivityTimer.getID() )
   {
      DIA_TR_INF( "Client inactivity timer elapsed of client 0x%x. Timer id %d.", m_clientAddress, m_clientInactivityTimer.getID() );
      m_fsm_p->acceptEvent( ClientAuthenticationStateFsm::FsmEvent::evAuthenticationTimerElapsed, nullptr );
   }

   if( f_id == m_overrideDefaultRoleTimer.getID() )
   {
      DIA_TR_INF( "Override default roles timer elapsed of client 0x%x. Timer id %d.", m_clientAddress, m_overrideDefaultRoleTimer.getID() );
      revokeOverriddenDefaultRoles();
   }
}

void ClientAuthenticationState::startAuthenticationTimer( void* )
{
   DIA_TR_SCOPE();

   if( 0U != m_authenticationTimeoutInMs )
   {
      DIA_TR_INF( "Starting client inactivity timer of client 0x%x for %d ms.", m_clientAddress, m_authenticationTimeoutInMs );
      (void) m_clientInactivityTimer.setTime( m_authenticationTimeoutInMs, 0U );
   }
   else
   {
      DIA_TR_ERR( "Unable to start client inactivity timer due to invalid timeout value." );
   }
}

void ClientAuthenticationState::startOverrideDefaultRoleTimer( std::uint32_t f_timeout )
{
   DIA_TR_SCOPE();

   if( 0U != f_timeout )
   {
      DIA_TR_INF( "Starting override default role timer for %d ms.", f_timeout );
      (void) m_overrideDefaultRoleTimer.setTime( f_timeout, 0U );
   }
   else
   {
      DIA_TR_ERR( "Unable to start override default role timer due to invalid timeout value." );
   }
}

void ClientAuthenticationState::stopAuthenticationTimer( void* )
{
   DIA_TR_SCOPE();
   (void) m_clientInactivityTimer.setTime( 0U, 0U );
}

void ClientAuthenticationState::stopOverrideDefaultRoleTimer()
{
   DIA_TR_SCOPE();
   (void) m_overrideDefaultRoleTimer.setTime( 0U, 0U );
}

void ClientAuthenticationState::overrideDefaultRoles( DiagnosticAuthRoleType f_roles, std::uint32_t f_timeout )
{
   DIA_TR_SCOPE();
   m_overriddenDefaultRoles         = f_roles;
   m_overrideDefaultRoleTimeoutInMs = f_timeout;
   startOverrideDefaultRoleTimer( f_timeout );
}

void ClientAuthenticationState::revokeOverriddenDefaultRoles()
{
   DIA_TR_SCOPE();
   m_overriddenDefaultRoles         = 0U;
   m_overrideDefaultRoleTimeoutInMs = 0U;
   stopOverrideDefaultRoleTimer();
}

void ClientAuthenticationState::refreshTimer()
{
   DIA_TR_SCOPE();

   if( m_clientInactivityTimer.isArmed() )
   {
      DIA_TR_INF( "Restarting client inactivity timer for %d ms.", m_authenticationTimeoutInMs );
      (void) m_clientInactivityTimer.restart( m_authenticationTimeoutInMs );
   }

   if( m_overrideDefaultRoleTimer.isArmed() )
   {
      DIA_TR_INF( "Restarting override default role timer for %d ms.", m_overrideDefaultRoleTimeoutInMs );
      (void) m_overrideDefaultRoleTimer.restart( m_overrideDefaultRoleTimeoutInMs );
   }
}

// FSM guards
bool ClientAuthenticationState::isActive( void* )
{
   DIA_TR_SCOPE();

   return m_currentActivityStatus;
}

std::unique_ptr<IClientAuthenticationState> IClientAuthenticationState::create( uint16_t f_clientAddress, uint32_t f_authenticationTimeoutInMs )
{
   DIA_TR_SCOPE();

   return std::move( std::make_unique<ClientAuthenticationState>( f_clientAddress, f_authenticationTimeoutInMs ) );
}

void ClientAuthenticationState::assignDynamicAccessList( std::vector<DynamicAccessListType>&& f_dynamicAccessList )
{
   DIA_TR_SCOPE();
   m_dynamicAccessList.clear(); // dynamic access list is always overwritten
   m_dynamicAccessList = std::move( f_dynamicAccessList );
}

bool ClientAuthenticationState::isRequestMatchingDynamicListPattern( const std::vector<uint8_t>& f_requestAsBytes, const struct DynamicAccessListType& f_dynamicListPattern )
{
   DIA_TR_SCOPE();

   if( f_requestAsBytes.empty() )
   {
      return false;
   }

   for(std::uint8_t i = 0; i < f_dynamicListPattern.bytePattern.size(); ++i)
   {
      if( f_dynamicListPattern.byteMatchOperationPattern[i] == ByteMatchOperationType::enInvalid )
      {
         // pattern matching finished successfully
         return true;
      }

      if( i >= f_requestAsBytes.size() )
      {
         // the pattern is not valid as it is larger than the request
         return false;
      }

      // Check if the byte should be matched or can be ignored.
      if( ( f_dynamicListPattern.byteMatchOperationPattern[i] == ByteMatchOperationType::enMatch ) && ( f_dynamicListPattern.bytePattern[i] != f_requestAsBytes[i] ) )
      {
         // received request did not match with provided pattern
         return false;
      }
   }

   return true;
}

std::vector<uint8_t> ClientAuthenticationState::getRequestAsBytes( uint32_t f_request )
{
   // f_request can be 1 byte, 2 bytes, 3 bytes or 4 bytes with zeros appended at front.
   constexpr std::uint32_t ONE_BYTE_SHIFT { 8U };
   std::vector<uint8_t>    requestBytes {};

   while( f_request != 0 )
   {
      requestBytes.push_back( static_cast<uint8_t>( f_request & 0xFF ) );
      f_request >>= ONE_BYTE_SHIFT;
   }

   // reverse the vector to get the SID at position 0
   std::reverse( requestBytes.begin(), requestBytes.end() );

   return requestBytes;
}

tDiaResult ClientAuthenticationState::isRequestSupportedInDynamicList( uint32_t f_request ) const
{
   DIA_TR_SCOPE();

   if( m_dynamicAccessList.empty() )
   {
      DIA_TR_DBG( "m_clientAddress=0x%x : dynamic access list is empty. Request: 0x%x", m_clientAddress, f_request );

      return DIA_FAILED;
   }
   auto requestAsBytes = getRequestAsBytes( f_request );

   for(const auto& dynamicListPattern : m_dynamicAccessList)
   {
      if( isRequestMatchingDynamicListPattern( requestAsBytes, dynamicListPattern ) )
      {
         DIA_TR_INF( "m_clientAddress=0x%x : Match for request: 0x%x found in dynamic access list. ", m_clientAddress, f_request );

         return DIA_SUCCESS;
      }
   }

   DIA_TR_DBG( "m_clientAddress=0x%x : Match for request: 0x%x not found in dynamic access list. ", m_clientAddress, f_request );

   return DIA_FAILED;
}

} // namespace authentication

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
