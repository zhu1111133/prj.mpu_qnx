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
#ifndef DIA_UCORE_ACTIVE_OBJECT_H_INCLUDED
#define DIA_UCORE_ACTIVE_OBJECT_H_INCLUDED
// project headers
#include "dia_core.h"

// 3rd library headers

// C++ standard library headers
#include <unistd.h>
#include <pthread.h>
#include <sched.h>
#include <algorithm>


#if defined ( __QNX__ )
   #include <sys/neutrino.h> // to get max thread name length
#endif

namespace dia {

namespace ukernel {

class ActiveObject
{
public:
   //! Default class constructor not available.
   ActiveObject() = delete;

   //! Class constructor
   //!
   //! \param[in] f_name -- Name of the new ActiveObject
   ActiveObject( std::string const f_name );

   //! Class destructor
   virtual ~ActiveObject();

protected:
   //! Thread entrypoint method.
   //!
   //! \param[in] f_obj_p -- Object used to create thread
   static void* vThreadEntrypoint( void* f_obj_p );

   //! Object specific thread function
   virtual void vThreadEntrypointObject() = 0;

   //! Initialization of the thread
   virtual void vThreadInitialize();

   //! Finalization of the thread
   virtual void vThreadFinalize();

   //! Spawn the active object thread using a give priority and scheduler.
   //!
   //! \param[in] f_priority -- Priority used for spawned thread
   //! \param[in] f_sched    -- Scheduler used for spawned thread
   //!
   //! Hint: In case of SCHED_OTHER (default) priority and scheduler will be inherited from the creating thread.
   //!       This means that f_Priority has no effect for SCHED_OTHER!
   //!
   //! \return DIA_SUCCESS if starting was successful, otherwise DIA_FAILED.
   virtual tDiaResult startThread( int32_t const f_priority = DIA_DEFAULT_THREAD_PRIORITY, int32_t const f_sched = DIA_DEFAULT_THREAD_SCHEDULER );

   //! Spawn the active object thread:
   //!  - use Round-Robin scheduler
   //!  - use default getDefaultThreadPriority for Thread priority
   //!
   //! \return DIA_SUCCESS if starting was successful, otherwise DIA_FAILED.
   virtual tDiaResult startThread_RR();

   //! Spawn the active object thread:
   //!  - use Round-Robin scheduler
   //!
   //! \param[in] f_priority -- thread priority
   //!
   //! \return DIA_SUCCESS if starting was successful, otherwise DIA_FAILED.
   virtual tDiaResult startThread_RR( int32_t const f_priority );

   //! Spawn the active object thread:
   //!  - use FIFO scheduler
   //!  - use default getDefaultThreadPriority for Thread priority
   //!
   //! \return DIA_SUCCESS if starting was successful, otherwise DIA_FAILED.
   virtual tDiaResult startThread_FIFO();

   //! Spawn the active object thread:
   //!  - use FIFO scheduler
   //!
   //! \param[in] f_priority -- thread priority
   //!
   //! \return DIA_SUCCESS if starting was successful, otherwise DIA_FAILED.
   virtual tDiaResult startThread_FIFO( int32_t const f_priority );

   //! Terminate the active object thread.
   //!
   //! \return DIA_SUCCESS will always be returned.
   virtual tDiaResult terminateThread();

   //! Retrieve the value of the default priority for starting an active object thread.
   //!
   //! \return Priority for the active object thread
   virtual int32_t getDefaultThreadPriority() const;

   //! Retrieve the priority for the active objects thread
   //!
   //! \return Stack size of active object thread.
   virtual size_t getStackSize() const;

   //! Join active object thread.
   virtual void join();

   //! Get ID of active object.
   //!
   //! \return Id of the active object (thread)
   virtual pthread_t getThreadID() const
   {
      return m_threadId;
   }

private:

   #if defined ( __QNX__ )
   size_t MAX_THREAD_NAME_LENGTH()
   {
      return _NTO_THREAD_NAME_MAX - 1U;    // -1 due to '\0' termination
   }
   #else
   constexpr size_t MAX_THREAD_NAME_LENGTH()
   {
      return 16 - 1;                       // -1 due to '\0' termination
   }
   #endif

   //! We set the Thread attributes for this active object.
   //!   - currently we will use the default stack size ( ActiveObject::getStackSize() )
   //!   - Scheduling algorithms: FIFO, RR, OTHER
   //!
   //! If f_Priority is out of range (sched_get_priority_max (...); sched_get_priority_min (...);) we will use min priority
   //!
   //! \param[in] f_priority -- Thread priority
   //! \param[in] f_sched -- Scheduling algorithms
   //!
   //! \return check code
   tDiaResult setActObjThreadAttr( int32_t const f_priority, int32_t const f_sched );

   //! Get the stack size of the active object thread and put it into variable f_actStackSize.
   //! Return value is the result of pthread_attr_getstacksize (...)
   int32_t getThreadStackSize( size_t& f_actStackSize );

   //! Retrieves the scheduling parameters for the thread.
   //!
   //! @param f_schedParams  -- Reference to a struct sched_param where the scheduling parameters will be stored.
   //! @return Returns 0 if the operation was successful, otherwise an error code.
   int32_t getThreadSchedParam( struct sched_param& f_schedParams );

   //! Sets the inheritance type of scheduling parameters for the thread.
   //!
   //! @param f_sched   -- The scheduling inheritance type. This should be either PTHREAD_INHERIT_SCHED or PTHREAD_EXPLICIT_SCHED.
   //! @return Returns 0 if the operation was successful, otherwise an error code.
   int32_t setThreadInheritSched( int f_sched );

   //! Sets the scheduling policy for the thread.
   //!
   //! @param f_schedPolicy   --  The scheduling policy to be set. This should be one of the scheduling policies defined in pthread.h, such as SCHED_RR, SCHED_FIFO, etc.
   //! @return Returns 0 if the operation was successful, otherwise an error code.
   int32_t setThreadSchedPolicy( int f_schedPolicy );

private:
   std::string  m_threadName;                             //!< name of the active object
   pthread_t    m_threadId { 0U };                        //!< ID of the active object thread
   size_t const m_defaultStackSize { 13U * 4096U };       // 53248 bytes (at least 50000)

protected:
   //   //! thread priority
   //   uint32_t m_PropThreadPrio;
   //   //! thread priority
   //   uint32_t m_PropThreadStackSize;
   pthread_attr_t m_threadAttr;                           //!< Attributes of the active object thread
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_ACTIVE_OBJECT_H_INCLUDED
