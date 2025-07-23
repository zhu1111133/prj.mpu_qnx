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
#ifndef DIA_UCORE_EVENT_H_INCLUDED
#define DIA_UCORE_EVENT_H_INCLUDED

// project headers
#include <dia_core.h>
#include <dia_Functor.h>
#include <dia_EventId.h>

// C++ standard library headers
#include <functional>


namespace dia {

namespace ukernel {

class EventHandler;

class Event
   : public ObjectWithUID,
     public std::enable_shared_from_this<Event>
{
public:
   using CbFuncEvent = std::function<void ( )>;

   Event( std::string const f_name );

   Event( std::string const f_name, /*std::shared_ptr<EventHandler>*/ EventHandler* f_handler_p );

   Event( std::string const f_name, std::shared_ptr<Functor> f_functor_sp );

   Event( std::string const f_name, CbFuncEvent f_cbFunc );

   //! ctor without argument, needed in the main thread loop to allocate memory for a generic event
   Event();

   Event( ukernel::event::tenEventId f_Id, tCookieType f_pCookie = tCookieType (nullptr) );

   Event( ukernel::event::tenEventId f_Id, std::shared_ptr<ukernel::Functor> f_functor_sp, tCookieType f_pCookie = tCookieType (nullptr) );

   Event( ukernel::event::tenEventId f_Id, Event::CbFuncEvent f_cbFunc, tCookieType f_pCookie = tCookieType (nullptr) );

   ~Event() noexcept override;

   virtual tDiaResult process();
   virtual tDiaResult execute();

   /*std::shared_ptr<EventHandler>*/ EventHandler* getHandler() const
   {
      return m_handler_p;
   }

   //! Get current id of this event
   virtual event::tenEventId getEventID() const
   {
      return m_EventID;
   }

   //! return unique message ID of the event object (like serial number)
   virtual tCookieType getCookie() const
   {
      return m_Cookie;
   }

protected:
   //! event type identifier
   ukernel::event::tenEventId m_EventID { ukernel::event::tenEventId::enEvIdUnknown };
   //! cookie passed to the constructor
   tCookieType m_Cookie { tCookieType( nullptr ) };

   EventHandler* m_handler_p { nullptr };
   //! functor passed to the constructor
   std::shared_ptr<Functor> m_functor_sp;
   //! callback function not using the functor class
   CbFuncEvent m_CbFunc { nullptr };
};

// internal event sent by the internal timer if the processing time limit is reached.
class EventTimeout
   : public Event
{
public:
   EventTimeout()
      : Object(),
        Event( ukernel::event::tenEventId::enEvIdTimeout )
   {
   }
};

// internal event sent by the internal timer if the processing time limit is reached.
class EventTimeoutProcessing
   : public Event
{
public:
   EventTimeoutProcessing()
      : Object(),
        Event( ukernel::event::tenEventId::enEvIdTimeoutProcessing )
   {
   }
};

// internal event sent by the internal timer if the processing time limit is reached.
class EventTimeoutValidation
   : public Event
{
public:
   EventTimeoutValidation()
      : Object(),
        Event( ukernel::event::tenEventId::enEvIdTimeoutValidation )
   {
   }
};

// internal event sent by the internal timer if the processing time limit is reached.
class EventTimeoutConfirmation
   : public Event
{
public:
   EventTimeoutConfirmation()
      : Object(),
        Event( ukernel::event::tenEventId::enEvIdTimeoutConfirmation )
   {
   }
};

// internal event sent by the internal timer if the processing time limit is reached.
class EventTimeoutPostProcessing
   : public Event
{
public:
   EventTimeoutPostProcessing()
      : Object(),
        Event( ukernel::event::tenEventId::enEvIdTimeoutPostProcessing )
   {
   }
};

// internal event sent if the service handler finished the preprocessing of the
// service and the response is ready to be sent.Once TxConf arrives the actual postprocessing takes place
class EventResReady
   : public Event
{
public:
   EventResReady()
      : Object(),
        Event( ukernel::event::tenEventId::enEvIdResReady )
   {
   }
};

// internal event sent if the service handler finished the processing of the
// service and the response is ready to be send.
class EventResReadyAndQuit
   : public Event
{
public:
   EventResReadyAndQuit()
      : Object(),
        Event( ukernel::event::tenEventId::enEvIdResReadyAndQuit )
   {
   }
};


class EventIntMsgRxGeneric
   : public Event
{
public:
   EventIntMsgRxGeneric( std::shared_ptr<ukernel::Functor> f_pFunctor, tCookieType f_pCookie = tCookieType (nullptr) )
      : Object(),
        Event( ukernel::event::tenEventId::enEvIdIntMsgRx, f_pFunctor, f_pCookie )
   {
   }

   EventIntMsgRxGeneric( CbFuncEvent f_pCbFunc, tCookieType f_pCookie = tCookieType (nullptr) )
      : Object(),
        Event( ukernel::event::tenEventId::enEvIdIntMsgRx, f_pCbFunc, f_pCookie )
   {
   }
};


// event sent if a diagnostic response was send to the outside source and the
// peer signals the successful confirmation of the transmission
class EventConfTxOk
   : public Event
{
public:

   EventConfTxOk()
      : Object(),
        Event( ukernel::event::tenEventId::enEvIdConfTxOk )
   {
   }
};

//! event sent if a diagnostic response was send to the outside source and the
//! peer does not signal the successful confirmation of the transmission
class EventConfTxNotOk
   : public Event
{
public:

   EventConfTxNotOk()
      : Object(),
        Event( ukernel::event::tenEventId::enEvIdConfTxNotOk )
   {
   }
};

// Event sent when the active session returns to idle.
class EventIdle
   : public Event
{
public:
   EventIdle()
      : Object(),
        Event( ukernel::event::tenEventId::enEvIdIdle )
   {
   }
};

// Event sent when the active session should be canceled.
class EventCancel
   : public Event
{
public:
   //! \deprecated Obsolete, parameterized ctor shall be used instead!
   EventCancel()
      : Object(),
        Event( ukernel::event::tenEventId::enEvIdCancel )
   {
   }

   EventCancel( uint16_t const f_msgIdentifier )
      : Object(),
        Event( ukernel::event::tenEventId::enEvIdCancel ),
        m_msgIdentifier( f_msgIdentifier )
   {
   }

   uint16_t getMsgIdentifier() const
   {
      return m_msgIdentifier;
   }

   uint16_t m_msgIdentifier { 0U };
};

// Event sent when canceled an active session.
class EventCancellationConfirmed
   : public Event
{
public:
   EventCancellationConfirmed()
      : Object(),
        Event( ukernel::event::tenEventId::enEvIdCancellationConfirmed )
   {
   }
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_EVENT_H_INCLUDED
