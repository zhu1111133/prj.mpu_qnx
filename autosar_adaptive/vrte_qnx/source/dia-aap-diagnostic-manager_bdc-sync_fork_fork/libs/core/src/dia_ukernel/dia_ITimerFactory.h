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
#ifndef DIA_UCORE_I_TIMER_FACTORY_H_INCLUDED
#define DIA_UCORE_I_TIMER_FACTORY_H_INCLUDED

// project headers
#include <dia_Timer.h>

namespace dia {

namespace ukernel {

class ITimerFactory
{
public:
   //! class destructor
   virtual ~ITimerFactory() = default;

   //! create a timer
   virtual std::shared_ptr<ukernel::Timer> create() = 0;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_I_TIMER_FACTORY_H_INCLUDED
