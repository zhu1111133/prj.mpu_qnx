/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines
 *
 * \copyright  (c) 2012-2021 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_RoutineCtrlTimer.h>
#include <dia_RoutineCtrlTimerClient.h>
#include <dia_RoutineCtrlManager.h>
#include <algorithm>

namespace dia {

namespace routines {

t_RoutineCtrlTimerFP g_getInstanceOfRoutineCtrlTimerFP     = RoutineCtrlTimer::getInstance;
t_voidFP             g_releaseInstanceOfRoutineCtrlTimerFP = RoutineCtrlTimer::deleteInstance;

void setRoutineCtrlTimerFunctionPointers
(
   t_RoutineCtrlTimerFP getInstanceOfRoutineCtrlTimer,
   t_voidFP             releaseInstanceOfRoutineCtrlTimer
)
{
   g_getInstanceOfRoutineCtrlTimerFP     = getInstanceOfRoutineCtrlTimer;
   g_releaseInstanceOfRoutineCtrlTimerFP = releaseInstanceOfRoutineCtrlTimer;
}

RoutineCtrlTimer* getInstanceOfRoutineCtrlTimer()
{
   return g_getInstanceOfRoutineCtrlTimerFP();
}

void releaseInstanceOfRoutineCtrlTimer()
{
   g_releaseInstanceOfRoutineCtrlTimerFP();
}

// implementation of the singleton methods
DIA_IMPL_SINGLETON_WITH_SETUP_AND_TEARDOWN( RoutineCtrlTimer )

//------------------------------------------------------------------------------

RoutineCtrlTimer::RoutineCtrlTimer()
   : ukernel::Timer(),
     mIsSetup( false ),
     mbIsActive( false )
{
   DIA_TR_SCOPE();
}

//------------------------------------------------------------------------------

RoutineCtrlTimer::~RoutineCtrlTimer()
{
// DIA_TR_SCOPE();
}

//------------------------------------------------------------------------------

tDiaResult RoutineCtrlTimer::setup()
{
   tDiaResult retVal = DIA_SUCCESS;

   if( !mIsSetup )
   {
      retVal = createTimer();

      mIsSetup = true;
   }

   return retVal;
}

//------------------------------------------------------------------------------

tDiaResult RoutineCtrlTimer::tearDown()
{
   if( mIsSetup )
   {
      const tDiaResult res1 = stop();

      if( DIA_SUCCESS != res1 )
      {
         DIA_TR_ERR( "stop() failed" );
      }
      const tDiaResult res2 = deleteTimer();

      if( DIA_SUCCESS != res2 )
      {
         DIA_TR_ERR( "deleteTimer() failed" );
      }
      mIsSetup = false;
   }

   return DIA_SUCCESS;
}

//------------------------------------------------------------------------------

tDiaResult RoutineCtrlTimer::start( uint32_t timeoutValue, uint32_t cycleValue )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   if( !mbIsActive && !mClientRep.empty() )
   {
      if( setTime( timeoutValue, cycleValue ) == DIA_SUCCESS )
      {
         retCode    = DIA_SUCCESS;
         mbIsActive = true;
      }
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult RoutineCtrlTimer::stop()
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   if( mbIsActive )
   {
      if( setTime( 0, 0 ) == DIA_SUCCESS )
      {
         retCode    = DIA_SUCCESS;
         mbIsActive = false;
      }
   }

   return retCode;
}

//------------------------------------------------------------------------------

bool RoutineCtrlTimer::bIsRunning() const
{
   return mbIsActive ? true : false;
}

//------------------------------------------------------------------------------

tDiaResult RoutineCtrlTimer::addTimerClient( std::shared_ptr<RoutineCtrlTimerClient> pClient )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   if( pClient )
   {
      // check if the corresponding object is already registered
      //list<dia_RoutineCtrlTimerClient*>::iterator iter;
      auto iter = std::find( mClientRep.begin(), mClientRep.end(), pClient );

      if( iter == mClientRep.end() )
      {
         mClientRep.push_back( pClient );
         retCode = DIA_SUCCESS;
      }
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult RoutineCtrlTimer::removeTimerClient( std::shared_ptr<RoutineCtrlTimerClient> pClient )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   if( pClient )
   {
      // check if the corresponding object is already registered
      //list<dia_RoutineCtrlTimerClient*>::iterator iter;
      auto iter = find( mClientRep.begin(), mClientRep.end(), pClient );

      if( iter != mClientRep.end() )
      {
         mClientRep.erase( iter );
         retCode = DIA_SUCCESS;
      }
   }

   return retCode;
}

//------------------------------------------------------------------------------

void RoutineCtrlTimer::vOnAlarm()
{
   DIA_TR_SCOPE();

   std::vector<std::shared_ptr<RoutineCtrlTimerClient>> elapsedTimers;

   // iterate through the timer list and record elapsed timers
   //list<dia_RoutineCtrlTimerClient*>::iterator iter;
   for( auto iter = mClientRep.begin(); iter != mClientRep.end(); iter++ )
   {
      DIA_TR_INF( "Calling TimerClient::Tick()" );

      if( ( *iter )->onTimerTickRoutineCtrl() == DIA_E_TIMEOUT )
      {
         DIA_TR_INF( "Timer of TimerClient is elapsed..." );
         // add the timer to the list of elapsed timers
         elapsedTimers.push_back( *iter );
      }
   }

   // remove elapsed timers from the client repository
   if( !elapsedTimers.empty() )
   {
      //vector<dia_RoutineCtrlTimerClient*>::iterator iter2;
      for( auto iter2 = elapsedTimers.begin(); iter2 != elapsedTimers.end(); iter2++ )
      {
         DIA_TR_INF( "Removing TimerClient from repository..." );
         removeTimerClient( *iter2 );
      }

      // at least one timer has been elapsed, so we need to update the ioctrl signal states
      RoutineCtrlManager* pMgr = getInstanceOfRoutineControlManager();

      if( pMgr )
      {
         pMgr->vUpdateRoutineCtrlStatus();
      }
   }

   // stop the timer if all signal timers are elapsed
   if( mClientRep.empty() )
   {
      DIA_TR_INF( "TimerClientRep is empty. Stop the timer !!" );
      stop();
   }
}

} // namespace routines

} // namespace dia
