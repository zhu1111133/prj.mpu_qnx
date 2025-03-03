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
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_MOCKROUTINECTRLMANAGER_H_
#define DIA_MOCKROUTINECTRLMANAGER_H_

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_RoutineCtrl.h>
#include <dia_Routine.h>
#include <dia_RoutineCtrlManager.h>
#include <utests/mocks/dia_SingletonMock.h> // from ukernel

namespace dia {

namespace routines {

class MockRoutineCtrlManager
   : public RoutineCtrlManager,
     public ukernel::SingletonMockUTGetter<RoutineCtrlManager, MockRoutineCtrlManager>
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockRoutineCtrlManager );

public:

   MOCK_METHOD1( addRoutine, tDiaResult( std::shared_ptr<Routine> pRoutine ) );
   MOCK_METHOD1( removeRoutine, tDiaResult( UID uid ) );
   MOCK_METHOD0( vUpdateRoutineCtrlStatus, void() );
   MOCK_METHOD0( getRoutineControlStatus, RoutineStatus() );

   MOCK_METHOD4( startRoutine, tDiaResult( UID ID, std::vector<uint8_t>&, uint8_t, const std::shared_ptr<ukernel::Message>& ) );
   MOCK_METHOD2( stopRoutine, tDiaResult( UID ID, std::vector<uint8_t>& params ) );
   MOCK_METHOD2( requestRoutineResult, tDiaResult( UID ID, std::vector<uint8_t>& results ) );
   MOCK_METHOD2( queryRoutine, tDiaResult( UID id, std::shared_ptr<Routine>& ppRoutine ) );

   MOCK_METHOD2( queryRoutineByUdsRoutineID, tDiaResult( uint16_t udsRoutineID, std::shared_ptr<Routine>& ppRoutine ) );
   MOCK_METHOD1( onRoutineTimeout, tDiaResult( UID id ) );
   MOCK_METHOD1( onRoutineCancel, tDiaResult( UID id ) );

   MOCK_METHOD1( vOnRoutineUpdate, void ( Routine & routine ) );
   MOCK_METHOD1( vOnRoutineCanceled, void ( Routine & routine ) );

   MOCK_METHOD( tDiaResult, postEvent, ( std::shared_ptr<ukernel::Event> ) );

   tDiaResult mock_setup( void )
   {
      return RoutineCtrlManager::setup();
   }

   tDiaResult mock_tearDown( void )
   {
      return RoutineCtrlManager::tearDown();
   }

   void mock_vFsmCollectRoutines( void* f_Arg )
   {
      return RoutineCtrlManager::vFsmCollectRoutines( f_Arg );
   }

   void mock_vFsmRemoveRoutine( void* f_Arg )
   {
      return RoutineCtrlManager::vFsmRemoveRoutine( f_Arg );
   }

   void mock_vFsmStopNextRoutine( void* f_Arg )
   {
      return RoutineCtrlManager::vFsmStopNextRoutine( f_Arg );
   }

   tDiaResult mock_bFsmIsNoRoutineActive( void* f_Arg )
   {
      return RoutineCtrlManager::bFsmIsNoRoutineActive( f_Arg );
   }

   std::map<UID, std::shared_ptr<Routine>> mock_getActiveRoutines( void )
   {
      return m_activeStoppableRoutines;
   }

   RoutineCtrlTimer* mock_getRoutineCtrlTimer()
   {
      return m_timer_p;
   }

   void mock_setRoutineCtrlTimer( RoutineCtrlTimer* f_timer_p )
   {
      m_timer_p = f_timer_p;
   }

   std::shared_ptr<Routine> mock_getPluginRoutinePtr( UID f_uid )
   {
      return m_pluginRep[f_uid];
   }

   void mock_setPluginRoutinePtr( UID f_uid, std::shared_ptr<Routine> f_routine_p )
   {
      m_pluginRep[f_uid] = f_routine_p;
   }

   void mockAcceptEventRoutineActivated( std::shared_ptr<Routine> f_value )
   {
      if( nullptr != m_fsm_p )
      {
         addCurrentActivatedRoutine( f_value );
         m_fsm_p->acceptEvent( dia_RoutineCtrlManagerFSM::evRoutineActivated, nullptr );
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

   void setNewSessionId( uint8_t f_sessionId )
   {
      m_newSessionId = f_sessionId;
   }

   void set_m_currentToBeStartedRoutineDelayed( bool const f_value )
   {
      m_currentToBeStartedRoutineDelayed = f_value;
   }

protected:
   // don't use this methods directly. Use the factory methods instead
   MockRoutineCtrlManager( void )
   {
   }

   virtual ~MockRoutineCtrlManager()
   {
   }
};

} // namespace routines

} // namespace dia

#endif /* DIA_MOCKROUTINECTRLMANAGER_H_ */
