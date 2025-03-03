//! @copyright 2023 ETAS GmbH. All rights reserved.

#include <dia/vrteplugin/rbdiag/udsservices/authentication/ClientAuthenticationStateFsm.cpp>

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

namespace authentication {

namespace {

/// Mock of the ClientAuthenticationStateFsm::FsmBehaviour class
class FsmBehaviourMock
   : public ClientAuthenticationStateFsm::FsmBehaviour
{
public:
   MOCK_METHOD1( deauthenticateClient, void (void*) );
   MOCK_METHOD1( isActive, bool (void*) );
   MOCK_METHOD1( notifyAuthenticationStateChange, void (void*) );
   MOCK_METHOD1( startAuthenticationTimer, void (void*) );
   MOCK_METHOD1( stopAuthenticationTimer, void (void*) );
};

class ClientAuthenticationStateFsm_Test
   : public ::testing::Test
{
protected:
   FsmBehaviourMock m_behaviour;
};

TEST_F( ClientAuthenticationStateFsm_Test, getEventName )
{
   ASSERT_STREQ( ClientAuthenticationStateFsm::getEventName( ClientAuthenticationStateFsm::FsmEvent::evUnknown ), "evUnknown" );
}

class ClientAuthenticationStateFsm_Authenticated_UT
   : public ::testing::Test
{
public:
   void SetUp() override
   {
      // Expect calls for entering the state.
      EXPECT_CALL( m_behaviour, deauthenticateClient ).Times( 1 );
      EXPECT_CALL( m_behaviour, notifyAuthenticationStateChange ).Times( 2 );

      // Create fsm and initialize
      m_fsm = ClientAuthenticationStateFsm::Fsm::createFSM( &m_behaviour );

      m_fsm->setOnDeferEventCallback( nullptr );

      // Transition to state under test
      m_fsm->acceptEvent( ClientAuthenticationStateFsm::FsmEvent::evAuthenticate, 0 );

      ASSERT_STREQ( m_fsm->getStateName(), "Authenticated" );
   }

protected:
   std::unique_ptr<ClientAuthenticationStateFsm::Fsm> m_fsm;
   FsmBehaviourMock                                   m_behaviour;
};

class ClientAuthenticationStateFsm_Deauthenticated_UT
   : public ::testing::Test
{
public:
   void SetUp() override
   {
      // Expect calls for entering the state.
      EXPECT_CALL( m_behaviour, deauthenticateClient ).Times( 1 );
      EXPECT_CALL( m_behaviour, notifyAuthenticationStateChange ).Times( 1 );

      // Create fsm and initialize
      m_fsm = ClientAuthenticationStateFsm::Fsm::createFSM( &m_behaviour );

      // Transition to state under test
      ASSERT_STREQ( m_fsm->getStateName(), "Deauthenticated" );
   }

protected:
   std::unique_ptr<ClientAuthenticationStateFsm::Fsm> m_fsm;
   FsmBehaviourMock                                   m_behaviour;
};

class ClientAuthenticationStateFsm_Deauthenticated_IgnoredEvents_UT
   : public ClientAuthenticationStateFsm_Deauthenticated_UT,
     public testing::WithParamInterface<ClientAuthenticationStateFsm::FsmEvent>
{
};

TEST_F( ClientAuthenticationStateFsm_Authenticated_UT, Authenticated_onEvent_evActivityStatusChanged_unchanged )
{
   // arrange
   EXPECT_CALL( m_behaviour, isActive ).Times( 1 ).WillRepeatedly( ::testing::Return( false ) );
   EXPECT_CALL( m_behaviour, startAuthenticationTimer ).Times( 1 );

   // act
   m_fsm->acceptEvent( ClientAuthenticationStateFsm::FsmEvent::evActivityStatusChanged, 0 );

   // assert
   ASSERT_STREQ( m_fsm->getStateName(), "Authenticated" );
}
TEST_F( ClientAuthenticationStateFsm_Authenticated_UT, Authenticated_onEvent_evActivityStatusChanged_guard_check_fails_no_action_1 )
{
   // arrange
   EXPECT_CALL( m_behaviour, isActive ).WillOnce( ::testing::Return( true ) );
   EXPECT_CALL( m_behaviour, stopAuthenticationTimer ).Times( 1 );

   // act
   m_fsm->acceptEvent( ClientAuthenticationStateFsm::FsmEvent::evActivityStatusChanged, 0 );

   // assert
   ASSERT_STREQ( m_fsm->getStateName(), "Authenticated" );
}


TEST_F( ClientAuthenticationStateFsm_Authenticated_UT, Authenticated_onEvent_evAuthenticationTimerElapsed_Deauthenticated )
{
   // arrange
   EXPECT_CALL( m_behaviour, deauthenticateClient ).Times( 1 );
   EXPECT_CALL( m_behaviour, stopAuthenticationTimer ).Times( 1 );
   EXPECT_CALL( m_behaviour, notifyAuthenticationStateChange ).Times( 1 );

   // act
   m_fsm->acceptEvent( ClientAuthenticationStateFsm::FsmEvent::evAuthenticationTimerElapsed, 0 );

   // assert
   ASSERT_STREQ( m_fsm->getStateName(), "Deauthenticated" );
}

TEST_F( ClientAuthenticationStateFsm_Authenticated_UT, Authenticated_onEvent_evDeauthenticate_Deauthenticated )
{
   // arrange
   EXPECT_CALL( m_behaviour, deauthenticateClient ).Times( 1 );
   EXPECT_CALL( m_behaviour, stopAuthenticationTimer ).Times( 1 );
   EXPECT_CALL( m_behaviour, notifyAuthenticationStateChange ).Times( 1 );

   // act
   m_fsm->acceptEvent( ClientAuthenticationStateFsm::FsmEvent::evDeauthenticate, 0 );

   // assert
   ASSERT_STREQ( m_fsm->getStateName(), "Deauthenticated" );
}

TEST_F( ClientAuthenticationStateFsm_Authenticated_UT, Authenticated_onEvent_evS3TimerElapsed_Deauthenticated )
{
   // arrange
   EXPECT_CALL( m_behaviour, deauthenticateClient ).Times( 1 );
   EXPECT_CALL( m_behaviour, stopAuthenticationTimer ).Times( 1 );
   EXPECT_CALL( m_behaviour, notifyAuthenticationStateChange ).Times( 1 );
   // act
   m_fsm->acceptEvent( ClientAuthenticationStateFsm::FsmEvent::evS3TimerElapsed, 0 );

   // assert
   ASSERT_STREQ( m_fsm->getStateName(), "Deauthenticated" );
}

TEST_F( ClientAuthenticationStateFsm_Authenticated_UT, Authenticated_onEvent_evAuthenticate_Authenticated )
{
   // arrange

   // act
   m_fsm->acceptEvent( ClientAuthenticationStateFsm::FsmEvent::evAuthenticate, 0 );

   // assert
   ASSERT_STREQ( m_fsm->getStateName(), "Authenticated" );
}

TEST_F( ClientAuthenticationStateFsm_Authenticated_UT, Authenticated_onEvent_evUnknown_Authenticated )
{
   // arrange

   // act
   m_fsm->acceptEvent( ClientAuthenticationStateFsm::FsmEvent::evUnknown, 0 );

   // assert
   ASSERT_STREQ( m_fsm->getStateName(), "Authenticated" );
}

TEST_F( ClientAuthenticationStateFsm_Deauthenticated_UT, Deauthenticated_onEvent_evAuthenticate_Authenticated )
{
   // arrange
   EXPECT_CALL( m_behaviour, notifyAuthenticationStateChange ).Times( 1 );

   // act
   m_fsm->acceptEvent( ClientAuthenticationStateFsm::FsmEvent::evAuthenticate, 0 );

   // assert
   ASSERT_STREQ( m_fsm->getStateName(), "Authenticated" );
}

TEST_P( ClientAuthenticationStateFsm_Deauthenticated_IgnoredEvents_UT, Deauthenticated_onIgnoredEvents_Deauthenticated )
{
   // arrange

   // act
   m_fsm->acceptEvent( GetParam(), 0 );

   // assert
   ASSERT_STREQ( m_fsm->getStateName(), "Deauthenticated" );
}
const static ClientAuthenticationStateFsm_Deauthenticated_IgnoredEvents_UT::ParamType s_ignoredEvents[] { ClientAuthenticationStateFsm::FsmEvent::evUnknown,
                                                                                                          ClientAuthenticationStateFsm::FsmEvent::evActivityStatusChanged,
                                                                                                          ClientAuthenticationStateFsm::FsmEvent::evAuthenticationTimerElapsed,
                                                                                                          ClientAuthenticationStateFsm::FsmEvent::evDeauthenticate,
                                                                                                          ClientAuthenticationStateFsm::FsmEvent::evS3TimerElapsed };
INSTANTIATE_TEST_SUITE_P( ClientAuthenticationStateFsm_Deauthenticated_IgnoredEvents,
                          ClientAuthenticationStateFsm_Deauthenticated_IgnoredEvents_UT,
                          testing::ValuesIn( s_ignoredEvents )
                          );

////////////////////////////////////////////////////////////
////////////the part that requires .cpp inclusion//////////
////////////////////////////////////////////////////////////

/// Subclass of the abstract ClientAuthenticationStateFsm::FsmState class.
class FsmStateDerived
   : public ClientAuthenticationStateFsm::FsmState
{
};

// Test all events on ClientAuthenticationStateFsm::FsmState
TEST_F( ClientAuthenticationStateFsm_Test, callEvents_fsmState )
{
   ClientAuthenticationStateFsm::FsmBody body( &m_behaviour );
   FsmStateDerived                       fsmState;

   ASSERT_STREQ( fsmState.getStateName(), "" );
   ASSERT_EQ( fsmState.getParent(), nullptr );
   ASSERT_NO_THROW( fsmState.exit( body, m_behaviour, nullptr ) );
   ASSERT_NO_THROW( fsmState.reset() );

   ASSERT_NO_THROW( fsmState.evActivityStatusChanged( body, m_behaviour, nullptr ) );
   ASSERT_NO_THROW( fsmState.evAuthenticate( body, m_behaviour, nullptr ) );
   ASSERT_NO_THROW( fsmState.evAuthenticationTimerElapsed( body, m_behaviour, nullptr ) );
   ASSERT_NO_THROW( fsmState.evDeauthenticate( body, m_behaviour, nullptr ) );
   ASSERT_NO_THROW( fsmState.evS3TimerElapsed( body, m_behaviour, nullptr ) );
}


/// Subclass of the abstract ClientAuthenticationStateFsm::FsmSuperState class.
class FsmSuperStateDerived
   : public ClientAuthenticationStateFsm::FsmSuperState
{
public:

   const ClientAuthenticationStateFsm::FsmState*  test_getHistory()
   {
      return _history;
   }

   void test_setHistoryEnable( bool isEnable )
   {
      _historyEnable = isEnable;
   }
};


// Test all events on ClientAuthenticationStateFsm::FsmSuperState
TEST_F( ClientAuthenticationStateFsm_Test, callFunctions_fsmSuperState )
{
   ClientAuthenticationStateFsm::FsmBody body( &m_behaviour );
   FsmSuperStateDerived                  fsmSuperState;
   FsmStateDerived                       currState;

   ASSERT_EQ( body.getStateName(), nullptr );
   fsmSuperState.reset();
   body.setState( &currState );
   ASSERT_NE( body.getStateName(), nullptr );

   ASSERT_EQ( fsmSuperState.test_getHistory(), nullptr );
   fsmSuperState.savepoint( body );
   ASSERT_EQ( fsmSuperState.test_getHistory(), nullptr );

   fsmSuperState.test_setHistoryEnable( true );
   fsmSuperState.savepoint( body );

   ASSERT_EQ( fsmSuperState.test_getHistory(), &currState );

   ASSERT_EQ( fsmSuperState.propagate( body, m_behaviour, nullptr ), &currState );

   fsmSuperState.reset();
   ASSERT_EQ( fsmSuperState.test_getHistory(), nullptr );
}

// Test fsmBody getEvent function against invalid args
TEST_F( ClientAuthenticationStateFsm_Test, fsmBody_getEvent_invalidArgs )
{
   {
      ClientAuthenticationStateFsm::FsmBody  body( &m_behaviour );
      void*                                  param { nullptr };
      ClientAuthenticationStateFsm::FsmEvent event;
      ASSERT_FALSE( body.getEvent( event, &param ) );
   }
   {
      ClientAuthenticationStateFsm::FsmBody  body( &m_behaviour );
      ClientAuthenticationStateFsm::FsmEvent event;
      ASSERT_FALSE( body.getEvent( event, nullptr ) );
   }
}

// Test fsmBody event processing against unhandled event
TEST_F( ClientAuthenticationStateFsm_Test, fsmBody_processEvents )
{
   ClientAuthenticationStateFsm::FsmBody body( &m_behaviour );
   FsmStateDerived                       fsmState;

   body.setState( &fsmState );

   // No event available yet
   body.processEvents();

   // Add an unknown event to process
   ASSERT_TRUE( body.addEvent( ClientAuthenticationStateFsm::FsmEvent::evUnknown, nullptr ) );
   body.processEvents();
}

// Test fsmBody event processing when busyflag is true
TEST_F( ClientAuthenticationStateFsm_Test, fsmBody_busyFlag )
{
   ClientAuthenticationStateFsm::FsmBody body( &m_behaviour );

   ASSERT_TRUE( body.mEventQueue.empty() );
   body.acceptEvent( ClientAuthenticationStateFsm::FsmEvent::evUnknown, nullptr );
   ASSERT_TRUE( body.mEventQueue.empty() );

   body.mBusyFlag = true;
   body.acceptEvent( ClientAuthenticationStateFsm::FsmEvent::evUnknown, nullptr );
   ASSERT_EQ( body.mEventQueue.size(), 1U );
}

} // anonymous namespace

} // namespace authentication

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
