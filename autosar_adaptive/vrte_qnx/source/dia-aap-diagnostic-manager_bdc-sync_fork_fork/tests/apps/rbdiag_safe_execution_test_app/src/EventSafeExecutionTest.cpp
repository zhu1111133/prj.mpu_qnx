//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include "EventSafeExecutionTest.h"

#include <iostream>
#include <rcheck/malloc.h>
#include <sstream>

namespace ara {

namespace diag {

namespace test {

EventSafeExecutionTest::EventSafeExecutionTest( std::string f_context )
   : m_eventInstanceSpecifier{ f_context },
     m_event{ ara::core::InstanceSpecifier( f_context ) }
{
   setEventStatusCallback();
}

void EventSafeExecutionTest::testGetDtcNumber()
{
   auto retVal { m_event.GetDTCNumber( ara::diag::DTCFormatType::kDTCFormatUDS ) };

   if( retVal.HasValue() )
   {
      if( 0x112211U == retVal.Value() )
      {
         std::cout << "EventSafeExecutionTest: GetDTCNumber() called for instance: " << m_eventInstanceSpecifier.c_str() << std::endl;
      }
   }
}

void EventSafeExecutionTest::onEventStatusChange( ara::diag::Event::EventStatusByte f_eventStatus )
{
   std::cout << "EventSafeExecutionTest::onEventStatusChange: Callback invoked for instance: " << m_eventInstanceSpecifier.c_str() << " with status: 0x" << std::hex << static_cast<std::uint32_t>( f_eventStatus.eventStatus ) << std::endl;
}

void EventSafeExecutionTest::setEventStatusCallback()
{
   auto retVal { m_event.SetEventStatusChangedNotifier( std::bind( &EventSafeExecutionTest::onEventStatusChange, this, std::placeholders::_1 ) ) };

   if( retVal.HasValue() )
   {
      std::cout << "EventSafeExecutionTest::setEventStatusCallback: Set callback successful." << std::endl;
   }
}

void EventSafeExecutionTest::testGetFaultDetectionCounter()
{
   auto retVal { m_event.GetFaultDetectionCounter() };

   if( retVal.HasValue() )
   {
      if( 0U == retVal.Value() )
      {
         std::cout << "EventSafeExecutionTest: GetFaultDetectionCounter() invoked" << std::endl;
      }
   }
}

void EventSafeExecutionTest::testGetDebouncingStatus()
{
   auto retVal { m_event.GetDebouncingStatus() };

   if( retVal.HasValue() )
   {
      if( ara::diag::Event::DebouncingState::kNeutral == retVal.Value() )
      {
         std::cout << "EventSafeExecutionTest: GetDebouncingStatus() invoked" << std::endl;
      }
   }
}

} // namespace test

} // namespace diag

} // namespace ara
