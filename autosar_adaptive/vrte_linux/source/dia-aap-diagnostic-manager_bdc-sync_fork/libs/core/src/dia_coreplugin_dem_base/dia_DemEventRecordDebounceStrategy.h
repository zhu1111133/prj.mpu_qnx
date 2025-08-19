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

#ifndef DIA_COREPLUGIN_DEM_DEM_EVENT_RECORD_DEBOUNCE_STRATEGY_H_INCLUDED
#define DIA_COREPLUGIN_DEM_DEM_EVENT_RECORD_DEBOUNCE_STRATEGY_H_INCLUDED

#include <dia_core.h>

namespace dia {

namespace dem {

//! Debouncing of reported events is the capability of the DM to filter out undesirable
//! noise reported by monitors. It can be configured on a per event basis.
//!
//! This class provides the basic framework for debouncing and any strategy should use this as a basis.
//!
//! Reference: 7.2.2.1 AUTOSAR R19-03 SWS Diagnostics
class DebounceStrategy
   : public ukernel::ObjectWithUID
{
   DebounceStrategy() = delete;

   DebounceStrategy( ObjectWithUID const& f_Obj ) = delete;

   DebounceStrategy& operator=( ObjectWithUID const& f_Obj ) = delete;

public:
   //! constructor
   DebounceStrategy( std::string const& f_Name )
      : ObjectWithUID( f_Name )
   {
   };
   //! virtual base class destructor
   ~DebounceStrategy() override
   {
   };

   //! Direct failed qualification
   virtual bool fail() = 0;

   //! Check if for the used Strategy all conditions for a qualified fail are met.
   //!
   //! \return true for a qualified fail, false otherwise
   //!
   virtual bool prefail() = 0;

   //! Direct passed qualification
   virtual bool pass() = 0;

   //! Check if for the used Strategy all conditions for a qualified pass are met.
   //!
   //! \return true for a qualified pass, false otherwise
   //!
   virtual bool prepass() = 0;


   //! To reset the debounce counter of an event, this method shall set the corresponding debounce counter
   //! to zero. For time-based debouncing the debounce timer shall be stopped as well.
   virtual bool reset() = 0;

   //! This method shall freeze the related debounce strategy
   virtual bool freeze() = 0;

   virtual bool saveToNVM() = 0;

   //! Will compute the Fault Detection Counter (FDC) from the number of PREPASSED/PREFAILED events and a defined Range
   virtual int8_t getFaultDetectionCounter() const = 0;
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_DEM_EVENT_RECORD_DEBOUNCE_STRATEGY_H_INCLUDED
