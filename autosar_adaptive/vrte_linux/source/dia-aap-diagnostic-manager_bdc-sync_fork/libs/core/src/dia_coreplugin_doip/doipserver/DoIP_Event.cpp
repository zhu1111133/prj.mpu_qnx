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
// project headers
#include "DoIP_ServerCfg.h"
#include "DoIP_Event.h"
#include "dia_ThreadMonitor.h"
#include <dia_Logger.h>

// 3rd library headers

// C++ standard library headers


namespace dia {
namespace doip {

DoIP_EventBase::DoIP_EventBase()
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "event=%p", this );
}

DoIP_EventBase::~DoIP_EventBase()
{
   deactivate();
}

void DoIP_EventBase::deactivate()
{
   if( !m_active )
   {
      // event is already deactivated
   }
   else
   {
      if( nullptr != m_prevEvent_p )
      {
         m_prevEvent_p->m_nextEvent_p = m_nextEvent_p;
      }

      if( nullptr != m_nextEvent_p )
      {
         m_nextEvent_p->m_prevEvent_p = m_prevEvent_p;
      }
      m_prevEvent_p = nullptr;
      m_nextEvent_p = nullptr;
      m_active      = false;
   }
}

void DoIP_EventQueue::post( DoIP_EventBase& f_event )
{
   DIA_TR_SCOPE();
   std::unique_lock<std::mutex> lock( m_mutex );

   if( f_event.m_active )
   {
      // f_event is already posted, nothing to be done.
   }
   else
   {
      DoIP_EventBase* cur_p = &m_eventRoot;

      while( nullptr != cur_p->m_nextEvent_p )
      {
         cur_p = cur_p->m_nextEvent_p;
      }
      cur_p->m_nextEvent_p  = &f_event;
      f_event.m_prevEvent_p = cur_p;
      f_event.m_nextEvent_p = nullptr;
      f_event.m_active      = true;
   }
}

void DoIP_EventQueue::clear()
{
   DIA_TR_SCOPE();
   std::unique_lock<std::mutex> lock( m_mutex );

   while( nullptr != m_eventRoot.m_nextEvent_p )
   {
      m_eventRoot.m_nextEvent_p->deactivate();
   }
}

void DoIP_EventQueue::execute()
{
   DIA_TR_SCOPE();

   while( 1 )
   {
      DoIP_EventBase* cur_p { nullptr };
      {
         std::unique_lock<std::mutex> lock( m_mutex );

         if( nullptr == m_eventRoot.m_nextEvent_p )
         {
            break;
         }
         DIA_TR_INF( "event=%p", m_eventRoot.m_nextEvent_p );
         cur_p = m_eventRoot.m_nextEvent_p;
      }

      if( nullptr != cur_p )
      {
         cur_p->deactivate();
         cur_p->execute();
      }
   }
}

DoIP_EventThread::DoIP_EventThread( DoIP_Lock& f_lock, char const* f_name_p, uint32_t f_stackSize )
   : m_started( false ),
     m_name( nullptr != f_name_p ? f_name_p : "unknown" ),
     m_threadId( 0 ),
     m_stackSize( f_stackSize ),
     m_lock( f_lock )
{
}

DoIP_EventThread::~DoIP_EventThread()
{
   stop();
}

bool DoIP_EventThread::start()
{
   pthread_attr_t rThreadAttr;

   pthread_attr_init( &rThreadAttr );
   pthread_attr_setstacksize( &rThreadAttr, m_stackSize );

   if( m_started )
   {
      // we are already started, nothing to be done here.
   }
   else
   {
      m_started = true;

      if( pthread_create( &m_threadId, &rThreadAttr, DoIP_EventThread::threadFnStatic, this ) == 0 )
      {
         pthread_setname_np( m_threadId, m_name.c_str() );
      }
      else
      {
         DIA_TR_FAT( "DoIP Event Thread is not started" );
         m_started = false;
      }
   }

   return m_started;
}

void DoIP_EventThread::stop()
{
   if( m_started )
   {
      m_started = false;
      m_condVar.notify_one();
      pthread_join( m_threadId, nullptr );
      m_threadId = 0;
      m_eventQueue.clear();
   }
}

void DoIP_EventThread::post( DoIP_EventBase& f_event )
{
   // don't take central lock here, posting of events shall not lead to locking
   m_eventQueue.post( f_event );
   m_condVar.notify_one();
}

void DoIP_EventThread::threadFn()
{
   DIA_TR_SCOPE();
   std::unique_lock<std::mutex> lock( m_mutex );

   while( m_started )
   {
      m_condVar.wait( lock );
      {
         DoIP_LockScope lockScope( m_lock );
         m_eventQueue.execute();
      }
   }
}

void* DoIP_EventThread::threadFnStatic( void* f_par_p )
{
   if( nullptr != f_par_p )
   {
      dia::ukernel::registerThread( "DoIP@Events" );
      DoIP_EventThread* poThis_p = (DoIP_EventThread*) f_par_p;
      poThis_p->threadFn();
      dia::ukernel::unregisterThread( "DoIP@Events" );
   }

   return nullptr;
}

} // namespace doip
} // namespace dia
