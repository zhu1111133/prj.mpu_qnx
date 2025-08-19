/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mocks
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef TESTS_VRTE_UT_MOCKS_DEMEVENT_H_
#define TESTS_VRTE_UT_MOCKS_DEMEVENT_H_

#include "gmock/gmock.h"
#include <dia_Event.h>

using namespace dia::ukernel;
using namespace dia;

class MockEvent
{
public:
   //mock methods
   MOCK_METHOD0( process, tDiaResult() );
   MOCK_METHOD0( execute, tDiaResult() );
   MOCK_CONST_METHOD0( getHandler, EventHandler * ( ) );
   MOCK_CONST_METHOD0( getEventID, event::tenEventId() );
};

MockEvent* mockEventptr { nullptr };

namespace dia {

namespace ukernel {

Event::Event( std::string const f_Name )
   : ObjectWithUID( f_Name )
{
}

Event::Event( std::string const f_Name, /*std::shared_ptr<EventHandler>*/ EventHandler* f_pHandler )
   : ObjectWithUID( f_Name )
{
   (void) f_pHandler;
}

Event::Event( std::string const f_Name, std::shared_ptr<Functor> f_spFunctor )
   : ObjectWithUID( f_Name )
{
   (void) f_spFunctor;
}

Event::Event( std::string const f_Name, CbFuncEvent f_cbFunc )
   : ObjectWithUID( f_Name )
{
   (void) f_cbFunc;
}

Event::Event()
   : ObjectWithUID( getEventName( ukernel::event::enEvIdUnknown ) )
{
}

Event::Event( ukernel::event::tenEventId f_Id, tCookieType f_pCookie )
   : ObjectWithUID( ukernel::event::getEventName( f_Id ) ),
     m_EventID( f_Id ),
     m_Cookie( f_pCookie )
{
}

Event::Event( ukernel::event::tenEventId f_Id, std::shared_ptr<ukernel::Functor> f_functor_sp, tCookieType f_pCookie )
   : ObjectWithUID( ukernel::event::getEventName( f_Id ) ),
     m_EventID( f_Id ),
     m_Cookie( f_pCookie ),
     m_functor_sp{ f_functor_sp }
{
}

Event::Event( ukernel::event::tenEventId f_Id, Event::CbFuncEvent f_cbFunc, tCookieType f_pCookie )
   : ObjectWithUID( ukernel::event::getEventName( f_Id ) ),
     m_EventID( f_Id ),
     m_Cookie( f_pCookie ),
     m_CbFunc{ f_cbFunc }
{
}

Event::~Event()
{
}

tDiaResult Event::process()
{
   return mockEventptr->process();
}

tDiaResult Event::execute()
{
   return mockEventptr->execute();
}

// stubs

ObjectWithUID::ObjectWithUID( std::string const& f_Name )
{
   (void) f_Name;
}

const char* event::getEventName( tenEventId event )
{
   (void) event;

   return "dummy";
}

} // namespace ukernel

} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_DEMEVENT_H_
