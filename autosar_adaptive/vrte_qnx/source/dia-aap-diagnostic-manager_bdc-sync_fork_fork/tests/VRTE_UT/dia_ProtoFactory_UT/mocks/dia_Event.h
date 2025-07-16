/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_VRTE_UT
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_EVENT_H_
#define DIA_EVENT_H_

#include <dia_core.h>
#include <dia_Functor.h>
#include <memory>
#include <dia_EventId.h>

namespace dia {

namespace ukernel {

class Event
{
public:
   using CbFuncEvent = std::function<void ( void )>;

   Event( const std::string& )
   {
   };
   Event( const std::string&, /*std::shared_ptr<EventHandler>*/ void* /*f_pHandler*/ )
   {
   };
   Event( std::string const f_Name, std::shared_ptr<Functor> f_spFunctor );

   Event( std::string const f_Name, CbFuncEvent f_cbFunc );

   virtual ~Event()
   {
   }

   virtual event::tenEventId getEventID() const
   {
      return event::tenEventId::enEvIdUnknown;
   }
};

} // namespace ukernel

} // namespace dia
#endif /* DIA_EVENT_H_ */
