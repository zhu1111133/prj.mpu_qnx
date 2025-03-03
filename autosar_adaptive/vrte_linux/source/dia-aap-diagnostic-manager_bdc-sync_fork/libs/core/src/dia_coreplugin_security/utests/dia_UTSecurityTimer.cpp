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
 * \copyright  (c) 2013-2021 Robert Bosch GmbH. All rights reserved.
 */
#include <limits.h>
#include "gtest/gtest.h"

#include <dia_core.h>
#include <dia_SecurityTimer.h>
#include <dia_SecurityTimerClient.h>
#include "dia_MockSecurityTimer.h"
#include "dia_MockSecurityTimerClient.h"

using namespace ::testing;

namespace dia {

namespace security {

constexpr uint32_t DIA_C_U32_SECURITY_TIMER_DEFAULT_TIMEOUT   = 1000U;  // timeout value in milliseconds
constexpr uint32_t DIA_C_U32_SECURITY_TIMER_DEFAULT_CYCLETIME = 1000U;  // timeout value in milliseconds

//-----------------------------------------------------------------------------

class UTSecurityTimer
   : public ::testing::Test
{
public:
   tDiaResult delegateStop( void )
   {
      return ( (MockSecurityTimer*) mpTestObj )->mock_stop();
   }

   tDiaResult delegateRemoveTimerClient( std::shared_ptr<SecurityTimerClient> pClient )
   {
      return ( (MockSecurityTimer*) mpTestObj )->mock_removeTimerClient( pClient );
   }

protected:
   void SetUp() override;
   void TearDown() override;

protected:
   SecurityTimer* mpTestObj;
};

//-----------------------------------------------------------------------------

void UTSecurityTimer::SetUp( void )
{
   MockSecurityTimer::useMockSingleton = true;

   mpTestObj = getInstanceOfSecurityTimer();
}

//-----------------------------------------------------------------------------

void UTSecurityTimer::TearDown( void )
{
   releaseInstanceOfSecurityTimer();
   mpTestObj                           = 0;
   MockSecurityTimer::useMockSingleton = false;
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityTimer, constructor )
{
   releaseInstanceOfSecurityTimer();
   MockSecurityTimer::useMockSingleton = false;
   mpTestObj                           = getInstanceOfSecurityTimer();

   EXPECT_FALSE( mpTestObj->isRunning() );
   EXPECT_EQ( DIA_C_U32_SECURITY_TIMER_DEFAULT_TIMEOUT, mpTestObj->getTimeout() );
   EXPECT_EQ( DIA_C_U32_SECURITY_TIMER_DEFAULT_CYCLETIME, mpTestObj->getCycleTime() );
   EXPECT_EQ( static_cast<size_t>( 0 ), ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
}


//-----------------------------------------------------------------------------

TEST_F( UTSecurityTimer, addTimerClient_ok )
{
   std::shared_ptr<MockSecurityTimerClient> pClient { new MockSecurityTimerClient };

   EXPECT_EQ( static_cast<size_t>( 0 ), ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SecurityTimer::addTimerClient( pClient ) );
   EXPECT_EQ( static_cast<size_t>( 1 ), ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityTimer, addTimerClient_NullPointer )
{
   EXPECT_EQ( static_cast<size_t>( 0 ), ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
   EXPECT_EQ( DIA_E_INVALID_POINTER, mpTestObj->SecurityTimer::addTimerClient( 0 ) );
   EXPECT_EQ( static_cast<size_t>( 0 ), ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityTimer, addTimerClient_AddingTwice )
{
   std::shared_ptr<MockSecurityTimerClient> pClient { new MockSecurityTimerClient };

   EXPECT_EQ( static_cast<size_t>( 0 ), ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SecurityTimer::addTimerClient( pClient ) );
   EXPECT_EQ( DIA_FAILED, mpTestObj->SecurityTimer::addTimerClient( pClient ) );
   EXPECT_EQ( static_cast<size_t>( 1 ), ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityTimer, removeTimerClient )
{
   std::shared_ptr<MockSecurityTimerClient> pClient { new MockSecurityTimerClient };

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SecurityTimer::addTimerClient( pClient ) );
   EXPECT_EQ( static_cast<size_t>( 1 ), ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
   EXPECT_EQ( DIA_SUCCESS, ( (MockSecurityTimer*) mpTestObj )->mock_removeTimerClient( pClient ) );
   EXPECT_EQ( static_cast<size_t>( 0 ), ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityTimer, removeTimerClient_NotExisting )
{
   std::shared_ptr<MockSecurityTimerClient> pClient1 { new MockSecurityTimerClient };
   std::shared_ptr<MockSecurityTimerClient> pClient2 { new MockSecurityTimerClient };

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SecurityTimer::addTimerClient( pClient1 ) );
   EXPECT_EQ( 1U, ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
   EXPECT_EQ( DIA_E_NOT_FOUND, ( (MockSecurityTimer*) mpTestObj )->mock_removeTimerClient( pClient2 ) );
   EXPECT_EQ( 1U, ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityTimer, removeTimerClient_NullPointer )
{
   EXPECT_EQ( 0U, ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
   EXPECT_EQ( DIA_E_INVALID_POINTER, ( (MockSecurityTimer*) mpTestObj )->mock_removeTimerClient( 0 ) );
   EXPECT_EQ( 0U, ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityTimer, start_ok )
{
   std::shared_ptr<MockSecurityTimerClient> pClient { new MockSecurityTimerClient };

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SecurityTimer::addTimerClient( pClient ) );
   EXPECT_EQ( 1U, ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
   EXPECT_FALSE( mpTestObj->isRunning() );

   EXPECT_CALL( *( (MockSecurityTimer*) mpTestObj ), setTime( An<uint32_t>(), An<uint32_t>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   EXPECT_EQ( DIA_SUCCESS, ( (MockSecurityTimer*) mpTestObj )->SecurityTimer::start() );
   EXPECT_TRUE( mpTestObj->isRunning() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityTimer, start_nok_noClient )
{
   EXPECT_EQ( 0U, ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
   EXPECT_FALSE( mpTestObj->isRunning() );
   EXPECT_EQ( DIA_FAILED, ( (MockSecurityTimer*) mpTestObj )->SecurityTimer::start() );
   EXPECT_FALSE( mpTestObj->isRunning() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityTimer, start_ok_alreadyStarted )
{
   std::shared_ptr<MockSecurityTimerClient> pClient { new MockSecurityTimerClient };

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SecurityTimer::addTimerClient( pClient ) );
   EXPECT_EQ( 1U, ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
   ( (MockSecurityTimer*) mpTestObj )->mock_setRunning();
   EXPECT_TRUE( mpTestObj->isRunning() );

   EXPECT_CALL( *( (MockSecurityTimer*) mpTestObj ), setTime( An<uint32_t>(), An<uint32_t>() ) ).Times( 0 );

   EXPECT_EQ( DIA_SUCCESS, ( (MockSecurityTimer*) mpTestObj )->SecurityTimer::start() );
   EXPECT_TRUE( mpTestObj->isRunning() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityTimer, stop_ok )
{
   std::shared_ptr<MockSecurityTimerClient> pClient { new MockSecurityTimerClient };

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SecurityTimer::addTimerClient( pClient ) );
   EXPECT_EQ( 1U, ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
   ( (MockSecurityTimer*) mpTestObj )->mock_setRunning();
   EXPECT_TRUE( mpTestObj->isRunning() );

   EXPECT_CALL( *( (MockSecurityTimer*) mpTestObj ), setTime( 0, 0 ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   EXPECT_EQ( DIA_SUCCESS, ( (MockSecurityTimer*) mpTestObj )->mock_stop() );
   EXPECT_FALSE( mpTestObj->isRunning() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityTimer, start_ok_notStarted )
{
   std::shared_ptr<MockSecurityTimerClient> pClient { new MockSecurityTimerClient };

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SecurityTimer::addTimerClient( pClient ) );
   EXPECT_EQ( 1U, ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
   EXPECT_FALSE( mpTestObj->isRunning() );

   EXPECT_CALL( *( (MockSecurityTimer*) mpTestObj ), setTime( 0, 0 ) ).Times( 0 );

   EXPECT_EQ( DIA_SUCCESS, ( (MockSecurityTimer*) mpTestObj )->mock_stop() );
   EXPECT_FALSE( mpTestObj->isRunning() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityTimer, vOnAlarm_noClient )
{
   EXPECT_EQ( 0U, ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
   ( (MockSecurityTimer*) mpTestObj )->mock_setRunning();
   EXPECT_TRUE( mpTestObj->isRunning() );

   EXPECT_CALL( *( (MockSecurityTimer*) mpTestObj ), setTime( 0, 0 ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *( (MockSecurityTimer*) mpTestObj ), stop() ).WillRepeatedly( Invoke( this, &UTSecurityTimer::delegateStop ) );

   ( (MockSecurityTimer*) mpTestObj )->SecurityTimer::vOnAlarm();
   EXPECT_FALSE( mpTestObj->isRunning() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityTimer, vOnAlarm_alreadyStopped )
{
   EXPECT_EQ( 0U, ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
   EXPECT_FALSE( mpTestObj->isRunning() );

   EXPECT_CALL( *( (MockSecurityTimer*) mpTestObj ), setTime( 0, 0 ) ).Times( 0 );
   EXPECT_CALL( *( (MockSecurityTimer*) mpTestObj ), stop() ).WillRepeatedly( Invoke( this, &UTSecurityTimer::delegateStop ) );

   ( (MockSecurityTimer*) mpTestObj )->SecurityTimer::vOnAlarm();
   EXPECT_FALSE( mpTestObj->isRunning() );
}

//-----------------------------------------------------------------------------

#if 0
TEST_F( UTSecurityTimer, vOnAlarm_twoClientsActive )
{
   std::shared_ptr<MockSecurityTimerClient> pClient1 { new MockSecurityTimerClient };
   std::shared_ptr<MockSecurityTimerClient> pClient2 { new MockSecurityTimerClient };

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SecurityTimer::addTimerClient( pClient1 ) );
   EXPECT_EQ( 1, ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SecurityTimer::addTimerClient( pClient2 ) );
   EXPECT_EQ( 2, ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
   ( (MockSecurityTimer*) mpTestObj )->mock_setRunning();
   EXPECT_TRUE( mpTestObj->isRunning() );

   //EXPECT_CALL(pClient1, vOnSecurityTimerTick()).WillOnce(Return(false));
   //EXPECT_CALL(pClient2, vOnSecurityTimerTick()).WillOnce(Return(false));
   EXPECT_CALL( *( (MockSecurityTimer*) mpTestObj ), setTime( 0, 0 ) ).Times( 0 );
   EXPECT_CALL( *( (MockSecurityTimer*) mpTestObj ), stop() ).Times( 0 );

   ( (MockSecurityTimer*) mpTestObj )->SecurityTimer::vOnAlarm();
   EXPECT_TRUE( mpTestObj->isRunning() );
   EXPECT_EQ( 2, ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );

   //EXPECT_CALL(pClient1, vOnSecurityTimerTick()).WillOnce(Return(true));
   //EXPECT_CALL(pClient2, vOnSecurityTimerTick()).WillOnce(Return(false));
   EXPECT_CALL( *( (MockSecurityTimer*) mpTestObj ), setTime( 0, 0 ) ).Times( 0 );
   EXPECT_CALL( *( (MockSecurityTimer*) mpTestObj ), stop() ).Times( 0 );
   EXPECT_CALL( *( (MockSecurityTimer*) mpTestObj ), removeTimerClient( pClient1 ) ).WillOnce( Invoke( this, &UTSecurityTimer::delegateRemoveTimerClient ) );

   ( (MockSecurityTimer*) mpTestObj )->SecurityTimer::vOnAlarm();
   EXPECT_TRUE( mpTestObj->isRunning() );
   EXPECT_EQ( 1, ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );

   //EXPECT_CALL(pClient1, vOnSecurityTimerTick()).Times(0);
   //EXPECT_CALL(pClient2, vOnSecurityTimerTick()).WillOnce(Return(true));
   EXPECT_CALL( *( (MockSecurityTimer*) mpTestObj ), setTime( 0, 0 ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *( (MockSecurityTimer*) mpTestObj ), stop() ).WillOnce( Invoke( this, &UTSecurityTimer::delegateStop ) );
   EXPECT_CALL( *( (MockSecurityTimer*) mpTestObj ), removeTimerClient( pClient2 ) ).WillOnce( Invoke( this, &UTSecurityTimer::delegateRemoveTimerClient ) );

   ( (MockSecurityTimer*) mpTestObj )->SecurityTimer::vOnAlarm();
   EXPECT_FALSE( mpTestObj->isRunning() );
   EXPECT_EQ( 0, ( (MockSecurityTimer*) mpTestObj )->mock_getNumberOfTimerClients() );
}
#endif
////------------------------------------------------------------------------------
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
