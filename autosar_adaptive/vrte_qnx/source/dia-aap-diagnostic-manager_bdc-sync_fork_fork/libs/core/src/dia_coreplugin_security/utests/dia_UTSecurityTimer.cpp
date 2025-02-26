/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security_UT
 *
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>
#include <dia_SecurityTimer.h>
#include <dia_SecurityTimerClient.h>
#include "dia_MockSecurityTimer.h"
#include "dia_MockSecurityTimerClient.h"

// 3rd library headers
#include "gtest/gtest.h"

// C++ standard library headers
#include <limits.h>


using namespace ::testing;

namespace dia {

namespace security {

constexpr uint32_t DIA_C_U32_SECURITY_TIMER_DEFAULT_TIMEOUT   = 1000U;  // timeout value in milliseconds
constexpr uint32_t DIA_C_U32_SECURITY_TIMER_DEFAULT_CYCLETIME = 1000U;  // timeout value in milliseconds

// ------------------------------------------------------------------------------------------------

class UTSecurityTimer
   : public ::testing::Test
{
public:
   tDiaResult delegateStop()
   {
      return ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_stop();
   }

   tDiaResult delegateRemoveTimerClient( std::shared_ptr<SecurityTimerClient> client_sp )
   {
      return ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_removeTimerClient( client_sp );
   }

protected:
   void SetUp() override;
   void TearDown() override;

protected:
   SecurityTimer* m_testObj_p { nullptr };
};

// ------------------------------------------------------------------------------------------------

void UTSecurityTimer::SetUp()
{
   MockSecurityTimer::useMockSingleton = true;

   m_testObj_p = getInstanceOfSecurityTimer();
}

// ------------------------------------------------------------------------------------------------

void UTSecurityTimer::TearDown()
{
   releaseInstanceOfSecurityTimer();
   m_testObj_p                         = nullptr;
   MockSecurityTimer::useMockSingleton = false;
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, constructor )
{
   releaseInstanceOfSecurityTimer();
   MockSecurityTimer::useMockSingleton = false;
   m_testObj_p                         = getInstanceOfSecurityTimer();

   EXPECT_FALSE( m_testObj_p->isRunning() );
   EXPECT_EQ( DIA_C_U32_SECURITY_TIMER_DEFAULT_TIMEOUT, m_testObj_p->getTimeout() );
   EXPECT_EQ( DIA_C_U32_SECURITY_TIMER_DEFAULT_CYCLETIME, m_testObj_p->getCycleTime() );
   EXPECT_EQ( static_cast<size_t>( 0 ), ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
}


// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, addTimerClient_ok )
{
   std::shared_ptr<MockSecurityTimerClient> client_sp { std::make_shared<MockSecurityTimerClient>() };

   EXPECT_EQ( static_cast<size_t>( 0 ), ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->SecurityTimer::addTimerClient( client_sp ) );
   EXPECT_EQ( static_cast<size_t>( 1 ), ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, addTimerClient_NullPointer )
{
   EXPECT_EQ( static_cast<size_t>( 0 ), ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_testObj_p->SecurityTimer::addTimerClient( 0 ) );
   EXPECT_EQ( static_cast<size_t>( 0 ), ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, addTimerClient_AddingTwice )
{
   std::shared_ptr<MockSecurityTimerClient> client_sp { std::make_shared<MockSecurityTimerClient>() };

   EXPECT_EQ( static_cast<size_t>( 0 ), ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->SecurityTimer::addTimerClient( client_sp ) );
   EXPECT_EQ( DIA_FAILED, m_testObj_p->SecurityTimer::addTimerClient( client_sp ) );
   EXPECT_EQ( static_cast<size_t>( 1 ), ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, removeTimerClient )
{
   std::shared_ptr<MockSecurityTimerClient> client_sp { std::make_shared<MockSecurityTimerClient>() };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->SecurityTimer::addTimerClient( client_sp ) );
   EXPECT_EQ( static_cast<size_t>( 1 ), ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
   EXPECT_EQ( DIA_SUCCESS, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_removeTimerClient( client_sp ) );
   EXPECT_EQ( static_cast<size_t>( 0 ), ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, removeTimerClient_NotExisting )
{
   std::shared_ptr<MockSecurityTimerClient> client1_sp { std::make_shared<MockSecurityTimerClient>() };
   std::shared_ptr<MockSecurityTimerClient> client2_sp { std::make_shared<MockSecurityTimerClient>() };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->SecurityTimer::addTimerClient( client1_sp ) );
   EXPECT_EQ( 1U, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
   EXPECT_EQ( DIA_E_NOT_FOUND, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_removeTimerClient( client2_sp ) );
   EXPECT_EQ( 1U, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, removeTimerClient_NullPointer )
{
   EXPECT_EQ( 0U, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
   EXPECT_EQ( DIA_E_INVALID_POINTER, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_removeTimerClient( 0 ) );
   EXPECT_EQ( 0U, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, start_ok )
{
   std::shared_ptr<MockSecurityTimerClient> client_sp { std::make_shared<MockSecurityTimerClient>() };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->SecurityTimer::addTimerClient( client_sp ) );
   EXPECT_EQ( 1U, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
   EXPECT_FALSE( m_testObj_p->isRunning() );

   EXPECT_CALL( *( static_cast<MockSecurityTimer*>( m_testObj_p ) ), setTime( An<uint32_t>(), An<uint32_t>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   EXPECT_EQ( DIA_SUCCESS, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->SecurityTimer::start() );
   EXPECT_TRUE( m_testObj_p->isRunning() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, start_okFailedSetTime )
{
   std::shared_ptr<MockSecurityTimerClient> client_sp { std::make_shared<MockSecurityTimerClient>() };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->SecurityTimer::addTimerClient( client_sp ) );
   EXPECT_EQ( 1U, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
   EXPECT_FALSE( m_testObj_p->isRunning() );

   EXPECT_CALL( *( static_cast<MockSecurityTimer*>( m_testObj_p ) ), setTime( An<uint32_t>(), An<uint32_t>() ) ).WillRepeatedly( Return( DIA_FAILED ) );

   EXPECT_EQ( DIA_FAILED, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->SecurityTimer::start() );
   EXPECT_FALSE( m_testObj_p->isRunning() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, start_nok_noClient )
{
   EXPECT_EQ( 0U, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
   EXPECT_FALSE( m_testObj_p->isRunning() );
   EXPECT_EQ( DIA_FAILED, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->SecurityTimer::start() );
   EXPECT_FALSE( m_testObj_p->isRunning() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, start_ok_alreadyStarted )
{
   std::shared_ptr<MockSecurityTimerClient> client_sp { std::make_shared<MockSecurityTimerClient>() };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->SecurityTimer::addTimerClient( client_sp ) );
   EXPECT_EQ( 1U, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
   ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_setRunning();
   EXPECT_TRUE( m_testObj_p->isRunning() );

   EXPECT_CALL( *( static_cast<MockSecurityTimer*>( m_testObj_p ) ), setTime( An<uint32_t>(), An<uint32_t>() ) ).Times( 0U );

   EXPECT_EQ( DIA_SUCCESS, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->SecurityTimer::start() );
   EXPECT_TRUE( m_testObj_p->isRunning() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, stop_ok )
{
   std::shared_ptr<MockSecurityTimerClient> client_sp { std::make_shared<MockSecurityTimerClient>() };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->SecurityTimer::addTimerClient( client_sp ) );
   EXPECT_EQ( 1U, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
   ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_setRunning();
   EXPECT_TRUE( m_testObj_p->isRunning() );

   EXPECT_CALL( *( static_cast<MockSecurityTimer*>( m_testObj_p ) ), setTime( 0U, 0U ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   EXPECT_EQ( DIA_SUCCESS, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_stop() );
   EXPECT_FALSE( m_testObj_p->isRunning() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, stop_okSetTimeFailed )
{
   std::shared_ptr<MockSecurityTimerClient> client_sp { std::make_shared<MockSecurityTimerClient>() };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->SecurityTimer::addTimerClient( client_sp ) );
   EXPECT_EQ( 1U, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
   ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_setRunning();
   EXPECT_TRUE( m_testObj_p->isRunning() );

   EXPECT_CALL( *( static_cast<MockSecurityTimer*>( m_testObj_p ) ), setTime( 0U, 0U ) ).WillRepeatedly( Return( DIA_FAILED ) );

   EXPECT_EQ( DIA_FAILED, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_stop() );
   EXPECT_TRUE( m_testObj_p->isRunning() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, start_ok_notStarted )
{
   std::shared_ptr<MockSecurityTimerClient> client_sp { std::make_shared<MockSecurityTimerClient>() };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->SecurityTimer::addTimerClient( client_sp ) );
   EXPECT_EQ( 1U, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
   EXPECT_FALSE( m_testObj_p->isRunning() );

   EXPECT_CALL( *( static_cast<MockSecurityTimer*>( m_testObj_p ) ), setTime( 0U, 0U ) ).Times( 0U );

   EXPECT_EQ( DIA_SUCCESS, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_stop() );
   EXPECT_FALSE( m_testObj_p->isRunning() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, vOnAlarm_noClient )
{
   EXPECT_EQ( 0U, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
   ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_setRunning();
   EXPECT_TRUE( m_testObj_p->isRunning() );

   EXPECT_CALL( *( static_cast<MockSecurityTimer*>( m_testObj_p ) ), setTime( 0U, 0U ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *( static_cast<MockSecurityTimer*>( m_testObj_p ) ), stop() ).WillRepeatedly( Invoke( this, &UTSecurityTimer::delegateStop ) );

   ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->SecurityTimer::vOnAlarm();
   EXPECT_FALSE( m_testObj_p->isRunning() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, vOnAlarm_alreadyStopped )
{
   EXPECT_EQ( 0U, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
   EXPECT_FALSE( m_testObj_p->isRunning() );

   EXPECT_CALL( *( static_cast<MockSecurityTimer*>( m_testObj_p ) ), setTime( 0U, 0U ) ).Times( 0U );
   EXPECT_CALL( *( static_cast<MockSecurityTimer*>( m_testObj_p ) ), stop() ).WillRepeatedly( Invoke( this, &UTSecurityTimer::delegateStop ) );

   ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->SecurityTimer::vOnAlarm();
   EXPECT_FALSE( m_testObj_p->isRunning() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, vOnAlarm_ClientsExistingSecurityTimerTickTrue )
{
   std::shared_ptr<MockSecurityTimerClient> client_sp { std::make_shared<MockSecurityTimerClient>() };

   EXPECT_EQ( static_cast<size_t>( 0U ), ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->SecurityTimer::addTimerClient( client_sp ) );
   EXPECT_EQ( static_cast<size_t>( 1U ), ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );

   EXPECT_FALSE( m_testObj_p->isRunning() );

   EXPECT_CALL( *( static_cast<MockSecurityTimer*>( m_testObj_p ) ), setTime( 0U, 0U ) ).Times( 0U );
   EXPECT_CALL( *( static_cast<MockSecurityTimer*>( m_testObj_p ) ), stop() ).Times( 0U );

   EXPECT_CALL( *client_sp, onSecurityTimerTick() ).WillOnce( Return( true ) );

   ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->SecurityTimer::vOnAlarm();
   EXPECT_FALSE( m_testObj_p->isRunning() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, vOnAlarm_ClientsExistingSecurityTimerTickFalse )
{
   std::shared_ptr<MockSecurityTimerClient> client_sp { std::make_shared<MockSecurityTimerClient>() };

   EXPECT_EQ( static_cast<size_t>( 0U ), ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->SecurityTimer::addTimerClient( client_sp ) );
   EXPECT_EQ( static_cast<size_t>( 1U ), ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );

   EXPECT_FALSE( m_testObj_p->isRunning() );

   EXPECT_CALL( *( static_cast<MockSecurityTimer*>( m_testObj_p ) ), setTime( 0U, 0U ) ).Times( 0U );
   EXPECT_CALL( *( static_cast<MockSecurityTimer*>( m_testObj_p ) ), stop() ).Times( 0U );

   EXPECT_CALL( *client_sp, onSecurityTimerTick() ).WillOnce( Return( false ) );

   ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->SecurityTimer::vOnAlarm();
   EXPECT_FALSE( m_testObj_p->isRunning() );
}
// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, setup_twice )
{
   MockSecurityTimer::useMockSingleton = false;
   SecurityTimer* testObj_p = getInstanceOfSecurityTimer();

   EXPECT_EQ( DIA_SUCCESS, testObj_p->setup() );
   EXPECT_EQ( DIA_SUCCESS, testObj_p->setup() );
   releaseInstanceOfSecurityTimer();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, teardown_twice )
{
   MockSecurityTimer::useMockSingleton = false;
   SecurityTimer* testObj_p = getInstanceOfSecurityTimer();

   EXPECT_EQ( DIA_SUCCESS, testObj_p->setup() );
   EXPECT_EQ( DIA_SUCCESS, testObj_p->tearDown() );
   EXPECT_EQ( DIA_SUCCESS, testObj_p->tearDown() );
   releaseInstanceOfSecurityTimer();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, getInstance_twice )
{
   MockSecurityTimer::useMockSingleton = false;
   getInstanceOfSecurityTimer();
   getInstanceOfSecurityTimer();
   releaseInstanceOfSecurityTimer();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, setTiming )
{
   MockSecurityTimer::useMockSingleton = false;
   SecurityTimer* testObj_p = getInstanceOfSecurityTimer();
   uint32_t       timeout { 8U };
   uint32_t       cycleValue { 4U };

   testObj_p->setTiming( timeout, cycleValue );
   releaseInstanceOfSecurityTimer();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityTimer, releaseInstance_twice )
{
   MockSecurityTimer::useMockSingleton = false;
   releaseInstanceOfSecurityTimer();
   releaseInstanceOfSecurityTimer();
}

// ------------------------------------------------------------------------------------------------

#if 0
TEST_F( UTSecurityTimer, vOnAlarm_twoClientsActive )
{
   std::shared_ptr<MockSecurityTimerClient> client1_sp { std::make_shared<MockSecurityTimerClient>() };
   std::shared_ptr<MockSecurityTimerClient> client2_sp { std::make_shared<MockSecurityTimerClient>() };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->SecurityTimer::addTimerClient( client1_sp ) );
   EXPECT_EQ( 1, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_p->SecurityTimer::addTimerClient( client2_sp ) );
   EXPECT_EQ( 2, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
   ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_setRunning();
   EXPECT_TRUE( m_testObj_p->isRunning() );

   //EXPECT_CALL(client1_sp, vOnSecurityTimerTick()).WillOnce(Return(false));
   //EXPECT_CALL(client2_sp, vOnSecurityTimerTick()).WillOnce(Return(false));
   EXPECT_CALL( *( static_cast<MockSecurityTimer*>( m_testObj_p ) ), setTime( 0U, 0U ) ).Times( 0U );
   EXPECT_CALL( *( static_cast<MockSecurityTimer*>( m_testObj_p ) ), stop() ).Times( 0U );

   ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->SecurityTimer::vOnAlarm();
   EXPECT_TRUE( m_testObj_p->isRunning() );
   EXPECT_EQ( 2, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );

   //EXPECT_CALL(client1_sp, vOnSecurityTimerTick()).WillOnce(Return(true));
   //EXPECT_CALL(client2_sp, vOnSecurityTimerTick()).WillOnce(Return(false));
   EXPECT_CALL( *( static_cast<MockSecurityTimer*>( m_testObj_p ) ), setTime( 0U, 0U ) ).Times( 0U );
   EXPECT_CALL( *( static_cast<MockSecurityTimer*>( m_testObj_p ) ), stop() ).Times( 0U );
   EXPECT_CALL( *( static_cast<MockSecurityTimer*>( m_testObj_p ) ), removeTimerClient( client1_sp ) ).WillOnce( Invoke( this, &UTSecurityTimer::delegateRemoveTimerClient ) );

   ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->SecurityTimer::vOnAlarm();
   EXPECT_TRUE( m_testObj_p->isRunning() );
   EXPECT_EQ( 1, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );

   //EXPECT_CALL(client1_sp, vOnSecurityTimerTick()).Times(0U);
   //EXPECT_CALL(client2_sp, vOnSecurityTimerTick()).WillOnce(Return(true));
   EXPECT_CALL( *( static_cast<MockSecurityTimer*>( m_testObj_p ) ), setTime( 0U, 0U ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *( static_cast<MockSecurityTimer*>( m_testObj_p ) ), stop() ).WillOnce( Invoke( this, &UTSecurityTimer::delegateStop ) );
   EXPECT_CALL( *( static_cast<MockSecurityTimer*>( m_testObj_p ) ), removeTimerClient( client2_sp ) ).WillOnce( Invoke( this, &UTSecurityTimer::delegateRemoveTimerClient ) );

   ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->SecurityTimer::vOnAlarm();
   EXPECT_FALSE( m_testObj_p->isRunning() );
   EXPECT_EQ( 0, ( static_cast<MockSecurityTimer*>( m_testObj_p ) )->mock_getNumberOfTimerClients() );
}
#endif
//// -------------------------------------------------------------------------------------------------
//
//void
//SecurityTimer::vOnAlarm ( void )
//{
//   dia_tclFnctTrace oTrace("SecurityTimer::vOnAlarm()");
//
//   std::vector<SecurityTimerClient*> elapsedTimers;
//
//   // iterate through the timer list and record elapsed timers
//   std::list<SecurityTimerClient*>::iterator iter;
//   for ( iter=mClientRep.begin(); iter != mClientRep.end(); iter++ )
//   {
//      DIA_TR_INF( "Calling SecurityTimerClient::Tick()");
//
//      if ( (*iter)->vOnSecurityTimerTick() )
//      {
//         DIA_TR_INF( "Timer of SecurityTimerClient is elapsed...");
//         // add the timer to the list of elapsed timers
//         elapsedTimers.push_back(*iter);
//      }
//   }
//
//   // remove elapsed timers from the client repository
//   if ( !elapsedTimers.empty() )
//   {
//      std::vector<SecurityTimerClient*>::iterator iter2;
//      for ( iter2=elapsedTimers.begin(); iter2 != elapsedTimers.end(); iter2++ )
//      {
//         DIA_TR_INF( "Removing SecurityTimerClient from repository...");
//         (void) removeTimerClient(*iter2);
//      }
//   }
//
//   // stop the timer if all signal timers are elapsed
//   if ( mClientRep.empty() )
//   {
//      DIA_TR_INF( "SecurityTimerClientRep is empty. Stop the timer !!");
//      stop();
//   }
//}

} // namespace security

} // namespace dia
