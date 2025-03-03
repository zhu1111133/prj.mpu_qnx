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
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>
#include <dia_RoutineCtrlManager.h>
#include <dia_RoutineCtrlTimer.h>
#include "dia_Routine.h"
#include <dia_MockRoutineCtrlManager.h>
#include <dia_MockRoutine.h>
#include <dia_MockRoutineCtrlTimer.h>
#include <dia_MockEngineManager.h>
#include <dia_MockEngineServerConfiguration.h>
#include <dia_MockEngineServer.h>
#include <dia_MockServiceAccessInfo.h>
#include <interfaces/dia_IMockRoutineControlListener.h>
#include <dia_MockPropertyManager.h>
#include "dia_IRoutineControlListener.h"
#include "dia_InterfaceManager.h"
#include <dia_defsUds.h>
#include <dia_ByteBuffer.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers
#include <limits.h>


using namespace ::testing;
using ::testing::DoAll;

// ----------------------------------------------------------------------------------------------------------------- //

namespace dia {

namespace routines {

class RoutineCtrlManagerAdapter
   : public RoutineCtrlManager
{
public:
   void mockAcceptEventStartRoutine( std::shared_ptr<Routine> f_value )
   {
      if( nullptr != m_fsm_p )
      {
         addCurrentActivatedRoutine( f_value );
         m_fsm_p->acceptEvent( dia_RoutineCtrlManagerFSM::evStartRoutine, nullptr );
      }
   }

   void mockAcceptEventRoutineUpdate( UID f_routineId )
   {
      if( nullptr != m_fsm_p )
      {
         UID* uid_p { new UID( f_routineId ) };

         m_fsm_p->acceptEvent( dia_RoutineCtrlManagerFSM::evRoutineUpdate, uid_p );
      }
   }

   void mockAcceptEventRoutineActivated( std::shared_ptr<Routine> f_value )
   {
      if( nullptr != m_fsm_p )
      {
         addCurrentActivatedRoutine( f_value );
         m_fsm_p->acceptEvent( dia_RoutineCtrlManagerFSM::evRoutineActivated, nullptr );
      }
   }

   void mockAcceptEventTerminateAllRoutines()
   {
      if( nullptr != m_fsm_p )
      {
         m_fsm_p->acceptEvent( dia_RoutineCtrlManagerFSM::evTerminateAllRoutines, nullptr );
      }
   }

   void mockAcceptEventRoutineDeactivated( std::shared_ptr<Routine> f_value )
   {
      if( nullptr != m_fsm_p )
      {
         addCurrentToBeRemovedRoutine( f_value );
         m_fsm_p->acceptEvent( dia_RoutineCtrlManagerFSM::evRoutineDeactivated, nullptr );
      }
   }

   std::shared_ptr<Routine> mock_popCurrentActivatedRoutines()
   {
      return RoutineCtrlManager::popCurrentActivatedRoutines();
   }

   std::shared_ptr<Routine> mock_popCurrentToBeRemovedRoutines()
   {
      return RoutineCtrlManager::popCurrentToBeRemovedRoutines();
   }

   uint32_t mock_getMinBytes( std::shared_ptr<Routine> f_routine_sp, uint8_t f_subId )
   {
      return RoutineCtrlManager::getMinBytes( f_routine_sp, f_subId );
   }

   void mock_vFsmAddRoutine( void* f_arg_p )
   {
      return RoutineCtrlManager::vFsmAddRoutine( f_arg_p );
   }

   void mock_vFsmRemoveRoutine( void* f_arg_p )
   {
      return RoutineCtrlManager::vFsmRemoveRoutine( f_arg_p );
   }

   void mock_vFsmStopNextRoutine( void* f_arg_p )
   {
      return RoutineCtrlManager::vFsmStopNextRoutine( f_arg_p );
   }

   void mock_vFsmStartRoutine( void* f_arg_p )
   {
      return RoutineCtrlManager::vFsmStartRoutine( f_arg_p );
   }

   void mock_vFsmStopRoutine( void* f_arg_p )
   {
      return RoutineCtrlManager::vFsmStopRoutine( f_arg_p );
   }

   void mock_vFsmInformListener( void* f_arg_p )
   {
      return RoutineCtrlManager::vFsmInformListener( f_arg_p );
   }

   void mock_vFsmHandleTimerExpired( void* f_arg_p )
   {
      return RoutineCtrlManager::vFsmHandleTimerExpired( f_arg_p );
   }

   void mock_vFsmResetCurrentToBeStartedRoutineDelayed( void* f_arg_p )
   {
      return RoutineCtrlManager::vFsmResetCurrentToBeStartedRoutineDelayed( f_arg_p );
   }

   bool mock_bFsmCurrentToBeRemovedRoutinesEmpty( void* f_arg_p )
   {
      return RoutineCtrlManager::bFsmCurrentToBeRemovedRoutinesEmpty( f_arg_p );
   }

   bool mock_bFsmCurrentToBeStartedRoutineDelayed( void* f_arg_p )
   {
      return RoutineCtrlManager::bFsmCurrentToBeStartedRoutineDelayed( f_arg_p );
   }

   void mock_setCurrentToBeStartedRoutineContainer( std::shared_ptr<StartRoutineContainer> f_value_sp )
   {
      RoutineCtrlManager::setCurrentToBeStartedRoutineContainer( f_value_sp );
   }

   tDiaResult mock_onRoutineTimeout( UID f_uid )
   {
      return RoutineCtrlManager::onRoutineTimeout( f_uid );
   }

   void mock_vFsmRoutineUpdate( void* f_arg_p )
   {
      RoutineCtrlManager::vFsmRoutineUpdate( f_arg_p );
   }

   void mock_vOnTimerElapsed( ukernel::TimerID f_id )
   {
      RoutineCtrlManager::vOnTimerElapsed( f_id );
   }

   void setFsmToNullptr()
   {
      m_fsm_p = nullptr;
   }

   void addToActiveRoutines( UID f_uid, std::shared_ptr<MockRoutine> f_routine_sp )
   {
      m_activeStoppableRoutines[f_uid] = f_routine_sp;
      m_activeStoppableRoutineIter     = m_activeStoppableRoutines.begin();
   }

   std::map<UID, std::shared_ptr<Routine>> & mock_getActiveStoppableRoutines()
   {
      return m_activeStoppableRoutines;
   }

   void addToCurrentToBeRemovedRoutines( std::shared_ptr<MockRoutine> f_routine_sp )
   {
      m_currentToBeRemovedRoutines.push_back( f_routine_sp );
   }

   bool getCurrentToBeStartedRoutineDelayed()
   {
      return m_currentToBeStartedRoutineDelayed;
   }

   void setCurrentToBeStartedRoutineDelayed( bool f_value )
   {
      m_currentToBeStartedRoutineDelayed = f_value;
   }

   tDiaResult mock_startRoutine( UID f_uid, std::vector<uint8_t>& f_params, uint8_t f_timerValue = DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE, const std::shared_ptr<ukernel::Message>& f_message_sp = nullptr )
   {
      return RoutineCtrlManager::startRoutine( f_uid, f_params, f_timerValue, f_message_sp );
   }

   tDiaResult mock_stopRoutine( UID f_uid, std::vector<uint8_t>& f_params )
   {
      return RoutineCtrlManager::stopRoutine( f_uid, f_params );
   }

   bool mock_bFsmIsNoRoutineActive()
   {
      return RoutineCtrlManager::bFsmIsNoRoutineActive( nullptr );
   }

   TimerRepository &getTimerRepo()
   {
      return m_timerRepository;
   }

   void mock_setInternalStopOperationIsRunning( bool f_value )
   {
      RoutineCtrlManager::setInternalStopOperationIsRunning( f_value );
   }

   bool mock_getInternalStopOperationIsRunning()
   {
      return RoutineCtrlManager::getInternalStopOperationIsRunning();
   }

   void mock_vFsmInit( void* f_arg_p )
   {
      RoutineCtrlManager::vFsmInit( f_arg_p );
   }

   // get plugin repo
   std::map<UID, std::shared_ptr<Routine>> &getPluginRepo()
   {
      return m_pluginRep;
   }

   void mock_addCurrentActivatedRoutine( std::shared_ptr<Routine> f_value )
   {
      RoutineCtrlManager::addCurrentActivatedRoutine( f_value );
   }

   void mock_vFsmHandleRoutineCanceled( void* f_arg_p )
   {
      RoutineCtrlManager::vFsmHandleRoutineCanceled( f_arg_p );
   }

   void mock_resetActiveStoppableRoutine()
   {
      m_activeStoppableRoutineIter = m_activeStoppableRoutines.end();
   }

   void printFsmStateName()
   {
      if( nullptr != m_fsm_p )
      {
         DIA_TR_INF( "FSM state: %s", m_fsm_p->getStateName() );
      }
   }
};


class dia_UTRoutineCtrlManager
   : public ::testing::Test,
     public IRoutineControlListenerImpl
{
public:
   dia_UTRoutineCtrlManager()
      : m_MockEngineServer( "MyMockEngineServer", m_mockEngineServerConfiguration ),
        m_routineCtrlManager_p( nullptr ),
        m_routineCtrlTimer_p( nullptr ),
        m_configManager_p( nullptr )
   {
   }

   tDiaResult delegateQueryRoutine( UID uid, std::shared_ptr<Routine>& ppRoutine )
   {
      return m_routineCtrlManager_p->RoutineCtrlManager::queryRoutine( uid, ppRoutine );
   }

   void delegateUpdateRoutineCtrlStatus()
   {
      m_routineCtrlManager_p->RoutineCtrlManager::vUpdateRoutineCtrlStatus();
   }

   tDiaResult fakeQueryEngineServer( UID /*f_uid*/, engine::EngineServer** f_engineServer_pp )
   {
      DIA_TR_SCOPE();

      if( nullptr != f_engineServer_pp )
      {
         *f_engineServer_pp = &m_MockEngineServer;
      }

      return DIA_SUCCESS;
   }

protected:
   void SetUp() override;
   void TearDown() override;

   void dontUseMockSingleton()
   {
      ( (MockRoutineCtrlManager*) m_routineCtrlManager_p )->mock_tearDown();
      releaseInstanceOfRoutineControlManager();

      MockRoutineCtrlManager::s_settings.m_useMockSingleton = false;

      m_routineCtrlManager_p = getInstanceOfRoutineControlManager();
      ( (MockRoutineCtrlManager*) m_routineCtrlManager_p )->mock_setup();
   }

protected:
   engine::MockEngineServerConfiguration m_mockEngineServerConfiguration;
   engine::dia_MockEngineServer          m_MockEngineServer;

   RoutineCtrlManager*         m_routineCtrlManager_p { nullptr };
   RoutineCtrlTimer*           m_routineCtrlTimer_p { nullptr };
   props::MockPropertyManager* m_configManager_p { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UTRoutineCtrlManager::SetUp()
{
   MockRoutineCtrlManager::s_settings.storeAndSet( true, false );

   m_routineCtrlTimer_p   = getInstanceOfRoutineCtrlTimer();
   m_routineCtrlManager_p = getInstanceOfRoutineControlManager();
   ASSERT_NE( nullptr, m_routineCtrlTimer_p );
   ASSERT_NE( nullptr, m_routineCtrlManager_p );
   ( (MockRoutineCtrlManager*) m_routineCtrlManager_p )->mock_setup();

   m_configManager_p = (props::MockPropertyManager*) props::getInstanceOfPropertyManager();
   EXPECT_NE( (props::MockPropertyManager*) 0, m_configManager_p );

   std::vector<uint8_t>                supportedSessions { engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, engine::defsUds::DIA_C_U8_UDS_SESSION_EXTENDED };
   engine::t_SessionTimingParameterMap sessionTimingParameters
   {
      { engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, engine::SessionTimingParameter( 50U, 5000U, 10U, 500U ) },
      { engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, engine::SessionTimingParameter( 50U, 5000U, 10U, 500U ) },
      { engine::defsUds::DIA_C_U8_UDS_SESSION_EXTENDED, engine::SessionTimingParameter( 50U, 5000U, 10U, 500U ) }
   };

   m_mockEngineServerConfiguration.loadSessions( supportedSessions );
}

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UTRoutineCtrlManager::TearDown()
{
   ( (MockRoutineCtrlManager*) m_routineCtrlManager_p )->mock_tearDown();
   releaseInstanceOfRoutineControlManager();
   releaseInstanceOfRoutineCtrlTimer();
   props::releaseInstanceOfPropertyManager();

   MockRoutineCtrlManager::s_settings.restore();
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

   auto routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   EXPECT_EQ( 0U, m_routineCtrlManager_p->numberOfRoutines() );
   EXPECT_EQ( DIA_SUCCESS, m_routineCtrlManager_p->addRoutine( routine_sp ) );
   EXPECT_EQ( 1U, m_routineCtrlManager_p->numberOfRoutines() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    addRoutine_NullPointer
///
/// Expected result:
///    Should handle routine nullptr addition successfully
TEST_F( dia_UTRoutineCtrlManager, addRoutine_NullPointer )
{
   EXPECT_EQ( 0U, m_routineCtrlManager_p->numberOfRoutines() );
   EXPECT_EQ( DIA_FAILED, m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( 0 ) );
   EXPECT_EQ( 0U, m_routineCtrlManager_p->numberOfRoutines() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    addRoutine_AddingTwice
///
/// Expected result:
///    Should handle multiple routine addition successfully
TEST_F( dia_UTRoutineCtrlManager, addRoutine_AddingTwice )
{
   auto routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   EXPECT_EQ( 0U, m_routineCtrlManager_p->numberOfRoutines() );
   EXPECT_EQ( DIA_SUCCESS, m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( routine_sp ) );
   EXPECT_EQ( DIA_E_ALREADY_EXISTS, m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( routine_sp ) );
   EXPECT_EQ( 1U, m_routineCtrlManager_p->numberOfRoutines() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    removeRoutine
///
/// Expected result:
///    Should remove routine successfully
TEST_F( dia_UTRoutineCtrlManager, removeRoutine )
{
   auto routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   UID uid { routine_sp->getUID() };

   (void) m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( routine_sp );
   EXPECT_EQ( 1U, m_routineCtrlManager_p->numberOfRoutines() );
   EXPECT_EQ( DIA_SUCCESS, m_routineCtrlManager_p->RoutineCtrlManager::removeRoutine( uid ) );
   EXPECT_EQ( 0U, m_routineCtrlManager_p->numberOfRoutines() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    removeRoutine_NotExisting
///
/// Expected result:
///    Should handle non-existent routine removal successfully
TEST_F( dia_UTRoutineCtrlManager, removeRoutine_NotExisting )
{
   UID uid { 0x2505U }; // arbitrary UID

   EXPECT_EQ( DIA_E_NOT_FOUND, m_routineCtrlManager_p->RoutineCtrlManager::removeRoutine( uid ) );
   EXPECT_EQ( 0U, m_routineCtrlManager_p->numberOfRoutines() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    queryRoutine_ok
///
/// Expected result:
///    Should query for routine successfully
TEST_F( dia_UTRoutineCtrlManager, queryRoutine_ok )
{
   auto routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( routine_sp );

   std::shared_ptr<Routine> pQueryRoutine { nullptr };

   EXPECT_EQ( DIA_SUCCESS, m_routineCtrlManager_p->RoutineCtrlManager::queryRoutine( routine_sp->getUID(), pQueryRoutine ) );
   EXPECT_NE( nullptr, pQueryRoutine );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    queryRoutine_noSignalRegistered
///
/// Expected result:
///    Should return a nullpointer when queried for an unregistered routine
TEST_F( dia_UTRoutineCtrlManager, queryRoutine_noSignalRegistered )
{
   std::shared_ptr<Routine> pQueryRoutine { nullptr };

   EXPECT_EQ( DIA_E_NOT_FOUND, m_routineCtrlManager_p->RoutineCtrlManager::queryRoutine( (UID) 0x0123U, pQueryRoutine ) );
   EXPECT_EQ( nullptr, pQueryRoutine );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManager, queryRoutine_RoutineIsNullptr )
{
   MockRoutineCtrlManager* mockRoutineCtrlManager_p { static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, mockRoutineCtrlManager_p );
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine_sp );
   dia::UID const uid { mockRoutine_sp->getUID() };

   mockRoutineCtrlManager_p->mock_setPluginRoutinePtr( uid, nullptr );

   std::shared_ptr<Routine> queryRoutine_sp { nullptr };

   EXPECT_EQ( DIA_E_INVALID_POINTER, m_routineCtrlManager_p->RoutineCtrlManager::queryRoutine( uid, queryRoutine_sp ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    queryRoutineControlSignal_queryPointerNotInitialized
///
/// Expected result:
///    Should return a nullpointer when queried for an uninitialized routine
TEST_F( dia_UTRoutineCtrlManager, queryRoutineControlSignal_queryPointerNotInitialized )
{
   std::shared_ptr<Routine> pQueryRoutine { new MockRoutine( "MyRoutine", 0x8888U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, pQueryRoutine );
   EXPECT_EQ( DIA_E_NOT_FOUND, m_routineCtrlManager_p->RoutineCtrlManager::queryRoutine( (UID) 0x9999U, pQueryRoutine ) );
   EXPECT_EQ( nullptr, pQueryRoutine );
}

// ------------------------------------------------------------------------------------------------

// deactivated because no such method:  queryRoutineByDID(...
//TEST_F(dia_UTRoutineCtrlManager, queryRoutineControlSignalByDID_ok)
//{
//   std::shared_ptr<Routine> pRoutine{new MockRoutine("MockRoutine",0x0123,RoutineMonitoringMode::NOT_SUPPORTED)};
//   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine(pRoutine);
//
//   std::shared_ptr<Routine> pQueryRoutine = nullptr;
//   EXPECT_EQ(DIA_SUCCESS,m_routineCtrlManager_p->RoutineCtrlManager::queryRoutineByDID((UID)0x0123,pQueryRoutine));
//   EXPECT_TRUE(pQueryRoutine != 0);
//}

// ------------------------------------------------------------------------------------------------

//TEST_F(dia_UTRoutineCtrlManager, queryRoutineByDID_noSignalRegistered)
//{
//   std::shared_ptr<Routine> pQueryRoutine = nullptr;
//   EXPECT_EQ(DIA_E_NOT_FOUND,m_routineCtrlManager_p->RoutineCtrlManager::queryRoutineByDID(0x0123,pQueryRoutine));
//   EXPECT_EQ(nullptr,pQueryRoutine);
//}

// ------------------------------------------------------------------------------------------------

//TEST_F(dia_UTRoutineCtrlManager, queryRoutineByDID_queryPointerNotInitialized)
//{
//   Routine* pQueryRoutine = (Routine*) 0x12345678;
//   EXPECT_EQ(DIA_E_NOT_FOUND,m_routineCtrlManager_p->RoutineCtrlManager::queryRoutineByDID(0x0123,pQueryRoutine));
//   EXPECT_EQ(nullptr,pQueryRoutine);
//}

// ------------------------------------------------------------------------------------------------

/// Description:
///    vUpdateRoutineCtrlStatus_noActiveRoutinesAtAll
///
/// Expected result:
///    Should return the correct status of the routine
TEST_F( dia_UTRoutineCtrlManager, vUpdateRoutineCtrlStatus_noActiveRoutinesAtAll )
{
   EXPECT_CALL( *( (MockRoutineCtrlManager*) m_routineCtrlManager_p ), vUpdateRoutineCtrlStatus() ).WillOnce( Invoke( this, &dia_UTRoutineCtrlManager::delegateUpdateRoutineCtrlStatus ) );
   EXPECT_EQ( RoutineStatus::IDLE, m_routineCtrlManager_p->RoutineCtrlManager::getRoutineControlStatus() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    vUpdateRoutineCtrlStatus_activeRoutinesFound
///
/// Expected result:
///    Should return the correct status of the routine
TEST_F( dia_UTRoutineCtrlManager, vUpdateRoutineCtrlStatus_activeRoutinesFound )
{
   std::shared_ptr<MockRoutine> routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( routine_sp );
   EXPECT_CALL( *routine_sp, getStatus() ).WillRepeatedly( Return( RoutineStatus::IN_PROGRESS ) );
   EXPECT_CALL( *( (MockRoutineCtrlManager*) m_routineCtrlManager_p ), vUpdateRoutineCtrlStatus() ).WillOnce( Invoke( this, &dia_UTRoutineCtrlManager::delegateUpdateRoutineCtrlStatus ) );
   EXPECT_EQ( RoutineStatus::IN_PROGRESS, m_routineCtrlManager_p->RoutineCtrlManager::getRoutineControlStatus() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTRoutineCtrlManager, vUpdateRoutineCtrlStatus_IDLE )
{
   std::shared_ptr<MockRoutine> routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( routine_sp );
   EXPECT_CALL( *routine_sp, getStatus() ).WillRepeatedly( Return( RoutineStatus::IDLE ) );
   EXPECT_CALL( *( (MockRoutineCtrlManager*) m_routineCtrlManager_p ), vUpdateRoutineCtrlStatus() ).WillOnce( Invoke( this, &dia_UTRoutineCtrlManager::delegateUpdateRoutineCtrlStatus ) );
   EXPECT_EQ( RoutineStatus::IDLE, m_routineCtrlManager_p->RoutineCtrlManager::getRoutineControlStatus() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTRoutineCtrlManager, vUpdateRoutineCtrlStatus_RoutineIsNullptr )
{
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine_sp );
   EXPECT_CALL( *mockRoutine_sp, getStatus() ).WillRepeatedly( Return( RoutineStatus::IN_PROGRESS ) );
   EXPECT_CALL( *( (MockRoutineCtrlManager*) m_routineCtrlManager_p ), vUpdateRoutineCtrlStatus() ).WillOnce( Invoke( this, &dia_UTRoutineCtrlManager::delegateUpdateRoutineCtrlStatus ) );

   MockRoutineCtrlManager* mockRoutineCtrlManager_p { static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, mockRoutineCtrlManager_p );
   dia::UID uid { ukernel::getHashCodeFromString( "MockRoutine" ) };

   mockRoutineCtrlManager_p->mock_setPluginRoutinePtr( uid, nullptr );

   EXPECT_EQ( RoutineStatus::IDLE, m_routineCtrlManager_p->RoutineCtrlManager::getRoutineControlStatus() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    vUpdateRoutineCtrlStatus_noActiveRoutinesButTimedOutRoutinesFound
///
/// Expected result:
///    Should return the correct status of the routine
TEST_F( dia_UTRoutineCtrlManager, vUpdateRoutineCtrlStatus_noActiveRoutinesButTimedOutRoutinesFound )
{
   std::shared_ptr<MockRoutine> routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( routine_sp );
   EXPECT_CALL( *routine_sp, getStatus() ).WillRepeatedly( Return( RoutineStatus::TIMED_OUT ) );
   EXPECT_CALL( *( (MockRoutineCtrlManager*) m_routineCtrlManager_p ), vUpdateRoutineCtrlStatus() ).WillOnce( Invoke( this, &dia_UTRoutineCtrlManager::delegateUpdateRoutineCtrlStatus ) );
   EXPECT_EQ( RoutineStatus::TIMED_OUT, m_routineCtrlManager_p->RoutineCtrlManager::getRoutineControlStatus() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    vUpdateRoutineCtrlStatus_noActiveRoutinesNoTimedOutRoutinesButAbortedRoutinesFound
///
/// Expected result:
///    Should return the correct status of the routine
TEST_F( dia_UTRoutineCtrlManager, vUpdateRoutineCtrlStatus_noActiveRoutinesNoTimedOutRoutinesButAbortedRoutinesFound )
{
   std::shared_ptr<MockRoutine> routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( routine_sp );
   EXPECT_CALL( *routine_sp, getStatus() ).WillRepeatedly( Return( RoutineStatus::ABORTED ) );
   EXPECT_CALL( *( (MockRoutineCtrlManager*) m_routineCtrlManager_p ), vUpdateRoutineCtrlStatus() ).WillOnce( Invoke( this, &dia_UTRoutineCtrlManager::delegateUpdateRoutineCtrlStatus ) );
   EXPECT_EQ( RoutineStatus::ABORTED, m_routineCtrlManager_p->RoutineCtrlManager::getRoutineControlStatus() );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    vUpdateRoutineCtrlStatus_ActiveRoutinesAndTimedOutRoutinesAndAbortedRoutinesFound
///
/// Expected result:
///    Should return the correct status of the routines
TEST_F( dia_UTRoutineCtrlManager, vUpdateRoutineCtrlStatus_ActiveRoutinesAndTimedOutRoutinesAndAbortedRoutinesFound )
{
   std::shared_ptr<MockRoutine> routine1_sp { std::make_shared<MockRoutine>( "MockRoutine1", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::shared_ptr<MockRoutine> routine2_sp { std::make_shared<MockRoutine>( "MockRoutine2", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::shared_ptr<MockRoutine> routine3_sp { std::make_shared<MockRoutine>( "MockRoutine3", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   EXPECT_CALL( *routine1_sp, getStatus() ).WillRepeatedly( Return( RoutineStatus::IN_PROGRESS ) );
   EXPECT_CALL( *routine2_sp, getStatus() ).WillRepeatedly( Return( RoutineStatus::TIMED_OUT ) );
   EXPECT_CALL( *routine3_sp, getStatus() ).WillRepeatedly( Return( RoutineStatus::ABORTED ) );
   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( routine1_sp );
   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( routine2_sp );
   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( routine3_sp );
   EXPECT_CALL( *( (MockRoutineCtrlManager*) m_routineCtrlManager_p ), vUpdateRoutineCtrlStatus() ).WillOnce( Invoke( this, &dia_UTRoutineCtrlManager::delegateUpdateRoutineCtrlStatus ) );
   EXPECT_EQ( RoutineStatus::IN_PROGRESS, m_routineCtrlManager_p->RoutineCtrlManager::getRoutineControlStatus() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    onRoutineTimeout
///
/// Expected result:
///    Should handle the timeout of the routine successfully
TEST_F( dia_UTRoutineCtrlManager, onRoutineTimeout )
{
   auto routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, routine_sp );
   UID uid { routine_sp->getUID() };

   (void) m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( routine_sp );
   EXPECT_CALL( *routine_sp, vOnServiceTimeout() ).Times( 1 );
   EXPECT_CALL( *( (MockRoutineCtrlTimer*) m_routineCtrlTimer_p ), removeTimerClient( ( std::shared_ptr<RoutineCtrlTimerClient> ) routine_sp ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   m_routineCtrlManager_p->RoutineCtrlManager::onRoutineTimeout( uid );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    onRoutineTimeout_noRoutine
///
/// Expected result:
///    Should return DIA_E_NOT_FOUND
TEST_F( dia_UTRoutineCtrlManager, onRoutineTimeout_noRoutine )
{
   UID uid { 0x2505U }; // arbitrary UID

   EXPECT_EQ( DIA_E_NOT_FOUND, m_routineCtrlManager_p->RoutineCtrlManager::onRoutineTimeout( uid ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManager, onRoutineTimeout_RoutineIsNullptr )
{
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   UID                          uid { mockRoutine_sp->getUID() };

   (void) m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine_sp );

   MockRoutineCtrlManager* mockRoutineCtrlManager_p { static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p ) };

   mockRoutineCtrlManager_p->mock_setPluginRoutinePtr( uid, nullptr );

   EXPECT_EQ( DIA_E_INVALID_POINTER, m_routineCtrlManager_p->RoutineCtrlManager::onRoutineTimeout( uid ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    onRoutineCancel
///
/// Expected result:
///    Should handle the cancellation of the routine successfully
TEST_F( dia_UTRoutineCtrlManager, onRoutineCancel )
{
   auto routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, routine_sp );
   UID uid { routine_sp->getUID() };

   (void) m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( routine_sp );

   EXPECT_CALL( *routine_sp, vOnServiceCancel() ).Times( 1 );
   EXPECT_CALL( *( (MockRoutineCtrlTimer*) m_routineCtrlTimer_p ), removeTimerClient( ( std::shared_ptr<RoutineCtrlTimerClient> ) routine_sp ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_routineCtrlManager_p->RoutineCtrlManager::onRoutineCancel( uid ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    onRoutineCancel_noRoutine
///
/// Expected result:
///    Should return DIA_E_NOT_FOUND
TEST_F( dia_UTRoutineCtrlManager, onRoutineCancel_noRoutine )
{
   UID uid { 0x2505U }; // arbitrary UID

   EXPECT_EQ( DIA_E_NOT_FOUND, m_routineCtrlManager_p->RoutineCtrlManager::onRoutineCancel( uid ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    onRoutineCancel_noRoutineCtrlTimer
///
/// Expected result:
///    Should handle the cancellation of the routine successfully, but not calling removeTimerClient
TEST_F( dia_UTRoutineCtrlManager, onRoutineCancel_noRoutineCtrlTimer )
{
   auto routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, routine_sp );
   UID               uid { routine_sp->getUID() };
   RoutineCtrlTimer* pTimer { ( (MockRoutineCtrlManager*) m_routineCtrlManager_p )->mock_getRoutineCtrlTimer() };

   ( (MockRoutineCtrlManager*) m_routineCtrlManager_p )->mock_setRoutineCtrlTimer( nullptr );
   (void) m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( routine_sp );

   EXPECT_CALL( *routine_sp, vOnServiceCancel() ).Times( 1 );
   EXPECT_CALL( *( (MockRoutineCtrlTimer*) m_routineCtrlTimer_p ), removeTimerClient( ( std::shared_ptr<RoutineCtrlTimerClient> ) routine_sp ) ).Times( 0 );
   EXPECT_EQ( DIA_SUCCESS, m_routineCtrlManager_p->RoutineCtrlManager::onRoutineCancel( uid ) );

   ( (MockRoutineCtrlManager*) m_routineCtrlManager_p )->mock_setRoutineCtrlTimer( pTimer );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    onRoutineCancel_noPluginRoutinePtr
///
/// Expected result:
///    Should return DIA_E_NOT_FOUND
TEST_F( dia_UTRoutineCtrlManager, onRoutineCancel_noPluginRoutinePtr )
{
   auto routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, routine_sp );
   UID uid { routine_sp->getUID() };

   (void) m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( routine_sp );

   std::shared_ptr<Routine> pPluginRoutine { ( (MockRoutineCtrlManager*) m_routineCtrlManager_p )->mock_getPluginRoutinePtr( uid ) };

   ( (MockRoutineCtrlManager*) m_routineCtrlManager_p )->mock_setPluginRoutinePtr( uid, nullptr );

   EXPECT_CALL( *routine_sp, vOnServiceCancel() ).Times( 0 );
   EXPECT_EQ( DIA_E_NOT_FOUND, m_routineCtrlManager_p->RoutineCtrlManager::onRoutineCancel( uid ) );

   ( (MockRoutineCtrlManager*) m_routineCtrlManager_p )->mock_setPluginRoutinePtr( uid, pPluginRoutine );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    isResultReady_RoutineFound
///
/// Expected result:
///    Should return true when result is ready
TEST_F( dia_UTRoutineCtrlManager, isResultReady_RoutineFound )
{
   auto routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, routine_sp );
   UID uid { routine_sp->getUID() };

   (void) m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( routine_sp );
   EXPECT_CALL( *routine_sp, isResultReady() ).WillRepeatedly( Return( true ) );
   EXPECT_TRUE( m_routineCtrlManager_p->RoutineCtrlManager::isResultReady( uid ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    isResultReady_RoutineNotFound
///
/// Expected result:
///    Should return false when routine is not found
TEST_F( dia_UTRoutineCtrlManager, isResultReady_RoutineNotFound )
{
   EXPECT_FALSE( m_routineCtrlManager_p->RoutineCtrlManager::isResultReady( 0x12345679 ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    onSessionChanged_routineActive
///
/// Expected result:
///    Should handle session change with active routines
TEST_F( dia_UTRoutineCtrlManager, onSessionChanged_routineActive )
{
   dontUseMockSingleton();

   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Invoke( [this](auto&& arg)
         {
            if( arg )
            {
               return arg->process();
            }

            return DIA_E_INVALID_POINTER;
         } ) );

   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );

   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   static RoutineStatus routineStatus { RoutineStatus::UNKNOWN };

   routineStatus = RoutineStatus::IN_PROGRESS;

   EXPECT_CALL( *mockRoutine_sp, getStatus() ).WillRepeatedly( Return( routineStatus ) );
   EXPECT_CALL( *mockRoutine_sp, setStatus( _ ) ).WillRepeatedly( ( [](RoutineStatus f_value)
         {
            DIA_TR_LAMBDA_INF( "Set RoutineStatus to %u", f_value );
            routineStatus = f_value;
         } ) );
   EXPECT_CALL( *mockRoutine_sp, isSubfunctionStopSupported() ).WillRepeatedly( Return( true ) );

   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );
   routineCtrlManagerAdapter_p->mockAcceptEventStartRoutine( nullptr );
   routineCtrlManagerAdapter_p->mockAcceptEventRoutineUpdate( mockRoutine_sp->getUID() );
   routineCtrlManagerAdapter_p->mockAcceptEventRoutineActivated( mockRoutine_sp );
   ASSERT_EQ( DIA_SUCCESS, m_routineCtrlManager_p->addRoutine( mockRoutine_sp ) );

   // simulate SessionChange
   EXPECT_CALL( *mockRoutine_sp, stop( _ ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mockRoutine_sp, getStartIsPending() ).WillOnce( Return( false ) );
   EXPECT_CALL( *mockRoutine_sp, getStopIsPending() ).WillOnce( Return( false ) );
   EXPECT_CALL( *mockRoutine_sp, setStopIsPending( true ) ).Times( 1 );

   routineCtrlManagerAdapter_p->vOnSessionChanged( engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, engine::defsUds::DIA_C_U8_UDS_SESSION_EXTENDED ); // SESSION_EXTENDED => SESSION_PROGRAMMING
   routineCtrlManagerAdapter_p->mockAcceptEventTerminateAllRoutines();

   // simulate Answer from rbdiag

   EXPECT_CALL( *mockRoutine_sp, isResultReady() ).WillOnce( Return( true ) );
   EXPECT_CALL( *mockRoutine_sp, getErrorCode() ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mockRoutine_sp, getStartIsPending() ).WillOnce( Return( false ) );
   EXPECT_CALL( *mockRoutine_sp, getStopIsPending() ).WillOnce( Return( true ) );
   EXPECT_CALL( *mockRoutine_sp, setStopIsPending( false ) ).Times( 1 );

   // in principle here comes a call of vFsmStopNextRoutine but it is not relevant for the test
   UID* uid_p { new UID( mockRoutine_sp->getUid() ) };

   // simulate evRoutineUpdate
   routineCtrlManagerAdapter_p->mock_vFsmRoutineUpdate( uid_p );

   // simulate evRoutineDeactivated
   routineCtrlManagerAdapter_p->mock_vFsmRemoveRoutine( nullptr );

   EXPECT_EQ( RoutineStatus::ABORTED, routineStatus );

   // cleanup
   engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTRoutineCtrlManager, onSessionChanged_routineActiveAsynchronouslyStop )
{
   dontUseMockSingleton();

   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   static RoutineStatus routineStatus { RoutineStatus::UNKNOWN };
   static bool          isRoutineResultReady { false };

   routineStatus = RoutineStatus::IN_PROGRESS;

   EXPECT_CALL( *mockRoutine_sp, getStatus() ).WillRepeatedly( []()
         {
            DIA_TR_LAMBDA_INF( "Call of getStatus, returning %u", routineStatus );

            return routineStatus;
         } );

   EXPECT_CALL( *mockRoutine_sp, isResultReady() ).WillRepeatedly( []()
         {
            DIA_TR_LAMBDA_INF( "Call of isResultReady, returning %u", isRoutineResultReady );

            return isRoutineResultReady;
         } );

   EXPECT_CALL( *mockRoutine_sp, setStatus( _ ) ).WillRepeatedly( [](RoutineStatus f_value)
         {
            DIA_TR_LAMBDA_INF( "Set RoutineStatus to %u", f_value );
            routineStatus = f_value;
         } );
   EXPECT_CALL( *mockRoutine_sp, isSubfunctionStopSupported() ).WillRepeatedly( Return( true ) );

   ASSERT_EQ( DIA_SUCCESS, m_routineCtrlManager_p->addRoutine( mockRoutine_sp ) );

   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );

   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );
   routineCtrlManagerAdapter_p->mockAcceptEventRoutineActivated( mockRoutine_sp );

   IMockRoutineControlListener listener;

   EXPECT_CALL( listener, vOnRoutineUpdate( An<Routine&>() ) ).Times( 0 );
   EXPECT_CALL( *mockRoutine_sp, stop( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   m_routineCtrlManager_p->vOnSessionChanged( engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, engine::defsUds::DIA_C_U8_UDS_SESSION_EXTENDED ); // SESSION_EXTENDED => SESSION_PROGRAMMING

   EXPECT_EQ( RoutineStatus::IN_PROGRESS, routineStatus );

   isRoutineResultReady = true;
   routineStatus        = RoutineStatus::ABORTED;
   m_routineCtrlManager_p->vOnRoutineUpdate( *mockRoutine_sp );

   EXPECT_EQ( RoutineStatus::ABORTED, routineStatus );

   // cleanup
   engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTRoutineCtrlManager, onRoutineUpdate_StartIsPending )
{
   dontUseMockSingleton();

   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   static RoutineStatus s_routineStatus { RoutineStatus::UNKNOWN };
   static bool          s_isRoutineResultReady { true };
   static tDiaResult    s_routineErrorCode { DIA_SUCCESS };

   EXPECT_CALL( *mockRoutine_sp, isResultReady() ).WillRepeatedly( []()
         {
            DIA_TR_LAMBDA_INF( "Call of isResultReady, returning %u", s_isRoutineResultReady );

            return s_isRoutineResultReady;
         } );

   EXPECT_CALL( *mockRoutine_sp, setStatus( _ ) ).WillRepeatedly( [](RoutineStatus newStatus)
         {
            DIA_TR_LAMBDA_INF( "Call of setStatus(%u)", newStatus );
            s_routineStatus = newStatus;
         } );

   EXPECT_CALL( *mockRoutine_sp, getStatus() ).WillRepeatedly( []()
         {
            DIA_TR_LAMBDA_INF( "Call of getStatus, returning %u", s_routineStatus );

            return s_routineStatus;
         } );

   EXPECT_CALL( *mockRoutine_sp, getErrorCode() ).WillRepeatedly( []()
         {
            DIA_TR_LAMBDA_INF( "Call of getErrorCode, returning %u", s_routineErrorCode );

            return s_routineErrorCode;
         } );

   EXPECT_CALL( *mockRoutine_sp, isSubfunctionStopSupported() ).WillRepeatedly( Return( true ) );

   mockRoutine_sp->setStartIsPending( true );

   ASSERT_EQ( DIA_SUCCESS, m_routineCtrlManager_p->addRoutine( mockRoutine_sp ) );

   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   m_routineCtrlManager_p->vOnRoutineUpdate( *mockRoutine_sp );

   // cleanup
   engine::releaseInstanceOfEngineManager();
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

   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );

   std::shared_ptr<MockRoutine> mockRoutine1_sp { std::make_shared<MockRoutine>( "MockRoutine1", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::shared_ptr<MockRoutine> mockRoutine2_sp { std::make_shared<MockRoutine>( "MockRoutine2", 0x4567U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   static RoutineStatus routineStatus1 { RoutineStatus::UNKNOWN };
   static RoutineStatus routineStatus2 { RoutineStatus::UNKNOWN };

   routineStatus1 = RoutineStatus::IN_PROGRESS;
   routineStatus2 = RoutineStatus::IN_PROGRESS;

   EXPECT_CALL( *mockRoutine1_sp, getStatus() ).WillRepeatedly( Return( routineStatus1 ) );
   EXPECT_CALL( *mockRoutine1_sp, setStatus( _ ) ).WillRepeatedly( ( [](RoutineStatus f_value)
         {
            DIA_TR_LAMBDA_INF( "Set RoutineStatus1 to %u", f_value );
            routineStatus1 = f_value;
         } ) );

   EXPECT_CALL( *mockRoutine2_sp, getStatus() ).WillRepeatedly( Return( routineStatus2 ) );
   EXPECT_CALL( *mockRoutine2_sp, setStatus( _ ) ).WillRepeatedly( ( [](RoutineStatus f_value)
         {
            DIA_TR_LAMBDA_INF( "Set RoutineStatus2 to %u", f_value );
            routineStatus2 = f_value;
         } ) );
   EXPECT_CALL( *mockRoutine1_sp, isSubfunctionStopSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockRoutine2_sp, isSubfunctionStopSupported() ).WillRepeatedly( Return( true ) );

   EXPECT_CALL( *mockRoutine1_sp, isResultReady() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockRoutine2_sp, isResultReady() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockRoutine1_sp, getErrorCode() ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mockRoutine2_sp, getErrorCode() ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mockRoutine1_sp, getStartIsPending() ).WillOnce( Return( true ) );
   EXPECT_CALL( *mockRoutine2_sp, getStartIsPending() ).WillOnce( Return( true ) );
   EXPECT_CALL( *mockRoutine1_sp, setStartIsPending( _ ) );
   EXPECT_CALL( *mockRoutine2_sp, setStartIsPending( _ ) );
   EXPECT_CALL( *mockRoutine1_sp, getStopIsPending() ).WillRepeatedly( Return( false ) );
   EXPECT_CALL( *mockRoutine2_sp, getStopIsPending() ).WillRepeatedly( Return( false ) );

   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   ASSERT_EQ( DIA_SUCCESS, m_routineCtrlManager_p->addRoutine( mockRoutine1_sp ) );
   routineCtrlManagerAdapter_p->mockAcceptEventStartRoutine( nullptr );
   routineCtrlManagerAdapter_p->mockAcceptEventRoutineUpdate( mockRoutine1_sp->getUID() );
   routineCtrlManagerAdapter_p->mockAcceptEventRoutineActivated( mockRoutine1_sp );

   ASSERT_EQ( DIA_SUCCESS, m_routineCtrlManager_p->addRoutine( mockRoutine2_sp ) );
   routineCtrlManagerAdapter_p->mockAcceptEventStartRoutine( nullptr );
   routineCtrlManagerAdapter_p->mockAcceptEventRoutineUpdate( mockRoutine2_sp->getUID() );
   routineCtrlManagerAdapter_p->mockAcceptEventRoutineActivated( mockRoutine2_sp );

   // simulate SessionChange
   EXPECT_CALL( *mockRoutine1_sp, getStartIsPending() ).WillOnce( Return( false ) );
   EXPECT_CALL( *mockRoutine1_sp, getStopIsPending() ).WillOnce( Return( false ) );
   EXPECT_CALL( *mockRoutine1_sp, setStopIsPending( true ) ).Times( 1 );
   EXPECT_CALL( *mockRoutine1_sp, stop( _ ) ).WillOnce( Return( DIA_SUCCESS ) );

   m_routineCtrlManager_p->vOnSessionChanged( engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, engine::defsUds::DIA_C_U8_UDS_SESSION_EXTENDED ); // SESSION_EXTENDED => SESSION_PROGRAMMING
   routineCtrlManagerAdapter_p->mockAcceptEventTerminateAllRoutines();

   // simulate Answer from rbdiag

   EXPECT_CALL( *mockRoutine1_sp, isResultReady() ).WillOnce( Return( true ) );
   EXPECT_CALL( *mockRoutine1_sp, getErrorCode() ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mockRoutine1_sp, getStartIsPending() ).WillOnce( Return( false ) );
   EXPECT_CALL( *mockRoutine1_sp, getStopIsPending() ).WillOnce( Return( true ) );
   EXPECT_CALL( *mockRoutine1_sp, setStopIsPending( false ) ).Times( 1 );

   // in principle here comes a call of vFsmStopNextRoutine but it is not relevant for the test
   UID* uid_p { new UID( mockRoutine1_sp->getUid() ) };

   routineCtrlManagerAdapter_p->mock_vFsmRoutineUpdate( uid_p );

   // check the status of the routines
   EXPECT_EQ( RoutineStatus::IN_PROGRESS, routineStatus1 );
   EXPECT_EQ( RoutineStatus::IN_PROGRESS, routineStatus2 );

   // simulate evRoutineDeactivated
   routineCtrlManagerAdapter_p->mock_vFsmRemoveRoutine( nullptr );

   // simulate evCheckRoutines
   EXPECT_FALSE( routineCtrlManagerAdapter_p->mock_bFsmIsNoRoutineActive() );
   // in principle here comes a call of vFsmStopNextRoutine but it is not relevant for the test
   uid_p = new UID( mockRoutine2_sp->getUid() );

   EXPECT_CALL( *mockRoutine2_sp, isResultReady() ).WillOnce( Return( true ) );
   EXPECT_CALL( *mockRoutine2_sp, getErrorCode() ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mockRoutine2_sp, getStartIsPending() ).WillOnce( Return( false ) );
   EXPECT_CALL( *mockRoutine2_sp, getStopIsPending() ).WillOnce( Return( true ) );
   EXPECT_CALL( *mockRoutine2_sp, setStopIsPending( false ) ).Times( 1 );
   routineCtrlManagerAdapter_p->mock_vFsmRoutineUpdate( uid_p );

   // check the status of the routines
   EXPECT_EQ( RoutineStatus::ABORTED, routineStatus1 );
   EXPECT_EQ( RoutineStatus::IN_PROGRESS, routineStatus2 );

   // simulate evRoutineDeactivated
   routineCtrlManagerAdapter_p->mock_vFsmRemoveRoutine( nullptr );

   // check the status of the routines
   EXPECT_EQ( RoutineStatus::ABORTED, routineStatus1 );
   EXPECT_EQ( RoutineStatus::ABORTED, routineStatus2 );

   // cleanup
   engine::releaseInstanceOfEngineManager();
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

   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );

   std::shared_ptr<MockRoutine> mockRoutine1_sp { std::make_shared<MockRoutine>( "MockRoutine1", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::shared_ptr<MockRoutine> mockRoutine2_sp { std::make_shared<MockRoutine>( "MockRoutine2", 0x4567U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   static RoutineStatus routineStatus1 { RoutineStatus::UNKNOWN };
   static RoutineStatus routineStatus2 { RoutineStatus::UNKNOWN };

   routineStatus1 = RoutineStatus::IN_PROGRESS;
   routineStatus2 = RoutineStatus::IDLE;

   EXPECT_CALL( *mockRoutine1_sp, getStatus() ).WillRepeatedly( Return( routineStatus1 ) );
   EXPECT_CALL( *mockRoutine1_sp, setStatus( _ ) ).WillRepeatedly( ( [](RoutineStatus f_value)
         {
            DIA_TR_LAMBDA_INF( "Set RoutineStatus1 to %u", f_value );
            routineStatus1 = f_value;
         } ) );

   EXPECT_CALL( *mockRoutine2_sp, getStatus() ).WillRepeatedly( Return( routineStatus2 ) );
   EXPECT_CALL( *mockRoutine2_sp, setStatus( _ ) ).WillRepeatedly( ( [](RoutineStatus f_value)
         {
            DIA_TR_LAMBDA_INF( "Set RoutineStatus2 to %u", f_value );
            routineStatus2 = f_value;
         } ) );

   EXPECT_CALL( *mockRoutine1_sp, isSubfunctionStopSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockRoutine2_sp, isSubfunctionStopSupported() ).WillRepeatedly( Return( true ) );

   EXPECT_CALL( *mockRoutine1_sp, isResultReady() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockRoutine2_sp, isResultReady() ).WillRepeatedly( Return( true ) );

   EXPECT_CALL( *mockRoutine1_sp, getErrorCode() ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mockRoutine2_sp, getErrorCode() ).WillRepeatedly( Return( DIA_SUCCESS ) );

   EXPECT_CALL( *mockRoutine1_sp, getStartIsPending() ).WillOnce( Return( true ) );
   EXPECT_CALL( *mockRoutine2_sp, getStartIsPending() ).WillOnce( Return( true ) );

   EXPECT_CALL( *mockRoutine1_sp, setStartIsPending( _ ) );
   EXPECT_CALL( *mockRoutine2_sp, setStartIsPending( _ ) );

   EXPECT_CALL( *mockRoutine1_sp, getStopIsPending() ).WillRepeatedly( Return( false ) );
   EXPECT_CALL( *mockRoutine2_sp, getStopIsPending() ).WillRepeatedly( Return( false ) );

   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   ASSERT_EQ( DIA_SUCCESS, m_routineCtrlManager_p->addRoutine( mockRoutine1_sp ) );
   routineCtrlManagerAdapter_p->mockAcceptEventStartRoutine( nullptr );
   routineCtrlManagerAdapter_p->mockAcceptEventRoutineUpdate( mockRoutine1_sp->getUID() );
   routineCtrlManagerAdapter_p->mockAcceptEventRoutineActivated( mockRoutine1_sp );

   ASSERT_EQ( DIA_SUCCESS, m_routineCtrlManager_p->addRoutine( mockRoutine2_sp ) );
   routineCtrlManagerAdapter_p->mockAcceptEventStartRoutine( nullptr );
   routineCtrlManagerAdapter_p->mockAcceptEventRoutineUpdate( mockRoutine2_sp->getUID() );
   routineCtrlManagerAdapter_p->mockAcceptEventRoutineActivated( mockRoutine2_sp );

   // simulate SessionChange

   IMockRoutineControlListener listener;

   EXPECT_CALL( listener, vOnRoutineUpdate( An<Routine&>() ) ).Times( 0 );
   EXPECT_CALL( *mockRoutine1_sp, stop( _ ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mockRoutine2_sp, stop( _ ) ).Times( 0 );

   EXPECT_CALL( *mockRoutine1_sp, getStartIsPending() ).WillOnce( Return( false ) );
   EXPECT_CALL( *mockRoutine2_sp, getStartIsPending() ).WillOnce( Return( false ) ).WillOnce( Return( false ) );

   EXPECT_CALL( *mockRoutine1_sp, getStopIsPending() ).WillOnce( Return( false ) );
   EXPECT_CALL( *mockRoutine1_sp, setStopIsPending( true ) );

   routineCtrlManagerAdapter_p->vOnSessionChanged( engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, engine::defsUds::DIA_C_U8_UDS_SESSION_EXTENDED ); // SESSION_EXTENDED => SESSION_PROGRAMMING
   routineCtrlManagerAdapter_p->mockAcceptEventTerminateAllRoutines();

   // simulate Answer from rbdiag

   EXPECT_CALL( *mockRoutine1_sp, isResultReady() ).WillOnce( Return( true ) );
   EXPECT_CALL( *mockRoutine1_sp, getErrorCode() ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mockRoutine1_sp, getStartIsPending() ).WillOnce( Return( false ) );
   EXPECT_CALL( *mockRoutine1_sp, getStopIsPending() ).WillOnce( Return( true ) );
   EXPECT_CALL( *mockRoutine1_sp, setStopIsPending( false ) ).Times( 1 );

   UID* uid_p { new UID( mockRoutine1_sp->getUid() ) };

   routineCtrlManagerAdapter_p->mock_vFsmRoutineUpdate( uid_p );

   // check the status of the routines
   EXPECT_EQ( RoutineStatus::IN_PROGRESS, routineStatus1 );
   EXPECT_EQ( RoutineStatus::IDLE, routineStatus2 );

   // simulate evRoutineDeactivated
   routineCtrlManagerAdapter_p->mock_vFsmRemoveRoutine( nullptr );

   EXPECT_EQ( RoutineStatus::ABORTED, routineStatus1 );
   EXPECT_EQ( RoutineStatus::IDLE, routineStatus2 );

   // cleanup
   engine::releaseInstanceOfEngineManager();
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
   m_routineCtrlManager_p->RoutineCtrlManager::vOnRoutineCanceled( *pRoutine );

   (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( &listener );
   (void) ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IRoutineControlListener, IRoutineControlNotifier>( static_cast<IRoutineControlNotifier*>( &notifier ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    vOnRoutineCanceled_no_listener
///
/// Expected result:
///    Should not call vOnRoutineCanceled
TEST_F( dia_UTRoutineCtrlManager, vOnRoutineCanceled_no_listener )
{
   auto                        routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   IMockRoutineControlListener listener;

   EXPECT_CALL( listener, vOnRoutineCanceled( An<Routine&>() ) ).Times( 0 );
   m_routineCtrlManager_p->RoutineCtrlManager::vOnRoutineCanceled( *routine_sp );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManager, vOnRoutineCanceled_currentToBeStartedRoutineDelayed )
{
   auto routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   // prepare
   static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p )->set_m_currentToBeStartedRoutineDelayed( true );

   IMockRoutineControlListener listener;

   EXPECT_CALL( listener, vOnRoutineCanceled( An<Routine&>() ) ).Times( 0 );
   m_routineCtrlManager_p->RoutineCtrlManager::vOnRoutineCanceled( *routine_sp );

   // cleanup
   static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p )->set_m_currentToBeStartedRoutineDelayed( false );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    addRoutineControl
///
/// Expected result:
///    function called, routine is added, code coverage increased
TEST_F( dia_UTRoutineCtrlManager, addRoutineControl )
{
   RoutineCtrlManager* routineCtrlManager_p { getInstanceOfRoutineControlManager() };

   EXPECT_EQ( 0U, routineCtrlManager_p->numberOfRoutines() );

   dia::routines::addRoutineControl<dia::routines::MockRoutine>( "MockRoutine", 0x0111U, RoutineMonitoringMode::NOT_SUPPORTED );

   EXPECT_EQ( 1U, routineCtrlManager_p->numberOfRoutines() );

   // re addition of same routine
   dia::routines::addRoutineControl<dia::routines::MockRoutine>( "MockRoutine", 0x0111U, RoutineMonitoringMode::NOT_SUPPORTED );

   // no addition should take place size remains 1
   EXPECT_EQ( 1U, routineCtrlManager_p->numberOfRoutines() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTRoutineCtrlManager, addRoutineControl_nullptr )
{
   MockRoutineCtrlManager::s_settings.m_useMockSingleton         = true;
   MockRoutineCtrlManager::s_settings.m_preventSingletonCreation = true;
   RoutineCtrlManager* routineCtrlManager_p { getInstanceOfRoutineControlManager() };

   ASSERT_EQ( nullptr, routineCtrlManager_p );
   dia::routines::addRoutineControl<dia::routines::MockRoutine>( "MockRoutine", 0x0111U, RoutineMonitoringMode::NOT_SUPPORTED );
   MockRoutineCtrlManager::s_settings.m_preventSingletonCreation = false;
   routineCtrlManager_p                                          = getInstanceOfRoutineControlManager();
   ASSERT_NE( nullptr, routineCtrlManager_p );
   EXPECT_EQ( 0U, routineCtrlManager_p->numberOfRoutines() );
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

   ASSERT_NE( nullptr, pMockRoutine );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IRoutineControlListener, IRoutineControlNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IRoutineControlListener>( this ) );

   EXPECT_EQ( DIA_SUCCESS, m_routineCtrlManager_p->requestRoutineResult( 0x00U, resultVec ) );
   EXPECT_EQ( DIA_SUCCESS, m_routineCtrlManager_p->queryRoutineByUdsRoutineID( 0x00U, pRoutine ) );
   m_routineCtrlManager_p->vOnSessionChanged( 0x00U, 0x00U );
   RoutineMap = m_routineCtrlManager_p->getRoutines();

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IRoutineControlListener>( this ) );

   dia::routines::addRoutineControl<dia::routines::MockRoutine>( nullptr, 0x0111U, RoutineMonitoringMode::NOT_SUPPORTED );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Verify that requestRoutineResult fails when no routine was added before
///
/// Expected result:
///    Return DIA_E_NOT_FOUND
TEST_F( dia_UTRoutineCtrlManager, RequestRoutineResult_RoutineNotFound )
{
   UID                  uid { 0x2505U }; // arbitrary UID
   std::vector<uint8_t> results;

   EXPECT_EQ( 0U, m_routineCtrlManager_p->numberOfRoutines() );
   EXPECT_EQ( DIA_E_NOT_FOUND, m_routineCtrlManager_p->RoutineCtrlManager::requestRoutineResult( uid, results ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test successful execution of requestRoutineResult
///
/// Expected result:
///    Call requestResult, return DIA_SUCCESS and results in output parameter
TEST_F( dia_UTRoutineCtrlManager, RequestRoutineResult_Successful )
{
   auto routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, routine_sp );
   UID                  uid { routine_sp->getUID() };
   std::vector<uint8_t> results;
   std::vector<uint8_t> mockRetVals;

   mockRetVals.push_back( 0xAAU );
   mockRetVals.push_back( 0x55U );
   mockRetVals.push_back( 0xFFU );

   EXPECT_CALL( *routine_sp, requestResult( An<std::vector<uint8_t>&>() ) )
   .Times( 1 )
   .WillOnce( DoAll( SetArgReferee<0>( mockRetVals ), Return( DIA_SUCCESS ) ) );

   (void) m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( routine_sp );
   EXPECT_EQ( DIA_SUCCESS, m_routineCtrlManager_p->RoutineCtrlManager::requestRoutineResult( uid, results ) );

   for( size_t i = 0U; i < results.size(); ++i )
   {
      EXPECT_EQ( mockRetVals[i], results[i] );
   }

   m_routineCtrlManager_p->RoutineCtrlManager::vOnRoutineUpdate( *routine_sp );
   EXPECT_EQ( DIA_SUCCESS, m_routineCtrlManager_p->RoutineCtrlManager::removeRoutine( routine_sp->getUID() ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test successful execution of queryRoutineByUdsRoutineID
///
/// Expected result:
///    Return DIA_SUCCESS and routine in output parameter
TEST_F( dia_UTRoutineCtrlManager, QueryRoutineByUdsRoutineID_Successful )
{
   auto                     routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::shared_ptr<Routine> pQueryRoutine { nullptr };

   ASSERT_NE( nullptr, routine_sp );
   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( routine_sp );
   EXPECT_EQ( DIA_SUCCESS, m_routineCtrlManager_p->RoutineCtrlManager::queryRoutineByUdsRoutineID( 0x123U, pQueryRoutine ) );
   EXPECT_EQ( routine_sp, pQueryRoutine );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Verify that queryRoutineByUdsRoutineID fails when no routine was found
///
/// Expected result:
///    Return DIA_E_NOT_FOUND
TEST_F( dia_UTRoutineCtrlManager, QueryRoutineByUdsRoutineID_NoRoutineFound )
{
   auto                     routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::shared_ptr<Routine> pQueryRoutine { nullptr };
   uint16_t                 uid { 0x2505U };           // arbitrary UID

   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( routine_sp );
   EXPECT_EQ( DIA_E_NOT_FOUND, m_routineCtrlManager_p->RoutineCtrlManager::queryRoutineByUdsRoutineID( uid, pQueryRoutine ) );
   EXPECT_EQ( nullptr, pQueryRoutine );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTRoutineCtrlManager, vFsmCollectRoutines_IN_PROGRESS )
{
   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   EXPECT_CALL( *mockRoutine_sp, getStatus() ).WillRepeatedly( Return( RoutineStatus::IN_PROGRESS ) );
   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine_sp );
   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   MockRoutineCtrlManager* mockRoutineCtrlManager_p { static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, mockRoutineCtrlManager_p );
   std::shared_ptr<engine::MockServiceAccessInfo> mockServiceAccessInfo_sp { std::make_shared<engine::MockServiceAccessInfo>() };

   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );
   EXPECT_CALL( *mockRoutine_sp, isSubfunctionStopSupported() ).Times( 2 ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockServiceAccessInfo_sp, getSecurityAccessConfigured() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( m_mockEngineServerConfiguration, getServiceConfiguration( _, _, _ ) ).WillRepeatedly( Return( mockServiceAccessInfo_sp ) );

   // test
   mockRoutineCtrlManager_p->mock_vFsmCollectRoutines( nullptr );

   // cleanup
   mockEngineManager_p = nullptr;
   engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTRoutineCtrlManager, vFsmCollectRoutines_ABORTED )
{
   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   EXPECT_CALL( *mockRoutine_sp, getStatus() ).WillRepeatedly( Return( RoutineStatus::ABORTED ) );
   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine_sp );
   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   MockRoutineCtrlManager* mockRoutineCtrlManager_p { static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, mockRoutineCtrlManager_p );
   std::shared_ptr<engine::MockServiceAccessInfo> mockServiceAccessInfo_sp { std::make_shared<engine::MockServiceAccessInfo>() };

   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );
   EXPECT_CALL( *mockRoutine_sp, isSubfunctionStopSupported() ).Times( 0 );

   // test
   mockRoutineCtrlManager_p->mock_vFsmCollectRoutines( nullptr );

   // cleanup
   mockEngineManager_p = nullptr;
   engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTRoutineCtrlManager, vFsmCollectRoutines_TIMED_OUT )
{
   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   EXPECT_CALL( *mockRoutine_sp, getStatus() ).WillRepeatedly( Return( RoutineStatus::TIMED_OUT ) );
   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine_sp );
   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   MockRoutineCtrlManager* mockRoutineCtrlManager_p { static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, mockRoutineCtrlManager_p );
   std::shared_ptr<engine::MockServiceAccessInfo> mockServiceAccessInfo_sp { std::make_shared<engine::MockServiceAccessInfo>() };

   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );
   EXPECT_CALL( *mockRoutine_sp, isSubfunctionStopSupported() ).Times( 0 );

   // test
   mockRoutineCtrlManager_p->mock_vFsmCollectRoutines( nullptr );

   // cleanup
   mockEngineManager_p = nullptr;
   engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTRoutineCtrlManager, vFsmCollectRoutines_UNKNOWN )
{
   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   mockRoutine_sp->mock_setStatus( RoutineStatus::UNKNOWN );
   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine_sp );
   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   MockRoutineCtrlManager* mockRoutineCtrlManager_p { static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, mockRoutineCtrlManager_p );
   std::shared_ptr<engine::MockServiceAccessInfo> mockServiceAccessInfo_sp { std::make_shared<engine::MockServiceAccessInfo>() };

   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );

   EXPECT_CALL( *mockServiceAccessInfo_sp, getSecurityAccessConfigured() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( m_mockEngineServerConfiguration, getServiceConfiguration( _, _, _ ) ).WillRepeatedly( Return( mockServiceAccessInfo_sp ) );

   // test
   mockRoutineCtrlManager_p->mock_vFsmCollectRoutines( nullptr );

   // cleanup
   mockEngineManager_p = nullptr;
   engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTRoutineCtrlManager, vFsmCollectRoutines_stopReturnsError )
{
   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   EXPECT_CALL( *mockRoutine_sp, getStatus() ).WillRepeatedly( Return( RoutineStatus::IN_PROGRESS ) );

   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine_sp );
   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   MockRoutineCtrlManager* mockRoutineCtrlManager_p { static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, mockRoutineCtrlManager_p );
   std::shared_ptr<engine::MockServiceAccessInfo> mockServiceAccessInfo_sp { std::make_shared<engine::MockServiceAccessInfo>() };

   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );
   EXPECT_CALL( *mockRoutine_sp, isSubfunctionStopSupported() ).Times( 2 ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockServiceAccessInfo_sp, getSecurityAccessConfigured() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( m_mockEngineServerConfiguration, getServiceConfiguration( _, _, _ ) ).WillRepeatedly( Return( mockServiceAccessInfo_sp ) );

   // test
   mockRoutineCtrlManager_p->mock_vFsmCollectRoutines( nullptr );

   // cleanup
   mockEngineManager_p = nullptr;
   engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTRoutineCtrlManager, vFsmCollectRoutines_isResultReadyReturnsError )
{
   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   EXPECT_CALL( *mockRoutine_sp, getStatus() ).WillRepeatedly( Return( RoutineStatus::IN_PROGRESS ) );

   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine_sp );
   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   MockRoutineCtrlManager* mockRoutineCtrlManager_p { static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, mockRoutineCtrlManager_p );
   std::shared_ptr<engine::MockServiceAccessInfo> mockServiceAccessInfo_sp { std::make_shared<engine::MockServiceAccessInfo>() };

   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );
   EXPECT_CALL( *mockRoutine_sp, isSubfunctionStopSupported() ).Times( 2 ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockServiceAccessInfo_sp, getSecurityAccessConfigured() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( m_mockEngineServerConfiguration, getServiceConfiguration( _, _, _ ) ).WillRepeatedly( Return( mockServiceAccessInfo_sp ) );

   // test
   mockRoutineCtrlManager_p->mock_vFsmCollectRoutines( nullptr );

   // cleanup
   mockEngineManager_p = nullptr;
   engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTRoutineCtrlManager, vFsmCollectRoutines_getServiceConfigurationReturnsNullptr )
{
   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   EXPECT_CALL( *mockRoutine_sp, getStatus() ).WillRepeatedly( Return( RoutineStatus::IN_PROGRESS ) );

   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine_sp );
   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };
   MockRoutineCtrlManager*    mockRoutineCtrlManager_p { static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, mockRoutineCtrlManager_p );
   ASSERT_NE( nullptr, mockEngineManager_p );
   std::shared_ptr<engine::MockServiceAccessInfo> mockServiceAccessInfo_sp { std::make_shared<engine::MockServiceAccessInfo>() };

   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );
   EXPECT_CALL( *mockRoutine_sp, isSubfunctionStopSupported() ).Times( 2 ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockServiceAccessInfo_sp, getSecurityAccessConfigured() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( m_mockEngineServerConfiguration, getServiceConfiguration( _, _, _ ) ).WillRepeatedly( Return( nullptr ) );

   // test
   mockRoutineCtrlManager_p->mock_vFsmCollectRoutines( nullptr );

   // cleanup
   mockEngineManager_p = nullptr;
   engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTRoutineCtrlManager, vFsmCollectRoutines_getSecurityAccessConfiguredReturnsFalse )
{
   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   EXPECT_CALL( *mockRoutine_sp, getStatus() ).WillRepeatedly( Return( RoutineStatus::IN_PROGRESS ) );

   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine_sp );
   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   MockRoutineCtrlManager* mockRoutineCtrlManager_p { static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, mockRoutineCtrlManager_p );
   std::shared_ptr<engine::MockServiceAccessInfo> mockServiceAccessInfo_sp { std::make_shared<engine::MockServiceAccessInfo>() };

   EXPECT_CALL( *mockRoutine_sp, isSubfunctionStopSupported() ).Times( 2 ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );
   EXPECT_CALL( *mockServiceAccessInfo_sp, getSecurityAccessConfigured() ).WillRepeatedly( Return( false ) );
   EXPECT_CALL( m_mockEngineServerConfiguration, getServiceConfiguration( _, _, _ ) ).WillRepeatedly( Return( mockServiceAccessInfo_sp ) );

   // test
   mockRoutineCtrlManager_p->mock_vFsmCollectRoutines( nullptr );

   // cleanup
   mockEngineManager_p = nullptr;
   engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTRoutineCtrlManager, vFsmCollectRoutines_ServiceAccessInfoSupportingStop )
{
   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   EXPECT_CALL( *mockRoutine_sp, getStatus() ).WillRepeatedly( Return( RoutineStatus::IN_PROGRESS ) );

   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine_sp );
   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   MockRoutineCtrlManager* mockRoutineCtrlManager_p { static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, mockRoutineCtrlManager_p );
   std::shared_ptr<engine::MockServiceAccessInfo> mockServiceAccessInfo_sp { std::make_shared<engine::MockServiceAccessInfo>() };

   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );
   EXPECT_CALL( *mockRoutine_sp, isSubfunctionStopSupported() ).Times( 2 ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockServiceAccessInfo_sp, getSecurityAccessConfigured() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( m_mockEngineServerConfiguration, getServiceConfiguration( _, _, _ ) ).WillRepeatedly( Return( mockServiceAccessInfo_sp ) );

   std::map<uint32_t, std::map<uint32_t, std::shared_ptr<engine::ServiceAccessInfo>>>& subFunctionRepo { m_mockEngineServerConfiguration.get_mSubFuncRep() };

   uint8_t const  sessionId { 1U };
   uint16_t const udsRoutineID { 0x0123U };
   uint8_t const  svcId { engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL };
   uint32_t const subFuncKey { ( static_cast<uint32_t>( svcId ) << 16U ) | static_cast<uint32_t>( udsRoutineID ) };

   subFunctionRepo[subFuncKey]            = std::map<uint32_t, std::shared_ptr<engine::ServiceAccessInfo>>();
   subFunctionRepo[subFuncKey][sessionId] = mockServiceAccessInfo_sp;

   // test
   mockRoutineCtrlManager_p->mock_vFsmCollectRoutines( nullptr );

   // cleanup
   mockEngineManager_p = nullptr;
   engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTRoutineCtrlManager, vFsmCollectRoutines_ServiceAccessInfoSupportingStopSecurityAccessNotConfigured )
{
   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   EXPECT_CALL( *mockRoutine_sp, getStatus() ).WillRepeatedly( Return( RoutineStatus::IN_PROGRESS ) );

   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine_sp );
   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   MockRoutineCtrlManager* mockRoutineCtrlManager_p { static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, mockRoutineCtrlManager_p );
   std::shared_ptr<engine::MockServiceAccessInfo> mockServiceAccessInfo_sp { std::make_shared<engine::MockServiceAccessInfo>() };

   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );
   EXPECT_CALL( *mockRoutine_sp, isSubfunctionStopSupported() ).Times( 2 ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockServiceAccessInfo_sp, getSecurityAccessConfigured() ).WillRepeatedly( Return( false ) );
   EXPECT_CALL( m_mockEngineServerConfiguration, getServiceConfiguration( _, _, _ ) ).WillRepeatedly( Return( mockServiceAccessInfo_sp ) );

   std::map<uint32_t, std::map<uint32_t, std::shared_ptr<engine::ServiceAccessInfo>>>& subFunctionRepo { m_mockEngineServerConfiguration.get_mSubFuncRep() };

   uint8_t const  sessionId { 1U };
   uint16_t const udsRoutineID { 0x0123U };
   uint8_t const  svcId { engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL };
   uint32_t const subFuncKey { ( static_cast<uint32_t>( svcId ) << 16U ) | static_cast<uint32_t>( udsRoutineID ) };

   subFunctionRepo[subFuncKey]            = std::map<uint32_t, std::shared_ptr<engine::ServiceAccessInfo>>();
   subFunctionRepo[subFuncKey][sessionId] = mockServiceAccessInfo_sp;

   // test
   mockRoutineCtrlManager_p->mock_vFsmCollectRoutines( nullptr );

   // cleanup
   mockEngineManager_p = nullptr;
   engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTRoutineCtrlManager, vFsmCollectRoutines_ServiceAccessInfoNotSupportingStop_subFuncKeyNotFound )
{
   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   mockRoutine_sp->mock_setStatus( RoutineStatus::IN_PROGRESS );
   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine_sp );
   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   MockRoutineCtrlManager* mockRoutineCtrlManager_p { static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, mockRoutineCtrlManager_p );
   std::shared_ptr<engine::MockServiceAccessInfo> mockServiceAccessInfo_sp { std::make_shared<engine::MockServiceAccessInfo>() };

   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );
   EXPECT_CALL( *mockServiceAccessInfo_sp, getSecurityAccessConfigured() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( m_mockEngineServerConfiguration, getServiceConfiguration( _, _, _ ) ).WillRepeatedly( Return( mockServiceAccessInfo_sp ) );

   // test
   mockRoutineCtrlManager_p->mock_vFsmCollectRoutines( nullptr );

   // cleanup
   mockEngineManager_p = nullptr;
   engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTRoutineCtrlManager, vFsmCollectRoutines_ServiceAccessInfoNotSupportingStop_SessionIdNotFound )
{
   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   mockRoutine_sp->mock_setStatus( RoutineStatus::IN_PROGRESS );
   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine_sp );
   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   MockRoutineCtrlManager* mockRoutineCtrlManager_p { static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, mockRoutineCtrlManager_p );
   std::shared_ptr<engine::MockServiceAccessInfo> mockServiceAccessInfo_sp { std::make_shared<engine::MockServiceAccessInfo>() };

   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );
   EXPECT_CALL( *mockServiceAccessInfo_sp, getSecurityAccessConfigured() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( m_mockEngineServerConfiguration, getServiceConfiguration( _, _, _ ) ).WillRepeatedly( Return( mockServiceAccessInfo_sp ) );

   std::map<uint32_t, std::map<uint32_t, std::shared_ptr<engine::ServiceAccessInfo>>>& subFunctionRepo { m_mockEngineServerConfiguration.get_mSubFuncRep() };

   uint8_t const  sessionId { 1U };
   uint16_t const udsRoutineID { 0x0123U };
   uint8_t const  svcId { engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL };
   uint32_t const subFuncKey { ( static_cast<uint32_t>( svcId ) << 16U ) | static_cast<uint32_t>( udsRoutineID ) };

   subFunctionRepo[subFuncKey]            = std::map<uint32_t, std::shared_ptr<engine::ServiceAccessInfo>>();
   subFunctionRepo[subFuncKey][sessionId] = mockServiceAccessInfo_sp;

   // test
   mockRoutineCtrlManager_p->mock_vFsmCollectRoutines( nullptr );

   // cleanup
   mockEngineManager_p = nullptr;
   engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTRoutineCtrlManager, vFsmCollectRoutines_ServiceAccessInfoIsNullptr )
{
   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   EXPECT_CALL( *mockRoutine_sp, getStatus() ).WillRepeatedly( Return( RoutineStatus::IN_PROGRESS ) );

   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine_sp );
   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   MockRoutineCtrlManager* mockRoutineCtrlManager_p { static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, mockRoutineCtrlManager_p );
   std::shared_ptr<engine::MockServiceAccessInfo> mockServiceAccessInfo_sp { std::make_shared<engine::MockServiceAccessInfo>() };

   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );
   EXPECT_CALL( *mockRoutine_sp, isSubfunctionStopSupported() ).Times( 2 ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockServiceAccessInfo_sp, getSecurityAccessConfigured() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( m_mockEngineServerConfiguration, getServiceConfiguration( _, _, _ ) ).WillRepeatedly( Return( mockServiceAccessInfo_sp ) );

   std::map<uint32_t, std::map<uint32_t, std::shared_ptr<engine::ServiceAccessInfo>>>& subFunctionRepo { m_mockEngineServerConfiguration.get_mSubFuncRep() };

   uint8_t const  sessionId { 1U };
   uint16_t const udsRoutineID { 0x0123U };
   uint8_t const  svcId { engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL };
   uint32_t const subFuncKey { ( static_cast<uint32_t>( svcId ) << 16U ) | static_cast<uint32_t>( udsRoutineID ) };

   subFunctionRepo[subFuncKey]            = std::map<uint32_t, std::shared_ptr<engine::ServiceAccessInfo>>();
   subFunctionRepo[subFuncKey][sessionId] = nullptr;

   // test
   mockRoutineCtrlManager_p->mock_vFsmCollectRoutines( nullptr );

   // cleanup
   mockEngineManager_p = nullptr;
   engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTRoutineCtrlManager, vFsmCollectRoutines_RoutineIsNullptr )
{
   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   EXPECT_CALL( *mockRoutine_sp, getStatus() ).WillRepeatedly( Return( RoutineStatus::IN_PROGRESS ) );

   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine_sp );
   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   MockRoutineCtrlManager* mockRoutineCtrlManager_p { static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, mockRoutineCtrlManager_p );
   std::shared_ptr<engine::MockServiceAccessInfo> mockServiceAccessInfo_sp { std::make_shared<engine::MockServiceAccessInfo>() };

   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );

   std::map<uint32_t, std::map<uint32_t, std::shared_ptr<engine::ServiceAccessInfo>>>& subFunctionRepo { m_mockEngineServerConfiguration.get_mSubFuncRep() };

   uint8_t const  sessionId { 1U };
   uint16_t const udsRoutineID { 0x0123U };
   uint8_t const  svcId { engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL };
   uint32_t const subFuncKey { ( static_cast<uint32_t>( svcId ) << 16U ) | static_cast<uint32_t>( udsRoutineID ) };

   subFunctionRepo[subFuncKey]            = std::map<uint32_t, std::shared_ptr<engine::ServiceAccessInfo>>();
   subFunctionRepo[subFuncKey][sessionId] = nullptr;

   dia::UID uid { ukernel::getHashCodeFromString( "MockRoutine" ) };

   mockRoutineCtrlManager_p->mock_setPluginRoutinePtr( uid, nullptr );

   // test
   static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p )->mock_vFsmCollectRoutines( nullptr );
//   m_routineCtrlManager_p->stopActiveRoutines( sessionId );

   // cleanup
   mockEngineManager_p = nullptr;
   engine::releaseInstanceOfEngineManager();
}


/// Description:
///    Test successfull execution of vFsmCollectRoutines
///
/// Expected result:
///    Function shall add active routines to map mActiveRoutines
TEST_F( dia_UTRoutineCtrlManager, vFsmCollectRoutines_Success )
{
   void*                        arg { nullptr };
   std::shared_ptr<MockRoutine> mockRoutine1_sp { std::make_shared<MockRoutine>( "MockRoutine1", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::shared_ptr<MockRoutine> mockRoutine2_sp { std::make_shared<MockRoutine>( "MockRoutine2", 0x0234U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::shared_ptr<MockRoutine> mockRoutine3_sp { std::make_shared<MockRoutine>( "MockRoutine3", 0x0345U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::shared_ptr<MockRoutine> mockRoutine4_sp { std::make_shared<MockRoutine>( "MockRoutine4", 0x0567U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine1_sp );
   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine2_sp );
   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine3_sp );
   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine4_sp );

   static RoutineStatus routineStatus1 { RoutineStatus::UNKNOWN };
   static RoutineStatus routineStatus2 { RoutineStatus::UNKNOWN };
   static RoutineStatus routineStatus3 { RoutineStatus::UNKNOWN };
   static RoutineStatus routineStatus4 { RoutineStatus::UNKNOWN };

   routineStatus1 = RoutineStatus::IDLE;
   routineStatus2 = RoutineStatus::IN_PROGRESS;
   routineStatus3 = RoutineStatus::ABORTED;
   routineStatus4 = RoutineStatus::TIMED_OUT;

   EXPECT_CALL( *mockRoutine1_sp, getStatus() ).WillRepeatedly( []()
         {
            DIA_TR_LAMBDA_INF( "Call of getStatus for mockRoutine1, returning %u", routineStatus1 );

            return routineStatus1;
         } );
   EXPECT_CALL( *mockRoutine2_sp, getStatus() ).WillRepeatedly( []()
         {
            DIA_TR_LAMBDA_INF( "Call of getStatus for mockRoutine2, returning %u", routineStatus2 );

            return routineStatus2;
         } );
   EXPECT_CALL( *mockRoutine3_sp, getStatus() ).WillRepeatedly( []()
         {
            DIA_TR_LAMBDA_INF( "Call of getStatus for mockRoutine3, returning %u", routineStatus3 );

            return routineStatus3;
         } );
   EXPECT_CALL( *mockRoutine4_sp, getStatus() ).WillRepeatedly( []()
         {
            DIA_TR_LAMBDA_INF( "Call of getStatus for mockRoutine4, returning %u", routineStatus4 );

            return routineStatus4;
         } );

   EXPECT_CALL( *mockRoutine1_sp, isSubfunctionStopSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockRoutine2_sp, isSubfunctionStopSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockRoutine3_sp, isSubfunctionStopSupported() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mockRoutine4_sp, isSubfunctionStopSupported() ).WillRepeatedly( Return( true ) );

   EXPECT_CALL( *mockRoutine1_sp, getStartIsPending() ).WillRepeatedly( Return( false ) );
   EXPECT_CALL( *mockRoutine2_sp, getStartIsPending() ).WillRepeatedly( Return( false ) );
   EXPECT_CALL( *mockRoutine3_sp, getStartIsPending() ).WillRepeatedly( Return( false ) );
   EXPECT_CALL( *mockRoutine4_sp, getStartIsPending() ).WillRepeatedly( Return( false ) );

   static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p )->setNewSessionId( 1U );

   std::shared_ptr<engine::MockServiceAccessInfo> mockServiceAccessInfo_sp { std::make_shared<engine::MockServiceAccessInfo>() };

   EXPECT_CALL( m_mockEngineServerConfiguration, getServiceConfiguration( _, _, _ ) ).WillRepeatedly( Return( mockServiceAccessInfo_sp ) );
   std::map<uint32_t, std::map<uint32_t, std::shared_ptr<engine::ServiceAccessInfo>>>& subFunctionRepo { m_mockEngineServerConfiguration.get_mSubFuncRep() };
   uint8_t const                                                                       sessionId { 1U };
   uint16_t const                                                                      udsRoutineID { 0x0234U };
   uint8_t const                                                                       svcId { engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL };
   uint32_t const                                                                      subFuncKey { ( static_cast<uint32_t>( svcId ) << 16U ) | static_cast<uint32_t>( udsRoutineID ) };

   subFunctionRepo[subFuncKey]            = std::map<uint32_t, std::shared_ptr<engine::ServiceAccessInfo>>();
   subFunctionRepo[subFuncKey][sessionId] = mockServiceAccessInfo_sp;

   EXPECT_CALL( *mockServiceAccessInfo_sp, getSecurityAccessConfigured() ).WillRepeatedly( Return( false ) );

   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );

   MockRoutineCtrlManager* mockRoutineCtrlManager_p { static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, mockRoutineCtrlManager_p );

   mockRoutineCtrlManager_p->mock_vFsmCollectRoutines( arg );

   std::map<UID, std::shared_ptr<Routine>> activeRoutines { mockRoutineCtrlManager_p->mock_getActiveRoutines() };

   EXPECT_EQ( activeRoutines[mockRoutine2_sp->getUID()], mockRoutine2_sp );
   EXPECT_NE( activeRoutines[mockRoutine3_sp->getUID()], mockRoutine3_sp );
   EXPECT_NE( activeRoutines[mockRoutine4_sp->getUID()], mockRoutine4_sp );
   EXPECT_NE( activeRoutines[mockRoutine1_sp->getUID()], mockRoutine1_sp );

   // cleanup
   engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTRoutineCtrlManager, vFsmStopNextRoutineStartIsPending )
{
   void*                        arg { nullptr };
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine_sp );

   EXPECT_CALL( *mockRoutine_sp, getStatus() ).Times( 1 ).WillOnce( Return( RoutineStatus::IN_PROGRESS ) );
   EXPECT_CALL( *mockRoutine_sp, isSubfunctionStopSupported() ).WillRepeatedly( Return( true ) );

   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );

   MockRoutineCtrlManager* mockRoutineCtrlManager_p { static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, mockRoutineCtrlManager_p );

   mockRoutineCtrlManager_p->mock_vFsmCollectRoutines( arg );

   EXPECT_CALL( *mockRoutine_sp, getStartIsPending() ).WillOnce( Return( true ) );

   mockRoutineCtrlManager_p->mock_vFsmStopNextRoutine( arg );

   // cleanup
   engine::releaseInstanceOfEngineManager();
}

TEST_F( dia_UTRoutineCtrlManager, vFsmStopNextRoutineStopIsPending )
{
   void*                        arg { nullptr };
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine_sp );

   EXPECT_CALL( *mockRoutine_sp, getStatus() ).Times( 1 ).WillOnce( Return( RoutineStatus::IN_PROGRESS ) );
   EXPECT_CALL( *mockRoutine_sp, isSubfunctionStopSupported() ).WillRepeatedly( Return( true ) );

   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );

   MockRoutineCtrlManager* mockRoutineCtrlManager_p { static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, mockRoutineCtrlManager_p );

   mockRoutineCtrlManager_p->mock_vFsmCollectRoutines( arg );

   EXPECT_CALL( *mockRoutine_sp, getStartIsPending() ).WillOnce( Return( false ) );
   EXPECT_CALL( *mockRoutine_sp, getStopIsPending() ).WillOnce( Return( true ) );

   mockRoutineCtrlManager_p->mock_vFsmStopNextRoutine( arg );

   // cleanup
   engine::releaseInstanceOfEngineManager();
}


/// Description:
///    Test successfull execution of vFsmStopNextRoutine
///
/// Expected result:
///    Active function shall have status COMPLETED_AND_NOK after call of vFsmStopNextRoutine
TEST_F( dia_UTRoutineCtrlManager, vFsmStopNextRoutine_Success )
{
   void*                        arg { nullptr };
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine_sp );

   EXPECT_CALL( *mockRoutine_sp, getStatus() ).Times( 1 ).WillOnce( Return( RoutineStatus::IN_PROGRESS ) );
   EXPECT_CALL( *mockRoutine_sp, isSubfunctionStopSupported() ).WillRepeatedly( Return( true ) );

   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );

   MockRoutineCtrlManager* mockRoutineCtrlManager_p { static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, mockRoutineCtrlManager_p );

   mockRoutineCtrlManager_p->mock_vFsmCollectRoutines( arg );

   EXPECT_CALL( *mockRoutine_sp, getStartIsPending() ).WillOnce( Return( false ) );
   EXPECT_CALL( *mockRoutine_sp, getStopIsPending() ).WillOnce( Return( false ) );
   EXPECT_CALL( *mockRoutine_sp, setStopIsPending( true ) ).Times( 1 );
   EXPECT_CALL( *mockRoutine_sp, stop( _ ) ).Times( 1 );

   mockRoutineCtrlManager_p->mock_vFsmStopNextRoutine( arg );

   // cleanup
   engine::releaseInstanceOfEngineManager();
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Verify that vFsmStopNextRoutine does not change the status of the routine when the result is not ready
///
/// Expected result:
///    Function status shall not be changed
TEST_F( dia_UTRoutineCtrlManager, vFsmStopNextRoutine_ResultNotReady )
{
   void* arg { nullptr };
   auto  mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_NE( nullptr, mockRoutine_sp );
   m_routineCtrlManager_p->RoutineCtrlManager::addRoutine( mockRoutine_sp );
   EXPECT_CALL( *mockRoutine_sp, getStatus() ).Times( 1 ).WillOnce( Return( RoutineStatus::IN_PROGRESS ) );
   EXPECT_CALL( *mockRoutine_sp, stop( _ ) ).Times( 1 ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mockRoutine_sp, isSubfunctionStopSupported() ).WillRepeatedly( Return( true ) );

   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( _, _ ) ).WillRepeatedly( Invoke( this, &dia_UTRoutineCtrlManager::fakeQueryEngineServer ) );

   MockRoutineCtrlManager* mockRoutineCtrlManager_p { static_cast<MockRoutineCtrlManager*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, mockRoutineCtrlManager_p );

   mockRoutineCtrlManager_p->mock_vFsmCollectRoutines( arg );

   EXPECT_CALL( *mockRoutine_sp, setStatus( _ ) ).Times( 0 );
   EXPECT_CALL( *mockRoutine_sp, getStartIsPending() ).Times( 1 ).WillOnce( Return( false ) );
   EXPECT_CALL( *mockRoutine_sp, getStopIsPending() ).Times( 1 ).WillOnce( Return( false ) );
   EXPECT_CALL( *mockRoutine_sp, setStopIsPending( true ) ).Times( 1 );

   mockRoutineCtrlManager_p->mock_vFsmStopNextRoutine( arg );

   // cleanup
   engine::releaseInstanceOfEngineManager();
}

/// Description:
///    Coverage of nullptr check of m_fsm_p
///
/// Expected result:
///    void method, therefore no check possible
TEST_F( dia_UTRoutineCtrlManager, test_initializeFailedFsmIsNotNull )
{
   m_routineCtrlManager_p->initialize();
   m_routineCtrlManager_p->initialize();
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManager, test_popCurrentActivatedRoutines_no_active_routines )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   EXPECT_EQ( nullptr, routineCtrlManagerAdapter_p->mock_popCurrentActivatedRoutines() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManager, test_popCurrentToBeRemovedRoutines_no_routines )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   EXPECT_EQ( nullptr, routineCtrlManagerAdapter_p->mock_popCurrentToBeRemovedRoutines() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManager, test_double_getInstance )
{
   auto routineCtrlManager_p { RoutineCtrlManager::getInstance() };

   EXPECT_NE( nullptr, routineCtrlManager_p );
   EXPECT_EQ( routineCtrlManager_p, RoutineCtrlManager::getInstance() );
   RoutineCtrlManager::deleteInstance();
   RoutineCtrlManager::deleteInstance();
}

// ------------------------------------------------------------------------------------------------

// test function vOnSessionChanged, where engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT == f_oldSessionId
// void function nothing cannot be tested. Only test coverage.
TEST_F( dia_UTRoutineCtrlManager, test_vOnSessionChanged_oldSessionIsDefault )
{
   m_routineCtrlManager_p->vOnSessionChanged( engine::defsUds::DIA_C_U8_UDS_SESSION_EXTENDED, engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManager, test_getMinBytes_routine_parameter_is_nullptr_return_0 )
{
   uint8_t subId { 1U };

   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   EXPECT_EQ( 0U, routineCtrlManagerAdapter_p->mock_getMinBytes( nullptr, subId ) );
}

// ------------------------------------------------------------------------------------------------

// only increase coverage for error case. void function cannot be tested.
TEST_F( dia_UTRoutineCtrlManager, test_vFsmAddRoutine_nothingToAdd )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   routineCtrlManagerAdapter_p->mock_vFsmAddRoutine( nullptr );
}

// ------------------------------------------------------------------------------------------------

// only increase coverage for error case. void function cannot be tested.
TEST_F( dia_UTRoutineCtrlManager, test_vFsmRemoveRoutine_nothingToRemove )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   routineCtrlManagerAdapter_p->mock_vFsmRemoveRoutine( nullptr );
}

// ------------------------------------------------------------------------------------------------

// increase coverage for vOnSessionChanged where fsm is nullptr.
// Since it is a void function no special test is possible
TEST_F( dia_UTRoutineCtrlManager, test_vOnSessionChanged_m_fsm_p_is_nullptr )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   routineCtrlManagerAdapter_p->setFsmToNullptr();

   routineCtrlManagerAdapter_p->vOnSessionChanged( engine::defsUds::DIA_C_U8_UDS_SESSION_EXTENDED, engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING );
}

// ------------------------------------------------------------------------------------------------

// increase coverage for onRoutineTimeout where fsm is nullptr.
TEST_F( dia_UTRoutineCtrlManager, test_onRoutineTimeout_m_fsm_p_is_nullptr )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   routineCtrlManagerAdapter_p->setFsmToNullptr();
   EXPECT_EQ( DIA_E_INVALID_POINTER, routineCtrlManagerAdapter_p->mock_onRoutineTimeout( 0U ) );
}

// ------------------------------------------------------------------------------------------------

// increase coverage for vFsmStopNextRoutine where getStartIsPending is true.
TEST_F( dia_UTRoutineCtrlManager, test_vFsmStopNextRoutine_getStartIsPending_true )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   std::shared_ptr<MockRoutine> routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::shared_ptr<MockRoutine> routine2_sp { std::make_shared<MockRoutine>( "MockRoutine2", 0x1234U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   routineCtrlManagerAdapter_p->addToActiveRoutines( 0U, routine_sp );
   routineCtrlManagerAdapter_p->addToActiveRoutines( 1U, routine2_sp );

   routine_sp->setStartIsPending( true );

   routineCtrlManagerAdapter_p->mock_vFsmStopNextRoutine( nullptr );
}

// ------------------------------------------------------------------------------------------------

// increase coverage for vFsmStopNextRoutine where getStopIsPending is true.
TEST_F( dia_UTRoutineCtrlManager, test_vFsmStopNextRoutine_getStopIsPending_true )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   std::shared_ptr<MockRoutine> routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::shared_ptr<MockRoutine> routine2_sp { std::make_shared<MockRoutine>( "MockRoutine2", 0x1234U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   routineCtrlManagerAdapter_p->addToActiveRoutines( 0U, routine_sp );
   routineCtrlManagerAdapter_p->addToActiveRoutines( 1U, routine2_sp );

   routine_sp->setStartIsPending( false );
   routine_sp->setStopIsPending( true );

   routineCtrlManagerAdapter_p->mock_vFsmStopNextRoutine( nullptr );
}

// ------------------------------------------------------------------------------------------------

// increase coverage for vFsmStopNextRoutine where stop returns DIA_FAILED.
TEST_F( dia_UTRoutineCtrlManager, test_vFsmStopNextRoutine_stop_FAILED )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   std::shared_ptr<MockRoutine> routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::shared_ptr<MockRoutine> routine2_sp { std::make_shared<MockRoutine>( "MockRoutine2", 0x1234U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   routineCtrlManagerAdapter_p->addToActiveRoutines( 0U, routine_sp );
   routineCtrlManagerAdapter_p->addToActiveRoutines( 1U, routine2_sp );

   routine_sp->setStartIsPending( false );
   routine_sp->setStopIsPending( false );
   EXPECT_CALL( *routine_sp, stop( _ ) ).WillOnce( Return( DIA_FAILED ) );

   routineCtrlManagerAdapter_p->mock_vFsmStopNextRoutine( nullptr );
}

// ------------------------------------------------------------------------------------------------

// increase coverage for vFsmRemoveRoutine where one of the routines is nullptr and the other is not existing
TEST_F( dia_UTRoutineCtrlManager, test_vFsmRemoveRoutine_nullptr_routine )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   routineCtrlManagerAdapter_p->setFsmToNullptr();
   std::shared_ptr<MockRoutine> routine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::shared_ptr<MockRoutine> routine2_sp { std::make_shared<MockRoutine>( "MockRoutine2", 0x1234U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   routineCtrlManagerAdapter_p->addToActiveRoutines( 10U, routine_sp );
   // add non-existing routine
   routineCtrlManagerAdapter_p->addToCurrentToBeRemovedRoutines( routine2_sp );
   // add nullptr routine
   routineCtrlManagerAdapter_p->addToCurrentToBeRemovedRoutines( nullptr );

   routineCtrlManagerAdapter_p->mock_vFsmRemoveRoutine( nullptr );
   routineCtrlManagerAdapter_p->mock_vFsmRemoveRoutine( nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManager, test_vFsmStartRoutineLogicalError )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );
   routineCtrlManagerAdapter_p->mock_vFsmStartRoutine( nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManager, test_vFsmStartRoutineErrorStartRoutine )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   // generate a start routine message for routine identifier 0x1234
   constexpr uint8_t                    startRoutine { 0x01U };
   std::vector<uint8_t>                 buffer { engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, startRoutine, 0x12U, 0x34U };
   std::shared_ptr<ukernel::ByteBuffer> buffer_sp { std::make_shared<ukernel::ByteBuffer>( buffer ) };
   std::shared_ptr<ukernel::Message>    message_sp { std::make_shared<ukernel::Message>( buffer_sp ) };

   // prepare
   std::shared_ptr<StartRoutineContainer> currentToBeStartedRoutineContainer_sp { std::make_shared<StartRoutineContainer>() };

   currentToBeStartedRoutineContainer_sp->routine_sp = mockRoutine_sp;
   currentToBeStartedRoutineContainer_sp->message_sp = message_sp;
   routineCtrlManagerAdapter_p->mock_setCurrentToBeStartedRoutineContainer( currentToBeStartedRoutineContainer_sp );

   EXPECT_CALL( *mockRoutine_sp, start( _, _, _ ) ).WillOnce( Return( DIA_FAILED ) );
   EXPECT_CALL( *mockRoutine_sp, setStatus( RoutineStatus::IN_PROGRESS ) ).Times( 1 );
   EXPECT_CALL( *mockRoutine_sp, setStartIsPending( true ) ).Times( 1 );

   EXPECT_CALL( *mockRoutine_sp, setStatus( RoutineStatus::ABORTED ) ).Times( 1 );
   EXPECT_CALL( *mockRoutine_sp, setStartIsPending( false ) ).Times( 1 );

   // test
   routineCtrlManagerAdapter_p->mock_vFsmStartRoutine( nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManager, test_vFsmStartRoutine )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   // generate a start routine message for routine identifier 0x1234
   constexpr uint8_t                    startRoutine { 0x01U };
   std::vector<uint8_t>                 buffer { engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, startRoutine, 0x12U, 0x34U };
   std::shared_ptr<ukernel::ByteBuffer> buffer_sp { std::make_shared<ukernel::ByteBuffer>( buffer ) };
   std::shared_ptr<ukernel::Message>    message_sp { std::make_shared<ukernel::Message>( buffer_sp ) };

   // prepare
   std::shared_ptr<StartRoutineContainer> currentToBeStartedRoutineContainer_sp { std::make_shared<StartRoutineContainer>() };

   currentToBeStartedRoutineContainer_sp->routine_sp = mockRoutine_sp;
   currentToBeStartedRoutineContainer_sp->message_sp = message_sp;
   routineCtrlManagerAdapter_p->mock_setCurrentToBeStartedRoutineContainer( currentToBeStartedRoutineContainer_sp );

   EXPECT_CALL( *mockRoutine_sp, start( _, _, _ ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mockRoutine_sp, setStatus( _ ) ).Times( 1 );
   EXPECT_CALL( *mockRoutine_sp, setStartIsPending( true ) ).Times( 1 );

   // test
   routineCtrlManagerAdapter_p->mock_vFsmStartRoutine( nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManager, test_vFsmStopRoutine_ok )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   // generate a start routine message for routine identifier 0x1234
   constexpr uint8_t                    stopRoutine { 0x02U };
   std::vector<uint8_t>                 buffer { engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, stopRoutine, 0x12U, 0x34U };
   std::shared_ptr<ukernel::ByteBuffer> buffer_sp { std::make_shared<ukernel::ByteBuffer>( buffer ) };
   std::shared_ptr<ukernel::Message>    message_sp { std::make_shared<ukernel::Message>( buffer_sp ) };

   // prepare
   EXPECT_CALL( *mockRoutine_sp, stop( _ ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mockRoutine_sp, setStatus( _ ) ).Times( 1 );
   EXPECT_CALL( *mockRoutine_sp, setStopIsPending( true ) ).Times( 1 );

   // test
   routineCtrlManagerAdapter_p->mock_vFsmStopRoutine( new StopRoutineContainer( mockRoutine_sp, buffer ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManager, test_vFsmStopRoutine_nok_stopReturnsError )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   // generate a start routine message for routine identifier 0x1234
   constexpr uint8_t                    stopRoutine { 0x02U };
   std::vector<uint8_t>                 buffer { engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, stopRoutine, 0x12U, 0x34U };
   std::shared_ptr<ukernel::ByteBuffer> buffer_sp { std::make_shared<ukernel::ByteBuffer>( buffer ) };
   std::shared_ptr<ukernel::Message>    message_sp { std::make_shared<ukernel::Message>( buffer_sp ) };

   // prepare
   EXPECT_CALL( *mockRoutine_sp, stop( _ ) ).WillOnce( Return( DIA_FAILED ) );
   EXPECT_CALL( *mockRoutine_sp, setStatus( RoutineStatus::IN_PROGRESS ) ).Times( 1 );
   EXPECT_CALL( *mockRoutine_sp, setStatus( RoutineStatus::ABORTED ) ).Times( 1 );
   EXPECT_CALL( *mockRoutine_sp, setStopIsPending( true ) ).Times( 1 );

   // test
   routineCtrlManagerAdapter_p->mock_vFsmStopRoutine( new StopRoutineContainer( mockRoutine_sp, buffer ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManager, test_vFsmStopRoutine_nok_RoutineInContainerIsNullptr )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   // test
   std::vector<uint8_t> buffer { engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0x02U, 0x12U, 0x34U };

   routineCtrlManagerAdapter_p->mock_vFsmStopRoutine( new StopRoutineContainer( nullptr, buffer ) );
}


// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManager, test_vFsmStopRoutine_nok_CurrentToBeStoppedRoutineIsNullptr )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   // test
   routineCtrlManagerAdapter_p->mock_vFsmStopRoutine( nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManager, test_vFsmResetCurrentToBeStartedRoutineDelayed )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   routineCtrlManagerAdapter_p->setCurrentToBeStartedRoutineDelayed( true );
   EXPECT_TRUE( routineCtrlManagerAdapter_p->getCurrentToBeStartedRoutineDelayed() );
   routineCtrlManagerAdapter_p->mock_vFsmResetCurrentToBeStartedRoutineDelayed( nullptr );
   EXPECT_FALSE( routineCtrlManagerAdapter_p->getCurrentToBeStartedRoutineDelayed() );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of vFsmInformListener
TEST_F( dia_UTRoutineCtrlManager, test_vFsmInformListener )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );


   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   // generate a start routine message for routine identifier 0x1234
   constexpr uint8_t                    startRoutine { 0x01U };
   std::vector<uint8_t>                 buffer { engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL + 0x40U, startRoutine, 0x12U, 0x34U };
   std::shared_ptr<ukernel::ByteBuffer> buffer_sp { std::make_shared<ukernel::ByteBuffer>( buffer ) };
   std::shared_ptr<ukernel::Message>    message_sp { std::make_shared<ukernel::Message>( buffer_sp ) };

   // generate a listener for RoutineControl
   IMockRoutineControlListenerImpl* routineControlListener_p { new IMockRoutineControlListenerImpl() };

   bool routineCompareSuccess { false }; // will be set in lambda function of following EXPECT_CALL

   EXPECT_CALL( *routineControlListener_p, vOnRoutineUpdate( _ ) )
   .Times( 1 )
   .WillOnce( Invoke( [&](const auto& routine)
         {
            routineCompareSuccess = ( routine.getUID() == mockRoutine_sp->getUID() );
         } ) );

   IRoutineControlNotifier notifier;

   (void) ukernel::assignNotifier<IRoutineControlListener, IRoutineControlNotifier>();
   (void) ukernel::setInterfaceListener<IRoutineControlListener>( routineControlListener_p );

   // test
   routineCtrlManagerAdapter_p->mock_vFsmInformListener( new InformListenerContainer( mockRoutine_sp ) );
   EXPECT_TRUE( routineCompareSuccess );

   // cleanup
   (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( routineControlListener_p );
   (void) ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IRoutineControlListener, IRoutineControlNotifier>( static_cast<IRoutineControlNotifier*>( &notifier ) );
   delete routineControlListener_p;
   routineControlListener_p = nullptr;
}

// This test is for coverage of RoutineCtrlManager::startRoutine for the case that m_currentToBeStartedRoutineDelayed will be set to true
TEST_F( dia_UTRoutineCtrlManager, test_startRoutine_delayed )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   // prepare
   std::shared_ptr<MockRoutine>         mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::vector<uint8_t>                 params { 0x12U, 0x34U };
   constexpr uint8_t                    startRoutine { 0x01U };
   std::vector<uint8_t>                 buffer { engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, startRoutine, 0x12U, 0x34U };
   std::shared_ptr<ukernel::ByteBuffer> buffer_sp { std::make_shared<ukernel::ByteBuffer>( buffer ) };
   std::shared_ptr<ukernel::Message>    message_sp { std::make_shared<ukernel::Message>( buffer_sp ) };

   routineCtrlManagerAdapter_p->addRoutine( mockRoutine_sp );
   routineCtrlManagerAdapter_p->mock_setInternalStopOperationIsRunning( true );

   UID uid { mockRoutine_sp->getUid() };

   // test
   EXPECT_EQ( DIA_SUCCESS, routineCtrlManagerAdapter_p->mock_startRoutine( uid, params, DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE, message_sp ) );
   EXPECT_TRUE( routineCtrlManagerAdapter_p->getCurrentToBeStartedRoutineDelayed() );
}

// This test is for coverage of RoutineCtrlManager::startRoutine for the case that the routine cannot be found in m_pluginRep
TEST_F( dia_UTRoutineCtrlManager, test_startRoutine_routine_not_found )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   // prepare
   std::shared_ptr<MockRoutine>         mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::vector<uint8_t>                 params { 0x12U, 0x34U };
   constexpr uint8_t                    startRoutine { 0x01U };
   std::vector<uint8_t>                 buffer { engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, startRoutine, 0x12U, 0x34U };
   std::shared_ptr<ukernel::ByteBuffer> buffer_sp { std::make_shared<ukernel::ByteBuffer>( buffer ) };
   std::shared_ptr<ukernel::Message>    message_sp { std::make_shared<ukernel::Message>( buffer_sp ) };

   // test
   EXPECT_EQ( DIA_E_NOT_FOUND, routineCtrlManagerAdapter_p->mock_startRoutine( mockRoutine_sp->getUid(), params, DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE, message_sp ) );
}

TEST_F( dia_UTRoutineCtrlManager, test_stopRoutine_ok )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   // prepare
   std::shared_ptr<MockRoutine>         mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::vector<uint8_t>                 params { 0x12U, 0x34U };
   constexpr uint8_t                    stopRoutine { 0x02U };
   std::vector<uint8_t>                 buffer { engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, stopRoutine, 0x12U, 0x34U };
   std::shared_ptr<ukernel::ByteBuffer> buffer_sp { std::make_shared<ukernel::ByteBuffer>( buffer ) };

   routineCtrlManagerAdapter_p->addRoutine( mockRoutine_sp );

   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   // test
   EXPECT_EQ( DIA_SUCCESS, routineCtrlManagerAdapter_p->mock_stopRoutine( mockRoutine_sp->getUid(), params ) );

   // cleanup
   engine::releaseInstanceOfEngineManager();
}

TEST_F( dia_UTRoutineCtrlManager, test_stopRoutine_nok )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   // prepare
   std::shared_ptr<MockRoutine>         mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };
   std::vector<uint8_t>                 params { 0x12U, 0x34U };
   constexpr uint8_t                    stopRoutine { 0x02U };
   std::vector<uint8_t>                 buffer { engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, stopRoutine, 0x12U, 0x34U };
   std::shared_ptr<ukernel::ByteBuffer> buffer_sp { std::make_shared<ukernel::ByteBuffer>( buffer ) };

   // test
   EXPECT_EQ( DIA_E_NOT_FOUND, routineCtrlManagerAdapter_p->mock_stopRoutine( mockRoutine_sp->getUid(), params ) );
}

// for coverage, no further tests possible
TEST_F( dia_UTRoutineCtrlManager, test_vFsmRoutineUpdate_pArgIsNullptr )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );
   routineCtrlManagerAdapter_p->mock_vFsmRoutineUpdate( nullptr );
}

// for coverage, no further tests possible
TEST_F( dia_UTRoutineCtrlManager, test_vFsmRoutineUpdate_RoutineNotInMap )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   // handle expected call of post event
   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   // test
   UID* routineUID_p { new UID( mockRoutine_sp->getUid() ) };

   routineCtrlManagerAdapter_p->mock_vFsmRoutineUpdate( routineUID_p );

   // cleanup
   engine::releaseInstanceOfEngineManager();
}

// This test is for coverage of RoutineCtrlManager::startRoutine for the case that the routine result is not ready
TEST_F( dia_UTRoutineCtrlManager, test_vFsmRoutineUpdate_ResultNotReady )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   // generate a start routine message for routine identifier 0x1234
   constexpr uint8_t                    startRoutine { 0x01U };
   std::vector<uint8_t>                 buffer { engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, startRoutine, 0x12U, 0x34U };
   std::shared_ptr<ukernel::ByteBuffer> buffer_sp { std::make_shared<ukernel::ByteBuffer>( buffer ) };
   std::shared_ptr<ukernel::Message>    message_sp { std::make_shared<ukernel::Message>( buffer_sp ) };

   routineCtrlManagerAdapter_p->addRoutine( mockRoutine_sp );

   // generate a listener for RoutineControl
   IMockRoutineControlListenerImpl* routineControlListener_p { new IMockRoutineControlListenerImpl() };
   IRoutineControlNotifier          notifier;

   (void) ukernel::assignNotifier<IRoutineControlListener, IRoutineControlNotifier>();
   (void) ukernel::setInterfaceListener<IRoutineControlListener>( routineControlListener_p );

   // handle expected call of post event
   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   // test
   UID* routineUID_p { new UID( mockRoutine_sp->getUid() ) };

   EXPECT_CALL( *( (MockRoutineCtrlManager*) routineCtrlManagerAdapter_p ), queryRoutine( *routineUID_p, _ ) )
   .WillRepeatedly( DoAll( testing::SetArgReferee<1>( mockRoutine_sp ), Return( DIA_SUCCESS ) ) );

   // handle expected call for isResultReady
   EXPECT_CALL( *mockRoutine_sp, isResultReady() ).WillOnce( Return( false ) );

   routineCtrlManagerAdapter_p->mock_vFsmRoutineUpdate( routineUID_p );

   // cleanup
   (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( routineControlListener_p );
   (void) ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IRoutineControlListener, IRoutineControlNotifier>( static_cast<IRoutineControlNotifier*>( &notifier ) );
   delete routineControlListener_p;
   routineControlListener_p = nullptr;

   engine::releaseInstanceOfEngineManager();
}

// This test is for coverage of RoutineCtrlManager::startRoutine for the case that the routine result is not ready
TEST_F( dia_UTRoutineCtrlManager, test_vFsmRoutineUpdate_ResultReady_StartIsPending )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   // generate a start routine message for routine identifier 0x1234
   constexpr uint8_t                    startRoutine { 0x01U };
   std::vector<uint8_t>                 buffer { engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, startRoutine, 0x12U, 0x34U };
   std::shared_ptr<ukernel::ByteBuffer> buffer_sp { std::make_shared<ukernel::ByteBuffer>( buffer ) };
   std::shared_ptr<ukernel::Message>    message_sp { std::make_shared<ukernel::Message>( buffer_sp ) };

   routineCtrlManagerAdapter_p->addRoutine( mockRoutine_sp );

   // generate a listener for RoutineControl
   IMockRoutineControlListenerImpl* routineControlListener_p { new IMockRoutineControlListenerImpl() };

   IRoutineControlNotifier notifier;

   (void) ukernel::assignNotifier<IRoutineControlListener, IRoutineControlNotifier>();
   (void) ukernel::setInterfaceListener<IRoutineControlListener>( routineControlListener_p );

   // handle expected call of post event
   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   // getStartIsPending

   // handle expected call for isResultReady
   EXPECT_CALL( *mockRoutine_sp, isResultReady() ).WillOnce( Return( true ) );

   // handle expected call for getStatus
   EXPECT_CALL( *mockRoutine_sp, getStatus() ).WillOnce( Return( RoutineStatus::IN_PROGRESS ) );

   // handle expected call for getErrorCode
   EXPECT_CALL( *mockRoutine_sp, getErrorCode() ).WillOnce( Return( DIA_SUCCESS ) );

   // handle expected call for getStartIsPending
   EXPECT_CALL( *mockRoutine_sp, getStartIsPending() ).WillOnce( Return( true ) );

   // handle expected call for getStopIsPending
   EXPECT_CALL( *mockRoutine_sp, getStopIsPending() ).WillOnce( Return( false ) );

   // test
   UID* routineUID_p { new UID( mockRoutine_sp->getUid() ) };

   EXPECT_CALL( *mockRoutine_sp, setStartIsPending( false ) ).Times( 1 );
   EXPECT_CALL( *( (MockRoutineCtrlManager*) routineCtrlManagerAdapter_p ), queryRoutine( *routineUID_p, _ ) )
   .WillRepeatedly( DoAll( testing::SetArgReferee<1>( mockRoutine_sp ), Return( DIA_SUCCESS ) ) );

   routineCtrlManagerAdapter_p->mock_vFsmRoutineUpdate( routineUID_p );

   // cleanup
   (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( routineControlListener_p );
   (void) ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IRoutineControlListener, IRoutineControlNotifier>( static_cast<IRoutineControlNotifier*>( &notifier ) );
   delete routineControlListener_p;
   routineControlListener_p = nullptr;

   engine::releaseInstanceOfEngineManager();
}

TEST_F( dia_UTRoutineCtrlManager, test_vFsmRoutineUpdate_ResultReady_StartIsPending_getErrorCodeReturnsFailed )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   // generate a start routine message for routine identifier 0x1234
   constexpr uint8_t                    startRoutine { 0x01U };
   std::vector<uint8_t>                 buffer { engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, startRoutine, 0x12U, 0x34U };
   std::shared_ptr<ukernel::ByteBuffer> buffer_sp { std::make_shared<ukernel::ByteBuffer>( buffer ) };
   std::shared_ptr<ukernel::Message>    message_sp { std::make_shared<ukernel::Message>( buffer_sp ) };

   routineCtrlManagerAdapter_p->addRoutine( mockRoutine_sp );

   // generate a listener for RoutineControl
   IMockRoutineControlListenerImpl* routineControlListener_p { new IMockRoutineControlListenerImpl() };

   IRoutineControlNotifier notifier;

   (void) ukernel::assignNotifier<IRoutineControlListener, IRoutineControlNotifier>();
   (void) ukernel::setInterfaceListener<IRoutineControlListener>( routineControlListener_p );

   // handle expected call of post event
   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   // handle expected call for isResultReady
   EXPECT_CALL( *mockRoutine_sp, isResultReady() ).WillOnce( Return( true ) );

   // handle expected call for getStatus
   EXPECT_CALL( *mockRoutine_sp, getStatus() ).WillOnce( Return( RoutineStatus::IN_PROGRESS ) );

   // handle expected call for getErrorCode
   EXPECT_CALL( *mockRoutine_sp, getErrorCode() ).WillOnce( Return( DIA_FAILED ) );

   // handle expected call for setStartIsPending
   EXPECT_CALL( *mockRoutine_sp, setStartIsPending( false ) ).Times( 1 );

   // handle expected call for getStartIsPending
   EXPECT_CALL( *mockRoutine_sp, getStartIsPending() ).WillOnce( Return( true ) );

   // handle expected call for getStopIsPending
   EXPECT_CALL( *mockRoutine_sp, getStopIsPending() ).WillOnce( Return( false ) );

   // test
   UID* routineUID_p { new UID( mockRoutine_sp->getUid() ) };
   EXPECT_CALL( *( (MockRoutineCtrlManager*) routineCtrlManagerAdapter_p ), queryRoutine( *routineUID_p, _ ) )
   .WillRepeatedly( DoAll( testing::SetArgReferee<1>( mockRoutine_sp ), Return( DIA_SUCCESS ) ) );

   routineCtrlManagerAdapter_p->mock_vFsmRoutineUpdate( routineUID_p );

   // cleanup
   (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( routineControlListener_p );
   (void) ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IRoutineControlListener, IRoutineControlNotifier>( static_cast<IRoutineControlNotifier*>( &notifier ) );
   delete routineControlListener_p;
   routineControlListener_p = nullptr;

   engine::releaseInstanceOfEngineManager();
}


TEST_F( dia_UTRoutineCtrlManager, test_vFsmRoutineUpdate_ResultReady_StopIsPending )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   // generate a start routine message for routine identifier 0x1234
   constexpr uint8_t                    startRoutine { 0x01U };
   std::vector<uint8_t>                 buffer { engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, startRoutine, 0x12U, 0x34U };
   std::shared_ptr<ukernel::ByteBuffer> buffer_sp { std::make_shared<ukernel::ByteBuffer>( buffer ) };
   std::shared_ptr<ukernel::Message>    message_sp { std::make_shared<ukernel::Message>( buffer_sp ) };

   routineCtrlManagerAdapter_p->addRoutine( mockRoutine_sp );

   // generate a listener for RoutineControl
   IMockRoutineControlListenerImpl* routineControlListener_p { new IMockRoutineControlListenerImpl() };

   IRoutineControlNotifier notifier;

   (void) ukernel::assignNotifier<IRoutineControlListener, IRoutineControlNotifier>();
   (void) ukernel::setInterfaceListener<IRoutineControlListener>( routineControlListener_p );

   // handle expected call of post event
   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   // handle expected call for isResultReady
   EXPECT_CALL( *mockRoutine_sp, isResultReady() ).WillOnce( Return( true ) );

   // handle expected call for getStatus
   EXPECT_CALL( *mockRoutine_sp, getStatus() ).WillOnce( Return( RoutineStatus::IN_PROGRESS ) );

   // handle expected call for getErrorCode
   EXPECT_CALL( *mockRoutine_sp, getErrorCode() ).WillOnce( Return( DIA_SUCCESS ) );

   // handle expected call for getStartIsPending
   EXPECT_CALL( *mockRoutine_sp, getStartIsPending() ).WillOnce( Return( false ) );

   // handle expected call for getStopIsPending
   EXPECT_CALL( *mockRoutine_sp, getStopIsPending() ).WillOnce( Return( true ) );

   // handle expected call for setStatus
   EXPECT_CALL( *mockRoutine_sp, setStopIsPending( false ) ).Times( 1 );

   // test
   UID* routineUID_p { new UID( mockRoutine_sp->getUid() ) };
   EXPECT_CALL( *( (MockRoutineCtrlManager*) routineCtrlManagerAdapter_p ), queryRoutine( *routineUID_p, _ ) )
   .WillRepeatedly( DoAll( testing::SetArgReferee<1>( mockRoutine_sp ), Return( DIA_SUCCESS ) ) );

   routineCtrlManagerAdapter_p->mock_vFsmRoutineUpdate( routineUID_p );

   // cleanup
   (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( routineControlListener_p );
   (void) ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IRoutineControlListener, IRoutineControlNotifier>( static_cast<IRoutineControlNotifier*>( &notifier ) );
   delete routineControlListener_p;
   routineControlListener_p = nullptr;

   engine::releaseInstanceOfEngineManager();
}

TEST_F( dia_UTRoutineCtrlManager, test_vFsmRoutineUpdate_ResultReady_StopIsPending_currentToBeStartedRoutineDelayed )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   // generate a start routine message for routine identifier 0x1234
   constexpr uint8_t                    startRoutine { 0x01U };
   std::vector<uint8_t>                 buffer { engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, startRoutine, 0x12U, 0x34U };
   std::shared_ptr<ukernel::ByteBuffer> buffer_sp { std::make_shared<ukernel::ByteBuffer>( buffer ) };
   std::shared_ptr<ukernel::Message>    message_sp { std::make_shared<ukernel::Message>( buffer_sp ) };

   routineCtrlManagerAdapter_p->addRoutine( mockRoutine_sp );

   // generate a listener for RoutineControl
   IMockRoutineControlListenerImpl* routineControlListener_p { new IMockRoutineControlListenerImpl() };

   IRoutineControlNotifier notifier;

   (void) ukernel::assignNotifier<IRoutineControlListener, IRoutineControlNotifier>();
   (void) ukernel::setInterfaceListener<IRoutineControlListener>( routineControlListener_p );

   // handle expected call of post event
   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   // handle expected call for isResultReady
   EXPECT_CALL( *mockRoutine_sp, isResultReady() ).WillOnce( Return( true ) );

   // handle expected call for getStatus
   EXPECT_CALL( *mockRoutine_sp, getStatus() ).WillOnce( Return( RoutineStatus::IN_PROGRESS ) );

   // handle expected call for getErrorCode
   EXPECT_CALL( *mockRoutine_sp, getErrorCode() ).WillOnce( Return( DIA_SUCCESS ) );

   // handle expected call for getStartIsPending
   EXPECT_CALL( *mockRoutine_sp, getStartIsPending() ).WillOnce( Return( false ) );

   // handle expected call for getStopIsPending
   EXPECT_CALL( *mockRoutine_sp, getStopIsPending() ).WillOnce( Return( true ) );

   // handle expected call for setStatus
   EXPECT_CALL( *mockRoutine_sp, setStopIsPending( false ) ).Times( 1 );

   // simulate that the start of the routine is delayed
   routineCtrlManagerAdapter_p->setCurrentToBeStartedRoutineDelayed( true );

   // test
   UID* routineUID_p { new UID( mockRoutine_sp->getUid() ) };
   EXPECT_CALL( *( (MockRoutineCtrlManager*) routineCtrlManagerAdapter_p ), queryRoutine( *routineUID_p, _ ) )
   .WillRepeatedly( DoAll( testing::SetArgReferee<1>( mockRoutine_sp ), Return( DIA_SUCCESS ) ) );

   routineCtrlManagerAdapter_p->mock_vFsmRoutineUpdate( routineUID_p );

   // cleanup
   (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( routineControlListener_p );
   (void) ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IRoutineControlListener, IRoutineControlNotifier>( static_cast<IRoutineControlNotifier*>( &notifier ) );
   delete routineControlListener_p;
   routineControlListener_p = nullptr;

   engine::releaseInstanceOfEngineManager();
}


TEST_F( dia_UTRoutineCtrlManager, test_vFsmRoutineUpdate_ResultReady_NeitherStartNorStopIsPending )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   // generate a start routine message for routine identifier 0x1234
   constexpr uint8_t                    startRoutine { 0x01U };
   std::vector<uint8_t>                 buffer { engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, startRoutine, 0x12U, 0x34U };
   std::shared_ptr<ukernel::ByteBuffer> buffer_sp { std::make_shared<ukernel::ByteBuffer>( buffer ) };
   std::shared_ptr<ukernel::Message>    message_sp { std::make_shared<ukernel::Message>( buffer_sp ) };

   routineCtrlManagerAdapter_p->addRoutine( mockRoutine_sp );

   // generate a listener for RoutineControl
   IMockRoutineControlListenerImpl* routineControlListener_p { new IMockRoutineControlListenerImpl() };

   IRoutineControlNotifier notifier;

   (void) ukernel::assignNotifier<IRoutineControlListener, IRoutineControlNotifier>();
   (void) ukernel::setInterfaceListener<IRoutineControlListener>( routineControlListener_p );

   // handle expected call of post event
   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   // handle expected call for isResultReady
   EXPECT_CALL( *mockRoutine_sp, isResultReady() ).WillOnce( Return( true ) );

   // handle expected call for getStatus
   EXPECT_CALL( *mockRoutine_sp, getStatus() ).WillOnce( Return( RoutineStatus::IN_PROGRESS ) );

   // handle expected call for getErrorCode
   EXPECT_CALL( *mockRoutine_sp, getErrorCode() ).WillOnce( Return( DIA_SUCCESS ) );

   // handle expected call for getStartIsPending
   EXPECT_CALL( *mockRoutine_sp, getStartIsPending() ).WillOnce( Return( false ) );

   // handle expected call for getStopIsPending
   EXPECT_CALL( *mockRoutine_sp, getStopIsPending() ).WillOnce( Return( false ) );

   // test
   UID* routineUID_p { new UID( mockRoutine_sp->getUid() ) };
   EXPECT_CALL( *( (MockRoutineCtrlManager*) routineCtrlManagerAdapter_p ), queryRoutine( *routineUID_p, _ ) )
   .WillRepeatedly( DoAll( testing::SetArgReferee<1>( mockRoutine_sp ), Return( DIA_SUCCESS ) ) );

   routineCtrlManagerAdapter_p->mock_vFsmRoutineUpdate( routineUID_p );

   // cleanup
   (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( routineControlListener_p );
   (void) ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IRoutineControlListener, IRoutineControlNotifier>( static_cast<IRoutineControlNotifier*>( &notifier ) );
   delete routineControlListener_p;
   routineControlListener_p = nullptr;

   engine::releaseInstanceOfEngineManager();
}

// This test is for coverage of bFsmCurrentToBeRemovedRoutinesEmpty
TEST_F( dia_UTRoutineCtrlManager, test_bFsmCurrentToBeRemovedRoutinesEmpty )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );
   EXPECT_TRUE( routineCtrlManagerAdapter_p->mock_bFsmCurrentToBeRemovedRoutinesEmpty( nullptr ) );

   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   routineCtrlManagerAdapter_p->addToCurrentToBeRemovedRoutines( mockRoutine_sp );
   EXPECT_FALSE( routineCtrlManagerAdapter_p->mock_bFsmCurrentToBeRemovedRoutinesEmpty( nullptr ) );
}

// This test is for coverage of bFsmCurrentToBeStartedRoutineDelayed
TEST_F( dia_UTRoutineCtrlManager, test_bFsmCurrentToBeStartedRoutineDelayed )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );
   EXPECT_FALSE( routineCtrlManagerAdapter_p->mock_bFsmCurrentToBeStartedRoutineDelayed( nullptr ) );
   routineCtrlManagerAdapter_p->setCurrentToBeStartedRoutineDelayed( true );
   EXPECT_TRUE( routineCtrlManagerAdapter_p->mock_bFsmCurrentToBeStartedRoutineDelayed( nullptr ) );
}

TEST_F( dia_UTRoutineCtrlManager, test_vFsmHandleTimerExpired_routineUidIsNullptr )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );
   routineCtrlManagerAdapter_p->mock_vFsmHandleTimerExpired( nullptr );
}

TEST_F( dia_UTRoutineCtrlManager, test_vFsmHandleTimerExpired )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   UID* uid_p { new UID( mockRoutine_sp->getUid() ) };

   // test
   routineCtrlManagerAdapter_p->mock_vFsmHandleTimerExpired( uid_p );
}

TEST_F( dia_UTRoutineCtrlManager, test_vFsmHandleTimerExpired_stopIsNotPending )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   routineCtrlManagerAdapter_p->addRoutine( mockRoutine_sp );

   EXPECT_CALL( *mockRoutine_sp, getStopIsPending() ).WillOnce( Return( false ) );

   UID* uid_p { new UID( mockRoutine_sp->getUid() ) };

   routineCtrlManagerAdapter_p->mock_vFsmHandleTimerExpired( uid_p );
}

TEST_F( dia_UTRoutineCtrlManager, test_vFsmHandleTimerExpired_stopIsPending )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   routineCtrlManagerAdapter_p->addRoutine( mockRoutine_sp );

   EXPECT_CALL( *mockRoutine_sp, getStopIsPending() ).WillOnce( Return( true ) );
   EXPECT_CALL( *mockRoutine_sp, setStopIsPending( _ ) ).Times( 1 );

   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Invoke( [this](auto&& arg)
         {
            if( arg )
            {
               return arg->process();
            }

            return DIA_E_INVALID_POINTER;
         } ) );

   UID* uid_p { new UID( mockRoutine_sp->getUid() ) };

   routineCtrlManagerAdapter_p->mock_vFsmHandleTimerExpired( uid_p );

   // cleanup
   engine::releaseInstanceOfEngineManager();
}

TEST_F( dia_UTRoutineCtrlManager, test_vOnTimerElapsed_timerIdNotFound )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   ukernel::TimerID timerId { 0x1234U };

   routineCtrlManagerAdapter_p->mock_vOnTimerElapsed( timerId );
}

TEST_F( dia_UTRoutineCtrlManager, test_vOnTimerElapsed_ok )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   // prepare
   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   ASSERT_EQ( DIA_SUCCESS, routineCtrlManagerAdapter_p->getTimerRepo().addTimer( mockRoutine_sp ) );
   auto timer_sp { routineCtrlManagerAdapter_p->getTimerRepo().getTimer( mockRoutine_sp ) };

   ASSERT_NE( nullptr, timer_sp );
   auto timerId { timer_sp->getID() };

   engine::MockEngineManager* mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );
   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   // test
   routineCtrlManagerAdapter_p->mock_vOnTimerElapsed( timerId );

   // cleanup
   engine::releaseInstanceOfEngineManager();
}

TEST_F( dia_UTRoutineCtrlManager, test_vFsmInit )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );
   routineCtrlManagerAdapter_p->mock_setInternalStopOperationIsRunning( true );
   ASSERT_TRUE( routineCtrlManagerAdapter_p->mock_getInternalStopOperationIsRunning() );
   routineCtrlManagerAdapter_p->mock_vFsmInit( nullptr );
   EXPECT_FALSE( routineCtrlManagerAdapter_p->mock_getInternalStopOperationIsRunning() );
}

TEST_F( dia_UTRoutineCtrlManager, vFsmInformListener_argIsNullptr )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );
   routineCtrlManagerAdapter_p->mock_vFsmInformListener( nullptr );
}

TEST_F( dia_UTRoutineCtrlManager, vFsmInformListener_RoutineIsNullptr )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   InformListenerContainer* informListenerContainer_p { new InformListenerContainer( nullptr ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );
   routineCtrlManagerAdapter_p->mock_vFsmInformListener( informListenerContainer_p );
}

TEST_F( dia_UTRoutineCtrlManager, test_startRoutine_RoutineIsNullptr )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   UID uid { 0x1234U };

   // construct an illegal case
   routineCtrlManagerAdapter_p->getPluginRepo()[uid] = nullptr;

   std::vector<uint8_t> params { 0x12U, 0x34U };

   EXPECT_EQ( DIA_E_INVALID_POINTER, routineCtrlManagerAdapter_p->mock_startRoutine( uid, params, DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE, nullptr ) );
}

TEST_F( dia_UTRoutineCtrlManager, test_startRoutine_currentToBeStartedRoutineContainerIsNotNullptr )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   std::vector<uint8_t> params { 0x12U, 0x34U };

   auto mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   routineCtrlManagerAdapter_p->addPlugin( mockRoutine_sp );

   auto rep { routineCtrlManagerAdapter_p->getPluginRepo() };

   std::shared_ptr<StartRoutineContainer> startRoutineContainer_sp { std::make_shared<StartRoutineContainer>( mockRoutine_sp, params, nullptr, DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE ) };

   routineCtrlManagerAdapter_p->mock_setCurrentToBeStartedRoutineContainer( startRoutineContainer_sp );

   EXPECT_EQ( DIA_E_INVALID_POINTER, routineCtrlManagerAdapter_p->mock_startRoutine( mockRoutine_sp->getUID(), params, DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE, nullptr ) );
}

TEST_F( dia_UTRoutineCtrlManager, test_stopRoutine_RoutineIsNullptr )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   UID uid { 0x1234U };

   // construct an illegal case
   routineCtrlManagerAdapter_p->getPluginRepo()[uid] = nullptr;

   std::vector<uint8_t> params { 0x12U, 0x34U };

   EXPECT_EQ( DIA_E_INVALID_POINTER, routineCtrlManagerAdapter_p->mock_stopRoutine( uid, params ) );
}

TEST_F( dia_UTRoutineCtrlManager, test_vFsmAddRoutine_SubfunctionStopIsNotSupported )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   EXPECT_CALL( *mockRoutine_sp, isSubfunctionStopSupported() ).WillOnce( Return( false ) );
   EXPECT_CALL( *mockRoutine_sp, setStatus( RoutineStatus::COMPLETED_AND_OK ) ).Times( 1 );

   routineCtrlManagerAdapter_p->mock_addCurrentActivatedRoutine( mockRoutine_sp );
   routineCtrlManagerAdapter_p->mock_vFsmAddRoutine( nullptr );
}

TEST_F( dia_UTRoutineCtrlManager, test_vFsmAddRoutine_SubfunctionStopIsSupported )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   EXPECT_CALL( *mockRoutine_sp, isSubfunctionStopSupported() ).WillOnce( Return( true ) );
   routineCtrlManagerAdapter_p->mock_addCurrentActivatedRoutine( mockRoutine_sp );

   auto& activeStoppableRoutines { routineCtrlManagerAdapter_p->mock_getActiveStoppableRoutines() };

   EXPECT_EQ( activeStoppableRoutines.end(), activeStoppableRoutines.find( mockRoutine_sp->getUid() ) );
   routineCtrlManagerAdapter_p->mock_vFsmAddRoutine( nullptr );
   EXPECT_NE( activeStoppableRoutines.end(), activeStoppableRoutines.find( mockRoutine_sp->getUid() ) );
}

TEST_F( dia_UTRoutineCtrlManager, test_vFsmHandleRoutineCanceled_nullptr )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );
   routineCtrlManagerAdapter_p->mock_vFsmHandleRoutineCanceled( nullptr );
}

TEST_F( dia_UTRoutineCtrlManager, test_vFsmHandleRoutineCanceled_RoutineNotFound )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   UID* uid_p { new UID( 0x1234U ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );
   routineCtrlManagerAdapter_p->mock_vFsmHandleRoutineCanceled( uid_p );
}

TEST_F( dia_UTRoutineCtrlManager, test_vFsmHandleRoutineCanceled_RoutineFoundStartIsNotPending )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   routineCtrlManagerAdapter_p->addPlugin( mockRoutine_sp );
   UID* uid_p { new UID( mockRoutine_sp->getUid() ) };

   EXPECT_CALL( *mockRoutine_sp, getStartIsPending() ).WillOnce( Return( false ) );
   routineCtrlManagerAdapter_p->mock_vFsmHandleRoutineCanceled( uid_p );
}

TEST_F( dia_UTRoutineCtrlManager, test_vFsmHandleRoutineCanceled_RoutineFoundStartIsPending )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );

   std::shared_ptr<MockRoutine> mockRoutine_sp { std::make_shared<MockRoutine>( "MockRoutine", 0x0123U, RoutineMonitoringMode::NOT_SUPPORTED ) };

   routineCtrlManagerAdapter_p->addPlugin( mockRoutine_sp );
   UID* uid_p { new UID( mockRoutine_sp->getUid() ) };

   EXPECT_CALL( *mockRoutine_sp, getStartIsPending() ).WillOnce( Return( true ) );
   EXPECT_CALL( *mockRoutine_sp, setStartIsPending( false ) ).Times( 1 );

   routineCtrlManagerAdapter_p->mock_vFsmHandleRoutineCanceled( uid_p );
}

TEST_F( dia_UTRoutineCtrlManager, test_vFsmStopNextRoutineNoRoutineToBeStopped )
{
   RoutineCtrlManagerAdapter* routineCtrlManagerAdapter_p { static_cast<RoutineCtrlManagerAdapter*>( m_routineCtrlManager_p ) };

   ASSERT_NE( nullptr, routineCtrlManagerAdapter_p );
   routineCtrlManagerAdapter_p->mock_resetActiveStoppableRoutine();

   routineCtrlManagerAdapter_p->mock_vFsmStopNextRoutine( nullptr );
}

} // namespace routines

} // namespace dia
