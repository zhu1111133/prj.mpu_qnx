//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CMONITORCOUNTERBASEDDEBOUNCING_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CMONITORCOUNTERBASEDDEBOUNCING_H_

#include <bosch/vrte/dia/rb_diag_eventmanagement/CMonitor.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/IRbDiagMonitorSkeleton.h>

#include <gtest/gtest.h>
#include <gmock/gmock.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

struct CounterBasedDebouncing
{
   std::int16_t  failedThreshold; ///< threshold until qualified failed
   std::int16_t  passedThreshold; ///< threshold until qualified passed
   std::uint16_t failedStepsize;  ///< stepsize per pre-failed report
   std::uint16_t passedStepsize;  ///< stepsize per pre-passed report
   std::int16_t  failedJumpValue; ///< jump up value
   std::int16_t  passedJumpValue; ///< jump down value
   bool          useJumpToFailed; ///< is jump up supported
   bool          useJumpToPassed; ///< is jump down supported
};

class CMonitorCounterBasedDebouncing
   : public CMonitor
{
public:
   static bool CMonitorCounterBasedDebouncingConstructorCall;
   CMonitorCounterBasedDebouncing( std::unique_ptr<IRbDiagMonitorSkeleton>,
                                   CInitMonitorCallback   f_initMonitor,
                                   CounterBasedDebouncing f_counterBasedDebouncing )
      : CMonitor( std::move( f_initMonitor ) ),
        m_counterBasedParams{ f_counterBasedDebouncing }
   {
      CMonitorCounterBasedDebouncingConstructorCall = true;
   }

   ~CMonitorCounterBasedDebouncing()
   {
   }

   DebouncingAlgorithm getDebouncingAlgorithm() override
   {
      return DebouncingAlgorithm::COUNTER_BASED_DEBOUNCING;
   }

private:
   CounterBasedDebouncing m_counterBasedParams {};
};

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection
