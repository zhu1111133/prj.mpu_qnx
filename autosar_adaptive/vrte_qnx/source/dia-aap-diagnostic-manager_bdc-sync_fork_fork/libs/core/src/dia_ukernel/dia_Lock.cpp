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
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_Lock.h>

// 3rd library headers

// C++ standard library headers
#include <cerrno>      //needed by ETIMEDOUT

namespace dia {

namespace ukernel {

// ------------------------------------------------------------------------------------------------

Lock::Lock( const char* f_name )
   : m_name( f_name )
{
//   DIA_DBG_TR_INF("dia::Lock::Lock \"%s\" this=%p", m_name.c_str(), this);
   int tempReturnValue { pthread_mutexattr_init( &m_attr ) };

//   if (0 != ret) DIA_DBG_TR_ERR("dia::Lock::Lock ERROR pthread_mutexattr_init returned %d. \"%s\"", ret, m_name.c_str());
   DIA_ASSERT( 0 == tempReturnValue );
   tempReturnValue = pthread_mutexattr_settype( &m_attr, PTHREAD_MUTEX_RECURSIVE );
//   if (0 != ret) DIA_DBG_TR_ERR("dia::Lock::Lock ERROR pthread_mutexattr_settype returned %d. \"%s\"", ret, m_name.c_str());
   DIA_ASSERT( 0 == tempReturnValue );
   tempReturnValue = pthread_mutex_init( &m_mutex, &m_attr );
//   if (0 != ret) DIA_DBG_TR_ERR("dia::Lock::Lock ERROR pthread_mutex_init returned %d. \"%s\"", ret, m_name.c_str());
   DIA_ASSERT( 0 == tempReturnValue );
}

// ------------------------------------------------------------------------------------------------

Lock::Lock( std::string const f_name )
   : m_name( std::move( f_name ) )
{
//   DIA_DBG_TR_INF("dia::Lock::Lock \"%s\" this=0x%08X", m_name.c_str(), this);
   int tempReturnValue { pthread_mutexattr_init( &m_attr ) };

//   if (0 != ret) DIA_DBG_TR_ERR("dia::Lock::Lock ERROR pthread_mutexattr_init returned %d. \"%s\"", returnValue, m_name.c_str());
   DIA_ASSERT( 0 == tempReturnValue );
   tempReturnValue = pthread_mutexattr_settype( &m_attr, PTHREAD_MUTEX_RECURSIVE );
//   if (0 != ret) DIA_DBG_TR_ERR("dia::Lock::Lock ERROR pthread_mutexattr_settype returned %d. \"%s\"", returnValue, m_name.c_str());
   DIA_ASSERT( 0 == tempReturnValue );
   tempReturnValue = pthread_mutex_init( &m_mutex, &m_attr );
//   if (0 != ret) DIA_DBG_TR_ERR("dia::Lock::Lock ERROR pthread_mutex_init returned %d. \"%s\"", ret, m_name.c_str());
   DIA_ASSERT( 0 == tempReturnValue );
}

// ------------------------------------------------------------------------------------------------

tDiaResult Lock::unlock()
{
   tDiaResult res { DIA_FAILED };

   if( amIOwner() )
   {
      // we decrease the lock counter BEFORE we release our ownership of this lock
      // - decreasing the counter after unlock can lead to a race problem
      --m_lockCount;
      int retVal { pthread_mutex_unlock( &m_mutex ) };

      if( 0 == retVal )
      {
         res = DIA_SUCCESS;
      }
      else
      {
         ++m_lockCount;
      }
   }

   return res;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Lock::lock()
{
   pthread_mutex_lock( &m_mutex );
   ++m_lockCount;
   m_threadId = pthread_self();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult Lock::lock( uint32_t f_timeoutInMilliSec )
{
   tDiaResult retCode { DIA_SUCCESS };

   timespec currentTimeSpec;

   currentTimeSpec.tv_sec  = static_cast<long>( f_timeoutInMilliSec / 1000U );
   currentTimeSpec.tv_nsec = static_cast<long>( ( f_timeoutInMilliSec % 1000U ) * 1000000U );

   auto posixRes { pthread_mutex_timedlock( &m_mutex, &currentTimeSpec ) };

   if( 0 != posixRes )
   {
      DIA_TR_INF( "dia::Lock::lock(timeoutMsec=%u) \"%s\" returned DIA_E_LOCK_TIMEOUT", f_timeoutInMilliSec, m_name.c_str() );
      retCode = DIA_FAILED; //DIA_E_LOCK_TIMEOUT;
   }
   else
   {
      ++m_lockCount;
      m_threadId = pthread_self();
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

bool Lock::amIOwner()
{
   return( m_lockCount && pthread_equal( m_threadId, pthread_self() ) );
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
