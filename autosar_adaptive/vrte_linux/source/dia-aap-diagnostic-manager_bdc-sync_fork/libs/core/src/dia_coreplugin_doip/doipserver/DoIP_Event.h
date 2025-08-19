/*!
 * \file
 *
 * \brief      Events for DoIP
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DOIP_DOIP_EVENT_H_INCLUDED
#define DIA_PLUGIN_DOIP_DOIP_EVENT_H_INCLUDED
// project headers
#include "DoIP_ServerCfg.h"
#include "DoIP_Lock.h"

// 3rd library headers

// C++ standard library headers
#include <unistd.h>
#include <time.h>
#include <mutex>
#include <condition_variable>
#include <thread>

namespace dia {

namespace doip {

class DoIP_EventQueue;

//! base-class for events
class DoIP_EventBase
{
   friend  class DoIP_EventQueue;

public:
   DoIP_EventBase();

   virtual ~DoIP_EventBase();

   virtual void execute() = 0;
   virtual void deactivate();

private:
   bool            m_active { false };
   DoIP_EventBase* m_prevEvent_p { nullptr };
   DoIP_EventBase* m_nextEvent_p { nullptr };
};

//! Concrete events are derived from the template.
//! USR is the class that shall receive the event
//! EVT is the message type that the object of type USR will receive
//! USR has to implement: void onEvent(EVT evt);
template<class USR, class EVT>
class DoIP_Event
   : public DoIP_EventBase
{
public:
   DoIP_Event( USR& f_usr )
      : DoIP_EventBase(),
        m_usr( f_usr )
   {
   }

   //! execute the event. here the event m_evt is dispatched to m_usr.
   void execute() override
   {
      DIA_TR_INF( "DoIP_Event::execute(): usr=%p", &m_usr );
      m_usr.onEvent( m_evt );
   }

   //! by default USR will receive a default-constructed EVT.
   //! if specific data are required, evt can be set here.
   //! USR will receive the data in void onEvent(EVT)
   void setEvent( EVT const& evt )
   {
      m_evt = evt;
   }

private:
   USR& m_usr;
   EVT  m_evt;
};

//! Queue to store all events.
class DoIP_EventQueue
{
   class DoIP_EventRoot
      : public DoIP_EventBase
   {
public:
      void execute() override
      {
      }
   };

public:
   DoIP_EventQueue()
   {
   }

   virtual ~DoIP_EventQueue()
   {
      clear();
   }

   //! add f_event to queue
   virtual void post( DoIP_EventBase& f_event );
   virtual void clear();

   //! execute all events in queue
   virtual void execute();

private:
   DoIP_EventRoot m_eventRoot;
   std::mutex     m_mutex;
};


//! in the thread-context of DoIP_EventThread all events will be dispatched.
class DoIP_EventThread
{
public:
   DoIP_EventThread( DoIP_Lock& lock, char const* f_name_p, uint32_t f_stackSize );

   virtual ~DoIP_EventThread();

   virtual bool start();
   virtual void stop();

   //! post an event
   virtual void post( DoIP_EventBase& f_event );

private:
   virtual void threadFn();
   static void* threadFnStatic( void* f_par_p );

   bool                    m_started;
   std::string             m_name;
   pthread_t               m_threadId;
   uint32_t                m_stackSize;
   DoIP_Lock&              m_lock;
   DoIP_EventQueue         m_eventQueue;
   std::mutex              m_mutex;
   std::condition_variable m_condVar;
};

} // namespace doip

} // namespace dia

#endif // DIA_PLUGIN_DOIP_DOIP_EVENT_H_INCLUDED
