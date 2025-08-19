/*!
 * \file
 *
 * \brief      Thread Monitoring Class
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
#include "dia_core.h"
#include "dia_ThreadMonitor.h"
#include "dia_LockScope.h"
#include "dia_HashCalculator.h"

// 3rd library headers

// C++ standard library headers
#include <unistd.h>        //lint !e537  kaa1hi: repeatedly included header file without standard include guard
#include <pthread.h>       //lint !e537  kaa1hi: repeatedly included header file without standard include guard
#include <sched.h>
#include <vector>
#include <algorithm>

// the following variable is stored in thread local storage
//__thread int tlsThreadID;

namespace dia {

namespace ukernel {

t_ThreadMonitorFP g_createInstanceOfThreadMonitorFP { ThreadMonitor::createInstance };
t_ThreadMonitorFP g_getInstanceOfThreadMonitorFP { ThreadMonitor::getInstance };
t_voidFP          g_releaseInstanceOfThreadMonitorFP { ThreadMonitor::deleteInstance };
t_voidFP          g_shutdownInstanceOfThreadMonitorFP { ThreadMonitor::shutdownInstance };

void setThreadMonitorFunctionPointers
(
   t_ThreadMonitorFP createInstanceOfThreadMonitor,
   t_ThreadMonitorFP getInstanceOfThreadMonitor,
   t_voidFP          releaseInstanceOfThreadMonitor,
   t_voidFP          shutdownInstanceOfThreadMonitor
)
{
   g_createInstanceOfThreadMonitorFP   = createInstanceOfThreadMonitor;
   g_getInstanceOfThreadMonitorFP      = getInstanceOfThreadMonitor;
   g_releaseInstanceOfThreadMonitorFP  = releaseInstanceOfThreadMonitor;
   g_shutdownInstanceOfThreadMonitorFP = shutdownInstanceOfThreadMonitor;
}

bool ThreadMonitor::m_isShutdown { false };

ThreadMonitor* ThreadMonitor::m_instance_p { nullptr };

__thread int ThreadMonitor::m_tlsThreadId;

// ------------------------------------------------------------------------------------------------

ThreadMonitor* createInstanceOfThreadMonitor()
{
   return g_createInstanceOfThreadMonitorFP();
}

// ------------------------------------------------------------------------------------------------

ThreadMonitor* getInstanceOfThreadMonitor()
{
   return g_getInstanceOfThreadMonitorFP();
}

// ------------------------------------------------------------------------------------------------

void releaseInstanceOfThreadMonitor()
{
   DIA_TR_SCOPE();
   g_releaseInstanceOfThreadMonitorFP();
}

// ------------------------------------------------------------------------------------------------

void shutdownInstanceOfThreadMonitor()
{
   DIA_TR_SCOPE();
   g_shutdownInstanceOfThreadMonitorFP();
}

// ------------------------------------------------------------------------------------------------

ThreadMonitor::ThreadMonitorBody::ThreadMonitorBody()
   : m_syncObj( "dia::ThreadMonitor_LK" )
{
}

// ------------------------------------------------------------------------------------------------

ThreadMonitor* ThreadMonitor::createInstance()
{
   m_isShutdown = false;

   return getInstance();
}

// ------------------------------------------------------------------------------------------------

ThreadMonitor* ThreadMonitor::getInstance()
{
   if( m_isShutdown )
   {
      return( nullptr );
   }

   if( nullptr == m_instance_p )
   {
      m_instance_p = new ThreadMonitor;

      if( m_instance_p->setup() != DIA_SUCCESS )
      {
         delete m_instance_p;
         m_instance_p = nullptr;
      }
   }

   return m_instance_p;
}

// ------------------------------------------------------------------------------------------------

void ThreadMonitor::deleteInstance()
{
   if( nullptr != m_instance_p )
   {
      (void) m_instance_p->tearDown();
      delete m_instance_p;
      m_instance_p = nullptr;
   }
}

// ------------------------------------------------------------------------------------------------

void ThreadMonitor::shutdownInstance()
{
   m_isShutdown = true;
   deleteInstance();
}

// ------------------------------------------------------------------------------------------------

ThreadMonitor::ThreadMonitor()
   : m_setupDone( false )
{
}

// ------------------------------------------------------------------------------------------------

tDiaResult ThreadMonitor::setup()
{
   DIA_TR_SCOPE();

   if( m_setupDone )
   {
      return DIA_SUCCESS;
   }

   m_body_p = new ThreadMonitorBody;

   m_setupDone = true;

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult ThreadMonitor::tearDown()
{
   DIA_TR_SCOPE();

   delete m_body_p;
   m_body_p = nullptr;

   m_setupDone          = false;
   ThreadInfo::s_serial = 0;

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult ThreadMonitor::registerThread( const char* f_name_p )
{
   DIA_TR_SCOPE();

   std::string strName( f_name_p );

   return registerThread( strName );
}

// ------------------------------------------------------------------------------------------------

tDiaResult ThreadMonitor::registerThread( const std::string& f_name )
{
   DIA_TR_SCOPE();

   LockScope oLock( m_body_p->m_syncObj );

   tDiaResult retCode { DIA_SUCCESS };

   // calculate hash code from string and check if the string was already registered
   UID nameUID { getHashCodeFromString( f_name ) };

   std::map<UID, ThreadInfo*>::iterator itFoundThreadInfo { m_threadInfoRep.find( nameUID ) };

   if( itFoundThreadInfo == m_threadInfoRep.end() )
   {
      // create new thread info element and store thread identifier in thread local variable
      ThreadInfo* pThreadInfo { new ThreadInfo( f_name ) };

      m_threadInfoRep[nameUID]                             = pThreadInfo;
      m_sysThreadInfoRep[pThreadInfo->getSystemThreadId()] = pThreadInfo;
      m_tlsThreadId                                        = pThreadInfo->getThreadId();
      DIA_TR_INF( "Registered Thread: name='%s', shortName='%s', threadID = %d, sysThreadID = 0x%x)",
                  f_name.c_str(), pThreadInfo->getShortName().c_str(), pThreadInfo->getThreadId(), pThreadInfo->getSystemThreadId()
                  );
   }
   else
   {
      retCode = DIA_E_THREAD_ALREADY_REGISTERED;
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

tDiaResult ThreadMonitor::registerThread( const std::string& f_name, const std::string& f_shortName )
{
   DIA_TR_SCOPE();

   LockScope oLock( m_body_p->m_syncObj );

   tDiaResult retCode { DIA_SUCCESS };
   UID        nameUID { getHashCodeFromString( f_name ) };

   std::map<UID, ThreadInfo*>::iterator itFoundThreadInfo { m_threadInfoRep.find( nameUID ) };

   if( itFoundThreadInfo == m_threadInfoRep.end() )
   {
      ThreadInfo* pThreadInfo { new ThreadInfo( f_name, f_shortName ) };

      m_threadInfoRep[nameUID]                             = pThreadInfo;
      m_sysThreadInfoRep[pThreadInfo->getSystemThreadId()] = pThreadInfo;
      m_tlsThreadId                                        = pThreadInfo->getThreadId();
      DIA_TR_INF( "Registered Thread: name='%s', shortName='%s', threadID = %d, sysThreadID = %x)",
                  f_name.c_str(), f_shortName.c_str(), pThreadInfo->getThreadId(), pThreadInfo->getSystemThreadId()
                  );
   }
   else
   {
      retCode = DIA_E_THREAD_ALREADY_REGISTERED;
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

tDiaResult ThreadMonitor::unregisterThread()
{
   DIA_TR_SCOPE();

   LockScope oLock( m_body_p->m_syncObj );

   pthread_t myThreadId { pthread_self() };

   std::map<pthread_t, ThreadInfo*>::iterator itFoundSysThreadInfo { m_sysThreadInfoRep.find( myThreadId ) };

   if( itFoundSysThreadInfo != m_sysThreadInfoRep.end() )
   {
      ThreadInfo* pThreadInfo { itFoundSysThreadInfo->second };

      if( nullptr != pThreadInfo )
      {
         std::map<UID, ThreadInfo*>::iterator iter2 { m_threadInfoRep.find( pThreadInfo->getUID() ) };

         if( iter2 != m_threadInfoRep.end() )
         {
            m_threadInfoRep.erase( iter2 );
         }

         m_sysThreadInfoRep.erase( itFoundSysThreadInfo );
         delete pThreadInfo;
         pThreadInfo   = nullptr;
         m_tlsThreadId = 0;
      }
      else
      {
         DIA_TR_WRN( "pThreadInfo is a nullptr." );
      }
   }

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult ThreadMonitor::unregisterThread( const std::string& f_name )
{
   DIA_TR_SCOPE();

   LockScope oLock( m_body_p->m_syncObj );

   UID nameUID { getHashCodeFromString( f_name ) };

   std::map<UID, ThreadInfo*>::iterator itFoundThreadInfo { m_threadInfoRep.find( nameUID ) };

   if( itFoundThreadInfo != m_threadInfoRep.end() )
   {
      ThreadInfo* pThreadInfo { itFoundThreadInfo->second };

      if( nullptr != pThreadInfo )
      {
         std::map<pthread_t, ThreadInfo*>::iterator iter2 { m_sysThreadInfoRep.find( pThreadInfo->getSystemThreadId() ) };

         if( iter2 != m_sysThreadInfoRep.end() )
         {
            m_sysThreadInfoRep.erase( iter2 );
         }

         m_threadInfoRep.erase( itFoundThreadInfo );
         delete pThreadInfo;
         pThreadInfo   = nullptr;
         m_tlsThreadId = 0;
      }
      else
      {
         DIA_TR_WRN( "pThreadInfo is a nullptr." );
      }
   }
   else
   {
      DIA_TR_WRN( "Thread '%s' is not registered.", f_name.c_str() );

      return DIA_FAILED;
   }

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

int ThreadMonitor::getCurrentThreadId() const
{
   return ( 0 < m_tlsThreadId ) ? m_tlsThreadId : -1;
//
//   int threadID = pthread_self();
//
//   std::map<int,ThreadInfo*>::const_iterator iter = m_sysThreadInfoRep.find(threadID);
//   return ( iter != m_sysThreadInfoRep.end() && iter->second ) ? iter->second->getThreadId() : -1;
}

// ------------------------------------------------------------------------------------------------

bool ThreadMonitor::isSetup() const
{
   return m_setupDone;
}

// ------------------------------------------------------------------------------------------------

size_t ThreadMonitor::getNumberOfRegisteredThreads() const
{
   return m_threadInfoRep.size();
}

// ------------------------------------------------------------------------------------------------

tDiaResult registerThread( const std::string& f_name, const std::string& f_shortName )
{
   ThreadMonitor* monitor_p { getInstanceOfThreadMonitor() };

   return ( nullptr != monitor_p ) ? monitor_p->registerThread( f_name, f_shortName ) : DIA_FAILED;
}

// ------------------------------------------------------------------------------------------------

tDiaResult registerThread( const std::string& f_name )
{
   ThreadMonitor* monitor_p { getInstanceOfThreadMonitor() };

   return ( nullptr != monitor_p ) ? monitor_p->registerThread( f_name ) : DIA_FAILED;
}

// ------------------------------------------------------------------------------------------------

tDiaResult unregisterThread()
{
   ThreadMonitor* monitor_p { getInstanceOfThreadMonitor() };

   return ( nullptr != monitor_p ) ? monitor_p->unregisterThread() : DIA_FAILED;
}

// ------------------------------------------------------------------------------------------------

tDiaResult unregisterThread( const std::string& f_name )
{
   ThreadMonitor* monitor_p { getInstanceOfThreadMonitor() };

   return ( nullptr != monitor_p ) ? monitor_p->unregisterThread( f_name ) : DIA_FAILED;
}

// ------------------------------------------------------------------------------------------------

int getCurrentThreadId()
{
   int            retCode { -2 };
   ThreadMonitor* monitor_p { getInstanceOfThreadMonitor() };

   if( nullptr != monitor_p )
   {
      retCode = monitor_p->getCurrentThreadId();
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

void logThreadInfo()
{
   ThreadMonitor* monitor_p { getInstanceOfThreadMonitor() };

   if( nullptr != monitor_p )
   {
      monitor_p->logThreadInfo();
   }
}

// ------------------------------------------------------------------------------------------------

pthread_t getCurrentSystemThreadId()
{
   return pthread_self();
}

// ------------------------------------------------------------------------------------------------

int getCurrentThreadCpuAffinity()
{
#if defined ( __QNXNTO__ ) // QNX -- provide correct implementation
   return 0;
#else
   return sched_getcpu();
#endif
}

// ------------------------------------------------------------------------------------------------

bool compareThreadId( ThreadInfo* f_left_p, ThreadInfo* f_right_p )
{
   bool returnValue { false };

   if( ( nullptr != f_left_p ) && ( nullptr != f_right_p ) )
   {
      returnValue = ( f_left_p->getThreadId() > f_right_p->getThreadId() );
   }

   return returnValue;
}

// ------------------------------------------------------------------------------------------------

template<typename TPair>
struct SecondPairType
{
   typename TPair::second_type operator()( const TPair& f_p ) const
   {
      return f_p.second;
   }
};

// ------------------------------------------------------------------------------------------------

template<typename TMap>
SecondPairType<typename TMap::value_type> secondMapType( const TMap& /*m*/ )
{
   return SecondPairType<typename TMap::value_type>();
}

// ------------------------------------------------------------------------------------------------

void ThreadMonitor::logThreadInfo() const
{
   LockScope oLock( m_body_p->m_syncObj );

   std::vector<ThreadInfo*> threadInfoVec;

   std::transform( m_threadInfoRep.begin(), m_threadInfoRep.end(), std::back_inserter( threadInfoVec ), secondMapType( m_threadInfoRep ) );
   std::sort( threadInfoVec.begin(), threadInfoVec.end(), compareThreadId ); //lint !e864 Info: Expression possibly depends on order of evaluation

   DIA_TR_FAT( "### Diagnostics Thread Info #########################" );
   DIA_TR_FAT( "#" );

   for( auto const& itCurrentThreadInfo : threadInfoVec )
   {
      DIA_TR_FAT( "# [%02d]: Name='%s', SysThreadID = 0x%x", itCurrentThreadInfo->getThreadId(), itCurrentThreadInfo->getName().c_str(), itCurrentThreadInfo->getSystemThreadId() );
   }
   DIA_TR_FAT( "#" );
   DIA_TR_FAT( "#####################################################" );
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
