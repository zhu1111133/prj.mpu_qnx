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
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_EVENT_HANDLER_H_INCLUDED
#define DIA_UCORE_EVENT_HANDLER_H_INCLUDED
// project headers
#include "dia_core.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

class Event;

class EventHandler
   : public ObjectWithUID
{
public:
   EventHandler( std::string const f_name );

   ~EventHandler() noexcept override = default;

   virtual tDiaResult handleEvent( std::shared_ptr<Event> f_event_sp );
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_EVENT_HANDLER_H_INCLUDED
