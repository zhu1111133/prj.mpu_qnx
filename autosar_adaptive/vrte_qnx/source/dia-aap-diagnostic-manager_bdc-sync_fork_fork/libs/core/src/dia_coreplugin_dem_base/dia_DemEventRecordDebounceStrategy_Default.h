/*!
 * \file
 *
 * \brief      Event Record Debounce Strategy Interface
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_DEM_DEM_EVENT_RECORD_DEBOUNCE_STRATEGY_DEFAULT_H_INCLUDED
#define DIA_COREPLUGIN_DEM_DEM_EVENT_RECORD_DEBOUNCE_STRATEGY_DEFAULT_H_INCLUDED

#include <dia_core.h>

#include "dia_DemEventRecordDebounceStrategy.h"

namespace dia {

namespace dem {

class DebounceStrategy_Default
   : public DebounceStrategy
{
   DebounceStrategy_Default() = delete;

   DebounceStrategy_Default( ObjectWithUID const& f_Obj ) = delete;

   DebounceStrategy_Default& operator=( ObjectWithUID const& f_Obj ) = delete;

public:
   //! constructor
   DebounceStrategy_Default( std::string const& f_Name )
      : ukernel::Object(),
        DebounceStrategy( f_Name )
   {
   }

   ~DebounceStrategy_Default() override
   {
   }

   bool fail() override;
   bool prefail() override;

   bool pass() override;
   bool prepass() override;

   bool reset() override
   {
      return true;
   };
   bool freeze() override
   {
      return true;
   }

   bool saveToNVM() override
   {
      return true;
   }

   int8_t getFaultDetectionCounter() const override
   {
      return 0;
   }

protected:
   //! virtual base class destructor
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_DEM_EVENT_RECORD_DEBOUNCE_STRATEGY_DEFAULT_H_INCLUDED
