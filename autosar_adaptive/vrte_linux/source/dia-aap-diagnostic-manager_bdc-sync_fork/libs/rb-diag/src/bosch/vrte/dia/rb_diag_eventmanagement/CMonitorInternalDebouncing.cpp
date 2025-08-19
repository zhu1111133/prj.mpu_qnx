#include <bosch/vrte/dia/rb_diag_eventmanagement/CMonitorInternalDebouncing.h>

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
     m_isDisabled( false ),
     m_eventStatus( ERbDiagEventStatus::kTestNotCompletedThisOperationCycle )
{
   m_skeleton->updateEventStatus( m_eventStatus );

   m_skeleton->offer( *this );
}

ERbDiagErrc CMonitorInternalDebouncing::reportFailed()
{
   if( m_isDisabled )
   {
      return ERbDiagErrc::kReportIgnored;
   }

    auto newStatus = ERbDiagEventStatus::kTestFailed;

   // set kTestFailedThisOperationCycle
   // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "Exception for BitmaskType, see PWI #38758", false);
   newStatus |= ERbDiagEventStatus::kTestFailedThisOperationCycle;

   updateEventStatus( newStatus );

   return reportMonitorAction( ERbDiagMonitorAction::kFailed );
}

ERbDiagErrc CMonitorInternalDebouncing::reportFdcThresholdReached()
{
   return reportMonitorAction( ERbDiagMonitorAction::kFdcThreshodReached );
}

ERbDiagErrc CMonitorInternalDebouncing::reportPassed()
{
   if( m_isDisabled )
   {
      return ERbDiagErrc::kReportIgnored;
   }

   auto newStatus = m_eventStatus;

   // clear kTestFailed
   // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "Exception for BitmaskType, see PWI #38758", false);
   newStatus &= ( ~ERbDiagEventStatus::kTestFailed );

   // clear kTestNotCompletedThisOperationCycle
   // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "Exception for BitmaskType, see PWI #38758", false);
   newStatus &= ( ~ERbDiagEventStatus::kTestNotCompletedThisOperationCycle );

   updateEventStatus( newStatus );

   return reportMonitorAction( ERbDiagMonitorAction::kPassed );
}

ERbDiagErrc CMonitorInternalDebouncing::resetTestFailed()
{
   if( m_isDisabled )
   {
      return ERbDiagErrc::kReportIgnored;
   }

   auto newStatus = m_eventStatus;

   // clear kTestFailed
   // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "Exception for BitmaskType, see PWI #38758", false);
   newStatus &= ( ~ERbDiagEventStatus::kTestFailed );

   updateEventStatus( newStatus );

   return reportMonitorAction( ERbDiagMonitorAction::kResetTestFailed );
}

void CMonitorInternalDebouncing::initMonitor( IRbDiagMonitorSkeletonCallback::EInitMonitorReason f_reason )
{
   if( f_reason == bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kClear )
   {
      initMonitor_kClear();
   }
   else if( f_reason == bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kRestart )
   {
      initMonitor_kRestart();
   }
   else if( f_reason == bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kDisabled )
   {
      initMonitor_kDisabled();
   }
   else if( f_reason == bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kReenabled )
   {
      initMonitor_kReenabled();
   }
   else
   {
      // else statement added to resolve SCA issue
      // it is just fine to call this function with an unhandled reason and to forward it to the initMonitor callback below
   }

   initMonitorInternal(f_reason);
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
   auto newStatus = m_eventStatus;

   // clear kTestFailedThisOperationCycle
   // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "Exception for BitmaskType, see PWI #38758", false);
   newStatus &= ( ~ERbDiagEventStatus::kTestFailedThisOperationCycle );

   // set kTestNotCompletedThisOperationCycle
   // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "Exception for BitmaskType, see PWI #38758", false);
   newStatus |= ERbDiagEventStatus::kTestNotCompletedThisOperationCycle;

   updateEventStatus( newStatus );

   m_isDisabled = false;
}

void CMonitorInternalDebouncing::initMonitor_kDisabled()
{
   m_isDisabled = true;
}

void CMonitorInternalDebouncing::initMonitor_kReenabled()
{
   m_isDisabled = false;
}

std::int8_t CMonitorInternalDebouncing::getFaultDetectionCounter()
{
   return m_get_fault_detection_counter();
}

ERbDiagErrc CMonitorInternalDebouncing::reportMonitorAction( ERbDiagMonitorAction action ) const
{
   if( m_isDisabled )
   {
      return ERbDiagErrc::kReportIgnored;
   }
   else
   {
      return m_skeleton->reportMonitorAction( action );
   }
}

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch
