/*!
 * \file
 *
 * \brief      Active Object Base Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// project headers
#include "dia_ActiveObject.h"
#include "dia_ThreadMonitor.h"

// 3rd library headers

// C++ standard library headers
#include <cerrno>
#include <cstring>
#include <climits>
#include <stdlib.h>


namespace dia {

namespace ukernel {

// ------------------------------------------------------------------------------------------------

ActiveObject::ActiveObject( std::string const f_name )
   : m_threadName( std::move( f_name ) )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "name = %s", m_threadName.c_str() );

   int retVal { pthread_attr_init( &m_threadAttr ) }; // Coverity Fix(CID:139743)

   DIA_TR_INF( "pthread_attr_init returned %d", retVal );

   struct sched_param schedParams;

   retVal = getThreadSchedParam( schedParams );

   DIA_TR_INF( "sched param = %d", schedParams.sched_priority );

   size_t actStackSize { 0U };

   retVal = getThreadStackSize( actStackSize );

   DIA_TR_INF( "actStackSize = %u", actStackSize );
}

// ------------------------------------------------------------------------------------------------

ActiveObject::~ActiveObject()
{
   DIA_TR_SCOPE();
}

// ------------------------------------------------------------------------------------------------

void* ActiveObject::vThreadEntrypoint( void* f_obj_p )
{
   DIA_TR_SCOPE();

   if( nullptr != f_obj_p )
   {
      auto obj_p = static_cast<ActiveObject*>( f_obj_p );

      DIA_TR_MIN( "Thread entrypoint reached (name: \"%s\", pObj: %p)", obj_p->m_threadName.c_str(), obj_p );

      registerThread( obj_p->m_threadName );
      obj_p->vThreadInitialize();
      obj_p->vThreadEntrypointObject();
      obj_p->vThreadFinalize();
   }
   else
   {
      DIA_TR_WRN( "no object pointer!" );
   }

   return nullptr;
}

// ------------------------------------------------------------------------------------------------

void ActiveObject::vThreadInitialize()
{
   DIA_TR_SCOPE();
}

// ------------------------------------------------------------------------------------------------

void ActiveObject::vThreadFinalize()
{
   DIA_TR_SCOPE();
   // Now everything cleared up --- Exit this thread of execution
   pthread_exit( nullptr );
}

// ------------------------------------------------------------------------------------------------

tDiaResult ActiveObject::setActObjThreadAttr( int32_t const f_priority, int32_t const f_sched )
{
   size_t const curStackSize { std::max( getStackSize(), (size_t) PTHREAD_STACK_MIN ) };

   struct sched_param schedParams;
   size_t             actStackSize { 0U };
   auto               expStackSize = curStackSize;
   int32_t            retVal { -1 };

   // set stack size
   retVal = pthread_attr_setstacksize( &m_threadAttr, expStackSize );

   if( 0 != retVal )
   {
      DIA_TR_ERR( "pthread_attr_setstacksize returned %d", retVal );
   }

   // check if stack size setting was successful
   retVal = getThreadStackSize( actStackSize );

   if( expStackSize != actStackSize )
   {
      DIA_TR_ERR( "Set size of stack failed" );
   }

   int32_t prioMax { INT_MIN };
   int32_t prioMin { INT_MAX };

   // we need to check this for different scheduler
   //  - supported scheduler
   //    - Round Robin
   //    - FIFO
   if( SCHED_RR == f_sched )
   {
      prioMax = sched_get_priority_max( SCHED_RR );
      prioMin = sched_get_priority_min( SCHED_RR );

      // override the default of INHERIT_SCHED
      retVal = setThreadInheritSched( PTHREAD_EXPLICIT_SCHED );

      retVal = setThreadSchedPolicy( SCHED_RR );
   }
   else if( SCHED_FIFO == f_sched )
   {
      prioMax = sched_get_priority_max( SCHED_FIFO );
      prioMin = sched_get_priority_min( SCHED_FIFO );

      // override the default of INHERIT_SCHED
      retVal = setThreadInheritSched( PTHREAD_EXPLICIT_SCHED );

      retVal = setThreadSchedPolicy( SCHED_FIFO );
   }
   else // other scheduler
   {
      // currently, we have to do nothing ...
      prioMax = sched_get_priority_max( SCHED_OTHER );
      prioMin = sched_get_priority_min( SCHED_OTHER );
   }

   // safe to get existing scheduling param
   retVal = getThreadSchedParam( schedParams );

   int32_t threadPrio { prioMin };

   // set schedule priority, ensure the priority is in range of (min, max)
   // otherwise we will use the lowest priority

   if( f_priority < prioMin )
   {
      threadPrio = prioMin;
      DIA_TR_WRN( "Priority: %d is below prioMin (%d)! We will use %d for thread priority!", f_priority, prioMin, prioMin );
   }
   else if( f_priority > prioMax )
   {
      threadPrio = prioMax;
      DIA_TR_WRN( "Priority: %d exceeds prioMax (%d)! We will use %d for thread priority!", f_priority, prioMax, prioMax );
   }
   else
   {
      threadPrio = f_priority;
   }

   schedParams.sched_priority = static_cast<int>( threadPrio );

   retVal = pthread_attr_setschedparam( &m_threadAttr, &schedParams );

   if( 0 != retVal )
   {
      DIA_TR_ERR( "pthread_attr_setschedparam returned %d", retVal );
      errno = retVal;

      std::string errnoString( std::strerror( errno ) );
      DIA_TR_ERR( "#### errno %s as string %s ", std::to_string( errno ).c_str(), errnoString.c_str() );

      return DIA_FAILED;
   }
   DIA_TR_INF( "expStackSize=%u actStackSize=%u schedParams.sched_priority=%d", expStackSize, actStackSize, schedParams.sched_priority );

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

int32_t ActiveObject::getThreadStackSize( size_t& f_actStackSize )
{
   int32_t retVal { pthread_attr_getstacksize( &m_threadAttr, &f_actStackSize ) };

   if( 0 != retVal )
   {
      DIA_TR_ERR( "pthread_attr_getstacksize returned %d", retVal );
   }

   return retVal;
}

// ------------------------------------------------------------------------------------------------

int32_t ActiveObject::getThreadSchedParam( struct sched_param& f_schedParams )
{
   int32_t retVal { pthread_attr_getschedparam( &m_threadAttr, &f_schedParams ) };

   if( 0 != retVal )
   {
      DIA_TR_ERR( "pthread_attr_getschedparam returned %d", retVal );
   }

   return retVal;
}

// ------------------------------------------------------------------------------------------------

int32_t ActiveObject::setThreadInheritSched( int f_sched )
{
   int32_t retVal { pthread_attr_setinheritsched( &m_threadAttr, f_sched ) };

   if( 0 != retVal )
   {
      DIA_TR_ERR( "pthread_attr_setinheritsched returned %d", retVal );
   }

   return retVal;
}

// ------------------------------------------------------------------------------------------------

int32_t ActiveObject::setThreadSchedPolicy( int schedPolicy )
{
   int32_t retVal { pthread_attr_setschedpolicy( &m_threadAttr, schedPolicy ) };

   if( 0 != retVal )
   {
      DIA_TR_ERR( "pthread_attr_setschedpolicy returned %d", retVal );
   }

   return retVal;
}

// ------------------------------------------------------------------------------------------------

// FIFO scheduler
tDiaResult ActiveObject::startThread_FIFO()
{
   return startThread( getDefaultThreadPriority(), SCHED_FIFO );
}

// ------------------------------------------------------------------------------------------------

tDiaResult ActiveObject::startThread_FIFO( int32_t const f_priority )
{
   return startThread( f_priority, SCHED_FIFO );
}

// ------------------------------------------------------------------------------------------------

// Round-Robin scheduler
tDiaResult ActiveObject::startThread_RR()
{
   return startThread( getDefaultThreadPriority(), SCHED_RR );
}

// ------------------------------------------------------------------------------------------------

tDiaResult ActiveObject::startThread_RR( int32_t const f_priority )
{
   return startThread( f_priority, SCHED_RR );
}

// ------------------------------------------------------------------------------------------------

tDiaResult ActiveObject::startThread( int32_t const f_priority, int32_t const f_sched )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "Start thread with: priority = %i, scheduler = %i", f_priority, f_sched );

   // set thread attributes (depending on the used scheduler)
   setActObjThreadAttr( f_priority, f_sched );

   int retCode { pthread_create( &m_threadId, &m_threadAttr, &( ActiveObject::vThreadEntrypoint ), this ) };

   if( 0 != retCode )
   {
      // the contents of m_threadId are undefined in case of failure
      m_threadId = 0;
      // since pthread does not set errno we have to do this
      errno = retCode;

      std::string errnoString( std::strerror( errno ) );
      DIA_TR_ERR( "ActiveObject::startThread -- returnCode %i, as string %s ", errno, errnoString );
   }
   else
   {
      int const retVal { pthread_setname_np( m_threadId, m_threadName.substr( 0, MAX_THREAD_NAME_LENGTH() ).c_str() ) };

      if( 0 != retVal )
      {
         DIA_TR_ERR( "pthread_setname_np failed with %d - %s", retVal, m_threadName.c_str() );
      }

      DIA_TR_INF( "ActiveObject::startThread -- Thread created with m_threadName=\"%s\", m_threadId=0x%08X", m_threadName.c_str(), m_threadId );
   }

   return ( retCode == 0 ) ? DIA_SUCCESS : DIA_FAILED;
}

// ------------------------------------------------------------------------------------------------

void ActiveObject::join()
{
   DIA_TR_VRB( "m_threadId=0x%08X", m_threadId );

   if( 0U != m_threadId )
   {
      (void) pthread_join( m_threadId, nullptr );
   }
}

// ------------------------------------------------------------------------------------------------

tDiaResult ActiveObject::terminateThread()
{
   DIA_TR_SCOPE();

   DIA_TR_VRB( "m_threadId=0x%08X", m_threadId );

   if( 0U != m_threadId )
   {
      int const returnValue = pthread_join( m_threadId, nullptr );

      if( 0 != returnValue )
      {
         DIA_TR_ERR( "pthread_join on thread with ID = 0x%08X returned error (%d)", m_threadId, returnValue );
         //         DIA_ASSERT_ALWAYS();
      }
      else
      {
         DIA_TR_MIN( "pthread_join on thread with ID = 0x%08X succeeded", m_threadId );
      }

      m_threadId = 0U;
   }

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

int32_t ActiveObject::getDefaultThreadPriority() const
{
   int32_t const threadPrio { DIA_DEFAULT_THREAD_PRIORITY };

   DIA_TR_INF( "Thread Priority = %d (TID = 0x%08x)", threadPrio, m_threadId );

   return threadPrio;
}

// ------------------------------------------------------------------------------------------------

size_t ActiveObject::getStackSize() const
{
   // \todo Clarify the reason for this magic number of stack size (50000U)
   size_t const returnValue { m_defaultStackSize };

   //   if ( mPropThreadStackSize != DIA_PROP_INVALID_IDENTIFIER )
   //   {
   //      if ( dia_getProperty(mPropThreadStackSize,returnValue) != DIA_SUCCESS )
   //      {
   //         returnValue = DIA_C_U32_PLATFORM_DEFAULT_THREAD_STACK_SIZE;
   //         DIA_TR_INF( "### UNABLE TO RETRIEVE THREAD STACK SIZE. ASSUMING PLATFORM DEFAULT VALUE (0x%08x) ###",returnValue);
   //      }
   //   }

   DIA_TR_INF( "Thread Stack Size = %d (TID = 0x%08x)", returnValue, m_threadId );

   return returnValue;
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
