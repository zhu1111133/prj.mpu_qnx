//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CMONITORINTERNALDEBOUNCING_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CMONITORINTERNALDEBOUNCING_H_

#include <bosch/vrte/dia/rb_diag_eventmanagement/CMonitor.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/IRbDiagMonitorSkeleton.h>
#include <cstdint>
#include <memory>

#include <gtest/gtest.h>
#include <gmock/gmock.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

class CMonitorInternalDebouncing
   : public CMonitor,
            IRbDiagMonitorSkeletonCallback
{
public:
   using CGetFdcCallback = std::function<int8_t ( void )>;
   static bool CMonitorInternalDebouncingConstructorCall;
   CMonitorInternalDebouncing( std::unique_ptr<IRbDiagMonitorSkeleton> f_skeleton_up,
                               CInitMonitorCallback                    f_init_monitor,
                               CGetFdcCallback )
      : CMonitor( std::move( f_init_monitor ) ),
        m_skeleton_up( std::move( f_skeleton_up ) )
   {
      CMonitorInternalDebouncingConstructorCall = true;
   }

   ~CMonitorInternalDebouncing()
   {
   }

   DebouncingAlgorithm getDebouncingAlgorithm() override
   {
      return DebouncingAlgorithm::INTERNAL_DEBOUNCING;
   }

private:
   void initMonitor( IRbDiagMonitorSkeletonCallback::EInitMonitorReason ) override
   {
   }

   std::int8_t getFaultDetectionCounter() override
   {
      return 0;
   }

   std::unique_ptr<IRbDiagMonitorSkeleton> m_skeleton_up;
   CGetFdcCallback                         m_get_fault_detection_counter;
};

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection
