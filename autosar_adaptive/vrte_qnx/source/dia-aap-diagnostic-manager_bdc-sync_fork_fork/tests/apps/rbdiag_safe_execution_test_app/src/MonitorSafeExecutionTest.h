//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef MONITORSAFEEXECUTIONTEST_H_INCLUDED
#define MONITORSAFEEXECUTIONTEST_H_INCLUDED

#include <ara/diag/monitor.h>

#include <memory>
#include <sstream>
#include <string>

namespace ara {

namespace diag {

namespace test {

class MonitorSafeExecutionTest
{
public:
   MonitorSafeExecutionTest( std::string f_context );

   virtual ~MonitorSafeExecutionTest()
   {
   }

   void initMonitor( ara::diag::InitMonitorReason f_reason );
   int8_t getFaultDetectionCounter();
   void testReportMonitorAction();

private:
   std::string        m_monitorInstanceSpecifier;
   ara::diag::Monitor m_monitor;
   int8_t             m_faultDetectionCounter { 0 };
};

} // namespace test

} // namespace diag

} // namespace ara

#endif // include protection
