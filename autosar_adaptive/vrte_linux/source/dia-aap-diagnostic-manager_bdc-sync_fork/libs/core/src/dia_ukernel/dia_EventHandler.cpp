/*!
 * \file
 *
 * \brief      Event Handler Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018 Robert Bosch GmbH. All rights reserved.
 */
// C++ standard library headers

// 3rd library headers

// project headers
#include <dia_Event.h>
#include <dia_EventHandler.h>

namespace dia {

namespace ukernel {

//-----------------------------------------------------------------------------

EventHandler::EventHandler( std::string f_name )
   : Object(),
     ObjectWithUID( std::move( f_name ) )
{
}

//-----------------------------------------------------------------------------

tDiaResult EventHandler::handleEvent( std::shared_ptr<Event> f_event_sp )
{
   DIA_TR_SCOPE();

   if( nullptr != f_event_sp )
   {
      DIA_TR_INF( "Handling Event with UID 0x%08x", f_event_sp->getUID() );

      return DIA_SUCCESS;
   }

   return DIA_FAILED;
}

//-----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
