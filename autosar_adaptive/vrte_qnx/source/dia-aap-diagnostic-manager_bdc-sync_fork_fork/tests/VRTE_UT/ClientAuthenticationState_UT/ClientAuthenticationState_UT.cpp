//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include <dia/vrteplugin/rbdiag/udsservices/authentication/ClientAuthenticationState.h>

#include <dia/vrteplugin/rbdiag/udsservices/authentication/AuthenticationManagerMock.h>

#include <dia_ConversationSessionListener.h>
#include <dia_EngineManager.h>
#include <dia_IConversationListener.h>
#include <dia_InterfaceManager.h>
#include <dia_Session.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace authentication = dia::vrteplugin::rbdiag::udsservices::authentication;
using ::testing::Return;
using ::testing::_;

namespace dia {

namespace engine {

EngineManager* EngineManager::mpInstance { nullptr };
EngineManager* getInstanceOfEngineManager()
{
   return EngineManager::getInstance();
}

} // namespace engine

} // namespace dia

/// @brief Test fixture for ClientAuthentication test.
class ClientAuthenticationState_UT
   : public ::testing::Test
{
public:
   void SetUp() override
   {
      m_engineManagerMock = dia::engine::getInstanceOfEngineManager();
      EXPECT_CALL( m_interfaceManagerConversationMock, setInterfaceListener ).WillOnce( Return( dia::DIA_SUCCESS ) );
      m_conversationManager = std::make_shared<dia::engine::ConversationManager>( 1U, "test" );
      m_conversation        = std::make_shared<dia::engine::Conversation>( "1" );
      EXPECT_CALL( m_authenticationTimerMock, removeTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
      EXPECT_CALL( m_authenticationTimerMock, deleteTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   }

   void TearDown() override
   {
      m_clientAuthenticationState = nullptr;
      delete dia::engine::EngineManager::mpInstance;
      dia::engine::EngineManager::mpInstance = nullptr;
      m_engineManagerMock                    = nullptr;
      m_conversation                         = nullptr;
      m_conversationManager                  = nullptr;
   }

   std::unique_ptr<authentication::ClientAuthenticationState>                 m_clientAuthenticationState { nullptr };
   authentication::AuthenticationManagerMock                                  m_authenticationManagerMock;
   dia::ukernel::InterfaceManagerMock<authentication::IAuthenticationManager> m_interfaceManagerMock;
   dia::ukernel::InterfaceManagerMock<dia::engine::IConversationListener>     m_interfaceManagerConversationMock;
   std::shared_ptr<dia::engine::Conversation>                                 m_conversation;
   std::shared_ptr<dia::engine::ConversationManager>                          m_conversationManager;
   dia::engine::EngineManager*                                                m_engineManagerMock;
   dia::engine::EngineUds                                                     m_engineUdsMock;
   dia::ukernel::TimerMock                                                    m_authenticationTimerMock;
};

struct DynamicAccessListTestParameters
{
   std::uint32_t                         serviceRequest;
   authentication::DynamicAccessListType dynamicAccessListPattern;
   dia::tDiaResult                       expectedOutcome;

   DynamicAccessListTestParameters( std::uint32_t serviceRequest, authentication::DynamicAccessListType dynamicAccessListPattern, dia::tDiaResult expectedOutcome )
      : serviceRequest( serviceRequest ),
        dynamicAccessListPattern( dynamicAccessListPattern ),
        expectedOutcome( expectedOutcome )
   {
   }
};

class DynamicAccessList_UT
   : public ::testing::TestWithParam<DynamicAccessListTestParameters>
{
public:
   void SetUp() override
   {
      m_engineManagerMock = dia::engine::getInstanceOfEngineManager();
      EXPECT_CALL( m_interfaceManagerConversationMock, setInterfaceListener ).WillOnce( Return( dia::DIA_SUCCESS ) );
      m_conversationManager = std::make_shared<dia::engine::ConversationManager>( 1U, "test" );
      m_conversation        = std::make_shared<dia::engine::Conversation>( "1" );
      EXPECT_CALL( m_authenticationTimerMock, removeTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
      EXPECT_CALL( m_authenticationTimerMock, deleteTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   }

   void TearDown() override
   {
      m_clientAuthenticationState = nullptr;
      delete dia::engine::EngineManager::mpInstance;
      dia::engine::EngineManager::mpInstance = nullptr;
      m_engineManagerMock                    = nullptr;
      m_conversation                         = nullptr;
      m_conversationManager                  = nullptr;
   }

   std::unique_ptr<authentication::ClientAuthenticationState>                 m_clientAuthenticationState { nullptr };
   authentication::AuthenticationManagerMock                                  m_authenticationManagerMock;
   dia::ukernel::InterfaceManagerMock<authentication::IAuthenticationManager> m_interfaceManagerMock;
   dia::ukernel::InterfaceManagerMock<dia::engine::IConversationListener>     m_interfaceManagerConversationMock;
   std::shared_ptr<dia::engine::Conversation>                                 m_conversation;
   std::shared_ptr<dia::engine::ConversationManager>                          m_conversationManager;
   dia::engine::EngineManager*                                                m_engineManagerMock;
   dia::engine::EngineUds                                                     m_engineUdsMock;
   dia::ukernel::TimerMock                                                    m_authenticationTimerMock;
};

/// @brief This fixture is used to test the handling of requests according to roles given to the client.
class ClientAuthentication_Roles_UT
   : public ClientAuthenticationState_UT
{
   void SetUp() override
   {
      m_engineManagerMock = dia::engine::getInstanceOfEngineManager();
      EXPECT_CALL( m_interfaceManagerConversationMock, setInterfaceListener ).WillOnce( Return( dia::DIA_SUCCESS ) );
      m_conversationManager = std::make_shared<dia::engine::ConversationManager>( 1U, "test" );
      m_conversation        = std::make_shared<dia::engine::Conversation>( "1" );

      EXPECT_CALL( *m_engineManagerMock, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineUds**>() ) ).WillOnce( [this](auto f_arg0, auto f_arg1)
      {
         static_cast<void>( f_arg0 );
         *f_arg1 = &m_engineUdsMock;

         return dia::DIA_SUCCESS;
      } );
      EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
      EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
      EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( true ) );  // initial activity status is true
      EXPECT_CALL( m_authenticationTimerMock, createTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
      EXPECT_CALL( m_authenticationTimerMock, addTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
      EXPECT_CALL( m_authenticationTimerMock, removeTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
      EXPECT_CALL( m_authenticationTimerMock, deleteTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   }
};

/// @brief This test fixture is used to test the handling of authenticated state depending on the status of Diagnostic conversation (activity status and current session).
class ClientAuthenticationState_Timer_UT
   : public ClientAuthenticationState_UT
{
   void SetUp() override
   {
      m_engineManagerMock = dia::engine::getInstanceOfEngineManager();
      EXPECT_CALL( m_interfaceManagerConversationMock, setInterfaceListener ).WillOnce( Return( dia::DIA_SUCCESS ) );
      m_conversationManager = std::make_shared<dia::engine::ConversationManager>( 1U, "test" );
      m_conversation        = std::make_shared<dia::engine::Conversation>( "1" );

      EXPECT_CALL( *m_engineManagerMock, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineUds**>() ) ).WillOnce( [this](auto f_arg0, auto f_arg1)
      {
         static_cast<void>( f_arg0 );
         *f_arg1 = &m_engineUdsMock;

         return dia::DIA_SUCCESS;
      } );

      EXPECT_CALL( m_authenticationTimerMock, createTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
      EXPECT_CALL( m_authenticationTimerMock, addTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
      EXPECT_CALL( m_authenticationTimerMock, removeTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
      EXPECT_CALL( m_authenticationTimerMock, deleteTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   }
};

/// Get default state
TEST_F( ClientAuthentication_Roles_UT, getDefaultState )
{
   m_clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 5000U );
   ASSERT_EQ( authentication::DiagnosticAuthState::kDeAuthenticated, m_clientAuthenticationState->getState() );
}

/// @brief This test fixture tests the case when the authentication manager fails resulting that notifyState will not be called.
TEST_F( ClientAuthentication_Roles_UT, AuthenticationManagerFailed )
{
   m_clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 5000U );

   ASSERT_EQ( authentication::DiagnosticAuthState::kDeAuthenticated, m_clientAuthenticationState->getState() );
   EXPECT_CALL( m_interfaceManagerMock, queryInterface( _ ) ).WillOnce( [this](authentication::IAuthenticationManager** arg0)
   {
      *arg0 = &m_authenticationManagerMock;

      return dia::DIA_FAILED;
   } );

   EXPECT_CALL( m_authenticationTimerMock, setTime( 0, 0 ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationManagerMock, notifyState( 0x767U, authentication::DiagnosticAuthState::kAuthenticated ) ).Times( 0 );

   // Set role and authenticate
   m_clientAuthenticationState->setRolesAndAuthenticate( 0x80U );

   ASSERT_EQ( authentication::DiagnosticAuthState::kAuthenticated, m_clientAuthenticationState->getState() );
}

/// @brief This test fixture tests the case when the EngineUdsServer query fails resulting that getConversation and getActivityStatus will not be called.
TEST_F( ClientAuthenticationState_UT, queryEngineUdsServerFailed )
{
   EXPECT_CALL( *m_engineManagerMock, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineUds**>() ) ).WillOnce( [this](auto f_arg0, auto f_arg1)
   {
      static_cast<void>( f_arg0 );
      *f_arg1 = &m_engineUdsMock;

      return dia::DIA_FAILED;
   } );
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).Times( 0 );
   EXPECT_CALL( *m_conversationManager, getConversation ).Times( 0 );
   EXPECT_CALL( *m_conversation, getActivityStatus ).Times( 0 );
   EXPECT_CALL( m_authenticationTimerMock, createTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationTimerMock, addTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );

   auto clientAuthenticationState = authentication::IClientAuthenticationState::create( 0x767, 5000U );

   ASSERT_NE( nullptr, clientAuthenticationState );
}

/// @brief This test fixture tests the case when the conversation variable is a nullptr then getActivityStatus will not be called.
TEST_F( ClientAuthenticationState_UT, getConversationReturnsNullptr )
{
   EXPECT_CALL( *m_engineManagerMock, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineUds**>() ) ).WillOnce( [this](auto f_arg0, auto f_arg1)
   {
      static_cast<void>( f_arg0 );
      *f_arg1 = &m_engineUdsMock;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillOnce( ::Return( nullptr ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).Times( 0 );
   EXPECT_CALL( m_authenticationTimerMock, createTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationTimerMock, addTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );

   auto clientAuthenticationState = authentication::IClientAuthenticationState::create( 0x767, 5000U );

   ASSERT_NE( nullptr, clientAuthenticationState );
}

/// Set role and get state
TEST_F( ClientAuthentication_Roles_UT, setRoleAndGetState )
{
   m_clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 5000U );

   ASSERT_EQ( authentication::DiagnosticAuthState::kDeAuthenticated, m_clientAuthenticationState->getState() );
   EXPECT_CALL( m_interfaceManagerMock, queryInterface( _ ) ).WillOnce( [this](authentication::IAuthenticationManager** arg0)
   {
      *arg0 = &m_authenticationManagerMock;

      return dia::DIA_SUCCESS;
   } );

   EXPECT_CALL( m_authenticationTimerMock, setTime( 0, 0 ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationManagerMock, notifyState( 0x767U, authentication::DiagnosticAuthState::kAuthenticated ) ).Times( 1 );

   // Set role and authenticate
   m_clientAuthenticationState->setRolesAndAuthenticate( 0x80U );

   ASSERT_EQ( authentication::DiagnosticAuthState::kAuthenticated, m_clientAuthenticationState->getState() );
}

/// Get state after executing deauthentication
TEST_F( ClientAuthentication_Roles_UT, executeDeauthenticateAfterAuthentication )
{
   m_clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 5000U );

   EXPECT_CALL( m_authenticationManagerMock, notifyState( 0x767U, authentication::DiagnosticAuthState::kDeAuthenticated ) ).Times( 1 );
   EXPECT_CALL( m_authenticationManagerMock, notifyState( 0x767U, authentication::DiagnosticAuthState::kAuthenticated ) ).Times( 1 );
   EXPECT_CALL( m_interfaceManagerMock, queryInterface( _ ) ).Times( 2 ).WillRepeatedly( [this](authentication::IAuthenticationManager** arg0)
   {
      *arg0 = &m_authenticationManagerMock;

      return dia::DIA_SUCCESS;
   } );

   ASSERT_EQ( authentication::DiagnosticAuthState::kDeAuthenticated, m_clientAuthenticationState->getState() );

   // Set role and authenticate
   EXPECT_CALL( m_authenticationTimerMock, setTime( 0, 0 ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   m_clientAuthenticationState->setRolesAndAuthenticate( 0x80U );
   ASSERT_EQ( authentication::DiagnosticAuthState::kAuthenticated, m_clientAuthenticationState->getState() );

   // Execute deauthentication
   EXPECT_CALL( m_authenticationTimerMock, setTime( 0, 0 ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   m_clientAuthenticationState->executeDeauthentication();
   ASSERT_EQ( authentication::DiagnosticAuthState::kDeAuthenticated, m_clientAuthenticationState->getState() );
}

/// Request supported by assigned role
TEST_F( ClientAuthentication_Roles_UT, requestedRoleAvailable )
{
   m_clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 5000U );

   EXPECT_CALL( m_authenticationManagerMock, notifyState( 0x767U, authentication::DiagnosticAuthState::kAuthenticated ) ).Times( 1 );
   EXPECT_CALL( m_interfaceManagerMock, queryInterface( _ ) ).WillOnce( [this](authentication::IAuthenticationManager** arg0)
   {
      *arg0 = &m_authenticationManagerMock;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( m_authenticationTimerMock, setTime( 0, 0 ) ).Times( 1 );
   EXPECT_CALL( m_authenticationTimerMock, setTime( 5000, 0 ) ).Times( 1 );

   // Set role and authenticate
   m_clientAuthenticationState->setRolesAndAuthenticate( 0x80U );
   m_clientAuthenticationState->overrideDefaultRoles( 0x20U, 5000U );

   EXPECT_EQ( dia::DIA_SUCCESS, m_clientAuthenticationState->hasRole( 0x80U ) );        // supported through authenticated role
   EXPECT_EQ( dia::DIA_SUCCESS, m_clientAuthenticationState->hasRole( 0x20U ) );        // supported through overridden default role
   EXPECT_EQ( dia::DIA_FAILED, m_clientAuthenticationState->hasRole( 0x40U | 0x10U ) ); // not supported
}


/// Request supported by assigned role
TEST_F( ClientAuthentication_Roles_UT, resetOverriddenRolesAndVerify )
{
   m_clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 5000U );

   EXPECT_CALL( m_authenticationManagerMock, notifyState( 0x767U, authentication::DiagnosticAuthState::kAuthenticated ) ).Times( 1 );
   EXPECT_CALL( m_interfaceManagerMock, queryInterface( _ ) ).WillOnce( [this](authentication::IAuthenticationManager** arg0)
   {
      *arg0 = &m_authenticationManagerMock;

      return dia::DIA_SUCCESS;
   } );

   // Set role and authenticate
   EXPECT_CALL( m_authenticationTimerMock, setTime( 5000, 0 ) ).Times( 1 );
   m_clientAuthenticationState->overrideDefaultRoles( 0x20U, 5000U );

   EXPECT_EQ( dia::DIA_SUCCESS, m_clientAuthenticationState->hasRole( 0x20U ) );

   EXPECT_CALL( m_authenticationTimerMock, setTime( 0, 0 ) ).Times( 1 );
   m_clientAuthenticationState->setRolesAndAuthenticate( 0x80U );

   EXPECT_EQ( dia::DIA_FAILED, m_clientAuthenticationState->hasRole( 0x20U ) ); // role has been resetted
}


/// Request supported by overridden role not supported after revoking of roles
TEST_F( ClientAuthentication_Roles_UT, requestedRoleByOverrideNotAvailable )
{
   m_clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 5000U );

   EXPECT_CALL( m_authenticationTimerMock, setTime( 5000, 0 ) ).Times( 1 );
   // Override default roles
   m_clientAuthenticationState->overrideDefaultRoles( 0x20U, 5000U );

   EXPECT_EQ( dia::DIA_SUCCESS, m_clientAuthenticationState->hasRole( 0x20U ) ); // supported through overridden default role

   EXPECT_CALL( m_authenticationTimerMock, setTime( 0, 0 ) ).Times( 1 );
   m_clientAuthenticationState->revokeOverriddenDefaultRoles();                  // revoke overridden default role

   EXPECT_EQ( dia::DIA_FAILED, m_clientAuthenticationState->hasRole( 0x20U ) );  // not supported anymore through overridden default role
}

/// Activity status of conversation changed from Active to inactive in state "Authenticated". Current session is default.
/// Verify that the timer is started.
TEST_F( ClientAuthenticationState_Timer_UT, activityStatusActiveToInactive_stateAuthenticated )
{
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( true ) );

   m_clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 5000U );

   EXPECT_CALL( m_authenticationManagerMock, notifyState( 0x767U, authentication::DiagnosticAuthState::kAuthenticated ) ).Times( 1 );
   EXPECT_CALL( m_interfaceManagerMock, queryInterface( _ ) ).WillOnce( [this](authentication::IAuthenticationManager** arg0)
   {
      *arg0 = &m_authenticationManagerMock;

      return dia::DIA_SUCCESS;
   } );

   // Set role and authenticate
   EXPECT_CALL( m_authenticationTimerMock, setTime( 0, 0 ) ).Times( 1 );
   m_clientAuthenticationState->setRolesAndAuthenticate( 0x80U );
   ASSERT_EQ( authentication::DiagnosticAuthState::kAuthenticated, m_clientAuthenticationState->getState() );

   EXPECT_CALL( *m_conversation, getTesterAddress() ).WillRepeatedly( Return( 0x767U ) );
   EXPECT_CALL( m_authenticationTimerMock, setTime( 5000, 0 ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   m_clientAuthenticationState->vOnConversationStatusUpdate( *m_conversation, false, true );
}

/// Activity status of conversation changed from inactive to active in state "Authenticated". Current session is default.
/// Verify that the timer is stopped.
TEST_F( ClientAuthenticationState_Timer_UT, activityStatusInactiveToActive_stateAuthenticated )
{
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( false ) ); // initial activity status is false

   m_clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 5000U );

   EXPECT_CALL( m_authenticationManagerMock, notifyState( 0x767U, authentication::DiagnosticAuthState::kAuthenticated ) ).Times( 1 );
   EXPECT_CALL( m_interfaceManagerMock, queryInterface( _ ) ).WillOnce( [this](authentication::IAuthenticationManager** arg0)
   {
      *arg0 = &m_authenticationManagerMock;

      return dia::DIA_SUCCESS;
   } );

   // Set role and authenticate
   EXPECT_CALL( m_authenticationTimerMock, setTime( 0, 0 ) ).Times( 1 );
   m_clientAuthenticationState->setRolesAndAuthenticate( 0x80U );
   ASSERT_EQ( authentication::DiagnosticAuthState::kAuthenticated, m_clientAuthenticationState->getState() );

   EXPECT_CALL( *m_conversation, getTesterAddress() ).WillRepeatedly( Return( 0x767U ) );
   EXPECT_CALL( m_authenticationTimerMock, setTime( 0, 0 ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   m_clientAuthenticationState->vOnConversationStatusUpdate( *m_conversation, true, false );
}

/// Activity status of conversation changed from inactive to active in state "Authenticated". Current session is non-default.
/// Verify that the timer is stopped.
TEST_F( ClientAuthenticationState_Timer_UT, activityStatusInactiveToActive_stateAuthenticated_sessionNonDefault )
{
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( false ) ); // initial activity status is false

   m_clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 5000U );

   EXPECT_CALL( m_authenticationManagerMock, notifyState( 0x767U, authentication::DiagnosticAuthState::kAuthenticated ) ).Times( 1 );
   EXPECT_CALL( m_interfaceManagerMock, queryInterface( _ ) ).WillOnce( [this](authentication::IAuthenticationManager** arg0)
   {
      *arg0 = &m_authenticationManagerMock;

      return dia::DIA_SUCCESS;
   } );

   // Set role and authenticate
   EXPECT_CALL( m_authenticationTimerMock, setTime( 0, 0 ) ).Times( 1 );
   m_clientAuthenticationState->setRolesAndAuthenticate( 0x80U );
   ASSERT_EQ( authentication::DiagnosticAuthState::kAuthenticated, m_clientAuthenticationState->getState() );

   EXPECT_CALL( *m_conversation, getTesterAddress() ).WillRepeatedly( Return( 0x767U ) );
   EXPECT_CALL( m_authenticationTimerMock, setTime( 0, 0 ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   m_clientAuthenticationState->vOnConversationStatusUpdate( *m_conversation, true, false );
}

/// S3 timer elapsed. State is authenticated
/// Verify that the client is deauthenticated.
TEST_F( ClientAuthenticationState_Timer_UT, s3TimerElapsed_stateAuthenticated )
{
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( true ) ); // initial activity status is true

   m_clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 5000U );

   EXPECT_CALL( m_authenticationManagerMock, notifyState( 0x767U, authentication::DiagnosticAuthState::kAuthenticated ) ).Times( 1 );
   EXPECT_CALL( m_interfaceManagerMock, queryInterface( _ ) ).WillOnce( [this](authentication::IAuthenticationManager** arg0)
   {
      *arg0 = &m_authenticationManagerMock;

      return dia::DIA_SUCCESS;
   } );

   // Set role and authenticate
   EXPECT_CALL( m_authenticationTimerMock, setTime( 0, 0 ) ).Times( 1 );
   m_clientAuthenticationState->setRolesAndAuthenticate( 0x80U );
   ASSERT_EQ( authentication::DiagnosticAuthState::kAuthenticated, m_clientAuthenticationState->getState() );

   EXPECT_CALL( *m_conversation, getTesterAddress() ).WillOnce( ::Return( 0x767U ) );
   EXPECT_CALL( m_authenticationManagerMock, notifyState( 0x767U, authentication::DiagnosticAuthState::kDeAuthenticated ) ).Times( 1 );
   EXPECT_CALL( m_interfaceManagerMock, queryInterface( _ ) ).WillOnce( [this](authentication::IAuthenticationManager** arg0)
   {
      *arg0 = &m_authenticationManagerMock;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( m_authenticationTimerMock, setTime( 0, 0 ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   m_clientAuthenticationState->vOnConversationS3TimerElapsed( *m_conversation );
   ASSERT_EQ( authentication::DiagnosticAuthState::kDeAuthenticated, m_clientAuthenticationState->getState() );
}


/// S3 timer elapsed. State is authenticated. Client is not assigned to conversation anymore.
/// The event is ignored.
/// Note: In this scenario where the client is replaced from the conversation, the conversation status shall change and timer will be started. Therefore, this event can be seen as "spurious" and should be ignored.
TEST_F( ClientAuthenticationState_Timer_UT, s3TimerElapsed_stateAuthenticated_clientReplaced )
{
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( true ) ); // initial activity status is true

   m_clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 5000U );

   EXPECT_CALL( m_authenticationManagerMock, notifyState( 0x767U, authentication::DiagnosticAuthState::kAuthenticated ) ).Times( 1 );
   EXPECT_CALL( m_interfaceManagerMock, queryInterface( _ ) ).WillOnce( [this](authentication::IAuthenticationManager** arg0)
   {
      *arg0 = &m_authenticationManagerMock;

      return dia::DIA_SUCCESS;
   } );

   // Set role and authenticate
   EXPECT_CALL( m_authenticationTimerMock, setTime( 0, 0 ) ).Times( 1 );
   m_clientAuthenticationState->setRolesAndAuthenticate( 0x80U );
   ASSERT_EQ( authentication::DiagnosticAuthState::kAuthenticated, m_clientAuthenticationState->getState() );

   EXPECT_CALL( *m_conversation, getTesterAddress() ).WillOnce( ::Return( 0x787U ) ); // return an address other than the current client address

   m_clientAuthenticationState->vOnConversationS3TimerElapsed( *m_conversation );
}

/// Create ClientAuthenticationState using builder function.
TEST_F( ClientAuthenticationState_UT, createInstanceUsingBuilderFunction )
{
   EXPECT_CALL( *m_engineManagerMock, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineUds**>() ) ).WillOnce( [this](auto f_arg0, auto f_arg1)
   {
      static_cast<void>( f_arg0 );
      *f_arg1 = &m_engineUdsMock;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( true ) ); // initial activity status is true
   EXPECT_CALL( m_authenticationTimerMock, createTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationTimerMock, addTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );

   auto clientAuthenticationState = authentication::IClientAuthenticationState::create( 0x767, 5000U );

   ASSERT_NE( nullptr, clientAuthenticationState );
}

/// Test the functionality in case if createTimer is failed.
/// Verify that function returns immediately and timer listener is not added.
TEST_F( ClientAuthenticationState_UT, clientAuthenticationState_createTimer_Failed )
{
   EXPECT_CALL( *m_engineManagerMock, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineUds**>() ) ).WillOnce( [this](auto f_arg0, auto f_arg1)
   {
      static_cast<void>( f_arg0 );
      *f_arg1 = &m_engineUdsMock;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( true ) ); // initial activity status is true
   EXPECT_CALL( m_authenticationTimerMock, createTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_FAILED ) );
   EXPECT_CALL( m_authenticationTimerMock, addTimerListener( _ ) ).Times( 0 );

   auto clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767, 5000U );

   ASSERT_NE( nullptr, clientAuthenticationState );
}

/// Test the functionality in case if addTimerListener is failed.
/// Verify that log is added as error.
TEST_F( ClientAuthenticationState_UT, clientAuthenticationState_addTimerListener_Failed )
{
   EXPECT_CALL( *m_engineManagerMock, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineUds**>() ) ).WillOnce( [this](auto f_arg0, auto f_arg1)
   {
      static_cast<void>( f_arg0 );
      *f_arg1 = &m_engineUdsMock;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( true ) ); // initial activity status is true
   EXPECT_CALL( m_authenticationTimerMock, createTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationTimerMock, addTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_FAILED ) );

   auto clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767, 5000U );

   ASSERT_NE( nullptr, clientAuthenticationState );
}

/// Test the functionality in case if startClientInactivityTimer is failed because of invalid timeout value.
/// Verify that timer is not started (i.e. setTime is not called) due to invalid timeout value and error is logged.
TEST_F( ClientAuthenticationState_UT, clientAuthenticationState_startClientInactivityTimer_Failed )
{
   EXPECT_CALL( *m_engineManagerMock, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineUds**>() ) ).WillOnce( [this](auto f_arg0, auto f_arg1)
   {
      static_cast<void>( f_arg0 );
      *f_arg1 = &m_engineUdsMock;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( true ) ); // initial activity status is true
   EXPECT_CALL( m_authenticationTimerMock, createTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationTimerMock, addTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );

   auto clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 0U );

   ASSERT_NE( nullptr, clientAuthenticationState );

   EXPECT_CALL( m_authenticationTimerMock, setTime( _, _ ) ).Times( 0 );
   clientAuthenticationState->startAuthenticationTimer( nullptr );
}

/// Test the functionality in case if startOverrideDefaultRoleTimer is failed because of invalid timeout value.
/// Verify that timer is not started (i.e. setTime is not called) due to invalid timeout value and error is logged.
TEST_F( ClientAuthenticationState_UT, clientAuthenticationState_startOverrideDefaultRoleTimer_Failed )
{
   EXPECT_CALL( *m_engineManagerMock, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineUds**>() ) ).WillOnce( [this](auto f_arg0, auto f_arg1)
   {
      static_cast<void>( f_arg0 );
      *f_arg1 = &m_engineUdsMock;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( true ) ); // initial activity status is true
   EXPECT_CALL( m_authenticationTimerMock, createTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationTimerMock, addTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );

   auto clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 0U );

   ASSERT_NE( nullptr, clientAuthenticationState );

   EXPECT_CALL( m_authenticationTimerMock, setTime( _, _ ) ).Times( 0 );
   clientAuthenticationState->overrideDefaultRoles( static_cast<authentication::DiagnosticAuthRoleType>( 0x20 ), 0x00 );
}

/// Test the functionality of overrideDefaultRoles.
/// Verify that timer is started (i.e. setTime is called) with timeout value passed as argument.
TEST_F( ClientAuthenticationState_UT, clientAuthenticationState_overrideDefaultRoles )
{
   EXPECT_CALL( *m_engineManagerMock, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineUds**>() ) ).WillOnce( [this](auto f_arg0, auto f_arg1)
   {
      static_cast<void>( f_arg0 );
      *f_arg1 = &m_engineUdsMock;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( true ) ); // initial activity status is true
   EXPECT_CALL( m_authenticationTimerMock, createTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationTimerMock, addTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );

   auto clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 5000U );

   ASSERT_NE( nullptr, clientAuthenticationState );

   EXPECT_CALL( m_authenticationTimerMock, setTime( 5000, _ ) ).Times( 1 );
   clientAuthenticationState->overrideDefaultRoles( static_cast<authentication::DiagnosticAuthRoleType>( 0x20 ), 5000 );
}

/// Test the functionality of revokeOverriddenDefaultRoles.
/// Verify that timer is stopped (i.e. setTime is called).
TEST_F( ClientAuthenticationState_UT, clientAuthenticationState_revokeOverriddenDefaultRoles )
{
   EXPECT_CALL( *m_engineManagerMock, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineUds**>() ) ).WillOnce( [this](auto f_arg0, auto f_arg1)
   {
      static_cast<void>( f_arg0 );
      *f_arg1 = &m_engineUdsMock;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( true ) ); // initial activity status is true
   EXPECT_CALL( m_authenticationTimerMock, createTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationTimerMock, addTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );

   auto clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 5000U );

   ASSERT_NE( nullptr, clientAuthenticationState );

   EXPECT_CALL( m_authenticationTimerMock, setTime( 0, _ ) ).Times( 1 );
   clientAuthenticationState->revokeOverriddenDefaultRoles();
}

/// Test the functionality of refreshTimer.
/// Verify that only the timer which is already running is restarted.
TEST_F( ClientAuthenticationState_UT, clientAuthenticationState_refreshTimer )
{
   EXPECT_CALL( *m_engineManagerMock, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineUds**>() ) ).WillOnce( [this](auto f_arg0, auto f_arg1)
   {
      static_cast<void>( f_arg0 );
      *f_arg1 = &m_engineUdsMock;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( true ) ); // initial activity status is true
   EXPECT_CALL( m_authenticationTimerMock, createTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationTimerMock, addTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );

   auto clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 5000U );

   ASSERT_NE( nullptr, clientAuthenticationState );

   EXPECT_CALL( m_authenticationTimerMock, setTime( 3000, _ ) ).Times( 1 );
   clientAuthenticationState->overrideDefaultRoles( static_cast<authentication::DiagnosticAuthRoleType>( 0x20 ), 3000 );

   EXPECT_CALL( m_authenticationTimerMock, isArmed() ).Times( 2 ).WillOnce( Return( true ) ).WillOnce( Return( false ) );
   EXPECT_CALL( m_authenticationTimerMock, restart( 5000 ) ).Times( 1 );
   clientAuthenticationState->refreshTimer();

   EXPECT_CALL( m_authenticationTimerMock, isArmed() ).Times( 2 ).WillOnce( Return( false ) ).WillOnce( Return( false ) );
   EXPECT_CALL( m_authenticationTimerMock, restart( _ ) ).Times( 0 );
   clientAuthenticationState->refreshTimer();

   EXPECT_CALL( m_authenticationTimerMock, isArmed() ).Times( 2 ).WillOnce( Return( false ) ).WillOnce( Return( true ) );
   EXPECT_CALL( m_authenticationTimerMock, restart( 3000 ) ).Times( 1 );
   clientAuthenticationState->refreshTimer();

   EXPECT_CALL( m_authenticationTimerMock, isArmed() ).Times( 2 ).WillOnce( Return( true ) ).WillOnce( Return( true ) );
   EXPECT_CALL( m_authenticationTimerMock, restart( 5000 ) ).Times( 1 );
   EXPECT_CALL( m_authenticationTimerMock, restart( 3000 ) ).Times( 1 );
   clientAuthenticationState->refreshTimer();
}

/// Test the functionality in case of setInterfaceListener is returned with error.
/// Verify that object of clientAuthenticationState can be destroyed and recreated properly.
TEST_F( ClientAuthenticationState_UT, clientAuthenticationState_setInterfaceListener_Failed )
{
   EXPECT_CALL( *m_engineManagerMock, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineUds**>() ) ).WillOnce( [this](auto f_arg0, auto f_arg1)
   {
      static_cast<void>( f_arg0 );
      *f_arg1 = &m_engineUdsMock;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( true ) ); // initial activity status is true
   EXPECT_CALL( m_authenticationTimerMock, createTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationTimerMock, addTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );

   auto clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 0U );

   ASSERT_NE( nullptr, clientAuthenticationState );

   clientAuthenticationState.reset();
   clientAuthenticationState = nullptr;

   EXPECT_CALL( m_interfaceManagerConversationMock, setInterfaceListener ).WillOnce( Return( dia::DIA_FAILED ) );

   EXPECT_CALL( *m_engineManagerMock, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineUds**>() ) ).WillOnce( [this](auto f_arg0, auto f_arg1)
   {
      static_cast<void>( f_arg0 );
      *f_arg1 = &m_engineUdsMock;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( true ) ); // initial activity status is true
   EXPECT_CALL( m_authenticationTimerMock, createTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationTimerMock, addTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );

   clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 0U );

   ASSERT_NE( nullptr, clientAuthenticationState );

   EXPECT_CALL( m_authenticationTimerMock, removeTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_FAILED ) );

   clientAuthenticationState.reset();
   clientAuthenticationState = nullptr;

   EXPECT_CALL( m_interfaceManagerConversationMock, setInterfaceListener ).WillOnce( Return( dia::DIA_FAILED ) );

   EXPECT_CALL( *m_engineManagerMock, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineUds**>() ) ).WillOnce( [this](auto f_arg0, auto f_arg1)
   {
      static_cast<void>( f_arg0 );
      *f_arg1 = &m_engineUdsMock;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( true ) ); // initial activity status is true
   EXPECT_CALL( m_authenticationTimerMock, createTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationTimerMock, addTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );

   clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 0U );

   ASSERT_NE( nullptr, clientAuthenticationState );

   EXPECT_CALL( m_authenticationTimerMock, removeTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationTimerMock, deleteTimer() ).Times( 2 ).WillRepeatedly( Return( dia::DIA_FAILED ) );
}

/// Test the functionality of vOnTimerElapsed when callback is called for client inactivity, override default roles timer and when it is called for different timer.(i.e. timer id does not match)
/// Verify that state is changed to DeAuthenticated in case of client inactivity timeout and revokeOverrideRoles timer is stopped in case of override default roles timeout.
TEST_F( ClientAuthenticationState_UT, clientAuthenticationState_vOnTimerElapsed )
{
   EXPECT_CALL( *m_engineManagerMock, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineUds**>() ) ).WillOnce( [this](auto f_arg0, auto f_arg1)
   {
      static_cast<void>( f_arg0 );
      *f_arg1 = &m_engineUdsMock;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( true ) ); // initial activity status is true
   EXPECT_CALL( m_authenticationTimerMock, createTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationTimerMock, addTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );

   auto clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 5000U );

   ASSERT_NE( nullptr, clientAuthenticationState );
   ASSERT_EQ( authentication::DiagnosticAuthState::kDeAuthenticated, clientAuthenticationState->getState() );
   EXPECT_CALL( m_interfaceManagerMock, queryInterface( _ ) ).Times( 2 ).WillRepeatedly( [this](authentication::IAuthenticationManager** arg0)
   {
      *arg0 = &m_authenticationManagerMock;

      return dia::DIA_SUCCESS;
   } );

   EXPECT_CALL( m_authenticationManagerMock, notifyState( 0x767U, authentication::DiagnosticAuthState::kAuthenticated ) ).Times( 1 );

   // Set role and authenticate
   EXPECT_CALL( m_authenticationTimerMock, setTime( 0, 0 ) ).Times( 1 );
   clientAuthenticationState->setRolesAndAuthenticate( 0x80U );
   ASSERT_EQ( authentication::DiagnosticAuthState::kAuthenticated, clientAuthenticationState->getState() );

   // Negative case : Timer ID mismatch
   EXPECT_CALL( m_authenticationTimerMock, getID() ).Times( 2 ).WillOnce( Return( 2 ) ).WillOnce( Return( 3 ) );
   EXPECT_CALL( m_authenticationManagerMock, notifyState( 0x767U, authentication::DiagnosticAuthState::kDeAuthenticated ) ).Times( 0 );
   clientAuthenticationState->vOnTimerElapsed( 1 );

   // Positive case : Timer ID matches.
   EXPECT_CALL( m_authenticationTimerMock, getID() ).Times( 3 ).WillOnce( Return( 1 ) ).WillOnce( Return( 1 ) ).WillOnce( Return( 2 ) );
   EXPECT_CALL( m_authenticationTimerMock, setTime( 0, 0 ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationManagerMock, notifyState( 0x767U, authentication::DiagnosticAuthState::kDeAuthenticated ) ).Times( 1 );
   clientAuthenticationState->vOnTimerElapsed( 1 );

   // Positive case : Timer ID matches.
   EXPECT_CALL( m_authenticationTimerMock, getID() ).Times( 3 ).WillOnce( Return( 1 ) ).WillOnce( Return( 2 ) ).WillOnce( Return( 2 ) );
   EXPECT_CALL( m_authenticationTimerMock, setTime( 0, 0 ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationManagerMock, notifyState( _, _ ) ).Times( 0 );
   clientAuthenticationState->vOnTimerElapsed( 2 );
}

/// Test the functionality of isRequestSupportedInDynamicList when dynamic access list is not set using call of assignDynamicAccessList().
/// Verify that isRequestSupportedInDynamicList() return DIA_FAILED.
TEST_F( ClientAuthenticationState_UT, clientAuthenticationState_isRequestSupportedInDynamicList_Failed )
{
   EXPECT_CALL( *m_engineManagerMock, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineUds**>() ) ).WillOnce( [this](auto f_arg0, auto f_arg1)
   {
      static_cast<void>( f_arg0 );
      *f_arg1 = &m_engineUdsMock;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( true ) ); // initial activity status is true
   EXPECT_CALL( m_authenticationTimerMock, createTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationTimerMock, addTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );

   auto clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 5000U );

   EXPECT_EQ( dia::DIA_FAILED, clientAuthenticationState->isRequestSupportedInDynamicList( 0x22F108 ) );
}

/// Test the functionality of isRequestSupportedInDynamicList in case if ReadDataByIdentifier(3 Byte) request is received which is not matched with DynamicAccessList entries.
/// Verify that isRequestSupportedInDynamicList() returns DIA_FAILED.
TEST_P( DynamicAccessList_UT, clientAuthenticationState_isRequestSupportedInDynamicList_parameterizedTest )
{
   EXPECT_CALL( *m_engineManagerMock, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineUds**>() ) ).WillOnce( [this](auto f_arg0, auto f_arg1)
   {
      static_cast<void>( f_arg0 );
      *f_arg1 = &m_engineUdsMock;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( true ) ); // initial activity status is true
   EXPECT_CALL( m_authenticationTimerMock, createTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationTimerMock, addTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );

   auto clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 5000U );

   auto                                               dynamicAccessListParameters { GetParam() };
   authentication::DynamicAccessListType              service { dynamicAccessListParameters.dynamicAccessListPattern };
   std::vector<authentication::DynamicAccessListType> dynamicAccessListVec;

   dynamicAccessListVec.push_back( service );

   clientAuthenticationState->assignDynamicAccessList( std::move( dynamicAccessListVec ) );

   std::uint32_t serviceRequest { dynamicAccessListParameters.serviceRequest };

   EXPECT_EQ( dynamicAccessListParameters.expectedOutcome, clientAuthenticationState->isRequestSupportedInDynamicList( serviceRequest ) );
}

INSTANTIATE_TEST_SUITE_P(
   clientAuthenticationState_isRequestSupportedInDynamicList_parameterizedTest,
   DynamicAccessList_UT,
   ::testing::Values(
      /// Test the functionality of isRequestSupportedInDynamicList in case if ReadDataByIdentifier(3 Byte) request is received which is not matched with DynamicAccessList entries.
      /// Verify that isRequestSupportedInDynamicList() returns DIA_FAILED.
      DynamicAccessListTestParameters(
         0x22F108,
         { { 0x22, 0xF1, 0x01, 0xFF },
            { authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enInvalid } },
         dia::DIA_FAILED
         ),
      /// Test the functionality of isRequestSupportedInDynamicList in case if ReadDataByIdentifier(3 Byte) request is received which is matched with DynamicAccessList entry.
      /// Verify that isRequestSupportedInDynamicList() returns DIA_SUCCESS.
      DynamicAccessListTestParameters(
         0x220008,
         { { 0x22, 0x00, 0x08, 0xFF },
            { authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enInvalid } },
         dia::DIA_SUCCESS
         ),
      /// Test the functionality of isRequestSupportedInDynamicList in case if EcuReset(2 Byte) request is received which is not matched with DynamicAccessList entries.
      /// Verify that isRequestSupportedInDynamicList() returns DIA_FAILED.
      DynamicAccessListTestParameters(
         0x1102,
         { { 0x11, 0x01, 0xFF, 0xFF },
            { authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enInvalid, authentication::ByteMatchOperationType::enInvalid } },
         dia::DIA_FAILED
         ),
      /// Test the functionality of isRequestSupportedInDynamicList in case if EcuReset(2 Byte) request is received which is matched with DynamicAccessList entry.
      /// Verify that isRequestSupportedInDynamicList() returns DIA_SUCCESS.
      DynamicAccessListTestParameters(
         0x1101,
         { { 0x11, 0x01, 0xFF, 0xFF },
            { authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enInvalid, authentication::ByteMatchOperationType::enInvalid } },
         dia::DIA_SUCCESS
         ),
      /// Test the functionality of isRequestSupportedInDynamicList in case if EcuReset(2 Byte) request is received which is matched with DynamicAccessList entry with IgnoreBytes.
      /// Verify that isRequestSupportedInDynamicList() returns DIA_SUCCESS.
      DynamicAccessListTestParameters(
         0x1102,
         { { 0x11, 0xFF, 0xFF, 0xFF },
            { authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enIgnore, authentication::ByteMatchOperationType::enInvalid, authentication::ByteMatchOperationType::enInvalid } },
         dia::DIA_SUCCESS
         ),
      /// Test the functionality of isRequestSupportedInDynamicList in case if TransferExit(1 Byte) request is received which is not matched with DynamicAccessList entries.
      /// Verify that isRequestSupportedInDynamicList() returns DIA_FAILED.
      DynamicAccessListTestParameters(
         0x37,
         { { 0x36, 0xFF, 0xFF, 0xFF },
            { authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enInvalid, authentication::ByteMatchOperationType::enInvalid, authentication::ByteMatchOperationType::enInvalid } },
         dia::DIA_FAILED
         ),
      /// Test the functionality of isRequestSupportedInDynamicList in case if TransferExit(1 Byte) request is received which is matched with DynamicAccessList entry.
      /// Verify that isRequestSupportedInDynamicList() returns DIA_SUCCESS.
      DynamicAccessListTestParameters(
         0x37,
         { { 0x37, 0xFF, 0xFF, 0xFF },
            { authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enInvalid, authentication::ByteMatchOperationType::enInvalid, authentication::ByteMatchOperationType::enInvalid } },
         dia::DIA_SUCCESS
         ),
      /// Test the functionality of isRequestSupportedInDynamicList in case if RoutineControl(4 Byte) request is received which is matched with DynamicAccessList entry.
      /// Verify that isRequestSupportedInDynamicList() returns DIA_SUCCESS.
      DynamicAccessListTestParameters(
         0x31010004,
         { { 0x31, 0x01, 0x00, 0x04 },
            { authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enMatch } },
         dia::DIA_SUCCESS
         ),
      /// Test the functionality of isRequestSupportedInDynamicList in case if RoutineControl(4 Byte) request is received which is matched with DynamicAccessList entry and having subroutine to ignore.
      /// Verify that isRequestSupportedInDynamicList() returns DIA_SUCCESS.
      DynamicAccessListTestParameters(
         0x31010004,
         { { 0x31, 0x02, 0x00, 0x04 },
            { authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enIgnore, authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enMatch } },
         dia::DIA_SUCCESS
         ),
      /// Test the functionality of isRequestSupportedInDynamicList in case if RoutineControl(4 Byte) request is received which is invalid request bytes.
      /// Verify that isRequestSupportedInDynamicList() returns DIA_FAILED.
      DynamicAccessListTestParameters(
         0x31010004,
         { { 0x31, 0x01, 0x00, 0x05 },
            { authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enMatch } },
         dia::DIA_FAILED
         ),
      /// Test the functionality of isRequestMatchingDynamicListPattern in case if access list pattern in invalid.
      /// Verify that isRequestMatchingDynamicListPattern() returns false and hence isRequestSupportedInDynamicList() returns DIA_FAILED.
      DynamicAccessListTestParameters(
         0x11,
         { { 0x11, 0xFF, 0xFF, 0xFF },
            { authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enInvalid } },
         dia::DIA_FAILED
         ),
      /// Test the functionality of isRequestMatchingDynamicListPattern in case if request is empty.
      /// Verify that isRequestMatchingDynamicListPattern() returns false and hence isRequestSupportedInDynamicList() returns DIA_FAILED.
      DynamicAccessListTestParameters(
         0x00,
         { { 0x11, 0x01, 0xFF, 0xFF },
            { authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enInvalid, authentication::ByteMatchOperationType::enInvalid } },
         dia::DIA_FAILED
         )
      )
   );


/// Test the functionality of assignDynamicAccessList.
/// Verify that pattern is added using isRequestMatchingDynamicListPattern
TEST_F( ClientAuthenticationState_UT, clientAuthenticationState_assignDynamicAccessList )
{
   EXPECT_CALL( *m_engineManagerMock, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineUds**>() ) ).WillOnce( [this](auto f_arg0, auto f_arg1)
   {
      static_cast<void>( f_arg0 );
      *f_arg1 = &m_engineUdsMock;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( true ) ); // initial activity status is true
   EXPECT_CALL( m_authenticationTimerMock, createTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationTimerMock, addTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );

   auto clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 5000U );

   authentication::DynamicAccessListType              service { { 0x22, 0xF1, 0x08 }, { authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enInvalid } };
   std::vector<authentication::DynamicAccessListType> dynamicAccessListVec;

   dynamicAccessListVec.push_back( service );

   clientAuthenticationState->assignDynamicAccessList( std::move( dynamicAccessListVec ) );

   EXPECT_EQ( dia::DIA_SUCCESS, clientAuthenticationState->isRequestSupportedInDynamicList( 0x22F108 ) );
}

/// Test that call to setRolesAndAuthenticate clears the dynamic access list.
/// Verify that patterns is empty after call to setRolesAndAuthenticate using isRequestMatchingDynamicListPattern.
TEST_F( ClientAuthenticationState_UT, clientAuthenticationState_setRolesAndAuthenticate_clears_dynamic_accessList )
{
   EXPECT_CALL( *m_engineManagerMock, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineUds**>() ) ).WillOnce( [this](auto f_arg0, auto f_arg1)
   {
      static_cast<void>( f_arg0 );
      *f_arg1 = &m_engineUdsMock;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( true ) ); // initial activity status is true
   EXPECT_CALL( m_authenticationTimerMock, createTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationTimerMock, addTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_interfaceManagerMock, queryInterface( _ ) ).WillOnce( [this](authentication::IAuthenticationManager** arg0)
   {
      *arg0 = &m_authenticationManagerMock;

      return dia::DIA_FAILED;
   } );

   EXPECT_CALL( m_authenticationTimerMock, setTime( 0, 0 ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   auto clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 5000U );

   authentication::DynamicAccessListType              service { { 0x22, 0xF1, 0x08 }, { authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enInvalid } };
   std::vector<authentication::DynamicAccessListType> dynamicAccessListVec;

   dynamicAccessListVec.push_back( service );

   clientAuthenticationState->assignDynamicAccessList( std::move( dynamicAccessListVec ) );

   EXPECT_EQ( dia::DIA_SUCCESS, clientAuthenticationState->isRequestSupportedInDynamicList( 0x22F108 ) ); // pattern is present

   clientAuthenticationState->setRolesAndAuthenticate( 0x80U );

   std::streambuf*    originalCoutBuffer = std::cout.rdbuf();
   std::ostringstream strCout;

   std::cout.rdbuf( strCout.rdbuf() );
   EXPECT_EQ( dia::DIA_FAILED, clientAuthenticationState->isRequestSupportedInDynamicList( 0x22F108 ) ); // after authenticate pattern is cleared and list is empty

   // Restore original stdout buffer
   std::cout.rdbuf( originalCoutBuffer );

   // Check if the debug message is in our stringstream
   std::string debugOutput          = strCout.str();
   std::string expectedDebugMessage = "m_clientAddress=0x767 : dynamic access list is empty. Request: 0x22f108";

   EXPECT_NE( std::string::npos, debugOutput.find( expectedDebugMessage ) );
}

/// Test that call to de-authenticate clears the dynamic access list.
/// Verify that patterns is empty after call to de-authenticate using isRequestMatchingDynamicListPattern.
TEST_F( ClientAuthenticationState_UT, clientAuthenticationState_deAuthenticate_clears_dynamic_accessList )
{
   EXPECT_CALL( *m_engineManagerMock, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineUds**>() ) ).WillOnce( [this](auto f_arg0, auto f_arg1)
   {
      static_cast<void>( f_arg0 );
      *f_arg1 = &m_engineUdsMock;

      return dia::DIA_SUCCESS;
   } );
   EXPECT_CALL( m_engineUdsMock, getConversationManager ).WillRepeatedly( ::Return( m_conversationManager ) );
   EXPECT_CALL( *m_conversationManager, getConversation ).WillRepeatedly( ::Return( m_conversation ) );
   EXPECT_CALL( *m_conversation, getActivityStatus ).WillOnce( ::Return( true ) ); // initial activity status is true
   EXPECT_CALL( m_authenticationTimerMock, createTimer ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authenticationTimerMock, addTimerListener( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );

   auto clientAuthenticationState = std::make_unique<authentication::ClientAuthenticationState>( 0x767U, 5000U );

   authentication::DynamicAccessListType              service { { 0x22, 0xF1, 0x08 }, { authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enMatch, authentication::ByteMatchOperationType::enInvalid } };
   std::vector<authentication::DynamicAccessListType> dynamicAccessListVec;

   dynamicAccessListVec.push_back( service );

   clientAuthenticationState->assignDynamicAccessList( std::move( dynamicAccessListVec ) );

   EXPECT_EQ( dia::DIA_SUCCESS, clientAuthenticationState->isRequestSupportedInDynamicList( 0x22F108 ) ); //pattern is present

   void* ptr = nullptr;

   clientAuthenticationState->deauthenticateClient( ptr );

   std::streambuf*    originalCoutBuffer = std::cout.rdbuf();
   std::ostringstream strCout;

   std::cout.rdbuf( strCout.rdbuf() );
   EXPECT_EQ( dia::DIA_FAILED, clientAuthenticationState->isRequestSupportedInDynamicList( 0x22F108 ) ); // after de-authenticate pattern is cleared and list is empty

   // Restore original stdout buffer
   std::cout.rdbuf( originalCoutBuffer );

   // Check if the debug message is in our stringstream
   std::string debugOutput          = strCout.str();
   std::string expectedDebugMessage = "m_clientAddress=0x767 : dynamic access list is empty. Request: 0x22f108";

   EXPECT_NE( std::string::npos, debugOutput.find( expectedDebugMessage ) );
}
