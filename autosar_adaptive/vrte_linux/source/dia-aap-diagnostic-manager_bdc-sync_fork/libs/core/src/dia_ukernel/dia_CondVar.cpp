/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2012-2021 Robert Bosch GmbH. All rights reserved.
 */
// C++ standard library headers

// 3rd library headers

// project headers
#include <dia_CondVar.h>
#include <dia_Timer.h>

namespace dia {

namespace ukernel {

CondVar::CondVar( const char* f_name_p, const uint32_t f_initMask )
   : m_name{ f_name_p },
     m_eventMask{ f_initMask },
     m_waitMask{ DIA_C_CONDVAR_EVENT_BROADCAST }
{
   int ret { pthread_cond_init( &m_condVar, nullptr ) };

   DIA_ASSERT( 0 == ret );
   ret = pthread_mutexattr_init( &m_attr );
   DIA_ASSERT( 0 == ret );
   ret = pthread_mutexattr_settype( &m_attr, PTHREAD_MUTEX_RECURSIVE );
   DIA_ASSERT( 0 == ret );
   ret = pthread_mutex_init( &m_mutex, &m_attr );
   DIA_ASSERT( 0 == ret );
}

// -------------------------------------------------------------------------------------------------

CondVar::~CondVar() noexcept
{
   /*DIA_ASSERT( 0==*/ pthread_cond_destroy( &m_condVar ) /*)*/;
   /*DIA_ASSERT( 0==*/ pthread_mutex_destroy( &m_mutex ) /*)*/;
   /*DIA_ASSERT( 0==*/ pthread_mutexattr_destroy( &m_attr ) /*)*/;
}

// -------------------------------------------------------------------------------------------------

tDiaResult CondVar::wait( const uint32_t f_condMask, const uint32_t f_timeoutMsec )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "CondVar (%s, %p) condMask 0x%08x, EventMask 0x%08x, Timeout 0x%08x (decimal %u)", m_name.c_str(), this, f_condMask, m_eventMask,
               f_timeoutMsec, f_timeoutMsec );

   tDiaResult retVal { DIA_SUCCESS };

   // lock before accessing m_eventMask and m_waitMask
   pthread_mutex_lock( &m_mutex );

   // check if at least a single bit (condition) is matching
   if( 0U == ( m_eventMask & f_condMask ) )
   {
      // none of the conditions is true, so we have to wait until condition is fullfilled or timed out
      // add broadcast bit
      // TODO: This overwrites the old value of m_waitMask without taking it into account
      m_waitMask = f_condMask | DIA_C_CONDVAR_EVENT_BROADCAST;

      // lock mutex, needed for pthread_cond_timedwait() or pthread_cond_wait()

      // create a Timer if we dont want to wait forever
      if( DIA_C_CONDVAR_TIMEOUT_FOREVER != f_timeoutMsec )
      {
         //         DIA_TR_INF("m_name = %s (*this = %p) timeoutMsec != DIA_C_CONDVAR_TIMEOUT_FOREVER", m_name.c_str(), this);
         uint64_t startTimeMs { Timer::getClockMs() };
         timespec timeoutTimeSpec;
         Timer::fillTimeSpec( timeoutTimeSpec, startTimeMs + f_timeoutMsec );

         //         DIA_TR_INF("timeSpec tv_sec=%d tv_nsec=%d", timeSpec.tv_sec, timeSpec.tv_nsec );

         int32_t const rc { pthread_cond_timedwait( &m_condVar, &m_mutex, &timeoutTimeSpec ) };
         DIA_TR_INF( "CondVarWait::wait (%s) pthread_cond_timedwait returned %d took %llu ms", m_name.c_str(), rc, Timer::getClockMs() - startTimeMs );

         switch( rc )
         {
            case 0: {
               /* OK, nothing to do */
            }
            break;

            case ETIMEDOUT: {
               DIA_TR_MIN( "m_name = %s (*this = %p) returned DIA_E_CONDVAR_TIMEOUT", m_name.c_str(), this );
               retVal = DIA_E_CONDVAR_TIMEOUT;
            }
            break;

            case EINVAL: {
               DIA_TR_ERR( "m_name = %s (*this = %p) returned DIA_E_CONDVAR_FAILED (EINVAL)", m_name.c_str(), this );
               retVal = DIA_E_CONDVAR_FAILED;
            }
            break;

            case EPERM: {
               DIA_TR_ERR( "m_name = %s (*this = %p) returned DIA_E_CONDVAR_FAILED (EPERM)", m_name.c_str(), this );
               retVal = DIA_E_CONDVAR_FAILED;
            }
            break;

            default: {
               DIA_TR_ERR( "m_name = %s (*this = %p) returned DIA_E_CONDVAR_FAILED (unknown error dec %d)", m_name.c_str(), this, rc );
               retVal = DIA_E_CONDVAR_FAILED;
            }
            break;
         }
      }
      else // we will wait until CondVar gets signaled
      {
         int32_t const retCode { pthread_cond_wait( &m_condVar, &m_mutex ) };
         // DIA_TR_INF("CondVarWait::wait pthread_cond_wait (%s, %p) returned %d", m_name.c_str(), this, retCode );

         switch( retCode )
         {
            case 0: {
               /* OK, nothing to do */
            }
            break;

            case ETIMEDOUT: {
               DIA_TR_MIN( "m_name = %s (*this = %p) returned DIA_E_CONDVAR_TIMEOUT", this, m_name.c_str() );
               retVal = DIA_E_CONDVAR_TIMEOUT;
            }
            break;

            case EINVAL: {
               DIA_TR_ERR( "m_name = %s (*this = %p) returned DIA_E_CONDVAR_FAILED (EINVAL)", this, m_name.c_str() );
               retVal = DIA_E_CONDVAR_FAILED;
            }
            break;

            case EPERM: {
               DIA_TR_ERR( "m_name = %s (*this = %p) returned DIA_E_CONDVAR_FAILED (EPERM)", this, m_name.c_str() );
               retVal = DIA_E_CONDVAR_FAILED;
            }
            break;

            default: {
               DIA_TR_MIN( "m_name = %s (*this = %p) returned DIA_E_CONDVAR_FAILED (unknown error dec %d)", m_name.c_str(), this, retCode );
               retVal = DIA_E_CONDVAR_FAILED;
            }
            break;
         }
      }
   }

   // if broadcast bit is set, remove it
   if( m_eventMask & DIA_C_CONDVAR_EVENT_BROADCAST )
   {
      m_eventMask &= ( ~DIA_C_CONDVAR_EVENT_BROADCAST );
   }

   int32_t const retVal_unlock { pthread_mutex_unlock( &m_mutex ) };

   if( retVal_unlock )
   {
      DIA_TR_FAT( "CondVar::wait(): pthread_mutex_unlock failed (%d)", retVal_unlock );
      retVal = DIA_E_CONDVAR_FAILED;
   }

   //   DIA_TR_INF("CondVarWait::wait (%s, %p) returned 0x%08X", m_name.c_str(), this, retVal);
   return retVal;
}

// -------------------------------------------------------------------------------------------------

tDiaResult CondVar::signal( uint32_t const f_condMask, bool const f_state )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   DIA_TR_INF( "m_name = %s (*this = %p) m_eventMask=0x%08X, condMask=0x%08X, m_waitMask=0x%08X, state %s", m_name.c_str(), this, m_eventMask,
               f_condMask, m_waitMask, ( f_state ? "true" : "false" ) );

   bool needsSignaling { false };

   // lock before accessing m_eventMask and m_waitMask
   pthread_mutex_lock( &m_mutex );

   // if state is true we will add f_condMask to m_eventMask otherwise remove f_condMask from m_eventMask
   if( f_state )
   {
      m_eventMask |= f_condMask;
   }
   else
   {
      m_eventMask &= ( ~f_condMask );
   }

   if( 0U != ( m_eventMask & ( m_waitMask & ( ~DIA_C_CONDVAR_EVENT_BROADCAST ) ) ) )
   {
      needsSignaling = true;
   }

   pthread_mutex_unlock( &m_mutex );

   if( needsSignaling )
   {
      int32_t const retVal { pthread_cond_signal( &m_condVar ) };

      if( 0 < retVal )
      {
         DIA_TR_FAT( "pthread_cond_signal failed (%d)", retVal );
         retCode = DIA_E_CONDVAR_FAILED;
      }
   }

   return retCode;
}

// -------------------------------------------------------------------------------------------------

bool CondVar::checkSignal( uint32_t const f_condMask ) const
{
   return( 0U != ( m_eventMask & f_condMask ) );
}

// -------------------------------------------------------------------------------------------------

//! Use pthread_cond_broadcast to release condition variable
tDiaResult CondVar::broadcast()
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   // lock before accessing m_eventMask and m_waitMask
   pthread_mutex_lock( &m_mutex );
   DIA_TR_INF( "m_name = %s (*this = %p) m_eventMask==0x%08X", m_name.c_str(), this, m_eventMask );
   // add broadcast bit
   m_eventMask |= DIA_C_CONDVAR_EVENT_BROADCAST;
   pthread_mutex_unlock( &m_mutex );
   const int rc = pthread_cond_broadcast( &m_condVar );

   if( 0 != rc )
   {
      retCode = DIA_FAILED;
      DIA_TR_FAT( "m_name = %s (*this = %p) pthread_cond_broadcast returned %d", m_name.c_str(), this, rc );
   }

   DIA_TR_INF( "m_name = %s (*this = %p) pthread_cond_broadcast returned 0x%08X", m_name.c_str(), this, retCode );

   return retCode;
}

// -------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
