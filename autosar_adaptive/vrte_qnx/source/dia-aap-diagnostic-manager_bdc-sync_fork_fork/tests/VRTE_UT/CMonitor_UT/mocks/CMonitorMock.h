//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_CMONITOR_UT_MOCKS_CMONITORMOCK
#define TESTS_VRTE_UT_CMONITOR_UT_MOCKS_CMONITORMOCK

#include "bosch/vrte/dia/rb_diag_eventmanagement/CMonitor.h"

#include <gmock/gmock.h>

class CMonitorMock
   : public bosch::vrte::dia::rb_diag_eventmanagement::CMonitor
{
public:
   CMonitorMock( std::function<void (bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback::EInitMonitorReason)> f_init_monitor )
      : CMonitor( f_init_monitor )
   {
   }

   ~CMonitorMock()
   {
   }

   MOCK_METHOD( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc, implReportFailed, ( ), ( override ) );
   MOCK_METHOD( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc, implReportPassed, ( ), ( override ) );
   MOCK_METHOD( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc, implResetTestFailed, ( ), ( override ) );
   MOCK_METHOD( bosch::vrte::dia::rb_diag_eventmanagement::DebouncingAlgorithm, getDebouncingAlgorithm, ( ), ( override ) );
   void callInitMonitorInternal_kRestart();
   void callInitMonitorInternal_kClear();
   void callInitMonitorInternal_kDisabled();
   void callInitMonitorInternal_kReenabled();
};

#endif /* TESTS_VRTE_UT_CMONITOR_UT_MOCKS_CMONITORMOCK */
