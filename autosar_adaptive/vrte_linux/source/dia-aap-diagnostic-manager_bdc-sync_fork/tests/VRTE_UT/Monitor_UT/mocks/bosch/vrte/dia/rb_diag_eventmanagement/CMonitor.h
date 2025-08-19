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

   CMonitor( CInitMonitorCallback f_init_monitor )
      : m_initMonitor( f_init_monitor )
   {
   }

   virtual ~CMonitor()
   {
   };

   MOCK_METHOD0( reportFailed, ERbDiagErrc() );
   MOCK_METHOD0( reportPassed, ERbDiagErrc() );
   MOCK_METHOD0( reportFdcThresholdReached, ERbDiagErrc() );
   MOCK_METHOD0( resetTestFailed, ERbDiagErrc() );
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

   CInitMonitorCallback m_initMonitor;
};

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection
