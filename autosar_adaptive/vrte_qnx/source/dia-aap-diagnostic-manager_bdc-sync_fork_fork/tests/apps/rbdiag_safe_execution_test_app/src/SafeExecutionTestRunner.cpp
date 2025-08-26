//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include "SafeExecutionTestRunner.h"

#include <fstream>
#include <iostream>
#include <string>

namespace ara {

namespace diag {

namespace test {

SafeExecutionTestRunner::SafeExecutionTestRunner()
   : m_monitorSafeExecutionTest( "RbdiagSafeExecutionTestApp/RbdiagSafeExecutionTestApp_RootSwComponent/rPortPrototype_monitor_0x112211" ),
     m_eventSafeExecutionTest( "RbdiagSafeExecutionTestApp/RbdiagSafeExecutionTestApp_RootSwComponent/rPortPrototype_event_0x112211" )
{
}

void SafeExecutionTestRunner::runTests()
{
   // run analysis for event
   m_eventSafeExecutionTest.testGetDtcNumber();
   // following two tests to be enabled with story #73478
   // m_eventSafeExecutionTest.testGetFaultDetectionCounter();
   // m_eventSafeExecutionTest.testGetDebouncingStatus();

   // run analysis for monitor
   m_monitorSafeExecutionTest.testReportMonitorAction();
}

} // namespace test

} // namespace diag

} // namespace ara
