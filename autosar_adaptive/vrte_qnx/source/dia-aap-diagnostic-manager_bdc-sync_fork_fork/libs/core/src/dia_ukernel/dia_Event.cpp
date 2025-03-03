/*!
 * \file
 *
 * \brief      Event Class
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
#include <dia_Event.h>
#include <dia_EventHandler.h>
#include <dia_Functor.h>

// 3rd library headers

// C++ standard library headers

namespace dia {

namespace ukernel {

//-----------------------------------------------------------------------------

Event::Event( std::string const f_name )
   : Object(),
     ObjectWithUID( std::move( f_name ) ),
     std::enable_shared_from_this<Event>()
{
}

//-----------------------------------------------------------------------------

Event::Event( std::string const f_name, /*std::shared_ptr<EventHandler>*/ EventHandler* f_handler_p )
   : Object(),
     ObjectWithUID( std::move( f_name ) ),
     std::enable_shared_from_this<Event>(),
     m_handler_p{ f_handler_p }
{
}

//-----------------------------------------------------------------------------

Event::Event( std::string const f_name, std::shared_ptr<Functor> f_functor_sp )
   : Object(),
     ObjectWithUID( std::move( f_name ) ),
     std::enable_shared_from_this<Event>(),
     m_functor_sp{ f_functor_sp }
{
}

//-----------------------------------------------------------------------------

Event::Event( std::string const f_name, CbFuncEvent f_cbFunc )
   : Object(),
     ObjectWithUID( std::move( f_name ) ),
     std::enable_shared_from_this<Event>(),
     m_CbFunc{ f_cbFunc }
{
}

//-----------------------------------------------------------------------------

Event::Event()
   : Object(),
     ObjectWithUID( getEventName( ukernel::event::tenEventId::enEvIdUnknown ) ),
     std::enable_shared_from_this<Event>()
{
}

//-----------------------------------------------------------------------------

Event::Event( ukernel::event::tenEventId f_Id, tCookieType f_pCookie )
   : Object(),
     ObjectWithUID( ukernel::event::getEventName( f_Id ) ),
     std::enable_shared_from_this<Event>(),
     m_EventID( f_Id ),
     m_Cookie( f_pCookie )
{
}

//-----------------------------------------------------------------------------

Event::Event( ukernel::event::tenEventId f_Id, std::shared_ptr<ukernel::Functor> f_functor_sp, tCookieType f_pCookie )
   : Object(),
     ObjectWithUID( ukernel::event::getEventName( f_Id ) ),
     std::enable_shared_from_this<Event>(),
     m_EventID( f_Id ),
     m_Cookie( f_pCookie ),
     m_functor_sp{ f_functor_sp }
{
}

//-----------------------------------------------------------------------------

Event::Event( ukernel::event::tenEventId f_Id, Event::CbFuncEvent f_cbFunc, tCookieType f_pCookie )
   : Object(),
     ObjectWithUID( ukernel::event::getEventName( f_Id ) ),
     std::enable_shared_from_this<Event>(),
     m_EventID( f_Id ),
     m_Cookie( f_pCookie ),
     m_CbFunc{ f_cbFunc }
{
}

//-----------------------------------------------------------------------------

Event::~Event() noexcept
{
   m_Cookie = tCookieType( nullptr );
}

//-----------------------------------------------------------------------------

tDiaResult Event::execute()
{
   return process();
}

//-----------------------------------------------------------------------------

tDiaResult Event::process()
{
   DIA_TR_SCOPE();

   if( nullptr != m_handler_p )
   {
      DIA_TR_INF( "Calling Event Handler ..." );

      return m_handler_p->handleEvent( shared_from_this() );
   }

   if( m_functor_sp )
   {
      DIA_TR_INF( "Calling Functor Object ..." );

      return ( *m_functor_sp ) ();
   }

   if( m_CbFunc )
   {
      DIA_TR_INF( "Calling Callback Function ..." );
      m_CbFunc();

      return DIA_SUCCESS;
   }

   DIA_TR_INF( "Event Ignored ..." );

   return DIA_E_INVALID_POINTER;
}

//-----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
