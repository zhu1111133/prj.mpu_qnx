/*!
 * \file
 *
 * \brief      Interface for a thread in DoIP-Context
 *
 * \details    Interface for a thread in Doip-server
 *             Functionality follows basically the posix-specification
 *             Using the class the user of DoIP has to provide the thread-implementation.
 *             For unit-tests thread can be mocked by implementing this interface.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DOIP_DOIP_ITHREAD_H_INCLUDED
#define DIA_PLUGIN_DOIP_DOIP_ITHREAD_H_INCLUDED

// project headers

// 3rd library headers

// C++ standard library headers

namespace dia {
namespace doip {

class DoIP_IThread
{
public:
   DoIP_IThread()
   {
   }

   virtual ~DoIP_IThread()
   {
   }

   //! start the thread with threadFn and parameter param
   virtual bool start( void* (threadFn) ( void* ), void* param = nullptr ) = 0;
   //! join the thread
   virtual void join() = 0;

   //! set the priority of thread according to active scheduler
   virtual void setPriority( int priority )      = 0;
   virtual void setStackSize( size_t stackSize ) = 0;

   //! set expliticit scheduler (SCHED_RR SCHED_FIFO SCHED_OTHER)
   virtual void setScheduler( int scheduler )        = 0;
   virtual void setName( std::string const& f_name ) = 0;

   //! detach the tread. if detached, no join is needed.
   virtual void setDetached() = 0;

   virtual int64_t getThreadID() const        = 0;
   virtual std::string const& getName() const = 0;
};

} // namespace doip
} // namespace dia

#endif // DIA_PLUGIN_DOIP_DOIP_ITHREAD_H_INCLUDED
