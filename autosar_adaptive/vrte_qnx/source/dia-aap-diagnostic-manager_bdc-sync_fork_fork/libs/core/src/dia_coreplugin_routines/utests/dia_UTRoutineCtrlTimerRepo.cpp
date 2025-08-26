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
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_RoutineCtrlTimerRepo.h>
#include <dia_MockRoutine.h>
#include <dia_ITimerListener.h>
#include <dia_MockTimer.h>
#include <dia_MockTimerFactory.h>
#include <dia_utilities.h>

// 3rd library headers
#include "gtest/gtest.h"

// C++ standard library headers

using namespace ::testing;

// ----------------------------------------------------------------------------------------------------------------- //

namespace dia {

namespace routines {

class UTRoutineCtrlTimerRepo
   : public Test,
     public ukernel::ITimerListener
{
public:
   UTRoutineCtrlTimerRepo()
   {
   }

   ~UTRoutineCtrlTimerRepo()
   {
   }

   void SetUp() override
   {
      m_elapsedTimerId  = 0U;
      m_timerFactory_sp = std::make_shared<ukernel::MockTimerFactory>();
   }

   void TearDown() override
   {
      m_timerFactory_sp.reset();
   }

   void vOnTimerElapsed( ukernel::TimerID f_id ) override
   {
      DIA_TR_SCOPE();
      m_elapsedTimerId = f_id;
   }

   ukernel::TimerID m_elapsedTimerId { 0U };

   std::shared_ptr<ukernel::MockTimerFactory> m_timerFactory_sp { nullptr };
};

TEST_F( UTRoutineCtrlTimerRepo, test_addTimer_removeTimer )
{
   TimerRepository              timerRepo( m_timerFactory_sp );
   std::shared_ptr<MockRoutine> routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x1234, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_EQ( 0U, timerRepo.getSize() );

   // add timer
   tDiaResult result { timerRepo.addTimer( routine_sp ) };

   EXPECT_EQ( DIA_SUCCESS, result );
   EXPECT_EQ( 1U, timerRepo.getSize() );

   // remove timer
   result = timerRepo.removeTimer( routine_sp );
   EXPECT_EQ( DIA_SUCCESS, result );
   EXPECT_EQ( 0U, timerRepo.getSize() );
}

TEST_F( UTRoutineCtrlTimerRepo, test_removeTimerFailedRoutineNotFound )
{
   TimerRepository              timerRepo( m_timerFactory_sp );
   std::shared_ptr<MockRoutine> routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x1234, RoutineMonitoringMode::NOT_SUPPORTED ) };

   // remove timer
   EXPECT_EQ( DIA_E_NOT_FOUND, timerRepo.removeTimer( routine_sp ) );
}

TEST_F( UTRoutineCtrlTimerRepo, test_addTimer_removeTimerByTimerId )
{
   TimerRepository              timerRepo( m_timerFactory_sp );
   std::shared_ptr<MockRoutine> routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x1234, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_EQ( 0U, timerRepo.getSize() );

   // add timer
   tDiaResult result { timerRepo.addTimer( routine_sp ) };

   EXPECT_EQ( DIA_SUCCESS, result );
   EXPECT_EQ( 1U, timerRepo.getSize() );

   std::shared_ptr<ukernel::Timer> timer_sp { timerRepo.getTimer( routine_sp ) };

   // remove timer
   result = timerRepo.removeTimer( timer_sp->getID() );
   EXPECT_EQ( DIA_SUCCESS, result );
   EXPECT_EQ( 0U, timerRepo.getSize() );
}

TEST_F( UTRoutineCtrlTimerRepo, test_removeTimerByTimerIdFailed )
{
   TimerRepository              timerRepo( m_timerFactory_sp );
   std::shared_ptr<MockRoutine> routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x1234, RoutineMonitoringMode::NOT_SUPPORTED ) };

   // remove timer
   EXPECT_EQ( DIA_E_NOT_FOUND, timerRepo.removeTimer( 999U ) );
}

TEST_F( UTRoutineCtrlTimerRepo, test_addTimerFailedFactoryNotSet )
{
   m_timerFactory_sp.reset();

   TimerRepository              timerRepo( m_timerFactory_sp );
   std::shared_ptr<MockRoutine> routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x1234, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_EQ( 0U, timerRepo.getSize() );

   // add timer
   tDiaResult result { timerRepo.addTimer( routine_sp ) };

   EXPECT_EQ( DIA_E_INVALID_POINTER, result );
   EXPECT_EQ( 0U, timerRepo.getSize() );
}

TEST_F( UTRoutineCtrlTimerRepo, test_addTimerFailed )
{
   m_timerFactory_sp->setReturnNullptr( true );

   TimerRepository              timerRepo( m_timerFactory_sp );
   std::shared_ptr<MockRoutine> routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x1234, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_EQ( 0U, timerRepo.getSize() );

   // add timer
   tDiaResult result { timerRepo.addTimer( routine_sp ) };

   EXPECT_EQ( DIA_E_INVALID_POINTER, result );
   EXPECT_EQ( 0U, timerRepo.getSize() );
}

TEST_F( UTRoutineCtrlTimerRepo, test_addTimerCreateTimerFailed )
{
   m_timerFactory_sp->setCreateMockTimer( true );

   TimerRepository              timerRepo( m_timerFactory_sp );
   std::shared_ptr<MockRoutine> routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x1234, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_EQ( 0U, timerRepo.getSize() );

   EXPECT_CALL( *m_timerFactory_sp->getMockTimer(), createTimer() ).WillOnce( Return( DIA_FAILED ) );

   // add timer
   tDiaResult result { timerRepo.addTimer( routine_sp ) };

   EXPECT_EQ( DIA_FAILED, result );
   EXPECT_EQ( 0U, timerRepo.getSize() );
}


TEST_F( UTRoutineCtrlTimerRepo, test_getTimer )
{
   TimerRepository              timerRepo( m_timerFactory_sp );
   std::shared_ptr<MockRoutine> routine1_sp { std::make_shared<MockRoutine>( "MockRoutine1", 0x1234, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::shared_ptr<MockRoutine> routine2_sp { std::make_shared<MockRoutine>( "MockRoutine2", 0x5678, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_EQ( DIA_SUCCESS, timerRepo.addTimer( routine1_sp ) );
   ASSERT_EQ( DIA_SUCCESS, timerRepo.addTimer( routine2_sp ) );
   ASSERT_EQ( 2U, timerRepo.getSize() );

   // get timer by routineId
   std::shared_ptr<ukernel::Timer> timer2_sp { timerRepo.getTimer( routine2_sp ) };

   ASSERT_TRUE( timer2_sp );

   // get timer by timerId
   std::shared_ptr<ukernel::Timer> timer_sp { timerRepo.getTimer( timer2_sp->getID() ) };

   ASSERT_TRUE( timer_sp );

   // compare the shared pointers
   EXPECT_EQ( timer2_sp, timer_sp );
}

TEST_F( UTRoutineCtrlTimerRepo, test_getTimerByTimerIdFailed )
{
   TimerRepository timerRepo( m_timerFactory_sp );

   EXPECT_EQ( nullptr, timerRepo.getTimer( 999U ) );
}

TEST_F( UTRoutineCtrlTimerRepo, test_getRoutineByTimerId )
{
   TimerRepository              timerRepo( m_timerFactory_sp );
   std::shared_ptr<MockRoutine> routine1_sp { std::make_shared<MockRoutine>( "MockRoutine1", 0x1234, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::shared_ptr<MockRoutine> routine2_sp { std::make_shared<MockRoutine>( "MockRoutine2", 0x5678, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_EQ( DIA_SUCCESS, timerRepo.addTimer( routine1_sp ) );
   ASSERT_EQ( DIA_SUCCESS, timerRepo.addTimer( routine2_sp ) );
   ASSERT_EQ( 2U, timerRepo.getSize() );

   // get timer by routineId
   std::shared_ptr<ukernel::Timer> timer2_sp { timerRepo.getTimer( routine2_sp ) };

   ASSERT_TRUE( timer2_sp );

   // get routine by timerId
   std::shared_ptr<Routine> routine_sp { timerRepo.getRoutine( timer2_sp->getID() ) };

   ASSERT_TRUE( routine_sp );

   EXPECT_EQ( routine2_sp, routine_sp );
}

TEST_F( UTRoutineCtrlTimerRepo, test_getRoutineByTimerIdFailed )
{
   TimerRepository timerRepo( m_timerFactory_sp );

   EXPECT_EQ( nullptr, timerRepo.getRoutine( 999U ) );
}

TEST_F( UTRoutineCtrlTimerRepo, test_addTimerListener_removeTimerListener )
{
   TimerRepository              timerRepo( m_timerFactory_sp );
   std::shared_ptr<MockRoutine> routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x1234, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_EQ( DIA_SUCCESS, timerRepo.addTimer( routine_sp ) );
   ASSERT_EQ( 1U, timerRepo.getSize() );

   // add listener
   tDiaResult result { timerRepo.addTimerListener( routine_sp, this ) };

   EXPECT_EQ( DIA_SUCCESS, result );

   // remove listener
   result = timerRepo.removeTimerListener( routine_sp, this );
   EXPECT_EQ( DIA_SUCCESS, result );
}

TEST_F( UTRoutineCtrlTimerRepo, test_addTimerListenerFailedRoutineNotFound )
{
   TimerRepository              timerRepo( m_timerFactory_sp );
   std::shared_ptr<MockRoutine> routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x1234, RoutineMonitoringMode::NOT_SUPPORTED ) };

   // add listener
   EXPECT_EQ( DIA_E_NOT_FOUND, timerRepo.addTimerListener( routine_sp, this ) );
}

TEST_F( UTRoutineCtrlTimerRepo, test_removeTimerListenerFailedRoutineNotFound )
{
   TimerRepository              timerRepo( m_timerFactory_sp );
   std::shared_ptr<MockRoutine> routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x1234, RoutineMonitoringMode::NOT_SUPPORTED ) };

   // remove listener
   EXPECT_EQ( DIA_E_NOT_FOUND, timerRepo.removeTimerListener( routine_sp, this ) );
}

TEST_F( UTRoutineCtrlTimerRepo, test_startTimer_stopTimer )
{
   TimerRepository              timerRepo( m_timerFactory_sp );
   std::shared_ptr<MockRoutine> routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x1234, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_EQ( DIA_SUCCESS, timerRepo.addTimer( routine_sp ) );
   ASSERT_EQ( 1U, timerRepo.getSize() );

   // start timer
   ASSERT_EQ( DIA_SUCCESS, timerRepo.startTimer( routine_sp, 10000 ) ); // 10s should be enough to check if timer is armed
   std::shared_ptr<ukernel::Timer> timer_sp { timerRepo.getTimer( routine_sp ) };

   ASSERT_TRUE( timer_sp );
   EXPECT_TRUE( timer_sp->isArmed() );

   // stop timer
   EXPECT_EQ( DIA_SUCCESS, timerRepo.stopTimer( routine_sp ) );
   EXPECT_FALSE( timer_sp->isArmed() );
}

TEST_F( UTRoutineCtrlTimerRepo, test_startTimerFailedNotFound )
{
   TimerRepository              timerRepo( m_timerFactory_sp );
   std::shared_ptr<MockRoutine> routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x1234, RoutineMonitoringMode::NOT_SUPPORTED ) };

   // start timer
   EXPECT_EQ( DIA_E_NOT_FOUND, timerRepo.startTimer( routine_sp, 10000U ) );
}


TEST_F( UTRoutineCtrlTimerRepo, test_stopTimerByTimerId )
{
   TimerRepository              timerRepo( m_timerFactory_sp );
   std::shared_ptr<MockRoutine> routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x1234, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_EQ( DIA_SUCCESS, timerRepo.addTimer( routine_sp ) );
   ASSERT_EQ( 1U, timerRepo.getSize() );

   // start timer
   ASSERT_EQ( DIA_SUCCESS, timerRepo.startTimer( routine_sp, 10000 ) ); // 10s should be enough to check if timer is armed
   std::shared_ptr<ukernel::Timer> timer_sp { timerRepo.getTimer( routine_sp ) };

   ASSERT_TRUE( timer_sp );
   ASSERT_TRUE( timer_sp->isArmed() );

   // stop timer
   EXPECT_EQ( DIA_SUCCESS, timerRepo.stopTimer( timer_sp->getID() ) );
   EXPECT_FALSE( timer_sp->isArmed() );
}

TEST_F( UTRoutineCtrlTimerRepo, test_stopTimerByTimerIdFailedNotFound )
{
   TimerRepository timerRepo( m_timerFactory_sp );

   // stop timer
   EXPECT_EQ( DIA_E_NOT_FOUND, timerRepo.stopTimer( 999U ) );
}

TEST_F( UTRoutineCtrlTimerRepo, test_timerWithListener )
{
   TimerRepository              timerRepo( m_timerFactory_sp );
   std::shared_ptr<MockRoutine> routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x1234, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_EQ( DIA_SUCCESS, timerRepo.addTimer( routine_sp ) );
   ASSERT_EQ( 1U, timerRepo.getSize() );

   // add listener
   tDiaResult result { timerRepo.addTimerListener( routine_sp, this ) };

   EXPECT_EQ( DIA_SUCCESS, result );

   // start timer
   uint32_t timerValue_ms { 100U };

   ASSERT_EQ( DIA_SUCCESS, timerRepo.startTimer( routine_sp, timerValue_ms ) );

   // wait 200ms
   ukernel::utils::sleep_ms( 200U );

   std::shared_ptr<ukernel::Timer> timer_sp { timerRepo.getTimer( routine_sp ) };

   // check if timer has elapsed
   EXPECT_EQ( timer_sp->getID(), m_elapsedTimerId );

   // check that timer is no more running
   EXPECT_FALSE( timer_sp->isArmed() );

   // cleanup
   (void) timerRepo.removeTimerListener( routine_sp, this );
}

} // namespace routines

} // namespace dia
