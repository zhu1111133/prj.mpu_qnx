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
#ifndef DIA_UCORE_THREAD_MONITOR_H_INCLUDED
#define DIA_UCORE_THREAD_MONITOR_H_INCLUDED

#include "dia_core.h"
#include "dia_ObjectWithUID.h"
#include "dia_Lock.h"

#include <pthread.h>
#include <map>

//#define DIA_C_S32_INVALID_SYSTEM_THREAD_ID ((int32_t) 0xFFFFFFFF)

//--> START OF COMPATIBILITY SECTION: DO NOT MODIFY

//typedef const std::string& eAppThreadID;
//
//const std::string eThreadID_Unknown                = "eThreadID_Unknown";
//const std::string eThreadID_Main                   = "eThreadID_Main";
//const std::string eThreadID_Body                   = "eThreadID_Body";
//const std::string eThreadID_EngineUDS              = "eThreadID_EngineUDS";
//const std::string eThreadID_EngineRUNIN            = "eThreadID_EngineRUNIN";
//const std::string eThreadID_EnginePDXFlash         = "eThreadID_EnginePDXFlash";
//const std::string eThreadID_EngineInternalTester   = "eThreadID_EngineInternalTester";
//const std::string eThreadID_EventLoop              = "eThreadID_EventLoop";
//const std::string eThreadID_DriverCAN              = "eThreadID_DriverCAN";
//const std::string eThreadID_DriverProd             = "eThreadID_DriverProd";
//const std::string eThreadID_DataLoggerRequest      = "eThreadID_DataLoggerRequest";
//const std::string eThreadID_VehicleSettings        = "eThreadID_VehicleSettings";

//<-- END OF COMPATIBILITY SECTION

namespace dia {

namespace ukernel {

class ThreadInfo
   : public ObjectWithUID
{
   friend class ThreadMonitor;

   DECL_DEPRECATED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ThreadInfo );

public:
   ThreadInfo( std::string const f_ThreadName );

   ThreadInfo( std::string const f_ThreadName, std::string const f_ThreadShortName );

   ThreadInfo() = delete;

   ~ThreadInfo() noexcept override = default;

   bool hasShortName() const
   {
      return ( mShortName.empty() ) ? false : true;
   }

   const std::string& getShortName() const
   {
      return mShortName;
   }

   pthread_t getSystemThreadID() const
   {
      return mSystemThreadID;
   }

   int getThreadID() const
   {
      return mThreadID;
   }

protected:
   std::string mShortName;
   pthread_t   mSystemThreadID;
   int         mThreadID;
   static int  mSerial;
};

//---------------------------------------------------------------------------------------------------------------------

class ThreadMonitor
{
//   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR(ThreadMonitor);

   class ThreadMonitorBody
   {
public:
      //! protected class constructor
      ThreadMonitorBody();

      //! protected class destructor
      virtual ~ThreadMonitorBody() = default;

      //! synchronization object used to synchronize concurrent access from multiple threads
      mutable Lock mSyncObj;
   };

public:
   static ThreadMonitor* createInstance();
   static ThreadMonitor* getInstance();
   static void deleteInstance();
   static void shutdownInstance();

   //! setup method for the application
   virtual tDiaResult setup();

   //! shutdown method for the application
   virtual tDiaResult tearDown();

   //! check if component is properly initialized
   virtual bool isSetup() const
   {
      return mIsSetup;
   }

   //! register thread information (verified: same default params as defined by base class)
   virtual tDiaResult registerThread( const char* f_pName );

   //! register thread information (verified: same default params as defined by base class)
   virtual tDiaResult registerThread( const std::string& f_Name );

   //! register thread information (verified: same default params as defined by base class)
   virtual tDiaResult registerThread( const std::string& f_Name, const std::string& f_ShortName );

   //! unregister the thread information for the calling thread
   virtual tDiaResult unregisterThread();

   //! unregister the thread information for the thread with the given ID
   virtual tDiaResult unregisterThread( const std::string& f_Name );

   //! get the identifier for the calling thread
   virtual int getCurrentThreadID() const;

   //! get the number of register threads
   virtual size_t getNumberOfRegisteredThreads() const
   {
      return mThreadInfoRep.size();
   }

   void logThreadInfo() const;

   static int readThreadIdentifierFromTLS()
   {
      return mTLSThreadID;
   }

   static void removeThreadIdentifierFromTLS()
   {
      mTLSThreadID = 0;
   }

protected:
   //! protected class constructor
   ThreadMonitor();

   //! protected class destructor
   virtual ~ThreadMonitor() = default;

protected:
   //! singleton instance
   static ThreadMonitor* mpInstance;
   //!
   static bool mIsShutdown;
   //! required to be able to create sync object properly
   ThreadMonitorBody* mpBody = nullptr;
   //! flag to indicate if the instance was already set up or not
   bool mIsSetup;
   // repository with thread information
   std::map<UID, ThreadInfo*> mThreadInfoRep;
   // repository with thread information (access via system thread ID)
   std::map<pthread_t, ThreadInfo*> mSysThreadInfoRep;
   //
   static __thread int mTLSThreadID;
};

tDiaResult registerThread( const std::string& f_Name, const std::string& f_ShortName );
tDiaResult registerThread( const std::string& f_Name );
tDiaResult unregisterThread();
tDiaResult unregisterThread( const std::string& f_Name );
int getCurrentThreadID();
pthread_t getCurrentSystemThreadID();
void logThreadInfo();

ThreadMonitor* createInstanceOfThreadMonitor();
ThreadMonitor* getInstanceOfThreadMonitor();
void releaseInstanceOfThreadMonitor();
void shutdownInstanceOfThreadMonitor();

typedef ThreadMonitor*(* t_ThreadMonitorFP)();
typedef void (* t_voidFP)();
extern t_ThreadMonitorFP g_createInstanceOfThreadMonitorFP;
extern t_ThreadMonitorFP g_getInstanceOfThreadMonitorFP;
extern t_voidFP          g_releaseInstanceOfThreadMonitorFP;
extern t_voidFP          g_shutdownInstanceOfThreadMonitorFP;

void setThreadMonitorFunctionPointers
(
   t_ThreadMonitorFP createInstanceOfThreadMonitor,
   t_ThreadMonitorFP getInstanceOfThreadMonitor,
   t_voidFP          releaseInstanceOfThreadMonitor,
   t_voidFP          shutdownInstanceOfThreadMonitor
);

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_THREAD_MONITOR_H_INCLUDED
