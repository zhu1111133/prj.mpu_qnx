/*!
 * \file
 *
 * \brief      Event Record Debounce Strategy -- Timer Based -- Base Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_DEM_DEM_EVENT_RECORD_DEBOUNCE_STRATEGY_TIMER_BASED_H_INCLUDED
#define DIA_COREPLUGIN_DEM_DEM_EVENT_RECORD_DEBOUNCE_STRATEGY_TIMER_BASED_H_INCLUDED

#include <dia_core.h>

#include "dia_DemEventRecordDebounceStrategy.h"

namespace dia {

namespace dem {

class DebounceStrategy_TimerBased
   : public DebounceStrategy
{
   DebounceStrategy_TimerBased() = delete;

   DebounceStrategy_TimerBased( ObjectWithUID const& f_Obj ) = delete;

   DebounceStrategy_TimerBased& operator=( ObjectWithUID const& f_Obj ) = delete;

public:
   //! constructor
   DebounceStrategy_TimerBased( std::string const& f_Name )
      : DebounceStrategy( f_Name )
   {
   }

   //! virtual base class destructor
   ~DebounceStrategy_TimerBased() override
   {
   }
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_DEM_EVENT_RECORD_DEBOUNCE_STRATEGY_TIMER_BASED_H_INCLUDED
