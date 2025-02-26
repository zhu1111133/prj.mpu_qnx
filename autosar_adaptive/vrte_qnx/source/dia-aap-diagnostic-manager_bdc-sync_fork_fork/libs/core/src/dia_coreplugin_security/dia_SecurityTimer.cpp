/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <dia_core.h>
#include <dia_SecurityManager.h>
#include <dia_SecurityTimer.h>
#include <dia_SecurityTimerClient.h>
#include <algorithm>
#include <list>
#include <vector>

namespace dia {

namespace security {

constexpr uint32_t DIA_C_U32_SECURITY_TIMER_DEFAULT_TIMEOUT   = 1000U;  // timeout value in milliseconds
constexpr uint32_t DIA_C_U32_SECURITY_TIMER_DEFAULT_CYCLETIME = 1000U;  // timeout value in milliseconds

DIA_IMPL_SINGLETON_WITH_SETUP_AND_TEARDOWN( SecurityTimer )

t_SecurityTimerFP g_getInstanceOfSecurityTimerFP = SecurityTimer::getInstance;
t_voidFP g_releaseInstanceOfSecurityTimerFP = SecurityTimer::deleteInstance;

void setSecurityTimerFunctionPointers
(
   t_SecurityTimerFP getInstanceOfSecurityTimer,
   t_voidFP          releaseInstanceOfSecurityTimer
)
{
   g_getInstanceOfSecurityTimerFP     = getInstanceOfSecurityTimer;
   g_releaseInstanceOfSecurityTimerFP = releaseInstanceOfSecurityTimer;
}

SecurityTimer* getInstanceOfSecurityTimer()
{
   return g_getInstanceOfSecurityTimerFP();
}

void releaseInstanceOfSecurityTimer()
{
   g_releaseInstanceOfSecurityTimerFP();
}

//------------------------------------------------------------------------------

SecurityTimer::SecurityTimer( void )
   : ukernel::Timer(),
     mIsSetup{ false },
     mIsActive{ false },
     mTimeout{ DIA_C_U32_SECURITY_TIMER_DEFAULT_TIMEOUT },
     mCycleValue{ DIA_C_U32_SECURITY_TIMER_DEFAULT_CYCLETIME }
{
   DIA_TR_SCOPE();
}

//------------------------------------------------------------------------------

SecurityTimer::~SecurityTimer( void )
{
// DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

tDiaResult SecurityTimer::setup( void )
{
   tDiaResult retVal = DIA_SUCCESS;

   if( !mIsSetup )
   {
      retVal   = createTimer();
      mIsSetup = true;
   }

   return retVal;
}

//-----------------------------------------------------------------------------

//! shutdown method for the application
tDiaResult SecurityTimer::tearDown()
{
   if( mIsSetup )
   {
      stop();
      deleteTimer();
      mIsSetup = false;
   }

   return DIA_SUCCESS;
}

//------------------------------------------------------------------------------

void SecurityTimer::setTiming( uint32_t timeout, uint32_t cycleValue )
{
   DIA_TR_SCOPE();

   mTimeout    = timeout;
   mCycleValue = cycleValue;
}

//------------------------------------------------------------------------------

tDiaResult SecurityTimer::start( void )
{
   DIA_TR_SCOPE();

   if( mIsActive )
   {
      return DIA_SUCCESS;
   }

   if( mClientRep.empty() )
   {
      return DIA_FAILED;
   }

   tDiaResult retCode = setTime( mTimeout, mCycleValue );

   if( retCode == DIA_SUCCESS )
   {
      mIsActive = true;
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult SecurityTimer::stop()
{
   DIA_TR_SCOPE();

   if( !mIsActive )
   {
      return DIA_SUCCESS;
   }

   tDiaResult retCode = setTime( 0, 0 );

   if( retCode == DIA_SUCCESS )
   {
      mIsActive = false;
   }

   return retCode;
}

//------------------------------------------------------------------------------

bool SecurityTimer::isRunning( void ) const
{
   return mIsActive;
}

//------------------------------------------------------------------------------

uint32_t SecurityTimer::getTimeout( void ) const
{
   return mTimeout;
}

//------------------------------------------------------------------------------

uint32_t SecurityTimer::getCycleTime( void ) const
{
   return mCycleValue;
}

//------------------------------------------------------------------------------

tDiaResult SecurityTimer::addTimerClient( std::shared_ptr<SecurityTimerClient> pClient )
{
   DIA_TR_SCOPE();

   if( !pClient )
   {
      return DIA_E_INVALID_POINTER;
   }

   // check if the corresponding object is already registered
   auto iter = std::find( mClientRep.begin(), mClientRep.end(), pClient );

   if( iter != mClientRep.end() )
   {
      return DIA_FAILED;
   }

   mClientRep.push_back( pClient );

   return DIA_SUCCESS;
}

//------------------------------------------------------------------------------

tDiaResult SecurityTimer::removeTimerClient( std::shared_ptr<SecurityTimerClient> pClient )
{
   DIA_TR_SCOPE();

   if( !pClient )
   {
      return DIA_E_INVALID_POINTER;
   }

   // check if the corresponding object is already registered
   auto iter = std::find( mClientRep.begin(), mClientRep.end(), pClient );

   if( iter == mClientRep.end() )
   {
      return DIA_E_NOT_FOUND;
   }

   mClientRep.erase( iter );

   return DIA_SUCCESS;
}

//------------------------------------------------------------------------------

void SecurityTimer::vOnAlarm( void )
{
   DIA_TR_SCOPE();

   std::vector<std::shared_ptr<SecurityTimerClient>> elapsedTimers;

   // iterate through the timer list and record elapsed timers
   for( auto clientEntry: mClientRep )
   {
      DIA_TR_INF( "Calling SecurityTimerClient::Tick()" );

      if( clientEntry->onSecurityTimerTick() )
      {
         DIA_TR_INF( "Timer of SecurityTimerClient is elapsed..." );
         // add the timer to the list of elapsed timers
         elapsedTimers.push_back( clientEntry );
      }
   }

   // remove elapsed timers from the client repository
   if( !elapsedTimers.empty() )
   {
      for( auto iter2 = elapsedTimers.begin(); iter2 != elapsedTimers.end(); ++iter2 )
      {
         DIA_TR_INF( "Removing SecurityTimerClient from repository..." );
         (void) removeTimerClient( *iter2 );
      }
   }

   // stop the timer if all signal timers are elapsed
   if( mClientRep.empty() )
   {
      DIA_TR_INF( "SecurityTimerClientRep is empty. Stop the timer !!" );
      stop();
   }
}

} // namespace security

} // namespace dia
