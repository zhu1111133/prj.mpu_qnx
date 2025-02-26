//! @copyright 2023 ETAS GmbH. All rights reserved.

#include "MonitorSafeExecutionTest.h"

#include <cstring>
#include <iostream>
#include <rcheck/malloc.h>

namespace ara {

namespace diag {

namespace test {

constexpr std::chrono::milliseconds DIA_DELAY_BETWEEN_MONITOR_ACTION { 1000 };

MonitorSafeExecutionTest::MonitorSafeExecutionTest( std::string f_context )
   : m_monitorInstanceSpecifier( f_context ),
     m_monitor( ara::core::InstanceSpecifier( f_context ), std::bind( &MonitorSafeExecutionTest::initMonitor, this, std::placeholders::_1 ), std::bind( &MonitorSafeExecutionTest::getFaultDetectionCounter, this ) )
{
}

void MonitorSafeExecutionTest::initMonitor( ara::diag::InitMonitorReason f_reason )
{
   char strArray[300];

   strcpy( strArray, "InitMonitor for Monitor instanceSpecifier " );
   strcat( strArray, m_monitorInstanceSpecifier.c_str() );
   strcat( strArray, " is called for reason " );
   strcat( strArray, std::to_string( static_cast<uint32_t>( f_reason ) ).c_str() );
   std::cout << strArray << std::endl;
}

int8_t MonitorSafeExecutionTest::getFaultDetectionCounter()
{
   return m_faultDetectionCounter;
}

void MonitorSafeExecutionTest::testReportMonitorAction()
{
   m_monitor.ReportMonitorAction( ara::diag::MonitorAction::kFailed );
   std::this_thread::sleep_for( DIA_DELAY_BETWEEN_MONITOR_ACTION );

   m_monitor.ReportMonitorAction( ara::diag::MonitorAction::kPassed );
   std::this_thread::sleep_for( DIA_DELAY_BETWEEN_MONITOR_ACTION );

   m_monitor.ReportMonitorAction( ara::diag::MonitorAction::kFdcThresholdReached );
   std::this_thread::sleep_for( DIA_DELAY_BETWEEN_MONITOR_ACTION );

   m_monitor.ReportMonitorAction( ara::diag::MonitorAction::kResetTestFailed );
   std::this_thread::sleep_for( DIA_DELAY_BETWEEN_MONITOR_ACTION );
}

} // namespace test

} // namespace diag

} // namespace ara
