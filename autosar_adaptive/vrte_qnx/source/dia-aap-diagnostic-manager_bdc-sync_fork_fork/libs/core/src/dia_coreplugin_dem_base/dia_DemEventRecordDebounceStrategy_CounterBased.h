/*!
 * \file
 *
 * \brief      Event Record Debounce Strategy -- Counter Based -- Base Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_DEM_DEM_EVENT_RECORD_DEBOUNCE_STRATEGY_COUNTER_BASED_H_INCLUDED
#define DIA_COREPLUGIN_DEM_DEM_EVENT_RECORD_DEBOUNCE_STRATEGY_COUNTER_BASED_H_INCLUDED

#include <dia_core.h>

#include "dia_DemEventRecordDebounceStrategy.h"

namespace dia {

namespace dem {

//! Counter-based debouncing is done on a per event based counting policy of reported PREPASSED or PREFAILED from diagnostic monitors. Per event an
//! internal debounce counter is used. Passed or failed event states for events are calculated by evaluating configured thresholds of the internal
//! debounce counter. This behaviour is moved to the Implementation class. This class only provides the known values.
//!
class DebounceStrategy_CounterBased
   : public DebounceStrategy
{
   DebounceStrategy_CounterBased() = delete;

   DebounceStrategy_CounterBased( ObjectWithUID const& f_Obj ) = delete;

   DebounceStrategy_CounterBased& operator=( ObjectWithUID const& f_Obj ) = delete;

public:
   //! constructor
   //!
   //! \param[in] f_Name -- Name used for UID generation
   //!
   DebounceStrategy_CounterBased( std::string const& f_Name )
      : DebounceStrategy( f_Name )
   {
   }

   //! constructor
   //!
   //! \param[in] f_Name                     -- Name used for UID generation
   //! \param[in] f_Counter                  -- Init value of the counter used for counting failed and passed events
   //! \param[in] f_CounterFailedThreshold   -- Value used to decide if a PREFAILED is a FAILED
   //! \param[in] f_CounterPassedThreshold   -- Value used to decide if a PREPASSED is a PASSED
   //!
   DebounceStrategy_CounterBased( std::string const& f_Name, int32_t f_Counter, int16_t f_CounterFailedThreshold, int16_t f_CounterPassedThreshold )
      : DebounceStrategy( f_Name ),
        m_Counter{ f_Counter },
        m_CounterFailedThreshold{ f_CounterFailedThreshold },
        m_CounterPassedThreshold{ f_CounterPassedThreshold }
   {
   }

   //! constructor
   //!
   //! \param[in] f_Name                     -- Name used for UID generation
   //! \param[in] f_Counter                  -- Init value of the counter used for counting failed and passed events
   //! \param[in] f_CounterFailedThreshold   -- Value used to decide if a PREFAILED is a FAILED
   //! \param[in] f_CounterIncrementStepSize -- The m_Counter will be increment by this value if we get a PREFAILED
   //! \param[in] f_CounterPassedThreshold   -- Value used to decide if a PREPASSED is a PASSED
   //! \param[in] f_CounterDecrementStepSize -- The m_Counter will be decrement by this value if we get a PREPASSED
   //!
   DebounceStrategy_CounterBased( std::string const& f_Name, int32_t f_Counter, int16_t f_CounterFailedThreshold, uint8_t f_CounterIncrementStepSize,
                                  int16_t f_CounterPassedThreshold, uint8_t f_CounterDecrementStepSize )
      : DebounceStrategy( f_Name ),
        m_Counter{ f_Counter },
        m_CounterFailedThreshold{ f_CounterFailedThreshold },
        m_CounterIncrementStepSize{ f_CounterIncrementStepSize },
        m_CounterPassedThreshold{ f_CounterPassedThreshold },
        m_CounterDecrementStepSize{ f_CounterDecrementStepSize }
   {
   }

   //! constructor
   //!
   //! \param[in] f_Name                     -- Name used for UID generation
   //! \param[in] f_Counter                  -- Init value of the counter used for counting failed and passed events
   //! \param[in] f_CounterFailedThreshold   -- Value used to decide if a PREFAILED is a FAILED
   //! \param[in] f_CounterIncrementStepSize -- The m_Counter will be increment by this value if we get a PREFAILED
   //! \param[in] f_CounterPassedThreshold   -- Value used to decide if a PREPASSED is a PASSED
   //! \param[in] f_CounterDecrementStepSize -- The m_Counter will be decrement by this value if we get a PREPASSED
   //! \param[in] f_CounterJumpDown          -- Is jump down enabled
   //! \param[in] f_CounterJumpDownValue     -- To this value m_Counter will be set if we a jump down is performed
   //! \param[in] f_CounterJumpUp            -- Is jump up enabled
   //! \param[in] f_CounterJumpUpValue       -- To this value m_Counter will be set if we a jump up is performed
   //!
   DebounceStrategy_CounterBased( std::string const& f_Name, int32_t f_Counter, int16_t f_CounterFailedThreshold, uint8_t f_CounterIncrementStepSize,
                                  int16_t f_CounterPassedThreshold, uint8_t f_CounterDecrementStepSize, bool f_CounterJumpDown,
                                  int8_t f_CounterJumpDownValue, bool f_CounterJumpUp, int8_t f_CounterJumpUpValue )
      : DebounceStrategy( f_Name ),
        m_Counter{ f_Counter },
        m_CounterFailedThreshold{ f_CounterFailedThreshold },
        m_CounterIncrementStepSize{ f_CounterIncrementStepSize },
        m_CounterPassedThreshold{ f_CounterPassedThreshold },
        m_CounterDecrementStepSize{ f_CounterDecrementStepSize },
        m_CounterJumpDown{ f_CounterJumpDown },
        m_CounterJumpDownValue{ f_CounterJumpDownValue },
        m_CounterJumpUp{ f_CounterJumpUp },
        m_CounterJumpUpValue{ f_CounterJumpUpValue }
   {
   }

   //! virtual base class destructor
   ~DebounceStrategy_CounterBased() override
   {
   }

protected:
   // \TODO: clarify data types for Ranges

   //! Initialized debounce counter, the value can be overwritten to the value stored in non-volatile memory
   //! This counter will be incremented by the configured step-size value when the
   //! monitor reports (PREFAILED) prefail().
   int32_t m_Counter { 0 };

   //! This value defines the event-specific limit that indicates the "failed" counter status.
   int16_t const m_CounterFailedThreshold { 5 };

   //! This value shall be taken to increment the internal debounce counter, if a PREFAILED is reported.
   uint8_t const m_CounterIncrementStepSize { 1U };

   //! This value defines the event-specific limit that indicates the "passed" counter status.
   int16_t const m_CounterPassedThreshold { -5 };

   //! This value shall be taken to decrement the internal debounce counter, if a PREPASSED is reported.
   uint8_t const m_CounterDecrementStepSize { 1U };

   //! This value activates or deactivates the counter jump-down behavior.
   bool const m_CounterJumpDown = false;

   //! This value represents the initial value of the internal debounce counter if the counting direction changes from
   //! incrementing to decrementing.
   int16_t const m_CounterJumpDownValue { 0 };

   //! This value activates or deactivates the counter jump-up behavior.
   bool const m_CounterJumpUp = false;

   //! This value represents the initial value of the internal debounce counter if the counting direction changes from
   //! decrementing to incrementing.
   int16_t const m_CounterJumpUpValue { 0 };
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_DEM_EVENT_RECORD_DEBOUNCE_STRATEGY_COUNTER_BASED_H_INCLUDED
