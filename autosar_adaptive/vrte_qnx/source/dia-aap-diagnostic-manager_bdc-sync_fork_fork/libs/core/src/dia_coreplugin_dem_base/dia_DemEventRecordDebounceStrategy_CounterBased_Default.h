/*!
 * \file
 *
 * \brief      Event Record Debounce Strategy -- Counter Based -- Default implementation (based on AUTOSAR R19-03)
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_DEM_DEM_EVENT_RECORD_DEBOUNCE_STRATEGY_COUNTER_BASED_DEFAULT_H_INCLUDED
#define DIA_COREPLUGIN_DEM_DEM_EVENT_RECORD_DEBOUNCE_STRATEGY_COUNTER_BASED_DEFAULT_H_INCLUDED

#include <dia_core.h>

#include "dia_DemEventRecordDebounceStrategy_CounterBased.h"

namespace dia {

namespace dem {

//! This class implements the concrete behavior regarding the handling of counter based debouncing.
//!
//! \note Missing SWS_DM_00018
//! \note jump behaviour is missing
class DebounceStrategy_CounterBased_Default
   : public DebounceStrategy_CounterBased
{
   DebounceStrategy_CounterBased_Default() = delete;

   DebounceStrategy_CounterBased_Default( ObjectWithUID const& f_Obj ) = delete;

   DebounceStrategy_CounterBased_Default& operator=( ObjectWithUID const& f_Obj ) = delete;

public:
   //! constructor
   //!
   //! \param[in] f_Name -- Name used for UID generation
   //!
   DebounceStrategy_CounterBased_Default( std::string const& f_Name )
      : ukernel::Object(),
        DebounceStrategy_CounterBased( f_Name )
   {
   }

   //! constructor
   //!
   //! \param[in] f_Name                     -- Name used for UID generation
   //! \param[in] f_Counter                  -- Init value of the counter used for counting failed and passed events
   //! \param[in] f_CounterFailedThreshold   -- Value used to decide if a PREFAILED is a FAILED
   //! \param[in] f_CounterPassedThreshold   -- Value used to decide if a PREPASSED is a PASSED
   //!
   DebounceStrategy_CounterBased_Default( std::string const& f_Name, int32_t f_Counter, int16_t f_CounterFailedThreshold,
                                          int16_t f_CounterPassedThreshold )
      : ukernel::Object(),
        DebounceStrategy_CounterBased( f_Name, f_Counter, f_CounterFailedThreshold, 1, f_CounterPassedThreshold, 1, false, 0, false, 0 )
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
   DebounceStrategy_CounterBased_Default( std::string const& f_Name, int32_t f_Counter, int16_t f_CounterFailedThreshold,
                                          uint8_t f_CounterIncrementStepSize, int16_t f_CounterPassedThreshold, uint8_t f_CounterDecrementStepSize )
      : ukernel::Object(),
        DebounceStrategy_CounterBased( f_Name, f_Counter, f_CounterFailedThreshold, f_CounterIncrementStepSize, f_CounterPassedThreshold,
                                       f_CounterDecrementStepSize, false, 0, false, 0 )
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
   DebounceStrategy_CounterBased_Default( std::string const& f_Name, int32_t f_Counter, int16_t f_CounterFailedThreshold,
                                          uint8_t f_CounterIncrementStepSize, int16_t f_CounterPassedThreshold, uint8_t f_CounterDecrementStepSize,
                                          bool f_CounterJumpDown, int8_t f_CounterJumpDownValue, bool f_CounterJumpUp, int8_t f_CounterJumpUpValue )
      : ukernel::Object(),
        DebounceStrategy_CounterBased( f_Name, f_Counter, f_CounterFailedThreshold, f_CounterIncrementStepSize, f_CounterPassedThreshold,
                                       f_CounterDecrementStepSize, f_CounterJumpDown, f_CounterJumpDownValue, f_CounterJumpUp,
                                       f_CounterJumpUpValue )
   {
   }

   //! virtual base class destructor
   ~DebounceStrategy_CounterBased_Default() override
   {
   }

   //! Direct failed qualification
   //! We set the internal debounce counter to the value m_CounterFailedThreshold and return true.
   bool fail() override;

   //! If m_CounterJumpUp is set to true for this event, we will set the debounce counter (m_Counter) of the event
   //! to m_CounterJumpUpValue, if the debounce counter value is less than m_CounterJumpUpValue.
   //!
   //! Afterwards, this method shall increment the events internal debounce counter by the configured step-size value
   //! of m_CounterIncrementStepSize, when the related monitor reports prepass().
   //!
   //! ISO 14229-1 2013: m_Counter will never be bigger than m_CounterFailedThreshold
   bool prefail() override;

   //! Direct passed qualification
   //! We set the internal debounce counter to the value m_CounterPassedThreshold and return true.
   bool pass() override;

   //! If m_CounterJumpDown is set to true for this event, we will set the debounce counter (m_Counter) of the event
   //! to m_CounterJumpDownValue, if the debounce counter value is less than m_CounterJumpDownValue.
   //!
   //! Afterwards, this method shall decrement the events internal debounce counter by the configured step-size value
   //! of m_CounterDecrementStepSize, when the related monitor reports prepass().
   //!
   //! ISO 14229-1 2013: m_Counter will never be smaller than m_CounterPassedThreshold
   bool prepass() override;

   bool reset() override
   {
      m_Counter = 0;

      return true;
   }

   bool freeze() override
   {
      return true;
   }

   // SWS_DM_00028
   bool saveToNVM() override
   {
      return true;
   }

   int8_t getFaultDetectionCounter() const override;

private:
   //! PreFailed Threshold as defined in ISO_14229-1_2013
   int8_t const m_UDSTestThresholdPreFailed { 127 };
   //! PrePassed Threshold as defined in ISO_14229-1_2013
   int8_t const m_UDSTestThresholdPrePassed { -128 };
   //! Range between m_UDSTestPreFailed and m_UDSTestPrePassed
   int32_t const m_UDSTestThresholdRange { static_cast<int32_t>( m_UDSTestThresholdPreFailed ) - m_UDSTestThresholdPrePassed };
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_DEM_EVENT_RECORD_DEBOUNCE_STRATEGY_COUNTER_BASED_DEFAULT_H_INCLUDED
