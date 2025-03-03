//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CMONITOR_H_INCLUDED
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CMONITOR_H_INCLUDED

#include <bosch/vrte/dia/code_annotation.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/IRbDiagMonitorSkeletonCallback.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagErrc.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <functional>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

enum class DebouncingAlgorithm : uint8_t
{
   INTERNAL_DEBOUNCING      = 0U,
   COUNTER_BASED_DEBOUNCING = 1U,
   TIMER_BASED_DEBOUNCING   = 2U
};

class CMonitor
{
public:
   // RULECHECKER_comment(1, 1, check_clean_global_namespace, "false positive, see PWI #27172", false);
   using CInitMonitorCallback = std::function<void ( IRbDiagMonitorSkeletonCallback::EInitMonitorReason )>;
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   CMonitor( CInitMonitorCallback f_init_monitor )
      : m_isDisabled{ false },
        m_initMonitor{ f_init_monitor }
   {
   }

   virtual ~CMonitor() noexcept = default;

   /// Freeze the debouncing until the next report.
   ///
   /// Only really makes sense for timer-based debouncing.
   /// Normally the freeze behavior of the debouncing is configured (e.g. freeze while the monitor is disabled) and this method is not needed to be called.
   /// @return ERbDiagErrc::kInvalidArgument if the debouncing method is not timer-based
   ERbDiagErrc freezeDebouncing()
   {
      return implFreezeDebouncing();
   }

   /// Report qualified test result failed.
   /// @return ERbDiagErrc::kReportIgnored if the monitor is disabled
   ERbDiagErrc reportFailed()
   {
      if( m_isDisabled )
      {
         return ERbDiagErrc::kReportIgnored;
      }

      return implReportFailed();
   }

   /// Report that the monitor-internal debouncing reached its FDC threshold
   /// @return ERbDiagErrc::kReportIgnored if the monitor is disabled
   /// @return ERbDiagErrc::kInvalidArgument if the debouncing method is not monitor-internal
   ERbDiagErrc reportFdcThresholdReached()
   {
      if( m_isDisabled )
      {
         return ERbDiagErrc::kReportIgnored;
      }

      return implReportFdcThresholdReached();
   }

   /// Report qualified test result passed.
   /// @return ERbDiagErrc::kReportIgnored if the monitor is disabled
   ERbDiagErrc reportPassed()
   {
      if( m_isDisabled )
      {
         return ERbDiagErrc::kReportIgnored;
      }

      return implReportPassed();
   }

   /// Report unqualified test result pre-failed.
   /// @return ERbDiagErrc::kReportIgnored if the monitor is disabled
   /// @return ERbDiagErrc::kInvalidArgument if the debouncing method is monitor-internal
   ERbDiagErrc reportPreFailed()
   {
      if( m_isDisabled )
      {
         return ERbDiagErrc::kReportIgnored;
      }

      return implReportPreFailed();
   }

   /// Report unqualified test result pre-passed.
   /// @return ERbDiagErrc::kReportIgnored if the monitor is disabled
   /// @return ERbDiagErrc::kInvalidArgument if the debouncing method is monitor-internal
   ERbDiagErrc reportPrePassed()
   {
      if( m_isDisabled )
      {
         return ERbDiagErrc::kReportIgnored;
      }

      return implReportPrePassed();
   }

   /// Reset internal debounce counter.
   /// @return ERbDiagErrc::kInvalidArgument if the debouncing method is monitor-internal
   ERbDiagErrc resetDebouncing()
   {
      return implResetDebouncing();
   }

   /// Reset TestFailed bit without any other side effects like readiness
   ERbDiagErrc resetTestFailed()
   {
      return implResetTestFailed();
   }

   /// Get type of debouncing algorithm.
   virtual DebouncingAlgorithm getDebouncingAlgorithm() = 0;

protected:
   void initMonitorInternal( IRbDiagMonitorSkeletonCallback::EInitMonitorReason f_reason )
   {
      if( f_reason == IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kDisabled )
      {
         m_isDisabled = true;
      }
      else if( f_reason == IRbDiagMonitorSkeletonCallback::EInitMonitorReason::kReenabled )
      {
         m_isDisabled = false;
      }

      if( m_initMonitor )
      {
         // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "false positive, see PWI #34303", false);
         m_initMonitor( f_reason );
      }
      else
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__ << "m_initMonitor is null.";
      }
   }

   /// Template methods that should be overridden by the derived class as needed.
   /// @{
   virtual ERbDiagErrc implFreezeDebouncing()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

   virtual ERbDiagErrc implReportFailed() = 0;

   virtual ERbDiagErrc implReportFdcThresholdReached()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

   virtual ERbDiagErrc implReportPassed() = 0;

   virtual ERbDiagErrc implReportPreFailed()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

   virtual ERbDiagErrc implReportPrePassed()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

   virtual ERbDiagErrc implResetDebouncing()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

   virtual ERbDiagErrc implResetTestFailed() = 0;

   /// @}

private:
   CMonitor() = delete;                             // delete default constructor

   CMonitor( const CMonitor& ) = delete;            // delete copy constructor

   CMonitor( CMonitor&& ) = delete;                 // delete move constructor

   CMonitor& operator=( const CMonitor& ) = delete; // delete copy assignment operator
   CMonitor& operator=( CMonitor&& )      = delete; // delete move assignment operator

   bool                 m_isDisabled;
   CInitMonitorCallback m_initMonitor;
};

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CMONITOR_H_INCLUDED
