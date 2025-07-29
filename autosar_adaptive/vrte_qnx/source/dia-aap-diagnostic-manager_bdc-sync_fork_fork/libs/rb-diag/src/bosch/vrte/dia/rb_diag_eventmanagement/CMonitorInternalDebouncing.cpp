//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "CMonitorInternalDebouncing.h"

#include <ara/core/abort.h>
#include <bosch/vrte/dia/code_annotation.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

// RULECHECKER_comment(1, 3, check_expensive_to_copy_in_parameter,"false positive, analyzed with PWI #25949", false);
CMonitorInternalDebouncing::CMonitorInternalDebouncing( std::unique_ptr<IRbDiagMonitorSkeleton> f_skeleton,
                                                        CInitMonitorCallback                    f_init_monitor,
                                                        CGetFdcCallback                         f_get_fault_detection_counter )
   : CMonitor( std::move( f_init_monitor ) ),
     IRbDiagMonitorSkeletonCallback(),
     m_skeleton( std::move( f_skeleton ) ),
     m_get_fault_detection_counter( std::move( f_get_fault_detection_counter ) ),
     m_eventStatus( ERbDiagEventStatus::kTestNotCompletedThisOperationCycle )
{
   if( nullptr != m_skeleton )
   {
      m_skeleton->updateEventStatus( m_eventStatus );

      m_skeleton->offer( *this );
   }
   else
   {
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Abort! MonitorSkeleton cannot be nullptr!" );
   }
}

ERbDiagErrc CMonitorInternalDebouncing::implReportFailed()
{
   auto newStatus { ERbDiagEventStatus::kTestFailed };

   // set kTestFailedThisOperationCycle
   // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "Exception for BitmaskType, see PWI #38758", false);
   newStatus |= ERbDiagEventStatus::kTestFailedThisOperationCycle;

   updateEventStatus( newStatus );

   return m_skeleton->reportMonitorAction( ERbDiagMonitorAction::kFailed );
}

ERbDiagErrc CMonitorInternalDebouncing::implReportFdcThresholdReached()
{
   return m_skeleton->reportMonitorAction( ERbDiagMonitorAction::kFdcThreshodReached );
}

ERbDiagErrc CMonitorInternalDebouncing::implReportPassed()
{
   auto newStatus { m_eventStatus };

   // clear kTestFailed
   // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "Exception for BitmaskType, see PWI #38758", false);
   newStatus &= ( ~ERbDiagEventStatus::kTestFailed );

   // clear kTestNotCompletedThisOperationCycle
   // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "Exception for BitmaskType, see PWI #38758", false);
   newStatus &= ( ~ERbDiagEventStatus::kTestNotCompletedThisOperationCycle );

   updateEventStatus( newStatus );

   return m_skeleton->reportMonitorAction( ERbDiagMonitorAction::kPassed );
}

ERbDiagErrc CMonitorInternalDebouncing::implResetTestFailed()
{
   auto newStatus { m_eventStatus };

   // clear kTestFailed
   // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "Exception for BitmaskType, see PWI #38758", false);
   newStatus &= ( ~ERbDiagEventStatus::kTestFailed );

   updateEventStatus( newStatus );

   return m_skeleton->reportMonitorAction( ERbDiagMonitorAction::kResetTestFailed );
}

DebouncingAlgorithm CMonitorInternalDebouncing::getDebouncingAlgorithm()
{
   return DebouncingAlgorithm::INTERNAL_DEBOUNCING;
}

COVERITY_FALSE_POSITIVE( "AUTOSAR C++14 A0-1-3", "False positive , see PWI #55053" )
void CMonitorInternalDebouncing::initMonitor( IRbDiagMonitorSkeletonCallback::EInitMonitorReason f_reason )
{
   if( f_reason == IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kClear )
   {
      initMonitor_kClear();
   }
   else if( f_reason == IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kRestart )
   {
      initMonitor_kRestart();
   }
   else
   {
      // else statement added to resolve SCA issue
      // it is just fine to call this function with an unhandled reason and to forward it to the initMonitor callback below
   }

   initMonitorInternal( f_reason );
}

void CMonitorInternalDebouncing::initMonitor_kClear()
{
   updateEventStatus( ERbDiagEventStatus::kTestNotCompletedThisOperationCycle );
}

void CMonitorInternalDebouncing::updateEventStatus( ERbDiagEventStatus f_newStatus )
{
   if( f_newStatus != m_eventStatus )
   {
      m_eventStatus = f_newStatus;
      m_skeleton->updateEventStatus( m_eventStatus );
   }
}

void CMonitorInternalDebouncing::initMonitor_kRestart()
{
   auto newStatus { m_eventStatus };

   // clear kTestFailedThisOperationCycle
   // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "Exception for BitmaskType, see PWI #38758", false);
   newStatus &= ( ~ERbDiagEventStatus::kTestFailedThisOperationCycle );

   // set kTestNotCompletedThisOperationCycle
   // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "Exception for BitmaskType, see PWI #38758", false);
   newStatus |= ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;

   updateEventStatus( newStatus );
}

COVERITY_DEVIATE( "AUTOSAR C++14 A0-1-3", "Currently deactivated feature. Will be re-enabled in the future" )
std::int8_t CMonitorInternalDebouncing::getFaultDetectionCounter()
{
   return m_get_fault_detection_counter();
}

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch
