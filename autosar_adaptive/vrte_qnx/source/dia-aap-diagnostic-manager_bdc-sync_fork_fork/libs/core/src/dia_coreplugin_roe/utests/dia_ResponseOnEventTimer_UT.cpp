/*!
 * \file       dia_ResponseOnEventTimer_UT.cpp
 *
 * \brief      ResponseOnEventTimer UTs
 *
 * \details    UTs for ResponseOnEventTimer
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#define ROETimer    TimerUTs
#define private     public
#define protected   public
#include "dia_ResponseOnEventTimer.h"
#include <dia_Timer.h>
#undef protected
#undef private
#undef ROETimer

#include <dia_MockTimerListener.h>

#include <memory>

using namespace testing;

namespace dia {

namespace roe {

class UTResponseOnEventTimer
   : public ::testing::Test
{
public:
   UTResponseOnEventTimer()
      : ::testing::Test()
   {
   }

protected:
   std::shared_ptr<ResponseOnEventTimer> m_RoETimer_sp { nullptr };

protected:
   void SetUp() override;
   void TearDown() override;
};

void UTResponseOnEventTimer::SetUp()
{
   // our testObj
   m_RoETimer_sp = std::make_shared<ResponseOnEventTimer>();

   // check instances
   ASSERT_NE( nullptr, m_RoETimer_sp );

   // Setup timer
   EXPECT_EQ( DIA_SUCCESS, m_RoETimer_sp->setup( 300U, false ) );

   // check for auto start flag
   ASSERT_EQ( false, m_RoETimer_sp->isAutoStartAndStop() );
}

void UTResponseOnEventTimer::TearDown()
{
   EXPECT_EQ( DIA_SUCCESS, m_RoETimer_sp->tearDown() );

   m_RoETimer_sp = nullptr;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the setup method must result in a DIA_SUCCESS returned
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTResponseOnEventTimer, setup_success )
{
   // validate tickRate
   EXPECT_EQ( 300U, m_RoETimer_sp->m_msTickRate );

   // validate auto start
   EXPECT_EQ( false, m_RoETimer_sp->isAutoStartAndStop() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the tearDown method must result in a DIA_SUCCESS returned
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTResponseOnEventTimer, tearDown_success )
{
   // set timer already started
   m_RoETimer_sp->m_bStarted.exchange( true );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the startTimer method must result in a DIA_FAILED returned
/// Expected result:
///    DIA_FAILED
TEST_F( UTResponseOnEventTimer, startTimer_invalidTickRate )
{
   // setup timer
   ASSERT_EQ( DIA_SUCCESS, m_RoETimer_sp->setup( 0U, false ) );

   // check for auto start flag
   ASSERT_EQ( false, m_RoETimer_sp->isAutoStartAndStop() );

   // Test
   EXPECT_EQ( DIA_FAILED, m_RoETimer_sp->startTimer() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the startTimer method, timer already started
/// Expected result:
///    DIA_E_ALREADY_STARTED
TEST_F( UTResponseOnEventTimer, startTimer_alreadyStarted )
{
   // set timer already started
   m_RoETimer_sp->m_bStarted.exchange( true );

   // Test
   EXPECT_EQ( DIA_E_ALREADY_STARTED, m_RoETimer_sp->startTimer() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the startTimer method, failed to set time
/// Expected result:
///    DIA_FAILED
TEST_F( UTResponseOnEventTimer, startTimer_setTime_failed )
{
   // set timer already started
   m_RoETimer_sp->m_bStarted.exchange( false );

   //! flag to indicate if the timer instance is valid
   m_RoETimer_sp->m_isTimerValid = false;

   // Test
   EXPECT_EQ( DIA_FAILED, m_RoETimer_sp->startTimer() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the startTimer method, setTime success
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTResponseOnEventTimer, startTimer_setTime_success )
{
   // set timer already started
   m_RoETimer_sp->m_bStarted.exchange( false );

   //! flag to indicate if the timer instance is valid
   m_RoETimer_sp->m_isTimerValid = true;

   // Test
   EXPECT_EQ( DIA_SUCCESS, m_RoETimer_sp->startTimer() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the stopTimer method, setTime success
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTResponseOnEventTimer, stopTimer_success )
{
   // set timer already started
   m_RoETimer_sp->m_bStarted.exchange( true );

   //! flag to indicate if the timer instance is valid
   m_RoETimer_sp->m_isTimerValid = true;

   // Test
   EXPECT_EQ( DIA_SUCCESS, m_RoETimer_sp->stopTimer() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the addTimerListener method, ITimerListener is nullptr
/// Expected result:
///    DIA_E_INVALID_POINTER
TEST_F( UTResponseOnEventTimer, addTimerListener_invalid )
{
   // Test
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_RoETimer_sp->addTimerListener( nullptr ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the addTimerListener method, success
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTResponseOnEventTimer, addTimerListener_success )
{
   ukernel::MockTimerListener mockTimerListener;

   // Test
   EXPECT_EQ( DIA_SUCCESS, m_RoETimer_sp->addTimerListener( &mockTimerListener ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the addTimerListener method, m_listenerRepository not empty
/// Expected result:
///    DIA_FAILED, because timerListener is already in the listenerRepository
TEST_F( UTResponseOnEventTimer, addTimerListener_listenerRepository_not_empty )
{
   EXPECT_EQ( DIA_SUCCESS, m_RoETimer_sp->setup( 300U, true ) );

   ukernel::MockTimerListener mockTimerListener;

   // check for auto start flag
   ASSERT_EQ( true, m_RoETimer_sp->isAutoStartAndStop() );

   // add 1 element to m_listenerRepository
   m_RoETimer_sp->m_listenerRepository.push_back( &mockTimerListener );

   ASSERT_EQ( 1U, m_RoETimer_sp->m_listenerRepository.size() );

   // Test
   EXPECT_EQ( DIA_FAILED, m_RoETimer_sp->addTimerListener( &mockTimerListener ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the addTimerListener method, fail to startTimer method
/// Expected result:
///    DIA_FAILED
TEST_F( UTResponseOnEventTimer, addTimerListener_startTimer_failed )
{
   ukernel::MockTimerListener mockTimerListener;

   ASSERT_EQ( DIA_SUCCESS, m_RoETimer_sp->setup( 0U, true ) );

   // check for auto start flag
   ASSERT_EQ( true, m_RoETimer_sp->isAutoStartAndStop() );

   // check to see if m_listenerRepository is 0
   ASSERT_EQ( 0U, m_RoETimer_sp->m_listenerRepository.size() );

   // Test
   EXPECT_EQ( DIA_FAILED, m_RoETimer_sp->addTimerListener( &mockTimerListener ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the addTimerListener method, startTimer success
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTResponseOnEventTimer, addTimerListener_startTimer_success )
{
   ukernel::MockTimerListener mockTimerListener;

   EXPECT_EQ( DIA_SUCCESS, m_RoETimer_sp->setup( 300U, true ) );

   // check for auto start flag
   ASSERT_EQ( true, m_RoETimer_sp->isAutoStartAndStop() );

   // check to see if m_listenerRepository is 0
   ASSERT_EQ( 0U, m_RoETimer_sp->m_listenerRepository.size() );

   //! flag to indicate if the timer instance is valid
   m_RoETimer_sp->m_isTimerValid = true;

   // Test
   EXPECT_EQ( DIA_SUCCESS, m_RoETimer_sp->addTimerListener( &mockTimerListener ) );

   // check to see if m_listenerRepository is 1
   ASSERT_EQ( 1U, m_RoETimer_sp->m_listenerRepository.size() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the removeTimerListener method, null listener
/// Expected result:
///    DIA_E_INVALID_POINTER
TEST_F( UTResponseOnEventTimer, removeTimerListener_listener_nullptr )
{
   // Test
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_RoETimer_sp->removeTimerListener( nullptr ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the removeTimerListener method, listener not found
/// Expected result:
///    DIA_FAILED
TEST_F( UTResponseOnEventTimer, removeTimerListener_listener_not_found )
{
   ukernel::MockTimerListener mockTimerListener;

   // check to see if m_listenerRepository is 0U
   ASSERT_EQ( 0U, m_RoETimer_sp->m_listenerRepository.size() );

   // Test
   EXPECT_EQ( DIA_FAILED, m_RoETimer_sp->removeTimerListener( &mockTimerListener ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the removeTimerListener method, listenerRep is empty
/// Expected result:
///    DIA_FAILED
TEST_F( UTResponseOnEventTimer, removeTimerListener_listenerRep_isEmpty )
{
   ukernel::MockTimerListener mockTimerListener;

   ASSERT_EQ( DIA_SUCCESS, m_RoETimer_sp->setup( 300U, true ) );

   // check for auto start flag
   ASSERT_EQ( true, m_RoETimer_sp->isAutoStartAndStop() );

   // check to see if m_listenerRepository is 0U
   ASSERT_EQ( 0U, m_RoETimer_sp->m_listenerRepository.size() );

   // Test
   EXPECT_EQ( DIA_FAILED, m_RoETimer_sp->removeTimerListener( &mockTimerListener ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the removeTimerListener method, listener found, stopTimer failed
/// Expected result:
///    DIA_FAILED
TEST_F( UTResponseOnEventTimer, removeTimerListener_failed_to_remove_last_listener )
{
   ukernel::MockTimerListener mockTimerListener;

   ASSERT_EQ( DIA_SUCCESS, m_RoETimer_sp->setup( 300U, true ) );

   // check for auto start flag
   ASSERT_EQ( true, m_RoETimer_sp->isAutoStartAndStop() );

   // push 1 listener
   m_RoETimer_sp->m_listenerRepository.push_back( &mockTimerListener );

   // check to see if m_listenerRepository is 1U
   ASSERT_EQ( 1U, m_RoETimer_sp->m_listenerRepository.size() );

   // timer running
   m_RoETimer_sp->m_bStarted.exchange( true );

   //! flag to indicate if the timer instance is valid
   m_RoETimer_sp->m_isTimerValid = false;

   // Test
   EXPECT_EQ( DIA_FAILED, m_RoETimer_sp->removeTimerListener( &mockTimerListener ) );

   // check size of m_listenerRepository, listener was not removed
   ASSERT_EQ( 1U, m_RoETimer_sp->m_listenerRepository.size() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Calling the removeTimerListener method, listener found and removed
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTResponseOnEventTimer, removeTimerListener_succesfully_removed_last_listener )
{
   ukernel::MockTimerListener mockTimerListener;

   ASSERT_EQ( DIA_SUCCESS, m_RoETimer_sp->setup( 300U, true ) );

   // check for auto start flag
   ASSERT_EQ( true, m_RoETimer_sp->isAutoStartAndStop() );

   // push 1 listener
   m_RoETimer_sp->m_listenerRepository.push_back( &mockTimerListener );

   // check to see if m_listenerRepository is 1U
   ASSERT_EQ( 1U, m_RoETimer_sp->m_listenerRepository.size() );

   // timer is not running
   m_RoETimer_sp->m_bStarted.exchange( false );

   // check is timer started
   ASSERT_EQ( false, m_RoETimer_sp->isStarted() );

   // Test
   EXPECT_EQ( DIA_SUCCESS, m_RoETimer_sp->removeTimerListener( &mockTimerListener ) );

   // check size of m_listenerRepository, listener was removed
   ASSERT_EQ( 0U, m_RoETimer_sp->m_listenerRepository.size() );
}

} // namespace roe

} // namespace dia
