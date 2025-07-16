//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#ifndef EVENTSAFEEXECUTIONTEST_H_INCLUDED
#define EVENTSAFEEXECUTIONTEST_H_INCLUDED

#include <ara/diag/event.h>

#include <memory>
#include <sstream>
#include <string>

namespace ara {

namespace diag {

namespace test {

class EventSafeExecutionTest
{
public:
   EventSafeExecutionTest( std::string f_context );

   virtual ~EventSafeExecutionTest()
   {
   }

   void testGetDtcNumber();
   void setEventStatusCallback();
   void testGetFaultDetectionCounter();
   void testGetDebouncingStatus();

private:
   void onEventStatusChange( ara::diag::Event::EventStatusByte f_eventStatus );

   std::string      m_eventInstanceSpecifier;
   ara::diag::Event m_event;
};

} // namespace test

} // namespace diag

} // namespace ara

#endif // include protection
