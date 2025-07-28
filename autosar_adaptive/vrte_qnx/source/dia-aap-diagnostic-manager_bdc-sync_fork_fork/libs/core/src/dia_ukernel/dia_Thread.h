/*!
 * \file
 *
 * \brief      Thread Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_THREAD_H_INCLUDED
#define DIA_UCORE_THREAD_H_INCLUDED
// project headers

// 3rd library headers

// C++ standard library headers
#include <unistd.h>
#include <pthread.h>

#include <cerrno>
#include <cstring>
#include <climits>
#include <sched.h>
#include <algorithm>

#if defined ( __QNX__ )
#include <sys/neutrino.h> // to get max thread name length
#endif

namespace dia {

namespace ukernel {

class IThread
{
public:
   IThread()
   {
   }

   virtual ~IThread()
   {
   }

   virtual tDiaResult start( void* (threadFn) ( void* ), void* param = nullptr ) = 0;
   virtual void join()                               = 0;
   virtual void setPriority( int priority )          = 0;
   virtual void setStackSize( size_t stackSize )     = 0;
   virtual void setScheduler( int scheduler )        = 0;
   virtual void setName( std::string const& f_name ) = 0;
   virtual void setDetached()                        = 0;

   virtual int64_t getThreadID() const = 0;

   virtual std::string const& getName() const = 0;
};


struct ThreadAttributes
{
public:
   ThreadAttributes()
   {
      pthread_attr_t threadAttr;

      int32_t retVal { initThreadAttr( threadAttr ) };

      struct sched_param schedParams;

      retVal = getThreadSchedParams( threadAttr, schedParams );

      mPriority       = schedParams.sched_priority;
      mWantedPriority = mPriority;  // better initial value than 0
      retVal          = pthread_attr_getstacksize( &threadAttr, &mStackSize );

      if( 0 != retVal )
      {
         DIA_TR_ERR( "pthread_attr_getstacksize failed with %d", retVal );
      }
      retVal = pthread_attr_getschedpolicy( &threadAttr, &mScheduler );

      if( 0 != retVal )
      {
         DIA_TR_ERR( "pthread_attr_getschedpolicy failed with %d", retVal );
      }
   }

   virtual ~ThreadAttributes() = default;

   virtual void setStackSize( size_t stackSize )
   {
      mStackSize = std::max( stackSize, (size_t) PTHREAD_STACK_MIN );
   }

   virtual void setPriority( int wantPrio )
   {
      mWantedPriority = wantPrio;
      int const prioMax = sched_get_priority_max( mScheduler );
      int const prioMin = sched_get_priority_min( mScheduler );

      if( wantPrio > prioMax )
      {
         mPriority = prioMax;
         DIA_TR_WRN( "wantPrio (%d) is too big, correcting to prioMax (%d)", wantPrio, prioMax );
      }
      else if( wantPrio < prioMin )
      {
         mPriority = prioMin;
         DIA_TR_WRN( "wantPrio (%d) is too small, correcting to prioMin (%d)", wantPrio, prioMin );
      }
      else
      {
         mPriority = wantPrio;
         DIA_TR_INF( "set priority to requested value %d", mPriority );
      }
   }

   virtual void setScheduler( int scheduler )
   {
      switch( scheduler )
      {
         case SCHED_RR:
         case SCHED_FIFO:
         case SCHED_OTHER:
            mScheduler = scheduler;
            // new scheduler might have different priority-limits
            setPriority( mWantedPriority );
            mExplicitScheduler = true;
            break;

         default:
            break;
      }
   }

   void getPthreadAttr( pthread_attr_t& threadAttr )
   {
      int32_t retVal { initThreadAttr( threadAttr ) };

      retVal = pthread_attr_setschedpolicy( &threadAttr, mScheduler );

      if( 0 != retVal )
      {
         DIA_TR_ERR( "pthread_attr_setschedpolicy failed with %d", retVal );
      }
      retVal = pthread_attr_setstacksize( &threadAttr, mStackSize );

      if( 0 != retVal )
      {
         DIA_TR_ERR( "pthread_attr_setstacksize failed with %d", retVal );
      }

      if( mExplicitScheduler )
      {
         retVal = pthread_attr_setinheritsched( &threadAttr, PTHREAD_EXPLICIT_SCHED );

         if( 0 != retVal )
         {
            DIA_TR_ERR( "pthread_attr_setinheritsched failed with %d", retVal );
         }
      }
      struct sched_param schedParams;

      retVal = getThreadSchedParams( threadAttr, schedParams );

      schedParams.sched_priority = mPriority;
      retVal                     = pthread_attr_setschedparam( &threadAttr, &schedParams );

      if( 0 != retVal )
      {
         DIA_TR_ERR( "pthread_attr_setschedparam failed with %d", retVal );
      }
   }

   int getPriority() const
   {
      return mPriority;
   }

   int getScheduler() const
   {
      return mScheduler;
   }

   size_t getStackSize() const
   {
      return mStackSize;
   }

   int getThreadSchedParams( pthread_attr_t& threadAttr, struct sched_param& schedParams )
   {
      int32_t retVal { pthread_attr_getschedparam( &threadAttr, &schedParams ) };

      if( 0 != retVal )
      {
         DIA_TR_ERR( "pthread_attr_getschedparam failed with %d", retVal );
      }

      return retVal;
   }

   int32_t initThreadAttr( pthread_attr_t& threadAttr )
   {
      int32_t retVal { pthread_attr_init( &threadAttr ) };

      if( 0 != retVal )
      {
         DIA_TR_ERR( "pthread_attr_init failed with %d", retVal );
      }

      return retVal;
   }

private:
   int    mPriority { 0 };
   // keep in mind the wanted priority. The priority range is dependent on the scheduler.
   // E.g. for SCHED_OTHER possible priorities are 0 and 1. For SCHED_FIFO the range is from 0 to 99 (for QNX).
   // If SCHED_OTHER is active (default) and someone tries to set the priority to 30, it is mapped to 1.
   // If the scheduler is then set to SCHED_FIFO, the priority would stay at 1. However, via mWantedPriority we
   // keep in mind, that 30 shall be set and this is then done.
   int    mWantedPriority { 0 };
   int    mScheduler { 0 };
   size_t mStackSize { 0U };
   bool   mExplicitScheduler { false };
};


class Thread
   : public IThread
{
public:
   constexpr size_t MAX_THREAD_NAME_LENGTH()
   {
      #if defined ( __QNX__ )
      return _NTO_THREAD_NAME_MAX - 1U; // -1 due to '\0' termination
      #else
      return 16U - 1U;                  // -1 due to '\0' termination
      #endif
   }

   Thread( std::string const& name = "unknown" )
      : IThread(),
        mName( name ),
        mDetached( false )
   {
   }

   tDiaResult start( void* (threadFn) ( void* ), void* param = nullptr ) override
   {
      pthread_attr_t attr;

      mAttributes.getPthreadAttr( attr );
      int retVal = pthread_create( &mThreadID, &attr, threadFn, param );

      if( 0 != retVal )
      {
         DIA_TR_ERR( "pthread_create failed with %d", retVal );
         //the contents of mThreadID are undefined in case of failure
         mThreadID = 0;
      }
      else
      {
         retVal = pthread_setname_np( mThreadID, mName.substr( 0U, MAX_THREAD_NAME_LENGTH() ).c_str() );

         if( 0 != retVal )
         {
            DIA_TR_ERR( "pthread_setname_np failed with %d - %s", retVal, mName.c_str() );
         }

         if( mDetached )
         {
            retVal = pthread_detach( mThreadID );

            if( 0 != retVal )
            {
               DIA_TR_ERR( "pthread_detach failed with %d", retVal );
            }
         }
      }

      return ( 0 == retVal ) ? DIA_SUCCESS : DIA_FAILED;
   };

   void join() override
   {
      if( 0 != mThreadID )
      {
         int const retVal = pthread_join( mThreadID, 0 );

         if( 0 != retVal )
         {
            DIA_TR_ERR( "pthread_join failed with %d", retVal );
         }
         mThreadID = 0;
      }
      else
      {
         DIA_TR_WRN( "join called on thread without threadID" );
      }
   };

   void setStackSize( size_t stackSize ) override
   {
      mAttributes.setStackSize( stackSize );
   }

   void setScheduler( int scheduler ) override
   {
      mAttributes.setScheduler( scheduler );
   }

   void setPriority( int priority ) override
   {
      mAttributes.setPriority( priority );
   }

   void setDetached() override
   {
      if( !mDetached )
      {
         mDetached = true;

         if( mThreadID )
         {
            int const retVal = pthread_detach( mThreadID );

            if( 0 != retVal )
            {
               DIA_TR_ERR( "pthread_detach failed with %d", retVal );
            }
         }
         else
         {
            DIA_TR_WRN( "setDetached called on thread without threadID" );
         }
      }
   }

   void setName( std::string const& f_name ) override
   {
      mName = f_name;

      if( mThreadID )
      {
         int const retVal = pthread_setname_np( mThreadID, mName.substr( 0U, MAX_THREAD_NAME_LENGTH() ).c_str() );

         if( 0 != retVal )
         {
            DIA_TR_ERR( "pthread_setname_np failed with %d - %s", retVal, mName.c_str() );
         }
      }
      else
      {
         DIA_TR_WRN( "setName called on thread without threadID" );
      }
   }

   int64_t getThreadID() const override
   {
      return static_cast<int64_t>( mThreadID );
   }

   std::string const& getName() const override
   {
      return mName;
   }

   int getPriority() const
   {
      return mAttributes.getPriority();
   }

   int getSchedulerPolicy() const
   {
      return mAttributes.getScheduler();
   }

   size_t getStackSize() const
   {
      return mAttributes.getStackSize();
   }

protected:
   //! name of thread
   std::string      mName;
   pthread_t        mThreadID = { 0 };
   ThreadAttributes mAttributes;
   bool             mDetached;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_THREAD_H_INCLUDED
