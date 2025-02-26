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
 * \copyright  (c) 2015-2016 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>
#include "gtest/gtest.h"

#include <dia_core.h>
#include <dia_RoutineCtrlManager.h>
#include <dia_RoutineCtrlTimer.h>
#include "dia_Routine.h"
#include <dia_MockRoutineCtrlManager.h>
#include <dia_MockRoutine.h>
#include <dia_MockRoutineCtrlTimer.h>
#include <interfaces/dia_IMockRoutineControlListener.h>
#include <dia_MockPropertyManager.h>
#include "dia_IRoutineControlListener.h"
#include "dia_InterfaceManager.h"

using namespace ::testing;
using ::testing::DoAll;

// ----------------------------------------------------------------------------------------------------------------- //

namespace dia {

namespace routines {

class dia_UTRoutineCtrlManager
   : public ::testing::Test,
     public IRoutineControlListenerImpl
{
public:
   dia_UTRoutineCtrlManager()
      : mpRoutineCtrlManager( 0 ),
        mpRoutineCtrlTimer( 0 ),
        mpConfigManager( 0 ),
        mSession( 0x00 )
   {
   }

   tDiaResult delegateQueryRoutine( UID uid, std::shared_ptr<Routine>& ppRoutine )
   {
      return mpRoutineCtrlManager->RoutineCtrlManager::queryRoutine( uid, ppRoutine );
   }

   void delegateUpdateRoutineCtrlStatus()
   {
      mpRoutineCtrlManager->RoutineCtrlManager::vUpdateRoutineCtrlStatus();
   }

   tDiaResult delegateConfigureSessionHandling( uint8_t currentSession, uint8_t nextSession, bool stopMode )
   {
      return mpRoutineCtrlManager->RoutineCtrlManager::configureSessionHandling( currentSession, nextSession, stopMode );
   }

   tDiaResult fakePropertyReadDefaultSession( uint32_t /*propID*/, uint8_t& propValue )
   {
      propValue = mSession;

      return DIA_SUCCESS;
   }

protected:
   void SetUp() override;
   void TearDown() override;

   void dontUseMockSingleton()
   {
      ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_tearDown();
      releaseInstanceOfRoutineControlManager();
      MockRoutineCtrlManager::useMockSingleton = false;
      mpRoutineCtrlManager                     = getInstanceOfRoutineControlManager();
      ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_setup();
   }

protected:
   RoutineCtrlManager*         mpRoutineCtrlManager { nullptr };
   RoutineCtrlTimer*           mpRoutineCtrlTimer { nullptr };
   props::MockPropertyManager* mpConfigManager { nullptr };
   uint8_t                     mSession { 0U };
};

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UTRoutineCtrlManager::SetUp()
{
   MockRoutineCtrlManager::preventSingletonCreation = false;
   MockRoutineCtrlManager::useMockSingleton         = true;

   mpRoutineCtrlTimer   = getInstanceOfRoutineCtrlTimer();
   mpRoutineCtrlManager = getInstanceOfRoutineControlManager();
   ASSERT_NE( nullptr, mpRoutineCtrlTimer );
   ASSERT_NE( nullptr, mpRoutineCtrlManager );
   ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_setup();

   mpConfigManager = (props::MockPropertyManager*) props::getInstanceOfPropertyManager();
   EXPECT_NE( (props::MockPropertyManager*) 0, mpConfigManager );
}

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UTRoutineCtrlManager::TearDown()
{
   ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_tearDown();
   releaseInstanceOfRoutineControlManager();
   releaseInstanceOfRoutineCtrlTimer();
   props::releaseInstanceOfPropertyManager();

   MockRoutineCtrlManager::preventSingletonCreation = false;
   MockRoutineCtrlManager::useMockSingleton         = true;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    addRoutine
///
/// Expected result:
///    Should add routine successfully
TEST_F( dia_UTRoutineCtrlManager, addRoutine )
{
   dontUseMockSingleton();

   std::shared_ptr<Routine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );
   EXPECT_EQ( 0U, mpRoutineCtrlManager->numberOfRoutines() );
   EXPECT_EQ( DIA_SUCCESS, mpRoutineCtrlManager->addRoutine( pRoutine ) );
   EXPECT_EQ( 1U, mpRoutineCtrlManager->numberOfRoutines() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    addRoutine_NullPointer
///
/// Expected result:
///    Should handle routine nullptr addition successfully
TEST_F( dia_UTRoutineCtrlManager, addRoutine_NullPointer )
{
   std::shared_ptr<Routine> pRoutine;

   EXPECT_EQ( 0U, mpRoutineCtrlManager->numberOfRoutines() );
   EXPECT_EQ( DIA_FAILED, mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( 0 ) );
   EXPECT_EQ( 0U, mpRoutineCtrlManager->numberOfRoutines() );
}

// ----------------------------------------------------------------------------------------------------------------- //
/// Description:
///    addRoutine_AddingTwice
///
/// Expected result:
///    Should handle multiple routine addition successfully
TEST_F( dia_UTRoutineCtrlManager, addRoutine_AddingTwice )
{
   std::shared_ptr<Routine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );
   EXPECT_EQ( 0U, mpRoutineCtrlManager->numberOfRoutines() );
   EXPECT_EQ( DIA_SUCCESS, mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine ) );
   EXPECT_EQ( DIA_E_ALREADY_EXISTS, mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine ) );
   EXPECT_EQ( 1U, mpRoutineCtrlManager->numberOfRoutines() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    removeRoutine
///
/// Expected result:
///    Should remove routine successfully
TEST_F( dia_UTRoutineCtrlManager, removeRoutine )
{
   std::shared_ptr<Routine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );
   UID uid { pRoutine->getUID() };

   (void) mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );
   EXPECT_EQ( 1U, mpRoutineCtrlManager->numberOfRoutines() );
   EXPECT_EQ( DIA_SUCCESS, mpRoutineCtrlManager->RoutineCtrlManager::removeRoutine( uid ) );
   EXPECT_EQ( 0U, mpRoutineCtrlManager->numberOfRoutines() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    removeRoutine_NotExisting
///
/// Expected result:
///    Should handle non-existent routine removal successfully
TEST_F( dia_UTRoutineCtrlManager, removeRoutine_NotExisting )
{
   UID uid { 0x2505U }; // arbitrary UID

   EXPECT_EQ( DIA_E_NOT_FOUND, mpRoutineCtrlManager->RoutineCtrlManager::removeRoutine( uid ) );
   EXPECT_EQ( 0U, mpRoutineCtrlManager->numberOfRoutines() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    addListener_ok
///
/// Expected result:
///    Should add Listener successfully
TEST_F( dia_UTRoutineCtrlManager, addListener_ok )
{
   IMockRoutineControlListener listener;
   std::shared_ptr<Routine>    pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );

   mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );

   EXPECT_CALL( *( (MockRoutineCtrlManager*) mpRoutineCtrlManager ), queryRoutine( pRoutine->getUID(), An<std::shared_ptr<Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::delegateQueryRoutine ) );
   EXPECT_EQ( DIA_SUCCESS, mpRoutineCtrlManager->RoutineCtrlManager::addRoutineControlListener( pRoutine->getUID(), &listener ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    addListener_NullPointer
///
/// Expected result:
///    Should handle listener nullptr addition successfully
TEST_F( dia_UTRoutineCtrlManager, addListener_NullPointer )
{
   EXPECT_EQ( DIA_E_INVALID_POINTER, mpRoutineCtrlManager->RoutineCtrlManager::addRoutineControlListener( 0x250566U, nullptr ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    addListener_RoutineNotRegistered
///
/// Expected result:
///    Should handle addition of listener when routine is unregistered successfully
TEST_F( dia_UTRoutineCtrlManager, addListener_RoutineNotRegistered )
{
   IMockRoutineControlListener listener;
   std::shared_ptr<Routine>    pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );
   EXPECT_CALL( *( (MockRoutineCtrlManager*) mpRoutineCtrlManager ), queryRoutine( pRoutine->getUID(), An<std::shared_ptr<Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::delegateQueryRoutine ) );
   EXPECT_EQ( DIA_E_NOT_FOUND, mpRoutineCtrlManager->RoutineCtrlManager::addRoutineControlListener( pRoutine->getUID(), &listener ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    removeListener_ok
///
/// Expected result:
///    Should remove listener successfully
TEST_F( dia_UTRoutineCtrlManager, removeListener_ok )
{
   IMockRoutineControlListener listener;
   std::shared_ptr<Routine>    pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );

   mpRoutineCtrlManager->addRoutine( pRoutine );

   EXPECT_CALL( *( (MockRoutineCtrlManager*) mpRoutineCtrlManager ), queryRoutine( pRoutine->getUID(), An<std::shared_ptr<Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::delegateQueryRoutine ) );

   EXPECT_EQ( DIA_SUCCESS, mpRoutineCtrlManager->RoutineCtrlManager::addRoutineControlListener( pRoutine->getUID(), &listener ) );
   EXPECT_EQ( DIA_SUCCESS, mpRoutineCtrlManager->RoutineCtrlManager::removeRoutineControlListener( pRoutine->getUID(), &listener ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    removeListener_NullPointer
///
/// Expected result:
///    Should handle nullptr listener removal successfully
TEST_F( dia_UTRoutineCtrlManager, removeListener_NullPointer )
{
   EXPECT_EQ( DIA_E_INVALID_POINTER, mpRoutineCtrlManager->RoutineCtrlManager::removeRoutineControlListener( 0x250566U, nullptr ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    removeListener_SignalNotRegistered
///
/// Expected result:
///    Should handle listener removal when routine is unregistered successfully
TEST_F( dia_UTRoutineCtrlManager, removeListener_SignalNotRegistered )
{
   IMockRoutineControlListener listener;
   std::shared_ptr<Routine>    pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   EXPECT_CALL( *( (MockRoutineCtrlManager*) mpRoutineCtrlManager ), queryRoutine( pRoutine->getUID(), An<std::shared_ptr<Routine>&>() ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::delegateQueryRoutine ) );
   EXPECT_EQ( DIA_E_NOT_FOUND, mpRoutineCtrlManager->RoutineCtrlManager::removeRoutineControlListener( pRoutine->getUID(), &listener ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    queryRoutine_ok
///
/// Expected result:
///    Should query for routine successfully
TEST_F( dia_UTRoutineCtrlManager, queryRoutine_ok )
{
   std::shared_ptr<Routine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );

   mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );

   std::shared_ptr<Routine> pQueryRoutine { nullptr };

   EXPECT_EQ( DIA_SUCCESS, mpRoutineCtrlManager->RoutineCtrlManager::queryRoutine( pRoutine->getUID(), pQueryRoutine ) );
   EXPECT_NE( nullptr, pQueryRoutine );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    queryRoutine_noSignalRegistered
///
/// Expected result:
///    Should return a nullpointer when queried for an unregistered routine
TEST_F( dia_UTRoutineCtrlManager, queryRoutine_noSignalRegistered )
{
   std::shared_ptr<Routine> pQueryRoutine { nullptr };

   EXPECT_EQ( DIA_E_NOT_FOUND, mpRoutineCtrlManager->RoutineCtrlManager::queryRoutine( (UID) 0x0123U, pQueryRoutine ) );
   EXPECT_EQ( nullptr, pQueryRoutine );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    queryRoutineControlSignal_queryPointerNotInitialized
///
/// Expected result:
///    Should return a nullpointer when queried for an uninitialized routine
TEST_F( dia_UTRoutineCtrlManager, queryRoutineControlSignal_queryPointerNotInitialized )
{
   std::shared_ptr<Routine> pQueryRoutine { new MockRoutine( "MyRoutine", 0x8888U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pQueryRoutine );
   EXPECT_EQ( DIA_E_NOT_FOUND, mpRoutineCtrlManager->RoutineCtrlManager::queryRoutine( (UID) 0x9999U, pQueryRoutine ) );
   EXPECT_EQ( nullptr, pQueryRoutine );
}

// ----------------------------------------------------------------------------------------------------------------- //

// deactivated because no such method:  queryRoutineByDID(...
//TEST_F(dia_UTRoutineCtrlManager, queryRoutineControlSignalByDID_ok)
//{
//   std::shared_ptr<Routine> pRoutine{new MockRoutine("MockRoutine",0x0123,RoutineMonitoringMode::NOT_SUPPORTED)};
//   mpRoutineCtrlManager->RoutineCtrlManager::addRoutine(pRoutine);
//
//   std::shared_ptr<Routine> pQueryRoutine = nullptr;
//   EXPECT_EQ(DIA_SUCCESS,mpRoutineCtrlManager->RoutineCtrlManager::queryRoutineByDID((UID)0x0123,pQueryRoutine));
//   EXPECT_TRUE(pQueryRoutine != 0);
//}

// ----------------------------------------------------------------------------------------------------------------- //

//TEST_F(dia_UTRoutineCtrlManager, queryRoutineByDID_noSignalRegistered)
//{
//   std::shared_ptr<Routine> pQueryRoutine = nullptr;
//   EXPECT_EQ(DIA_E_NOT_FOUND,mpRoutineCtrlManager->RoutineCtrlManager::queryRoutineByDID(0x0123,pQueryRoutine));
//   EXPECT_EQ(nullptr,pQueryRoutine);
//}

// ----------------------------------------------------------------------------------------------------------------- //

//TEST_F(dia_UTRoutineCtrlManager, queryRoutineByDID_queryPointerNotInitialized)
//{
//   Routine* pQueryRoutine = (Routine*) 0x12345678;
//   EXPECT_EQ(DIA_E_NOT_FOUND,mpRoutineCtrlManager->RoutineCtrlManager::queryRoutineByDID(0x0123,pQueryRoutine));
//   EXPECT_EQ(nullptr,pQueryRoutine);
//}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    vUpdateRoutineCtrlStatus_noActiveRoutinesAtAll
///
/// Expected result:
///    Should return the correct status of the routine
TEST_F( dia_UTRoutineCtrlManager, vUpdateRoutineCtrlStatus_noActiveRoutinesAtAll )
{
   EXPECT_CALL( *( (MockRoutineCtrlManager*) mpRoutineCtrlManager ), vUpdateRoutineCtrlStatus() ).WillOnce( Invoke( this, &dia_UTRoutineCtrlManager::delegateUpdateRoutineCtrlStatus ) );
   EXPECT_EQ( RoutineStatus::IDLE, mpRoutineCtrlManager->RoutineCtrlManager::getRoutineControlStatus() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    vUpdateRoutineCtrlStatus_activeRoutinesFound
///
/// Expected result:
///    Should return the correct status of the routine
TEST_F( dia_UTRoutineCtrlManager, vUpdateRoutineCtrlStatus_activeRoutinesFound )
{
   std::shared_ptr<Routine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );

   mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );
   pRoutine->Routine::setStatus( RoutineStatus::IN_PROGRESS );

   EXPECT_CALL( *( (MockRoutineCtrlManager*) mpRoutineCtrlManager ), vUpdateRoutineCtrlStatus() ).WillOnce( Invoke( this, &dia_UTRoutineCtrlManager::delegateUpdateRoutineCtrlStatus ) );
   EXPECT_EQ( RoutineStatus::IN_PROGRESS, mpRoutineCtrlManager->RoutineCtrlManager::getRoutineControlStatus() );
}

//enum dia_eRoutineStatus
//{
//   DIA_EN_RTCTRL_STATUS_UNKNOWN = 0,
//   DIA_EN_RTCTRL_STATUS_IDLE,
//   DIA_EN_RTCTRL_STATUS_IN_PROGRESS,
//   DIA_EN_RTCTRL_STATUS_COMPLETED_AND_OK,
//   DIA_EN_RTCTRL_STATUS_COMPLETED_AND_NOK,
//   DIA_EN_RTCTRL_STATUS_ABORTED,
//   DIA_EN_RTCTRL_STATUS_TIMED_OUT,
//   DI

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    vUpdateRoutineCtrlStatus_noActiveRoutinesButTimedOutRoutinesFound
///
/// Expected result:
///    Should return the correct status of the routine
TEST_F( dia_UTRoutineCtrlManager, vUpdateRoutineCtrlStatus_noActiveRoutinesButTimedOutRoutinesFound )
{
   std::shared_ptr<Routine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );

   mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );
   pRoutine->Routine::setStatus( RoutineStatus::TIMED_OUT );

   EXPECT_CALL( *( (MockRoutineCtrlManager*) mpRoutineCtrlManager ), vUpdateRoutineCtrlStatus() ).WillOnce( Invoke( this, &dia_UTRoutineCtrlManager::delegateUpdateRoutineCtrlStatus ) );
   EXPECT_EQ( RoutineStatus::TIMED_OUT, mpRoutineCtrlManager->RoutineCtrlManager::getRoutineControlStatus() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    vUpdateRoutineCtrlStatus_noActiveRoutinesNoTimedOutRoutinesButAbortedRoutinesFound
///
/// Expected result:
///    Should return the correct status of the routine
TEST_F( dia_UTRoutineCtrlManager, vUpdateRoutineCtrlStatus_noActiveRoutinesNoTimedOutRoutinesButAbortedRoutinesFound )
{
   std::shared_ptr<Routine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );

   mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );
   pRoutine->Routine::setStatus( RoutineStatus::ABORTED );

   EXPECT_CALL( *( (MockRoutineCtrlManager*) mpRoutineCtrlManager ), vUpdateRoutineCtrlStatus() ).WillOnce( Invoke( this, &dia_UTRoutineCtrlManager::delegateUpdateRoutineCtrlStatus ) );
   EXPECT_EQ( RoutineStatus::ABORTED, mpRoutineCtrlManager->RoutineCtrlManager::getRoutineControlStatus() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    vUpdateRoutineCtrlStatus_ActiveRoutinesAndTimedOutRoutinesAndAbortedRoutinesFound
///
/// Expected result:
///    Should return the correct status of the routines
TEST_F( dia_UTRoutineCtrlManager, vUpdateRoutineCtrlStatus_ActiveRoutinesAndTimedOutRoutinesAndAbortedRoutinesFound )
{
   std::shared_ptr<Routine> pRoutine1 { new MockRoutine( "MockRoutine1", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::shared_ptr<Routine> pRoutine2 { new MockRoutine( "MockRoutine2", 0x0456U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::shared_ptr<Routine> pRoutine3 { new MockRoutine( "MockRoutine3", 0x0789U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine1 );
   ASSERT_NE( nullptr, pRoutine2 );
   ASSERT_NE( nullptr, pRoutine3 );

   pRoutine1->Routine::setStatus( RoutineStatus::IN_PROGRESS );
   pRoutine2->Routine::setStatus( RoutineStatus::TIMED_OUT );
   pRoutine3->Routine::setStatus( RoutineStatus::ABORTED );
   mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine1 );
   mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine2 );
   mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine3 );

   EXPECT_CALL( *( (MockRoutineCtrlManager*) mpRoutineCtrlManager ), vUpdateRoutineCtrlStatus() ).WillOnce( Invoke( this, &dia_UTRoutineCtrlManager::delegateUpdateRoutineCtrlStatus ) );
   EXPECT_EQ( RoutineStatus::IN_PROGRESS, mpRoutineCtrlManager->RoutineCtrlManager::getRoutineControlStatus() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    startRoutine_ok_withoutTimerSupport
///
/// Expected result:
///    Should start routine successfully
TEST_F( dia_UTRoutineCtrlManager, startRoutine_ok_withoutTimerSupport )
{
   std::shared_ptr<MockRoutine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );

   UID uid { pRoutine->getUID() };

   (void) mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );

   std::vector<uint8_t> startParams;

   EXPECT_CALL( *pRoutine, start( An<std::vector<uint8_t>&>(), (uint8_t) 25U ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   EXPECT_CALL( *pRoutine, isResultReady() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *pRoutine, getMonitoringMode() ).WillRepeatedly( Return( RoutineMonitoringMode::NOT_SUPPORTED ) );
   EXPECT_CALL( *pRoutine, setStatus( RoutineStatus::IN_PROGRESS ) );
   EXPECT_CALL( *( (MockRoutineCtrlManager*) mpRoutineCtrlManager ), vUpdateRoutineCtrlStatus() ).Times( 1 );

   EXPECT_EQ( DIA_SUCCESS, mpRoutineCtrlManager->RoutineCtrlManager::startRoutine( uid, startParams, 25U ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    startRoutine_ok_withTimerSupport
///
/// Expected result:
///    Should start routine successfully
TEST_F( dia_UTRoutineCtrlManager, startRoutine_ok_withTimerSupport_MonitoringModeUndefined )
{
   std::shared_ptr<MockRoutine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );

   UID uid { pRoutine->getUID() };

   (void) mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );

   std::vector<uint8_t> startParams;

   EXPECT_CALL( *pRoutine, start( An<std::vector<uint8_t>&>(), (uint8_t) 25U ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   EXPECT_CALL( *pRoutine, isResultReady() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *pRoutine, getMonitoringMode() ).WillRepeatedly( Return( RoutineMonitoringMode::UNDEFINED ) );
   EXPECT_CALL( *pRoutine, setMonitoringMode( RoutineMonitoringMode::ENABLED, 25U ) ).Times( 1 );
   EXPECT_CALL( *pRoutine, setStatus( RoutineStatus::IN_PROGRESS ) );
   EXPECT_CALL( *( (MockRoutineCtrlManager*) mpRoutineCtrlManager ), vUpdateRoutineCtrlStatus() ).Times( 1 );

   EXPECT_EQ( DIA_SUCCESS, mpRoutineCtrlManager->RoutineCtrlManager::startRoutine( uid, startParams, 25U ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    startRoutine_ok_ResultNotReady
///
/// Expected result:
///    Should start routine successfully
TEST_F( dia_UTRoutineCtrlManager, startRoutine_ok_withTimerSupport_ResultNotReady )
{
   std::shared_ptr<MockRoutine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );

   UID uid { pRoutine->getUID() };

   (void) mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );

   std::vector<uint8_t> startParams;

   EXPECT_CALL( *pRoutine, start( An<std::vector<uint8_t>&>(), (uint8_t) 25U ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   EXPECT_CALL( *pRoutine, isResultReady() ).WillRepeatedly( Return( false ) );
   EXPECT_CALL( *pRoutine, getMonitoringMode() ).WillRepeatedly( Return( RoutineMonitoringMode::UNDEFINED ) );
   EXPECT_CALL( *pRoutine, setMonitoringMode( RoutineMonitoringMode::ENABLED, 25 ) ).Times( 1 );
   EXPECT_CALL( *pRoutine, setStatus( _ ) ).Times( 0 );
   EXPECT_CALL( *( (MockRoutineCtrlManager*) mpRoutineCtrlManager ), vUpdateRoutineCtrlStatus() ).Times( 1 );

   EXPECT_EQ( DIA_SUCCESS, mpRoutineCtrlManager->RoutineCtrlManager::startRoutine( uid, startParams, 25U ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    startRoutine_ok_withTimerSupport
///
/// Expected result:
///    Should start routine successfully
TEST_F( dia_UTRoutineCtrlManager, startRoutine_ok_withTimerSupport )
{
   std::shared_ptr<MockRoutine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );
   UID uid { pRoutine->getUID() };

   (void) mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );

   std::vector<uint8_t> startParams;

   EXPECT_CALL( *pRoutine, start( An<std::vector<uint8_t>&>(), (uint8_t) 25U ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *pRoutine, isResultReady() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *pRoutine, setStatus( RoutineStatus::IN_PROGRESS ) );
   EXPECT_CALL( *pRoutine, getMonitoringMode() ).WillRepeatedly( Return( RoutineMonitoringMode::NOT_SUPPORTED ) );
//   EXPECT_CALL(*pRoutine, setMonitoringMode(RoutineMonitoringMode::ENABLED,25)).Times(1);
//   EXPECT_CALL(*((MockRoutineCtrlTimer*) mpRoutineCtrlTimer), addTimerClient(pRoutine)).Times(1);
//   EXPECT_CALL(*((MockRoutineCtrlTimer*) mpRoutineCtrlTimer), start(DIA_C_U32_UDS_RTCTRL_TIMER_DEFAULT_TIMEOUT,DIA_C_U32_UDS_RTCTRL_TIMER_DEFAULT_CYCLETIME)).Times(1);
   EXPECT_CALL( *( (MockRoutineCtrlManager*) mpRoutineCtrlManager ), vUpdateRoutineCtrlStatus() ).Times( 1 );

   EXPECT_EQ( DIA_SUCCESS, mpRoutineCtrlManager->RoutineCtrlManager::startRoutine( uid, startParams, 25U ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    startRoutine_ok_withTimerSupport_TimerDisabledByTester
///
/// Expected result:
///    Should start routine successfully
TEST_F( dia_UTRoutineCtrlManager, startRoutine_ok_withTimerSupport_TimerDisabledByTester )
{
   std::shared_ptr<MockRoutine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );
   UID uid { pRoutine->getUID() };

   (void) mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );

   std::vector<uint8_t> startParams;

   EXPECT_CALL( *pRoutine, start( An<std::vector<uint8_t>&>(), (uint8_t) DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *pRoutine, isResultReady() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *pRoutine, setStatus( RoutineStatus::IN_PROGRESS ) );
   EXPECT_CALL( *pRoutine, getMonitoringMode() ).WillRepeatedly( Return( RoutineMonitoringMode::NOT_SUPPORTED ) );
//   EXPECT_CALL(*pRoutine, setMonitoringMode(RoutineMonitoringMode::ENABLED,DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE)).Times(1);
//   EXPECT_CALL(*((MockRoutineCtrlTimer*) mpRoutineCtrlTimer), addTimerClient(pRoutine)).Times(0);
   EXPECT_CALL( *( (MockRoutineCtrlTimer*) mpRoutineCtrlTimer ), start( DIA_C_U32_UDS_RTCTRL_TIMER_DEFAULT_TIMEOUT, DIA_C_U32_UDS_RTCTRL_TIMER_DEFAULT_CYCLETIME ) ).Times( 0 );
   EXPECT_CALL( *( (MockRoutineCtrlManager*) mpRoutineCtrlManager ), vUpdateRoutineCtrlStatus() ).Times( 2 );

   EXPECT_EQ( DIA_SUCCESS, mpRoutineCtrlManager->RoutineCtrlManager::startRoutine( uid, startParams, DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE ) );
   ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_vFsmRemoveRoutine( &pRoutine );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    startRoutine_noRoutine
///
/// Expected result:
///    Should return DIA_E_NOT_FOUND
TEST_F( dia_UTRoutineCtrlManager, startRoutine_noRoutine )
{
   UID uid { 0x2505U }; // arbitrary UID

   std::vector<uint8_t> startParams;

   EXPECT_EQ( DIA_E_NOT_FOUND, mpRoutineCtrlManager->RoutineCtrlManager::startRoutine( uid, startParams, 25U ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    stopRoutine_ok
///
/// Expected result:
///    Should stop routine successfully
TEST_F( dia_UTRoutineCtrlManager, stopRoutine_ok )
{
   std::shared_ptr<MockRoutine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );
   UID uid { pRoutine->getUID() };

   (void) mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );
   std::vector<uint8_t> stopParams;

   EXPECT_CALL( *pRoutine, stop( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *pRoutine, isResultReady() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *( (MockRoutineCtrlTimer*) mpRoutineCtrlTimer ), removeTimerClient( ( std::shared_ptr<RoutineCtrlTimerClient> ) pRoutine ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *pRoutine, setStatus( RoutineStatus::ABORTED ) );
   EXPECT_CALL( *( (MockRoutineCtrlManager*) mpRoutineCtrlManager ), vUpdateRoutineCtrlStatus() ).Times( 1 );

   EXPECT_EQ( DIA_SUCCESS, mpRoutineCtrlManager->RoutineCtrlManager::stopRoutine( uid, stopParams ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    stopRoutine_ok_ResultNotRdy
///
/// Expected result:
///    Should stop routine successfully
TEST_F( dia_UTRoutineCtrlManager, stopRoutine_ok_ResultNotReady )
{
   std::shared_ptr<MockRoutine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );
   UID uid { pRoutine->getUID() };

   (void) mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );
   std::vector<uint8_t> stopParams;

   EXPECT_CALL( *pRoutine, stop( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *pRoutine, isResultReady() ).WillRepeatedly( Return( false ) );
   EXPECT_CALL( *( (MockRoutineCtrlTimer*) mpRoutineCtrlTimer ), removeTimerClient( ( std::shared_ptr<RoutineCtrlTimerClient> ) pRoutine ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *pRoutine, setStatus( _ ) ).Times( 0 );
   EXPECT_CALL( *( (MockRoutineCtrlManager*) mpRoutineCtrlManager ), vUpdateRoutineCtrlStatus() ).Times( 1 );

   EXPECT_EQ( DIA_SUCCESS, mpRoutineCtrlManager->RoutineCtrlManager::stopRoutine( uid, stopParams ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    stopRoutine_noRoutine
///
/// Expected result:
///    Should return DIA_E_NOT_FOUND
TEST_F( dia_UTRoutineCtrlManager, stopRoutine_noRoutine )
{
   UID uid { 0x2505U }; // arbitrary UID

   std::vector<uint8_t> stopParams;

   EXPECT_EQ( DIA_E_NOT_FOUND, mpRoutineCtrlManager->RoutineCtrlManager::stopRoutine( uid, stopParams ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    onRoutineTimeout
///
/// Expected result:
///    Should handle the timeout of the routine successfully
TEST_F( dia_UTRoutineCtrlManager, onRoutineTimeout )
{
   std::shared_ptr<MockRoutine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );
   UID uid { pRoutine->getUID() };

   (void) mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );
   EXPECT_CALL( *pRoutine, vOnServiceTimeout() ).Times( 1 );
   EXPECT_CALL( *( (MockRoutineCtrlTimer*) mpRoutineCtrlTimer ), removeTimerClient( ( std::shared_ptr<RoutineCtrlTimerClient> ) pRoutine ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   mpRoutineCtrlManager->RoutineCtrlManager::onRoutineTimeout( uid );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    onRoutineTimeout_noRoutine
///
/// Expected result:
///    Should return DIA_E_NOT_FOUND
TEST_F( dia_UTRoutineCtrlManager, onRoutineTimeout_noRoutine )
{
   UID uid { 0x2505U }; // arbitrary UID

   EXPECT_EQ( DIA_E_NOT_FOUND, mpRoutineCtrlManager->RoutineCtrlManager::onRoutineTimeout( uid ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    onRoutineCancel
///
/// Expected result:
///    Should handle the cancellation of the routine successfully
TEST_F( dia_UTRoutineCtrlManager, onRoutineCancel )
{
   std::shared_ptr<MockRoutine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );
   UID uid { pRoutine->getUID() };

   (void) mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );

   EXPECT_CALL( *pRoutine, vOnServiceCancel() ).Times( 1 );
   EXPECT_CALL( *( (MockRoutineCtrlTimer*) mpRoutineCtrlTimer ), removeTimerClient( ( std::shared_ptr<RoutineCtrlTimerClient> ) pRoutine ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, mpRoutineCtrlManager->RoutineCtrlManager::onRoutineCancel( uid ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    onRoutineCancel_noRoutine
///
/// Expected result:
///    Should return DIA_E_NOT_FOUND
TEST_F( dia_UTRoutineCtrlManager, onRoutineCancel_noRoutine )
{
   UID uid { 0x2505U }; // arbitrary UID

   EXPECT_EQ( DIA_E_NOT_FOUND, mpRoutineCtrlManager->RoutineCtrlManager::onRoutineCancel( uid ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    onRoutineCancel_noRoutineCtrlTimer
///
/// Expected result:
///    Should handle the cancellation of the routine successfully, but not calling removeTimerClient
TEST_F( dia_UTRoutineCtrlManager, onRoutineCancel_noRoutineCtrlTimer )
{
   std::shared_ptr<MockRoutine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );
   UID               uid { pRoutine->getUID() };
   RoutineCtrlTimer* pTimer { ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_getRoutineCtrlTimer() };

   ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_setRoutineCtrlTimer( nullptr );
   (void) mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );

   EXPECT_CALL( *pRoutine, vOnServiceCancel() ).Times( 1 );
   EXPECT_CALL( *( (MockRoutineCtrlTimer*) mpRoutineCtrlTimer ), removeTimerClient( ( std::shared_ptr<RoutineCtrlTimerClient> ) pRoutine ) ).Times( 0 );
   EXPECT_EQ( DIA_SUCCESS, mpRoutineCtrlManager->RoutineCtrlManager::onRoutineCancel( uid ) );

   ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_setRoutineCtrlTimer( pTimer );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    onRoutineCancel_noPluginRoutinePtr
///
/// Expected result:
///    Should return DIA_E_NOT_FOUND
TEST_F( dia_UTRoutineCtrlManager, onRoutineCancel_noPluginRoutinePtr )
{
   std::shared_ptr<MockRoutine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );
   UID uid { pRoutine->getUID() };

   (void) mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );

   std::shared_ptr<Routine> pPluginRoutine { ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_getPluginRoutinePtr( uid ) };

   ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_setPluginRoutinePtr( uid, nullptr );

   EXPECT_CALL( *pRoutine, vOnServiceCancel() ).Times( 0 );
   EXPECT_EQ( DIA_E_NOT_FOUND, mpRoutineCtrlManager->RoutineCtrlManager::onRoutineCancel( uid ) );

   ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_setPluginRoutinePtr( uid, pPluginRoutine );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    isResultReady_RoutineFound
///
/// Expected result:
///    Should return true when result is ready
TEST_F( dia_UTRoutineCtrlManager, isResultReady_RoutineFound )
{
   std::shared_ptr<MockRoutine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );
   UID uid { pRoutine->getUID() };

   (void) mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );
   EXPECT_CALL( *pRoutine, isResultReady() ).WillRepeatedly( Return( true ) );
   EXPECT_TRUE( mpRoutineCtrlManager->RoutineCtrlManager::isResultReady( uid ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    isResultReady_RoutineNotFound
///
/// Expected result:
///    Should return false when routine is not found
TEST_F( dia_UTRoutineCtrlManager, isResultReady_RoutineNotFound )
{
   EXPECT_FALSE( mpRoutineCtrlManager->RoutineCtrlManager::isResultReady( 0x12345679 ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    configureSessionHandling_Session2SessionEnable
///
/// Expected result:
///    Should configure session handling successfully
TEST_F( dia_UTRoutineCtrlManager, configureSessionHandling_Session2SessionEnable )
{
   EXPECT_EQ( (size_t) 0, ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_getSessionHandlingConfig().size() );
   (void) mpRoutineCtrlManager->RoutineCtrlManager::configureSessionHandling( 0x03U, 0x02U, true );
   EXPECT_EQ( (size_t) 1, ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_getSessionHandlingConfig().size() );
   std::map<uint16_t, bool>::const_iterator cIter = ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_getSessionHandlingConfig().begin();

   EXPECT_EQ( 0x0302U, cIter->first );
   EXPECT_TRUE( cIter->second );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    configureSessionHandling_Session2SessionDisable
///
/// Expected result:
///    Should configure session handling successfully
TEST_F( dia_UTRoutineCtrlManager, configureSessionHandling_Session2SessionDisable )
{
   EXPECT_EQ( (size_t) 0, ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_getSessionHandlingConfig().size() );
   (void) mpRoutineCtrlManager->RoutineCtrlManager::configureSessionHandling( 0x03U, 0x02U, false );
   EXPECT_EQ( (size_t) 1, ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_getSessionHandlingConfig().size() );
   std::map<uint16_t, bool>::const_iterator cIter = ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_getSessionHandlingConfig().begin();

   EXPECT_EQ( 0x0302U, cIter->first );
   EXPECT_FALSE( cIter->second );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    configureSessionHandling_SessionEnableAllSwitches
///
/// Expected result:
///    Should configure session handling successfully
TEST_F( dia_UTRoutineCtrlManager, configureSessionHandling_SessionEnableAllSwitches )
{
   EXPECT_EQ( (size_t) 0, ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_getSessionHandlingConfig().size() );
   EXPECT_CALL( *( (MockRoutineCtrlManager*) mpRoutineCtrlManager ), configureSessionHandling( 0x03U, 0x00U, true ) ).WillOnce( Invoke( this, &dia_UTRoutineCtrlManager::delegateConfigureSessionHandling ) );
   (void) ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->RoutineCtrlManager::configureSessionHandling( 0x03, true );
   EXPECT_EQ( (size_t) 1, ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_getSessionHandlingConfig().size() );
   std::map<uint16_t, bool>::const_iterator cIter { ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_getSessionHandlingConfig().begin() };

   EXPECT_EQ( 0x0300U, cIter->first );
   EXPECT_TRUE( cIter->second );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    configureSessionHandling_SessionDisableAllSwitches
///
/// Expected result:
///    Should configure session handling successfully
TEST_F( dia_UTRoutineCtrlManager, configureSessionHandling_SessionDisableAllSwitches )
{
   EXPECT_EQ( (size_t) 0, ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_getSessionHandlingConfig().size() );
   EXPECT_CALL( *( (MockRoutineCtrlManager*) mpRoutineCtrlManager ), configureSessionHandling( 0x03U, 0x00U, false ) ).WillOnce( Invoke( this, &dia_UTRoutineCtrlManager::delegateConfigureSessionHandling ) );

   (void) ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->RoutineCtrlManager::configureSessionHandling( 0x03, false );
   EXPECT_EQ( (size_t) 1, ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_getSessionHandlingConfig().size() );
   std::map<uint16_t, bool>::const_iterator cIter { ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_getSessionHandlingConfig().begin() };

   EXPECT_EQ( 0x0300U, cIter->first );
   EXPECT_FALSE( cIter->second );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    onSessionChanged_noRoutineActive
///
/// Expected result:
///    Should handle session change with no active routines
TEST_F( dia_UTRoutineCtrlManager, onSessionChanged_noRoutineActive )
{
   dontUseMockSingleton();
   (void) mpRoutineCtrlManager->configureSessionHandling( 0x03U, true );
   std::shared_ptr<MockRoutine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );

   //UID uid = pRoutine->getUID();
   EXPECT_CALL( *pRoutine, setStatus( RoutineStatus::IDLE ) );
   pRoutine->setStatus( RoutineStatus::IDLE );
   (void) mpRoutineCtrlManager->addRoutine( pRoutine );
   IMockRoutineControlListener listener;

   EXPECT_CALL( listener, vOnRoutineUpdate( An<Routine&>() ) ).Times( 0 );
   mSession = 0x03U;
   mpRoutineCtrlManager->vOnSessionChanged( 0x03U, 0x02U );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    onSessionChanged_routineActive
///
/// Expected result:
///    Should handle session change with active routines
TEST_F( dia_UTRoutineCtrlManager, onSessionChanged_routineActive )
{
   dontUseMockSingleton();
   (void) mpRoutineCtrlManager->configureSessionHandling( 0x03U, true );

   std::shared_ptr<MockRoutine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );
   UID uid { pRoutine->getUID() };

   EXPECT_CALL( *pRoutine, setStatus( RoutineStatus::IN_PROGRESS ) );
   pRoutine->setStatus( RoutineStatus::IN_PROGRESS );
   pRoutine->setResultReady( true );
   (void) mpRoutineCtrlManager->addRoutine( pRoutine );

   IMockRoutineControlListener listener;

   (void) mpRoutineCtrlManager->addRoutineControlListener( uid, &listener );

   //EXPECT_CALL(*mpConfigManager,getProperty(DIA_PROP_DEFAULT_SESSION,An<uint8_t&>())).WillOnce(Invoke(this,&dia_UTRoutineCtrlManager::fakePropertyReadDefaultSession));
   EXPECT_CALL( listener, vOnRoutineUpdate( An<Routine&>() ) ).Times( 0 );
   EXPECT_CALL( *pRoutine, stop( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   mSession = 0x03U;
   mpRoutineCtrlManager->vOnSessionChanged( 0x03U, 0x02U );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    onSessionChanged_twoRoutinesActive
///
/// Expected result:
///    Should handle session change with two active routines
TEST_F( dia_UTRoutineCtrlManager, onSessionChanged_twoRoutinesActive )
{
   dontUseMockSingleton();
   (void) mpRoutineCtrlManager->configureSessionHandling( 0x03, true );

   std::shared_ptr<MockRoutine> pRoutine1 { new MockRoutine( "MockRoutine1", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine1 );
   UID uid1 { pRoutine1->getUID() };

   EXPECT_CALL( *pRoutine1, setStatus( RoutineStatus::IN_PROGRESS ) );
   pRoutine1->setStatus( RoutineStatus::IN_PROGRESS );
   pRoutine1->setResultReady( true );
   (void) mpRoutineCtrlManager->addRoutine( pRoutine1 );

   std::shared_ptr<MockRoutine> pRoutine2 { new MockRoutine( "MockRoutine2", 0x4567U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine2 );
   UID uid2 { pRoutine2->getUID() };

   EXPECT_CALL( *pRoutine2, setStatus( RoutineStatus::IN_PROGRESS ) );
   pRoutine2->setStatus( RoutineStatus::IN_PROGRESS );
   pRoutine2->setResultReady( true );
   (void) mpRoutineCtrlManager->addRoutine( pRoutine2 );

   IMockRoutineControlListener listener;

   (void) mpRoutineCtrlManager->addRoutineControlListener( uid1, &listener );
   (void) mpRoutineCtrlManager->addRoutineControlListener( uid2, &listener );

   EXPECT_CALL( listener, vOnRoutineUpdate( An<Routine&>() ) ).Times( 0 );
   EXPECT_CALL( *pRoutine1, stop( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *pRoutine2, stop( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   mSession = 0x03U;
   mpRoutineCtrlManager->vOnSessionChanged( 0x03U, 0x02U );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    onSessionChanged_oneRoutineActiveOneRoutineInactive
///
/// Expected result:
///    Should handle session change with one active and one inactive routines
TEST_F( dia_UTRoutineCtrlManager, onSessionChanged_oneRoutineActiveOneRoutineInactive )
{
   dontUseMockSingleton();
   (void) mpRoutineCtrlManager->configureSessionHandling( 0x03U, true );

   std::shared_ptr<MockRoutine> pRoutine1 { new MockRoutine( "MockRoutine1", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine1 );
   UID uid1 { pRoutine1->getUID() };

   EXPECT_CALL( *pRoutine1, setStatus( RoutineStatus::IN_PROGRESS ) );
   pRoutine1->setStatus( RoutineStatus::IN_PROGRESS );
   pRoutine1->setResultReady( true );
   (void) mpRoutineCtrlManager->addRoutine( pRoutine1 );

   std::shared_ptr<MockRoutine> pRoutine2 { new MockRoutine( "MockRoutine2", 0x4567U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine2 );
   UID uid2 { pRoutine2->getUID() };

   EXPECT_CALL( *pRoutine2, setStatus( RoutineStatus::IDLE ) );
   pRoutine2->setStatus( RoutineStatus::IDLE );
   pRoutine2->setResultReady( true );
   (void) mpRoutineCtrlManager->addRoutine( pRoutine2 );

   IMockRoutineControlListener listener;

   (void) mpRoutineCtrlManager->addRoutineControlListener( uid1, &listener );
   (void) mpRoutineCtrlManager->addRoutineControlListener( uid2, &listener );

   EXPECT_CALL( listener, vOnRoutineUpdate( An<Routine&>() ) ).Times( 0 );
   EXPECT_CALL( *pRoutine1, stop( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *pRoutine2, stop( An<std::vector<uint8_t>&>() ) ).Times( 0 );

   mSession = 0x03U;
   mpRoutineCtrlManager->vOnSessionChanged( 0x03U, 0x02U );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    vOnRoutineCanceled
///
/// Expected result:
///    Should call vOnRoutineCanceled
TEST_F( dia_UTRoutineCtrlManager, vOnRoutineCanceled )
{
   std::shared_ptr<MockRoutine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );
   IMockRoutineControlListener listener;
   IRoutineControlNotifier     notifier;

   (void) ukernel::assignNotifier<IRoutineControlListener, IRoutineControlNotifier>();

   (void) ukernel::setInterfaceListener<IRoutineControlListener>( &listener );

   EXPECT_CALL( listener, vOnRoutineCanceled( An<Routine&>() ) ).Times( 1 );
   mpRoutineCtrlManager->RoutineCtrlManager::vOnRoutineCanceled( *pRoutine );

   (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( &listener );
   (void) ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IRoutineControlListener, IRoutineControlNotifier>( static_cast<IRoutineControlNotifier*>( &notifier ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    vOnRoutineCanceled_no_listener
///
/// Expected result:
///    Should not call vOnRoutineCanceled
TEST_F( dia_UTRoutineCtrlManager, vOnRoutineCanceled_no_listener )
{
   std::shared_ptr<MockRoutine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );
   IMockRoutineControlListener listener;

   EXPECT_CALL( listener, vOnRoutineCanceled( An<Routine&>() ) ).Times( 0 );
   mpRoutineCtrlManager->RoutineCtrlManager::vOnRoutineCanceled( *pRoutine );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    addRoutineControl
///
/// Expected result:
///    function called, routine is added, code coverage increased
TEST_F( dia_UTRoutineCtrlManager, addRoutineControl )
{
   RoutineCtrlManager* routineCtrlManager_p { routines::RoutineCtrlManager::getInstance() };

   EXPECT_EQ( 0U, routineCtrlManager_p->numberOfRoutines() );

   dia::routines::addRoutineControl<dia::routines::MockRoutine>( "MockRoutine", 0x0111U, RoutineMonitoringMode::NOT_SUPPORTED );

   EXPECT_EQ( 1U, routineCtrlManager_p->numberOfRoutines() );

   // re addition of same routine
   dia::routines::addRoutineControl<dia::routines::MockRoutine>( "MockRoutine", 0x0111U, RoutineMonitoringMode::NOT_SUPPORTED );

   // no addition should take place size remains 1
   EXPECT_EQ( 1U, routineCtrlManager_p->numberOfRoutines() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( dia_UTRoutineCtrlManager, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   std::vector<uint8_t>                    resultVec;
   std::map<UID, std::shared_ptr<Routine>> RoutineMap;
   std::shared_ptr<Routine>                pRoutine { nullptr };
   std::shared_ptr<MockRoutine>            pMockRoutine { new MockRoutine( "MockRoutine", 0x0111U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   void*                                   arg { nullptr };

   ASSERT_NE( nullptr, pMockRoutine );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IRoutineControlListener, IRoutineControlNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IRoutineControlListener>( this ) );

   EXPECT_FALSE( mpRoutineCtrlManager->isSetup() );
   EXPECT_EQ( DIA_SUCCESS, mpRoutineCtrlManager->requestRoutineResult( 0x00U, resultVec ) );
   EXPECT_EQ( DIA_SUCCESS, mpRoutineCtrlManager->queryRoutineByUdsRoutineID( 0x00U, pRoutine ) );
   mpRoutineCtrlManager->vOnSessionChanged( 0x00U, 0x00U );
   RoutineMap = mpRoutineCtrlManager->getRoutines();

   ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_vFsmCollectRoutines( arg );
   ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_vFsmRemoveRoutine( arg );
   ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_vFsmStopNextRoutine( arg );
   EXPECT_TRUE( ( (MockRoutineCtrlManager*) mpRoutineCtrlManager )->mock_bFsmIsNoRoutineActive( arg ) );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IRoutineControlListener>( this ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that requestRoutineResult fails when no routine was added before
///
/// Expected result:
///    Return DIA_E_NOT_FOUND
TEST_F( dia_UTRoutineCtrlManager, RequestRoutineResult_RoutineNotFound )
{
   UID                  uid { 0x2505U }; // arbitrary UID
   std::vector<uint8_t> results;

   EXPECT_EQ( 0U, mpRoutineCtrlManager->numberOfRoutines() );
   EXPECT_EQ( DIA_E_NOT_FOUND, mpRoutineCtrlManager->RoutineCtrlManager::requestRoutineResult( uid, results ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successful execution of requestRoutineResult
///
/// Expected result:
///    Call requestResult, return DIA_SUCCESS and results in output parameter
TEST_F( dia_UTRoutineCtrlManager, RequestRoutineResult_Successful )
{
   std::shared_ptr<MockRoutine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );
   UID                  uid { pRoutine->getUID() };
   std::vector<uint8_t> results;
   std::vector<uint8_t> mockRetVals;

   mockRetVals.push_back( 0xAAU );
   mockRetVals.push_back( 0x55U );
   mockRetVals.push_back( 0xFFU );

   EXPECT_CALL( *pRoutine, requestResult( An<std::vector<uint8_t>&>() ) )
   .Times( 1 )
   .WillOnce( DoAll( SetArgReferee<0>( mockRetVals ), Return( DIA_SUCCESS ) ) );

   (void) mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );
   EXPECT_EQ( DIA_SUCCESS, mpRoutineCtrlManager->RoutineCtrlManager::requestRoutineResult( uid, results ) );

   for( size_t i = 0U; i < results.size(); ++i )
   {
      EXPECT_EQ( mockRetVals[i], results[i] );
   }

   mpRoutineCtrlManager->RoutineCtrlManager::vOnRoutineUpdate( *pRoutine );
   EXPECT_EQ( DIA_SUCCESS, mpRoutineCtrlManager->RoutineCtrlManager::removeRoutine( pRoutine->getUID() ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successful execution of queryRoutineByUdsRoutineID
///
/// Expected result:
///    Return DIA_SUCCESS and routine in output parameter
TEST_F( dia_UTRoutineCtrlManager, QueryRoutineByUdsRoutineID_Successful )
{
   std::shared_ptr<Routine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::shared_ptr<Routine> pQueryRoutine { nullptr };

   ASSERT_NE( nullptr, pRoutine );
   mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );
   EXPECT_EQ( DIA_SUCCESS, mpRoutineCtrlManager->RoutineCtrlManager::queryRoutineByUdsRoutineID( 0x123U, pQueryRoutine ) );
   EXPECT_EQ( pRoutine, pQueryRoutine );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that queryRoutineByUdsRoutineID fails when no routine was found
///
/// Expected result:
///    Return DIA_E_NOT_FOUND
TEST_F( dia_UTRoutineCtrlManager, QueryRoutineByUdsRoutineID_NoRoutineFound )
{
   std::shared_ptr<Routine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::shared_ptr<Routine> pQueryRoutine { nullptr };
   uint16_t                 uid { 0x2505U };           // arbitrary UID

   mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );
   EXPECT_EQ( DIA_E_NOT_FOUND, mpRoutineCtrlManager->RoutineCtrlManager::queryRoutineByUdsRoutineID( uid, pQueryRoutine ) );
   EXPECT_EQ( nullptr, pQueryRoutine );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successfull execution of vFsmCollectRoutines
///
/// Expected result:
///    Function shall add active routines to map mActiveRoutines
TEST_F( dia_UTRoutineCtrlManager, vFsmCollectRoutines_Success )
{
   void*                    arg { nullptr };
   std::shared_ptr<Routine> pRoutine1 { new MockRoutine( "MockRoutine1", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::shared_ptr<Routine> pRoutine2 { new MockRoutine( "MockRoutine2", 0x0234U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::shared_ptr<Routine> pRoutine3 { new MockRoutine( "MockRoutine3", 0x0345U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::shared_ptr<Routine> pRoutine4 { new MockRoutine( "MockRoutine4", 0x0567U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine1 );
   ASSERT_NE( nullptr, pRoutine2 );
   ASSERT_NE( nullptr, pRoutine3 );
   ASSERT_NE( nullptr, pRoutine4 );
   mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine1 );
   mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine2 );
   mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine3 );
   mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine4 );

   pRoutine1->Routine::setStatus( RoutineStatus::IDLE );
   pRoutine2->Routine::setStatus( RoutineStatus::IN_PROGRESS );
   pRoutine3->Routine::setStatus( RoutineStatus::ABORTED );
   pRoutine4->Routine::setStatus( RoutineStatus::TIMED_OUT );

   ( ( MockRoutineCtrlManager* ) mpRoutineCtrlManager )->mock_vFsmCollectRoutines( arg );

   std::map<UID, std::shared_ptr<Routine>> mActRoutines { ( ( MockRoutineCtrlManager* ) mpRoutineCtrlManager )->mock_getActiveRoutines() };

   EXPECT_EQ( mActRoutines[pRoutine2->getUID()], pRoutine2 );
   EXPECT_EQ( mActRoutines[pRoutine3->getUID()], pRoutine3 );
   EXPECT_EQ( mActRoutines[pRoutine4->getUID()], pRoutine4 );
   EXPECT_NE( mActRoutines[pRoutine1->getUID()], pRoutine1 );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successfull execution of vFsmStopNextRoutine
///
/// Expected result:
///    Active function shall have status COMPLETED_AND_NOK after call of vFsmStopNextRoutine
TEST_F( dia_UTRoutineCtrlManager, vFsmStopNextRoutine_Success )
{
   void*                        arg { nullptr };
   std::shared_ptr<MockRoutine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );
   mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );
   pRoutine->Routine::setStatus( RoutineStatus::IN_PROGRESS );
   ( ( MockRoutineCtrlManager* ) mpRoutineCtrlManager )->mock_vFsmCollectRoutines( arg );

   EXPECT_CALL( *pRoutine, isResultReady() )
   .Times( 1 )
   .WillOnce( Return( true ) );
   EXPECT_CALL( *pRoutine, setStatus( RoutineStatus::COMPLETED_AND_NOK ) )
   .Times( 1 );

   ( ( MockRoutineCtrlManager* ) mpRoutineCtrlManager )->mock_vFsmStopNextRoutine( arg );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that vFsmStopNextRoutine does not change the status of the routine when the result is not ready
///
/// Expected result:
///    Function status shall not be changed
TEST_F( dia_UTRoutineCtrlManager, vFsmStopNextRoutine_ResultNotReady )
{
   void*                        arg { nullptr };
   std::shared_ptr<MockRoutine> pRoutine { new MockRoutine( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pRoutine );
   mpRoutineCtrlManager->RoutineCtrlManager::addRoutine( pRoutine );
   pRoutine->Routine::setStatus( RoutineStatus::IN_PROGRESS );
   ( ( MockRoutineCtrlManager* ) mpRoutineCtrlManager )->mock_vFsmCollectRoutines( arg );

   EXPECT_CALL( *pRoutine, isResultReady() )
   .Times( 1 )
   .WillOnce( Return( false ) );
   EXPECT_CALL( *pRoutine, setStatus( _ ) ).Times( 0 );

   ( ( MockRoutineCtrlManager* ) mpRoutineCtrlManager )->mock_vFsmStopNextRoutine( arg );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace routines

} // namespace dia
