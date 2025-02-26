#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CMONITOR_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CMONITOR_H_

#include <bosch/vrte/dia/rb_diag_eventmanagement/IRbDiagMonitorSkeletonCallback.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagErrc.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <functional>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

class CMonitor
{
public:
   // RULECHECKER_comment(1, 1, check_clean_global_namespace, "false positive, see PWI #27172", false);
   using CInitMonitorCallback = std::function<void ( IRbDiagMonitorSkeletonCallback::EInitMonitorReason )>;
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   CMonitor( CInitMonitorCallback f_init_monitor )
      : m_initMonitor( f_init_monitor )
   {
   }

   virtual ~CMonitor()
   {
   }

   // RULECHECKER_comment(1, 1, check_member_function_missing_static, "default implementation to override, analyzed by PWI #34513", false);
   virtual ERbDiagErrc freezeDebouncing()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

   virtual ERbDiagErrc reportFailed() = 0;

   // RULECHECKER_comment(1, 1, check_member_function_missing_static, "default implementation to override, analyzed by PWI #34513", false);
   virtual ERbDiagErrc reportFdcThresholdReached()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

   virtual ERbDiagErrc reportPassed() = 0;

   // RULECHECKER_comment(1, 1, check_member_function_missing_static, "default implementation to override, analyzed by PWI #34513", false);
   virtual ERbDiagErrc reportPreFailed()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

   // RULECHECKER_comment(1, 1, check_member_function_missing_static, "default implementation to override, analyzed by PWI #34513", false);
   virtual ERbDiagErrc reportPrePassed()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

   // RULECHECKER_comment(1, 1, check_member_function_missing_static, "default implementation to override, analyzed by PWI #34513", false);
   virtual ERbDiagErrc resetDebouncing()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

   virtual ERbDiagErrc resetTestFailed() = 0;

protected:
   void initMonitorInternal( IRbDiagMonitorSkeletonCallback::EInitMonitorReason f_reason ) const
   {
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

private:
   CMonitor() = delete;                             // delete default constructor

   CMonitor( const CMonitor& ) = delete;            // delete copy constructor

   CMonitor( CMonitor&& ) = delete;                 // delete move constructor

   CMonitor& operator=( const CMonitor& ) = delete; // delete copy assignment operator
   CMonitor& operator=( CMonitor&& )      = delete; // delete move assignment operator

   CInitMonitorCallback m_initMonitor;
};

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif
