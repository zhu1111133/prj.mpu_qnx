/*!
 * \file
 *
 * \brief      Event Class Mock
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mock
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_MOCK_UCORE_DIA_EVENT_H_INCLUDED
#define DIA_MOCK_UCORE_DIA_EVENT_H_INCLUDED

#include <dia_core.h>
#include <dia_Functor.h>
#include <memory>

namespace dia {

namespace ukernel {

class EventHandler;

class Event
   : public ObjectWithUID,
     public std::enable_shared_from_this<Event>
{
public:
   explicit Event( const std::string& f_name, EventHandler* f_handler_p = nullptr )
      : ObjectWithUID( f_name ),
        m_handler_p{ f_handler_p },
        m_functor_sp{ nullptr }
   {
   }

   Event( const std::string& f_name, std::shared_ptr<Functor> f_functor_sp )
      : ObjectWithUID( f_name ),
        m_handler_p{ nullptr },
        m_functor_sp{ f_functor_sp }
   {
   }

   virtual ~Event() noexcept
   {
   }

   virtual void process()
   {
   }

   EventHandler* getHandler() const
   {
      return m_handler_p;
   }

protected:
   EventHandler*            m_handler_p;
   std::shared_ptr<Functor> m_functor_sp;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_MOCK_UCORE_DIA_EVENT_H_INCLUDED
