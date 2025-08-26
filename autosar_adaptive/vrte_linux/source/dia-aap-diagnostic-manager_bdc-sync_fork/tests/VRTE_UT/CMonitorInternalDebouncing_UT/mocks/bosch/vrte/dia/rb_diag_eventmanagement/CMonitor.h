#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CMONITOR_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CMONITOR_H_
#include <bosch/vrte/dia/rb_diag_eventmanagement/CMonitor.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/IRbDiagMonitorSkeletonCallback.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagErrc.h>
#include <functional>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <memory>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

class CMonitor
{
public:
   using CInitMonitorCallback = std::function<void ( IRbDiagMonitorSkeletonCallback::EInitMonitorReason )>;
   static bool CMonitorConstructorCall;
   CMonitor( CInitMonitorCallback f_init_monitor )
      : m_initMonitor( f_init_monitor )
   {
      CMonitorConstructorCall = true;
   }

   virtual ~CMonitor()
   {
   };

   virtual ERbDiagErrc reportFailed()    = 0;
   virtual ERbDiagErrc reportPassed()    = 0;
   virtual ERbDiagErrc resetTestFailed() = 0;

   virtual ERbDiagErrc reportFdcThresholdReached()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

   virtual ERbDiagErrc freezeDebouncing()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

   virtual ERbDiagErrc reportPreFailed()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

   virtual ERbDiagErrc reportPrePassed()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

   virtual ERbDiagErrc resetDebouncing()
   {
      return ERbDiagErrc::kInvalidArgument;
   }

protected:
   void initMonitorInternal( IRbDiagMonitorSkeletonCallback::EInitMonitorReason f_reason )
   {
      if( m_initMonitor )
      {
         m_initMonitor( f_reason );
      }
   }
private:
   CInitMonitorCallback m_initMonitor;
};

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection
