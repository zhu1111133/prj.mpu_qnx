/*!
 * \file
 *
 * \brief      Unit tests for class dia::Timer
 *
 * \details    Unit tests for class dia::Timer
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <limits.h>
#include <array>
#include <iostream>

#include <dia_Logger.h>
#include "dia_MockTimerListener.h"
#include <dia_Timer.h>
#include <dia_utilities.h>

#include "gtest/gtest.h"

#include "dia_MockThreadMonitor.h"

using namespace ::testing;

namespace dia {

namespace ukernel {

// ----------------------------------------------------------------------------------------------------------------- //
// Matcher used to check the data sent to the listener
//
class TimerEqMatcher
   : public MatcherInterface<Timer const&>
{
public:
   explicit TimerEqMatcher( Timer const& timer )
      : m_rTimer( timer )
   {
   }

   virtual bool MatchAndExplain( Timer const& timer, MatchResultListener* /*listener*/ ) const
   {
      return( ( &timer ) == ( &m_rTimer ) );
   }

   virtual void DescribeTo( std::ostream* os ) const
   {
      *os << "timer data matches";
   }

   virtual void DescribeNegationTo( std::ostream* os ) const
   {
      *os << "timer data does not match.";
   }

private:
   Timer const& m_rTimer;
};

inline Matcher<const Timer&> TimerEq( Timer const& timer )
{
   return MakeMatcher( new TimerEqMatcher( timer ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

class UTTimer
   : public ::testing::Test
{
public:
   uint32_t const m_MILLISECONDS_TO_NANOSECONDS_FACTOR { 1000000U };
   uint32_t const m_SECONDS_TO_MILLISECONDS_FACTOR { 1000U };

protected:
   void SetUp() override;
   void TearDown() override;
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTTimer::SetUp()
{
   ukernel::MockThreadMonitor::useMockSingleton = true;
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTTimer::TearDown()
{
   ukernel::MockThreadMonitor::useMockSingleton = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Create Timer.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTTimer, Create )
{
   Timer timer;

   // in case of a valgrind warning
   //  - could be related to the underlying glibc version
   ASSERT_EQ( DIA_SUCCESS, timer.createTimer() );
   ASSERT_EQ( DIA_SUCCESS, timer.deleteTimer() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Destroy Timer which is not created.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTTimer, DestroyWithoutCreate )
{
   Timer timer;

   ASSERT_EQ( DIA_SUCCESS, timer.deleteTimer() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Set Time without a created Timer.
///
/// Expected result:
///    Test functions return DIA_FAILED.
TEST_F( UTTimer, SetTimeWithoutCreate )
{
   Timer    timer;
   uint32_t milliSecs = 0U;
   uint32_t interval  = 0U;

   ASSERT_EQ( DIA_FAILED, (uint32_t) timer.setTime( milliSecs, interval ) );
   ASSERT_EQ( DIA_SUCCESS, timer.deleteTimer() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Adding nullptr as listener for Timer.
///
/// Expected result:
///    Test functions return DIA_FAILED.
TEST_F( UTTimer, addTimerListener_NullPointer )
{
   Timer timer;

   // TestStep: init thread monitor
   MockThreadMonitor* pThreadMonitor { MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( An<std::string const&>() ) ).WillOnce( Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_FAILED, timer.addTimerListener( nullptr ) );
   timer.vOnAlarm(); // for coverage
   timer.vOnAlarm(); // for coverage

   ASSERT_EQ( DIA_SUCCESS, timer.deleteTimer() );
   pThreadMonitor->deleteInstance();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Adding a valid listener for Timer.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTTimer, addTimerListener_ValidObject )
{
   Timer             timer;
   MockTimerListener mockListener;

   ASSERT_EQ( DIA_SUCCESS, timer.addTimerListener( &mockListener ) );

   sigval sigVal;

   sigVal.sival_ptr = nullptr;
   timer.vTimerThreadFunc( sigVal ); // for coverage
   ASSERT_EQ( DIA_SUCCESS, timer.deleteTimer() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Adding a valid listener for Timer.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTTimer, vTimerThreadFunc_ValidObject )
{
   Timer             timer;
   MockTimerListener mockListener;

   ASSERT_EQ( DIA_SUCCESS, timer.addTimerListener( &mockListener ) );

   // TestStep: init thread monitor
   MockThreadMonitor* pThreadMonitor { MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( An<std::string const&>() ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( mockListener, vOnTimerElapsed( An<ukernel::TimerID>() ) ).Times( 1 );

   sigval sigVal;

   sigVal.sival_ptr = &timer;
   timer.vTimerThreadFunc( sigVal ); // for coverage
   pThreadMonitor->deleteInstance();
   ASSERT_EQ( DIA_SUCCESS, timer.deleteTimer() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Adding same listener for Timer twice.
///
/// Expected result:
///    Test functions return DIA_SUCCESS for first listener, DIA_FAILED afterwards.
TEST_F( UTTimer, addTimerListener_ValidObjectTwice )
{
   Timer             timer;
   MockTimerListener mockListener;

   ASSERT_EQ( DIA_SUCCESS, timer.addTimerListener( &mockListener ) );
   ASSERT_EQ( DIA_FAILED, timer.addTimerListener( &mockListener ) );

   // TestStep: init thread monitor
   MockThreadMonitor* pThreadMonitor { MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( An<std::string const&>() ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( mockListener, vOnTimerElapsed( An<ukernel::TimerID>() ) ).Times( 1 );

   timer.vOnAlarm(); // for coverage
   pThreadMonitor->deleteInstance();
   ASSERT_EQ( DIA_SUCCESS, timer.deleteTimer() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Remove a listener (nullptr) for Timer.
///
/// Expected result:
///    Test functions return DIA_FAILED.
TEST_F( UTTimer, removeTimerListener_NullPointer )
{
   Timer timer;

   ASSERT_EQ( DIA_FAILED, timer.removeTimerListener( nullptr ) );

   // TestStep: init thread monitor
   MockThreadMonitor* pThreadMonitor { MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( An<std::string const&>() ) ).WillOnce( Return( DIA_SUCCESS ) );

   timer.vOnAlarm(); // for coverage
   pThreadMonitor->deleteInstance();
   ASSERT_EQ( DIA_SUCCESS, timer.deleteTimer() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Remove a valid listener for Timer.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTTimer, removeTimerListener_ValidObject )
{
   Timer             timer;
   MockTimerListener mockListener;

   timer.addTimerListener( &mockListener );

   ASSERT_EQ( DIA_SUCCESS, timer.removeTimerListener( &mockListener ) );
   ASSERT_EQ( DIA_SUCCESS, timer.deleteTimer() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Remove a valid listener which is not added before Timer.
///
/// Expected result:
///    Test functions return DIA_FAILED.
TEST_F( UTTimer, removeTimerListener_ValidObjectNotFound )
{
   Timer             timer;
   MockTimerListener mockListener;

   ASSERT_EQ( DIA_FAILED, timer.removeTimerListener( &mockListener ) );
   ASSERT_EQ( DIA_SUCCESS, timer.deleteTimer() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Remove a valid listener from Timer twice.
///
/// Expected result:
///    Test functions return DIA_SUCCESS on first call, afterwards DIA_FAILED.
TEST_F( UTTimer, removeTimerListener_ValidObjectTwice )
{
   Timer             timer;
   MockTimerListener mockListener;

   timer.addTimerListener( &mockListener );

   ASSERT_EQ( DIA_SUCCESS, timer.removeTimerListener( &mockListener ) );
   ASSERT_EQ( DIA_FAILED, timer.removeTimerListener( &mockListener ) );
   ASSERT_EQ( DIA_SUCCESS, timer.deleteTimer() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Convert 0ms to Timer specification.
///
/// Expected result:
///    Test functions return 0ms for different units.
TEST_F( UTTimer, convertToTimerSpec_0ms )
{
   struct itimerspec currentTimerSpecification = Timer::convertToTimerSpec( 0U, 0U );

   EXPECT_EQ( 0U, currentTimerSpecification.it_value.tv_sec );
   EXPECT_EQ( 0U, currentTimerSpecification.it_value.tv_nsec );
   EXPECT_EQ( 0U, currentTimerSpecification.it_interval.tv_sec );
   EXPECT_EQ( 0U, currentTimerSpecification.it_interval.tv_nsec );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Convert 1ms to Timer specification.
///
/// Expected result:
///    Test functions return 1ms for different units.
TEST_F( UTTimer, convertToTimerSpec_1ms )
{
   struct itimerspec currentTimerSpecification = Timer::convertToTimerSpec( 1U, 1U );

   EXPECT_EQ( 0U, currentTimerSpecification.it_value.tv_sec );
   EXPECT_EQ( 1000000U, currentTimerSpecification.it_value.tv_nsec );
   EXPECT_EQ( 0U, currentTimerSpecification.it_interval.tv_sec );
   EXPECT_EQ( 1000000U, currentTimerSpecification.it_interval.tv_nsec );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Convert 1000ms to Timer specification.
///
/// Expected result:
///    Test functions return 1000ms for different units.
TEST_F( UTTimer, convertToTimerSpec_1000ms )
{
   struct itimerspec currentTimerSpecification = Timer::convertToTimerSpec( 1000U, 1000U );

   EXPECT_EQ( 1U, currentTimerSpecification.it_value.tv_sec );
   EXPECT_EQ( 0U, currentTimerSpecification.it_value.tv_nsec );
   EXPECT_EQ( 1U, currentTimerSpecification.it_interval.tv_sec );
   EXPECT_EQ( 0U, currentTimerSpecification.it_interval.tv_nsec );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Convert 40ms value and 4500ms interval to Timer specification.
///
/// Expected result:
///    Test functions return 40ms value and 4500ms interval for different units.
TEST_F( UTTimer, convertToTimerSpec_40ms_4500ms )
{
   struct itimerspec currentTimerSpecification = Timer::convertToTimerSpec( 40U, 4500U );

   EXPECT_EQ( 0U, currentTimerSpecification.it_value.tv_sec );
   EXPECT_EQ( 40000000U, currentTimerSpecification.it_value.tv_nsec );
   EXPECT_EQ( 4U, currentTimerSpecification.it_interval.tv_sec );
   EXPECT_EQ( 500000000U, currentTimerSpecification.it_interval.tv_nsec );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Convert MAX_UINT32 - 1 value to Timer specification.
///
/// Expected result:
///    Test functions return MAX_UINT32 - 1 for different units.
TEST_F( UTTimer, convertToTimerSpec_UINT32_MAXminus1 )
{
   struct itimerspec currentTimerSpecification = Timer::convertToTimerSpec( UINT32_MAX - 1, UINT32_MAX - 1 );

   EXPECT_EQ( 4294967U, currentTimerSpecification.it_value.tv_sec );
   EXPECT_EQ( 294000000U, currentTimerSpecification.it_value.tv_nsec );
   EXPECT_EQ( 4294967U, currentTimerSpecification.it_interval.tv_sec );
   EXPECT_EQ( 294000000U, currentTimerSpecification.it_interval.tv_nsec );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Convert MAX_UINT32 value to Timer specification.
///
/// Expected result:
///    Test functions return MAX_UINT32 for different units.
TEST_F( UTTimer, convertToTimerSpec_UINT32_MAX )
{
   struct itimerspec currentTimerSpecification = Timer::convertToTimerSpec( UINT32_MAX, UINT32_MAX );

   EXPECT_EQ( 4294967U, currentTimerSpecification.it_value.tv_sec );
   EXPECT_EQ( 295000000U, currentTimerSpecification.it_value.tv_nsec );
   EXPECT_EQ( 4294967U, currentTimerSpecification.it_interval.tv_sec );
   EXPECT_EQ( 295000000U, currentTimerSpecification.it_interval.tv_nsec );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Convert 1ms value using Timer specification into ms.
///
/// Expected result:
///    Test functions return 1ms.
TEST_F( UTTimer, convertToTimerSpecToMs_1ms )
{
   Timer timer;

   struct timespec timeValue {};
   uint32_t Msec { 1U };

   timeValue.tv_sec  = Msec / m_SECONDS_TO_MILLISECONDS_FACTOR;
   timeValue.tv_nsec = ( Msec % m_SECONDS_TO_MILLISECONDS_FACTOR ) * m_MILLISECONDS_TO_NANOSECONDS_FACTOR;

   EXPECT_EQ( 1U, Timer::timeSpecToMs( timeValue ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Convert 42ms value using Timer specification into ms.
///
/// Expected result:
///    Test functions return 42ms.
TEST_F( UTTimer, convertToTimerSpecToMs_42ms )
{
   Timer timer;

   struct timespec timeValue;
   uint32_t        Msec = 42U;

   timeValue.tv_sec  = Msec / m_SECONDS_TO_MILLISECONDS_FACTOR;
   timeValue.tv_nsec = ( Msec % m_SECONDS_TO_MILLISECONDS_FACTOR ) * m_MILLISECONDS_TO_NANOSECONDS_FACTOR;

   EXPECT_EQ( 42U, Timer::timeSpecToMs( timeValue ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Get current Clock in ms.
///
/// Expected result:
///    NO VALUE.
TEST_F( UTTimer, getClockMs )
{
   Timer::getClockMs();
}

class UTMockTimer
   : public Timer
{
public:
   void handleTimerCreateError() const
   {
      Timer::handleTimerCreateError();
   }

   void handleTimerSetTimeError() const
   {
      Timer::handleTimerSetTimeError();
   }

   void handleTimerDeleteError() const
   {
      Timer::handleTimerDeleteError();
   }
};

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( UTTimer, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   constexpr uint8_t      UNKNOWN = 0xFFU;
   std::array<uint8_t, 5> handleTimerCreateErrorCode { { EAGAIN, EFAULT, EINVAL, ENOMEM, UNKNOWN } };
   std::array<uint8_t, 3> handleTimerSetTimeErrorCode { { EFAULT, EINVAL, UNKNOWN } };
   std::array<uint8_t, 2> handleTimerDeleteErrorCode { { EINVAL, UNKNOWN } };
   const UTMockTimer      timer;

   for( auto&& val : handleTimerCreateErrorCode )
   {
      errno = val;
      timer.handleTimerCreateError();
   }

   for( auto&& val : handleTimerSetTimeErrorCode )
   {
      errno = val;
      timer.handleTimerSetTimeError();
   }

   for( auto&& val : handleTimerDeleteErrorCode )
   {
      errno = val;
      timer.handleTimerDeleteError();
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    The timer must not be "armed" in default state.
///
/// Expected result:
///    Test functions return false.
TEST_F( UTTimer, isArmed_default )
{
   Timer timer;

   EXPECT_EQ( false, timer.isArmed() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    The timer must not be "armed" when timer is created.
///
/// Expected result:
///    Test functions return false.
TEST_F( UTTimer, isArmed_createdTimer )
{
   Timer timer;

   EXPECT_EQ( DIA_SUCCESS, timer.createTimer() );
   EXPECT_EQ( false, timer.isArmed() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    The timer must be "armed" when timer is started.
///
/// Expected result:
///    Test functions return true.
TEST_F( UTTimer, isArmed_startedTimer )
{
   Timer timer;

   EXPECT_EQ( DIA_SUCCESS, timer.createTimer() );

   // Start the timer
   EXPECT_EQ( DIA_SUCCESS, timer.setTime( 200, 0 ) );

   // The timer must be armed
   EXPECT_EQ( true, timer.isArmed() );

   // Stop the timer
   EXPECT_EQ( DIA_SUCCESS, timer.setTime( 0, 0 ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

// This test is for coverage of Timer::stop()
TEST_F( UTTimer, stop )
{
   Timer timer;

   EXPECT_EQ( DIA_SUCCESS, timer.createTimer() );

   // Start the timer
   EXPECT_EQ( DIA_SUCCESS, timer.setTime( 200, 0 ) );

   // The timer must be armed
   EXPECT_TRUE( timer.isArmed() );

   // Stop the timer
   EXPECT_EQ( DIA_SUCCESS, timer.stop() );

   // The timer must not be armed
   EXPECT_FALSE( timer.isArmed() );
}

// ----------------------------------------------------------------------------------------------------------------- //

// This test is for coverage of Timer::restart()
TEST_F( UTTimer, restart )
{
   Timer timer;

   EXPECT_EQ( DIA_SUCCESS, timer.createTimer() );

   // Start the timer
   EXPECT_EQ( DIA_SUCCESS, timer.setTime( 200, 0 ) );

   // The timer must be armed
   EXPECT_TRUE( timer.isArmed() );

   // Restart the timer
   EXPECT_EQ( DIA_SUCCESS, timer.restart( 200 ) );

   // The timer must be armed
   EXPECT_TRUE( timer.isArmed() );

   // Stop the timer
   EXPECT_EQ( DIA_SUCCESS, timer.stop() );

   // The timer must not be armed
   EXPECT_FALSE( timer.isArmed() );
}

// ----------------------------------------------------------------------------------------------------------------- //

// This test is for coverage of Timer::restart() in case the internal call of stop() failed.
TEST_F( UTTimer, restart_ErrorCase )
{
   class MyTimer
      : public Timer
   {
public:
      MOCK_METHOD( tDiaResult, stop, ( ), ( override ) );
   } timer;

   EXPECT_EQ( DIA_SUCCESS, timer.createTimer() );

   // Start the timer
   EXPECT_EQ( DIA_SUCCESS, timer.setTime( 200, 0 ) );

   // The timer must be armed
   EXPECT_TRUE( timer.isArmed() );

   // Restart the timer
   EXPECT_CALL( timer, stop() ).WillOnce( Return( DIA_FAILED ) );
   EXPECT_EQ( DIA_FAILED, timer.restart( 200 ) );

   // cleanup
   ukernel::utils::sleep_ms( 500U ); // wait 500ms to let the timer thread finish
}

} // namespace ukernel

} // namespace dia
