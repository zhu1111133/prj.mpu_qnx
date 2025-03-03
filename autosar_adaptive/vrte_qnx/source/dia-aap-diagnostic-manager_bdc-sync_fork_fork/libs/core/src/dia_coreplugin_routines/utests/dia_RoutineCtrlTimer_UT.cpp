/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <limits.h>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "dia_RoutineCtrlTimer.h"
#include "dia_Routine.h"

using namespace ::testing;

namespace dia {

namespace routines {

class MyRoutineCtrlTimer
   : public RoutineCtrlTimer
{
public:
   MyRoutineCtrlTimer()
   {
   }

   virtual ~MyRoutineCtrlTimer()
   {
   }

   void setIsSetup( bool const f_IsSetup )
   {
      mIsSetup = f_IsSetup;
   }

   void setIsActive( bool const f_IsActive )
   {
      mbIsActive = f_IsActive;
   }

   bool getIsActive() const
   {
      return mbIsActive;
   }

   tDiaResult mock_setup()
   {
      return setup();
   }

   tDiaResult mock_tearDown()
   {
      return tearDown();
   }

   tDiaResult mock_start( uint32_t timeoutValue = DIA_C_U32_UDS_RTCTRL_TIMER_DEFAULT_TIMEOUT, uint32_t cycleValue = DIA_C_U32_UDS_RTCTRL_TIMER_DEFAULT_CYCLETIME )
   {
      return RoutineCtrlTimer::start( timeoutValue, cycleValue );
   }

   tDiaResult mock_stop()
   {
      return RoutineCtrlTimer::stop();
   }

   //mock methods
   MOCK_METHOD0( stop, tDiaResult() );
   MOCK_METHOD2( setTime, tDiaResult( uint32_t, uint32_t ) );
   MOCK_METHOD0( deleteTimer, tDiaResult() );
};
class UTRoutineCtrlTimer
   : public ::testing::Test
{
public:
   UTRoutineCtrlTimer()
   {
   }

   virtual ~UTRoutineCtrlTimer()
   {
   }

protected:
   void SetUp() override
   {
   }

   void TearDown() override
   {
   }
};

class MyMockRoutineCtrlTimerClient
   : public RoutineCtrlTimerClient
{
public:
   //mock methods
   MOCK_METHOD0( onTimerTickRoutineCtrl, tDiaResult() );

   virtual ~MyMockRoutineCtrlTimerClient()
   {
   }
};

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( UTRoutineCtrlTimer, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   MyRoutineCtrlTimer*                     myRoutineCtrlTimerPtr { new MyRoutineCtrlTimer() };
   std::shared_ptr<RoutineCtrlTimerClient> pClient { nullptr };

   ASSERT_NE( nullptr, myRoutineCtrlTimerPtr );

   myRoutineCtrlTimerPtr->setIsSetup( false );
   EXPECT_EQ( DIA_SUCCESS, myRoutineCtrlTimerPtr->mock_setup() );

   myRoutineCtrlTimerPtr->setIsSetup( true );
   EXPECT_EQ( DIA_SUCCESS, myRoutineCtrlTimerPtr->mock_setup() );

   EXPECT_CALL( *myRoutineCtrlTimerPtr, stop() ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *myRoutineCtrlTimerPtr, deleteTimer() ).WillOnce( testing::Return( DIA_FAILED ) );

   myRoutineCtrlTimerPtr->setIsSetup( false );
   EXPECT_EQ( DIA_SUCCESS, myRoutineCtrlTimerPtr->mock_tearDown() );

   myRoutineCtrlTimerPtr->setIsSetup( true );
   EXPECT_EQ( DIA_SUCCESS, myRoutineCtrlTimerPtr->mock_tearDown() );

   EXPECT_CALL( *myRoutineCtrlTimerPtr, setTime( An<uint32_t>(), An<uint32_t>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   myRoutineCtrlTimerPtr->setIsActive( true );
   EXPECT_EQ( DIA_FAILED, myRoutineCtrlTimerPtr->mock_start() );

   myRoutineCtrlTimerPtr->setIsActive( false );
   EXPECT_EQ( DIA_FAILED, myRoutineCtrlTimerPtr->mock_start() );

   myRoutineCtrlTimerPtr->setIsActive( true );
   EXPECT_EQ( DIA_SUCCESS, myRoutineCtrlTimerPtr->mock_stop() );

   myRoutineCtrlTimerPtr->setIsActive( false );
   EXPECT_EQ( DIA_FAILED, myRoutineCtrlTimerPtr->mock_stop() );

   EXPECT_EQ( DIA_FAILED, myRoutineCtrlTimerPtr->RoutineCtrlTimer::addTimerClient( pClient ) );
   EXPECT_EQ( DIA_FAILED, myRoutineCtrlTimerPtr->RoutineCtrlTimer::removeTimerClient( pClient ) );

   myRoutineCtrlTimerPtr->RoutineCtrlTimer::vOnAlarm();

   myRoutineCtrlTimerPtr->setIsActive( true );
   EXPECT_TRUE( myRoutineCtrlTimerPtr->RoutineCtrlTimer::bIsRunning() );

   myRoutineCtrlTimerPtr->setIsActive( false );
   EXPECT_FALSE( myRoutineCtrlTimerPtr->RoutineCtrlTimer::bIsRunning() );

   delete myRoutineCtrlTimerPtr;
   myRoutineCtrlTimerPtr = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test RoutineCtrlTimer::start when setTime fails
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTRoutineCtrlTimer, RoutineCtrlTimerStartSetTimeFail )
{
   MyRoutineCtrlTimer*                           myRoutineCtrlTimerPtr { new MyRoutineCtrlTimer() };
   std::shared_ptr<MyMockRoutineCtrlTimerClient> pClient = std::make_shared<MyMockRoutineCtrlTimerClient>();

   EXPECT_CALL( *myRoutineCtrlTimerPtr, setTime( An<uint32_t>(), An<uint32_t>() ) ).WillOnce( Return( DIA_FAILED ) );

   myRoutineCtrlTimerPtr->setIsActive( false );
   EXPECT_EQ( DIA_SUCCESS, myRoutineCtrlTimerPtr->RoutineCtrlTimer::addTimerClient( pClient ) );
   EXPECT_EQ( DIA_FAILED, myRoutineCtrlTimerPtr->mock_start() );

   delete myRoutineCtrlTimerPtr;
   myRoutineCtrlTimerPtr = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test RoutineCtrlTimer::start when setTime succeeds
///
/// Expected result:
///    Return DIA_SUCCESS
TEST_F( UTRoutineCtrlTimer, RoutineCtrlTimerStartSetTimeSuccess )
{
   MyRoutineCtrlTimer*                           myRoutineCtrlTimerPtr { new MyRoutineCtrlTimer() };
   std::shared_ptr<MyMockRoutineCtrlTimerClient> pClient = std::make_shared<MyMockRoutineCtrlTimerClient>();

   EXPECT_CALL( *myRoutineCtrlTimerPtr, setTime( An<uint32_t>(), An<uint32_t>() ) ).WillOnce( Return( DIA_SUCCESS ) );

   myRoutineCtrlTimerPtr->setIsActive( false );
   EXPECT_EQ( DIA_SUCCESS, myRoutineCtrlTimerPtr->RoutineCtrlTimer::addTimerClient( pClient ) );
   EXPECT_EQ( DIA_SUCCESS, myRoutineCtrlTimerPtr->mock_start() );

   delete myRoutineCtrlTimerPtr;
   myRoutineCtrlTimerPtr = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test RoutineCtrlTimer::stop when setTime fails
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTRoutineCtrlTimer, RoutineCtrlTimerStopSetTimeFail )
{
   MyRoutineCtrlTimer*                           myRoutineCtrlTimerPtr { new MyRoutineCtrlTimer() };
   std::shared_ptr<MyMockRoutineCtrlTimerClient> pClient = std::make_shared<MyMockRoutineCtrlTimerClient>();

   EXPECT_CALL( *myRoutineCtrlTimerPtr, setTime( An<uint32_t>(), An<uint32_t>() ) ).WillOnce( Return( DIA_FAILED ) );

   myRoutineCtrlTimerPtr->setIsActive( true );
   EXPECT_EQ( DIA_FAILED, myRoutineCtrlTimerPtr->mock_stop() );

   delete myRoutineCtrlTimerPtr;
   myRoutineCtrlTimerPtr = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that addTimerClient fails when Client was already added
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTRoutineCtrlTimer, RoutineCtrlTimerAddTimerClientTwice )
{
   MyRoutineCtrlTimer*                           myRoutineCtrlTimerPtr { new MyRoutineCtrlTimer() };
   std::shared_ptr<MyMockRoutineCtrlTimerClient> pClient = std::make_shared<MyMockRoutineCtrlTimerClient>();

   EXPECT_EQ( DIA_SUCCESS, myRoutineCtrlTimerPtr->RoutineCtrlTimer::addTimerClient( pClient ) );
   EXPECT_EQ( DIA_FAILED, myRoutineCtrlTimerPtr->RoutineCtrlTimer::addTimerClient( pClient ) );

   delete myRoutineCtrlTimerPtr;
   myRoutineCtrlTimerPtr = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test succesfull execution of removeTimerClient
///
/// Expected result:
///    Return DIA_SUCCESS
TEST_F( UTRoutineCtrlTimer, RoutineCtrlTimerRemoveTimerClientSuccess )
{
   MyRoutineCtrlTimer*                           myRoutineCtrlTimerPtr { new MyRoutineCtrlTimer() };
   std::shared_ptr<MyMockRoutineCtrlTimerClient> pClient = std::make_shared<MyMockRoutineCtrlTimerClient>();

   EXPECT_EQ( DIA_SUCCESS, myRoutineCtrlTimerPtr->RoutineCtrlTimer::addTimerClient( pClient ) );
   EXPECT_EQ( DIA_SUCCESS, myRoutineCtrlTimerPtr->RoutineCtrlTimer::removeTimerClient( pClient ) );

   delete myRoutineCtrlTimerPtr;
   myRoutineCtrlTimerPtr = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verifiy that removeTimerClient fails when trying to remove Client which wasn't added before
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTRoutineCtrlTimer, RoutineCtrlTimerRemoveTimerClientFail )
{
   MyRoutineCtrlTimer*                           myRoutineCtrlTimerPtr { new MyRoutineCtrlTimer() };
   std::shared_ptr<MyMockRoutineCtrlTimerClient> pClient = std::make_shared<MyMockRoutineCtrlTimerClient>();

   EXPECT_EQ( DIA_FAILED, myRoutineCtrlTimerPtr->RoutineCtrlTimer::removeTimerClient( pClient ) );

   delete myRoutineCtrlTimerPtr;
   myRoutineCtrlTimerPtr = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successful execution of vOnAlarm when Timer is elapsed
///
/// Expected result:
///    Call to method stop()
TEST_F( UTRoutineCtrlTimer, RoutineCtrlTimerOnAlarmTimerElapsed )
{
   MyRoutineCtrlTimer*                           myRoutineCtrlTimerPtr { new MyRoutineCtrlTimer() };
   std::shared_ptr<MyMockRoutineCtrlTimerClient> pClient = std::make_shared<MyMockRoutineCtrlTimerClient>();

   EXPECT_CALL( *pClient, onTimerTickRoutineCtrl() ).WillOnce( Return( DIA_E_TIMEOUT ) );
   EXPECT_CALL( *myRoutineCtrlTimerPtr, stop() ).Times( 1 );

   EXPECT_EQ( DIA_SUCCESS, myRoutineCtrlTimerPtr->RoutineCtrlTimer::addTimerClient( pClient ) );
   myRoutineCtrlTimerPtr->vOnAlarm();

   delete myRoutineCtrlTimerPtr;
   myRoutineCtrlTimerPtr = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that vOnAlarm does not stop the Timer when it is not elapsed
///
/// Expected result:
///    No call to method stop()
TEST_F( UTRoutineCtrlTimer, RoutineCtrlTimerOnAlarmTimerNotElapsed )
{
   MyRoutineCtrlTimer*                           myRoutineCtrlTimerPtr { new MyRoutineCtrlTimer() };
   std::shared_ptr<MyMockRoutineCtrlTimerClient> pClient = std::make_shared<MyMockRoutineCtrlTimerClient>();

   EXPECT_CALL( *pClient, onTimerTickRoutineCtrl() ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *myRoutineCtrlTimerPtr, stop() ).Times( 0 );

   EXPECT_EQ( DIA_SUCCESS, myRoutineCtrlTimerPtr->RoutineCtrlTimer::addTimerClient( pClient ) );
   myRoutineCtrlTimerPtr->vOnAlarm();

   delete myRoutineCtrlTimerPtr;
   myRoutineCtrlTimerPtr = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTRoutineCtrlTimer, RoutineCtrlTimer_create_deleteInstance )
{
   auto myRoutineCtrlTimer1_p = RoutineCtrlTimer::getInstance();
   auto myRoutineCtrlTimer2_p = RoutineCtrlTimer::getInstance();

   EXPECT_NE( nullptr, myRoutineCtrlTimer1_p );
   EXPECT_EQ( myRoutineCtrlTimer1_p, myRoutineCtrlTimer2_p );
   RoutineCtrlTimer::deleteInstance();
   // second delete for coverage of other branch
   RoutineCtrlTimer::deleteInstance();
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace routines

} // namespace dia
