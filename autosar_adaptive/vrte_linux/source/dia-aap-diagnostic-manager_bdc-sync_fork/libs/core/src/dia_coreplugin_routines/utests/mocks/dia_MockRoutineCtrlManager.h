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
 * \copyright  (c) 2014 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_MOCKROUTINECTRLMANAGER_H_
#define DIA_MOCKROUTINECTRLMANAGER_H_

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_RoutineCtrl.h>
#include <dia_Routine.h>
#include <dia_RoutineCtrlManager.h>

namespace dia {

namespace routines {

class MockRoutineCtrlManager
   : public RoutineCtrlManager
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockRoutineCtrlManager );

public:

   MOCK_METHOD1( addRoutine, tDiaResult( std::shared_ptr<Routine> pRoutine ) );
   MOCK_METHOD1( removeRoutine, tDiaResult( UID uid ) );
   MOCK_METHOD0( vUpdateRoutineCtrlStatus, void() );
   MOCK_METHOD0( getRoutineControlStatus, RoutineStatus() );

   MOCK_METHOD3( startRoutine, tDiaResult( UID ID, std::vector<uint8_t>& params, uint8_t timerValue /*=DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE*/ ) );
   MOCK_METHOD2( stopRoutine, tDiaResult( UID ID, std::vector<uint8_t>& params ) );
   MOCK_METHOD2( requestRoutineResult, tDiaResult( UID ID, std::vector<uint8_t>& results ) );
   MOCK_METHOD2( queryRoutine, tDiaResult( UID id, std::shared_ptr<Routine>& ppRoutine ) );

   MOCK_METHOD2( queryRoutineByUdsRoutineID, tDiaResult( uint16_t udsRoutineID, std::shared_ptr<Routine>& ppRoutine ) );
   MOCK_METHOD1( onRoutineTimeout, tDiaResult( UID id ) );
   MOCK_METHOD1( onRoutineCancel, tDiaResult( UID id ) );

   MOCK_METHOD1( vOnRoutineUpdate, void ( Routine & routine ) );
   MOCK_METHOD1( vOnRoutineCanceled, void ( Routine & routine ) );
   MOCK_METHOD3( configureSessionHandling, tDiaResult( uint8_t currentSession, uint8_t nextSession, bool stopMode ) );
   MOCK_METHOD2( configureSessionHandling, tDiaResult( uint8_t currentSession, bool stopMode ) );

   tDiaResult mock_setup( void )
   {
      return RoutineCtrlManager::setup();
   }

   tDiaResult mock_tearDown( void )
   {
      return RoutineCtrlManager::tearDown();
   }

   const std::map<uint16_t, bool>& mock_getSessionHandlingConfig( void ) const
   {
      return mSessionHandlingRep;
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
      return mActiveRoutines;
   }

   RoutineCtrlTimer* mock_getRoutineCtrlTimer()
   {
      return mpTimer;
   }

   void mock_setRoutineCtrlTimer( RoutineCtrlTimer* f_pTimer )
   {
      mpTimer = f_pTimer;
   }

   std::shared_ptr<Routine> mock_getPluginRoutinePtr( UID f_uid )
   {
      return mPluginRep[f_uid];
   }

   void mock_setPluginRoutinePtr( UID f_uid, std::shared_ptr<Routine> f_pRoutine )
   {
      mPluginRep[f_uid] = f_pRoutine;
   }

   static bool preventSingletonCreation;
   static bool useMockSingleton;

protected:
   // don't use this methods directly. Use the factory methods instead
   MockRoutineCtrlManager( void )
   {
   }

   virtual ~MockRoutineCtrlManager()
   {
   }
};

extern RoutineCtrlManager* UTgetInstanceOfRoutineControlManager();
extern void UTreleaseInstanceOfRoutineControlManager();

} // namespace routines

} // namespace dia

#endif /* DIA_MOCKROUTINECTRLMANAGER_H_ */
