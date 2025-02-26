//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TEST_VRTE_UT_CMONITORCOUNTERBASEDDEBOUNCING_UT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CMONITORINTERNALDEBOUNCING_H_
#define TEST_VRTE_UT_CMONITORCOUNTERBASEDDEBOUNCING_UT_MOCKS_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CMONITORINTERNALDEBOUNCING_H_

#include <bosch/vrte/dia/rb_diag_eventmanagement/CMonitor.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/IRbDiagMonitorSkeleton.h>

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
   using CGetFdcCallback = std::function<std::int8_t ( void )>;

   CMonitorInternalDebouncing( std::unique_ptr<IRbDiagMonitorSkeleton>,
                               CInitMonitorCallback f_init_monitor,
                               CGetFdcCallback )
      : CMonitor( std::move( f_init_monitor ) )
   {
      m_monitorInternalDebouncingConstructorCalled = true;
   }

   MOCK_METHOD( std::int8_t, getFaultDetectionCounter, ( ), ( override ) );
   MOCK_METHOD( void, initMonitor, ( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason ), ( override ) );
   MOCK_METHOD( DebouncingAlgorithm, getDebouncingAlgorithm, ( ), ( override ) );

   static bool m_monitorInternalDebouncingConstructorCalled;
};

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection
