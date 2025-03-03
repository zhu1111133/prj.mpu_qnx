//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef SAFEEXECUTIONTESTRUNNER_H_INCLUDED
#define SAFEEXECUTIONTESTRUNNER_H_INCLUDED

#include "MonitorSafeExecutionTest.h"
#include "EventSafeExecutionTest.h"

#include <memory>
#include <string>

namespace ara {

namespace diag {

namespace test {

class SafeExecutionTestRunner
{
public:
   SafeExecutionTestRunner();

   virtual ~SafeExecutionTestRunner()
   {
   }

   void runTests();

private:
   ara::diag::test::MonitorSafeExecutionTest m_monitorSafeExecutionTest;
   ara::diag::test::EventSafeExecutionTest   m_eventSafeExecutionTest;
};

} // namespace test

} // namespace diag

} // namespace ara

#endif // include protection
