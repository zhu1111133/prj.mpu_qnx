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
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_core.h"
#include "dia_ThreadMonitor.h"
#include "dia_LockScope.h"
#include "dia_HashCalculator.h"

#include <unistd.h>        //lint !e537  kaa1hi: repeatedly included header file without standard include guard
#include <pthread.h>       //lint !e537  kaa1hi: repeatedly included header file without standard include guard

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

bool ThreadMonitor::mIsShutdown { false };

ThreadMonitor* ThreadMonitor::mpInstance { nullptr };

int ThreadInfo::mSerial { 0 };

__thread int ThreadMonitor::mTLSThreadID;

//---------------------------------------------------------------------------------------------------------------------

ThreadInfo::ThreadInfo( std::string const f_ThreadName )
   : Object(),
     ObjectWithUID( std::move( f_ThreadName ) ),
     mThreadID( ++mSerial )
{
   mSystemThreadID = pthread_self();
}

//---------------------------------------------------------------------------------------------------------------------

ThreadInfo::ThreadInfo( std::string const f_ThreadName, std::string const f_ThreadShortName )
   : Object(),
     ObjectWithUID( std::move( f_ThreadName ) ),
     mShortName( std::move( f_ThreadShortName ) ),
     mThreadID( ++mSerial )
{
   mSystemThreadID = pthread_self();
}

//---------------------------------------------------------------------------------------------------------------------

ThreadMonitor* createInstanceOfThreadMonitor()
{
//   DIA_TR_SCOPE();
   return g_createInstanceOfThreadMonitorFP();
}

//---------------------------------------------------------------------------------------------------------------------

ThreadMonitor* getInstanceOfThreadMonitor()
{
//   DIA_TR_SCOPE();
   return g_getInstanceOfThreadMonitorFP();
}

//---------------------------------------------------------------------------------------------------------------------

void releaseInstanceOfThreadMonitor()
{
   DIA_TR_SCOPE();
   g_releaseInstanceOfThreadMonitorFP();
}

//---------------------------------------------------------------------------------------------------------------------

void shutdownInstanceOfThreadMonitor()
{
   DIA_TR_SCOPE();
   g_shutdownInstanceOfThreadMonitorFP();
}

//---------------------------------------------------------------------------------------------------------------------

ThreadMonitor::ThreadMonitorBody::ThreadMonitorBody()
   : mSyncObj( "dia::ThreadMonitor_LK" )
{
}

//---------------------------------------------------------------------------------------------------------------------

ThreadMonitor* ThreadMonitor::createInstance()
{
   mIsShutdown = false;

   return getInstance();
}

//---------------------------------------------------------------------------------------------------------------------

ThreadMonitor* ThreadMonitor::getInstance()
{
   if( mIsShutdown )
   {
      return( nullptr );
   }

   if( nullptr == mpInstance )
   {
      mpInstance = new ThreadMonitor;

      if( nullptr != mpInstance )
      {
         if( mpInstance->setup() != DIA_SUCCESS )
         {
            delete mpInstance;
            mpInstance = nullptr;
         }
      }
   }

   return mpInstance;
}

//---------------------------------------------------------------------------------------------------------------------

void ThreadMonitor::deleteInstance()
{
   if( nullptr != mpInstance )
   {
      (void) mpInstance->tearDown();
      delete mpInstance;
      mpInstance = nullptr;
   }
}

//---------------------------------------------------------------------------------------------------------------------

void ThreadMonitor::shutdownInstance()
{
   mIsShutdown = true;
   deleteInstance();
}

//---------------------------------------------------------------------------------------------------------------------

ThreadMonitor::ThreadMonitor()
   : mIsSetup( false )
{
}

//---------------------------------------------------------------------------------------------------------------------

tDiaResult ThreadMonitor::setup()
{
   DIA_TR_SCOPE();

   if( mIsSetup )
   {
      return DIA_SUCCESS;
   }

   mpBody = new ThreadMonitorBody;

   // TODO use exception handler instead! new will never return a nullptr
   if( nullptr == mpBody )
   {
      return DIA_FAILED;
   }

   mIsSetup = true;

   return DIA_SUCCESS;
}

//---------------------------------------------------------------------------------------------------------------------

tDiaResult ThreadMonitor::tearDown()
{
   DIA_TR_SCOPE();

   delete mpBody;
   mpBody = nullptr;

   mIsSetup            = false;
   ThreadInfo::mSerial = 0;

   return DIA_SUCCESS;
}

//---------------------------------------------------------------------------------------------------------------------

tDiaResult ThreadMonitor::registerThread( const char* f_pName )
{
   DIA_TR_SCOPE();

   std::string strName( f_pName );

   return registerThread( strName );
}

//---------------------------------------------------------------------------------------------------------------------

tDiaResult ThreadMonitor::registerThread( const std::string& f_Name )
{
   DIA_TR_SCOPE();

   LockScope oLock( mpBody->mSyncObj );

   tDiaResult retCode { DIA_SUCCESS };

   // calculate hash code from string and check if the string was already registered
   UID nameUID { getHashCodeFromString( f_Name ) };

   std::map<UID, ThreadInfo*>::iterator itFoundThreadInfo { mThreadInfoRep.find( nameUID ) };

   if( itFoundThreadInfo == mThreadInfoRep.end() )
   {
      // create new thread info element and store thread identifier in thread local variable
      ThreadInfo* pThreadInfo { new ThreadInfo( f_Name ) };

      if( nullptr != pThreadInfo )
      {
         mThreadInfoRep[nameUID]                             = pThreadInfo;
         mSysThreadInfoRep[pThreadInfo->getSystemThreadID()] = pThreadInfo;
         mTLSThreadID                                        = pThreadInfo->getThreadID();
         DIA_TR_INF( "Registered Thread: name='%s', shortName='%s', threadID = %d, sysThreadID = 0x%x)",
                     f_Name.c_str(), pThreadInfo->getShortName().c_str(), pThreadInfo->getThreadID(), pThreadInfo->getSystemThreadID()
                     );
      }
      else
      {
         DIA_TR_INF( "FAILED TO REGISTER THREAD '%s'", f_Name.c_str() );
         retCode = DIA_FAILED;
      }
   }
   else
   {
      retCode = DIA_E_THREAD_ALREADY_REGISTERED;
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult ThreadMonitor::registerThread( const std::string& f_Name, const std::string& f_ShortName )
{
   DIA_TR_SCOPE();

   LockScope oLock( mpBody->mSyncObj );

   tDiaResult retCode { DIA_SUCCESS };
   UID        nameUID { getHashCodeFromString( f_Name ) };

   std::map<UID, ThreadInfo*>::iterator itFoundThreadInfo { mThreadInfoRep.find( nameUID ) };

   if( itFoundThreadInfo == mThreadInfoRep.end() )
   {
      ThreadInfo* pThreadInfo { new ThreadInfo( f_Name, f_ShortName ) };

      if( nullptr != pThreadInfo )
      {
         mThreadInfoRep[nameUID]                             = pThreadInfo;
         mSysThreadInfoRep[pThreadInfo->getSystemThreadID()] = pThreadInfo;
         mTLSThreadID                                        = pThreadInfo->getThreadID();
         DIA_TR_INF( "Registered Thread: name='%s', shortName='%s', threadID = %d, sysThreadID = %x)",
                     f_Name.c_str(), f_ShortName.c_str(), pThreadInfo->getThreadID(), pThreadInfo->getSystemThreadID()
                     );
      }
      else
      {
         DIA_TR_INF( "FAILED TO REGISTER THREAD '%s'", f_Name.c_str() );
         retCode = DIA_FAILED;
      }
   }
   else
   {
      retCode = DIA_E_THREAD_ALREADY_REGISTERED;
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult ThreadMonitor::unregisterThread()
{
   DIA_TR_SCOPE();

   LockScope oLock( mpBody->mSyncObj );

   pthread_t myThreadId { pthread_self() };

   std::map<pthread_t, ThreadInfo*>::iterator itFoundSysThreadInfo { mSysThreadInfoRep.find( myThreadId ) };

   if( itFoundSysThreadInfo != mSysThreadInfoRep.end() )
   {
      ThreadInfo* pThreadInfo { itFoundSysThreadInfo->second };

      if( nullptr != pThreadInfo )
      {
         std::map<UID, ThreadInfo*>::iterator iter2 { mThreadInfoRep.find( pThreadInfo->getUID() ) };

         if( iter2 != mThreadInfoRep.end() )
         {
            mThreadInfoRep.erase( iter2 );
         }

         mSysThreadInfoRep.erase( itFoundSysThreadInfo );
         delete pThreadInfo;
         pThreadInfo  = nullptr;
         mTLSThreadID = 0;
      }
      else
      {
         DIA_TR_WRN( "pThreadInfo is a nullptr." );
      }
   }

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult ThreadMonitor::unregisterThread( const std::string& f_Name )
{
   DIA_TR_SCOPE();

   LockScope oLock( mpBody->mSyncObj );

   UID nameUID { getHashCodeFromString( f_Name ) };

   std::map<UID, ThreadInfo*>::iterator itFoundThreadInfo { mThreadInfoRep.find( nameUID ) };

   if( itFoundThreadInfo != mThreadInfoRep.end() )
   {
      ThreadInfo* pThreadInfo { itFoundThreadInfo->second };

      if( nullptr != pThreadInfo )
      {
         std::map<pthread_t, ThreadInfo*>::iterator iter2 { mSysThreadInfoRep.find( pThreadInfo->getSystemThreadID() ) };

         if( iter2 != mSysThreadInfoRep.end() )
         {
            mSysThreadInfoRep.erase( iter2 );
         }

         mThreadInfoRep.erase( itFoundThreadInfo );
         delete pThreadInfo;
         pThreadInfo  = nullptr;
         mTLSThreadID = 0;
      }
      else
      {
         DIA_TR_WRN( "pThreadInfo is a nullptr." );
      }
   }

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

int ThreadMonitor::getCurrentThreadID() const
{
   return ( 0 < mTLSThreadID ) ? mTLSThreadID : -1;
//
//   int threadID = pthread_self();
//
//   std::map<int,ThreadInfo*>::const_iterator iter = mSysThreadInfoRep.find(threadID);
//   return ( iter != mSysThreadInfoRep.end() && iter->second ) ? iter->second->getThreadID() : -1;
}

//-----------------------------------------------------------------------------

tDiaResult registerThread( const std::string& f_Name, const std::string& f_ShortName )
{
   ThreadMonitor* pMonitor { getInstanceOfThreadMonitor() };

   return ( nullptr != pMonitor ) ? pMonitor->registerThread( f_Name, f_ShortName ) : DIA_FAILED;
}

//-----------------------------------------------------------------------------

tDiaResult registerThread( const std::string& f_Name )
{
   ThreadMonitor* pMonitor { getInstanceOfThreadMonitor() };

   return ( nullptr != pMonitor ) ? pMonitor->registerThread( f_Name ) : DIA_FAILED;
}

//-----------------------------------------------------------------------------

tDiaResult unregisterThread()
{
   ThreadMonitor* pMonitor { getInstanceOfThreadMonitor() };

   return ( nullptr != pMonitor ) ? pMonitor->unregisterThread() : DIA_FAILED;
}

//-----------------------------------------------------------------------------

tDiaResult unregisterThread( const std::string& f_Name )
{
   ThreadMonitor* pMonitor { getInstanceOfThreadMonitor() };

   return ( nullptr != pMonitor ) ? pMonitor->unregisterThread( f_Name ) : DIA_FAILED;
}

//-----------------------------------------------------------------------------

int getCurrentThreadID()
{
   int            retCode { -2 };
   ThreadMonitor* pMonitor { getInstanceOfThreadMonitor() };

   if( nullptr != pMonitor )
   {
      retCode = pMonitor->getCurrentThreadID();
   }

   return retCode;
}

//-----------------------------------------------------------------------------

void logThreadInfo()
{
   ThreadMonitor* pMonitor { getInstanceOfThreadMonitor() };

   if( nullptr != pMonitor )
   {
      pMonitor->logThreadInfo();
   }
}

//-----------------------------------------------------------------------------

pthread_t getCurrentSystemThreadID()
{
   return pthread_self();
}

//-----------------------------------------------------------------------------

bool compare_thread_id( ThreadInfo* pLeft, ThreadInfo* pRight )
{
   bool returnValue { false };

   if( ( nullptr != pLeft ) && ( nullptr != pRight ) )
   {
      returnValue = ( pLeft->getThreadID() > pRight->getThreadID() );
   }

   return returnValue;
}

template<typename TPair>
struct SecondPairType
{
   typename TPair::second_type operator()( const TPair& f_p ) const
   {
      return f_p.second;
   }
};

template<typename TMap>
SecondPairType<typename TMap::value_type> secondMapType( const TMap& /*m*/ )
{
   return SecondPairType<typename TMap::value_type>();
}

void ThreadMonitor::logThreadInfo() const
{
   LockScope oLock( mpBody->mSyncObj );

   std::vector<ThreadInfo*> threadInfoVec;

   std::transform( mThreadInfoRep.begin(), mThreadInfoRep.end(), std::back_inserter( threadInfoVec ), secondMapType( mThreadInfoRep ) );
   std::sort( threadInfoVec.begin(), threadInfoVec.end(), compare_thread_id ); //lint !e864 Info: Expression possibly depends on order of evaluation

   DIA_TR_FAT( "### Diagnostics Thread Info #########################" );
   DIA_TR_FAT( "#" );

   for( auto const& itCurrentThreadInfo : threadInfoVec )
   {
      DIA_TR_FAT( "# [%02d]: Name='%s', SysThreadID = 0x%x", itCurrentThreadInfo->getThreadID(), itCurrentThreadInfo->getName().c_str(), itCurrentThreadInfo->getSystemThreadID() );
   }
   DIA_TR_FAT( "#" );
   DIA_TR_FAT( "#####################################################" );
}

} // namespace ukernel

} // namespace dia
