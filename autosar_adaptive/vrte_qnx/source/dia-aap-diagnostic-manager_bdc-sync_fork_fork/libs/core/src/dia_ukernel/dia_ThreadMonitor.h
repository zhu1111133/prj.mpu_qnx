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
#ifndef DIA_UCORE_THREAD_MONITOR_H_INCLUDED
#define DIA_UCORE_THREAD_MONITOR_H_INCLUDED
// project headers
#include "dia_core.h"
#include "dia_ObjectWithUID.h"
#include "dia_Lock.h"
#include <dia_ThreadInfo.h>

// 3rd library headers

// C++ standard library headers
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

// ------------------------------------------------------------------------------------------------

class ThreadMonitor
{
   class ThreadMonitorBody
   {
public:
      //! protected class constructor
      ThreadMonitorBody();

      //! protected class destructor
      virtual ~ThreadMonitorBody() = default;

      //! synchronization object used to synchronize concurrent access from multiple threads
      mutable Lock m_syncObj;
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
   virtual bool isSetup() const;

   //! register thread information (verified: same default params as defined by base class)
   //!
   //! \param[in] f_name_p -- Name is used to create hash for adding to repo
   //!
   //! \return Status of adding thread to monitoring repo.
   //! \retval DIA_SUCCESS -- Thread could be added to repo
   //! \retval DIA_E_THREAD_ALREADY_REGISTERED -- Thread with same name/UID is already registered
   virtual tDiaResult registerThread( const char* f_name_p );

   //! register thread information (verified: same default params as defined by base class)
   //!
   //! \param[in] f_name_p -- Name is used to create hash for adding to repo
   //!
   //! \return Status of adding thread to monitoring repo.
   //! \retval DIA_SUCCESS -- Thread could be added to repo
   //! \retval DIA_E_THREAD_ALREADY_REGISTERED -- Thread with same name/UID is already registered
   virtual tDiaResult registerThread( const std::string& f_name );

   //! register thread information (verified: same default params as defined by base class)
   virtual tDiaResult registerThread( const std::string& f_name, const std::string& f_shortName );

   //! unregister the thread information for the calling thread
   virtual tDiaResult unregisterThread();

   //! unregister the thread information for the thread with the given ID
   virtual tDiaResult unregisterThread( const std::string& f_name );

   //! get the identifier for the calling thread
   //! \todo wrong description!
   virtual int getCurrentThreadId() const;

   //! get the number of register threads
   virtual size_t getNumberOfRegisteredThreads() const;

   //! get the thread information repository
   //!
   //! \return The thread information repository
   std::map<UID, ThreadInfo*> const getThreadInfoRep() const
   {
      return m_threadInfoRep;
   }


   void logThreadInfo() const;

   static int readThreadIdentifierFromTLS()
   {
      return m_tlsThreadId;
   }

   static void removeThreadIdentifierFromTLS()
   {
      m_tlsThreadId = 0;
   }

protected:
   //! protected class constructor
   ThreadMonitor();

   //! protected class destructor
   virtual ~ThreadMonitor() = default;

protected:
   //! singleton instance
   static ThreadMonitor* m_instance_p;
   //! Shutdown flag
   static bool m_isShutdown;
   //! required to be able to create sync object properly
   ThreadMonitorBody* m_body_p { nullptr };
   //! flag to indicate if the instance was already set up or not
   bool m_setupDone { false };
   //! repository with thread information
   std::map<UID, ThreadInfo*> m_threadInfoRep {};
   //! repository with thread information (access via system thread ID)
   std::map<pthread_t, ThreadInfo*> m_sysThreadInfoRep {};
   //
   static __thread int m_tlsThreadId;
};

// ------------------------------------------------------------------------------------------------

tDiaResult registerThread( const std::string& f_name, const std::string& f_shortName );
tDiaResult registerThread( const std::string& f_name );
tDiaResult unregisterThread();
tDiaResult unregisterThread( const std::string& f_name );

//! Get id of the current thread we are running on.
int getCurrentThreadId();

//! Get CPU affinity of the current thread
//!
//! \todo: QNX impl is missing
int getCurrentThreadCpuAffinity();

pthread_t getCurrentSystemThreadId();

void logThreadInfo();

bool compareThreadId( ThreadInfo* f_left_p, ThreadInfo* f_right_p );

ThreadMonitor* createInstanceOfThreadMonitor();
ThreadMonitor* getInstanceOfThreadMonitor();
void releaseInstanceOfThreadMonitor();
void shutdownInstanceOfThreadMonitor();

using t_ThreadMonitorFP = ThreadMonitor * ( * ) ();
using t_voidFP          = void ( * ) ();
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
