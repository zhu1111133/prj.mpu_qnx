/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_TIMER_FACTORY_H_INCLUDED
#define DIA_UCORE_TIMER_FACTORY_H_INCLUDED

// project headers
#include <dia_ITimerFactory.h>

namespace dia {

namespace ukernel {

class TimerFactory
   : public ITimerFactory
{
public:
   //! class constructor
   TimerFactory() = default;

   //! class destructor
   ~TimerFactory() override = default;

   //! create a timer
   std::shared_ptr<Timer> create() override
   {
      return std::make_shared<Timer>();
   }
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_TIMER_FACTORY_H_INCLUDED
