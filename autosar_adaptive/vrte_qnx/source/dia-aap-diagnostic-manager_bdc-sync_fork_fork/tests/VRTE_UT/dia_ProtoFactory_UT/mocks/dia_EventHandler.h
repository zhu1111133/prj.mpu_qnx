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
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_EVENTHANDLER_H_
#define DIA_EVENTHANDLER_H_

#include "dia_core.h"

namespace dia {
namespace ukernel {

class Event;

class EventHandler {
public:
  EventHandler(const std::string &) {}
  virtual ~EventHandler() noexcept {}
  virtual tDiaResult handleEvent(std::shared_ptr<Event>) { return dia::DIA_SUCCESS; }
};

} // namespace ukernel
} // namespace dia

#endif
