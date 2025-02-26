//! @copyright 2018-2023 Robert Bosch GmbH. All rights reserved.

#include <iomanip>
#include <sstream>
#include <DemTestAppEvent.h>

namespace ara {

namespace diag {

namespace test {

bool DemTestAppEvent::checkIdValidity( eventAppIdtype id )
{
   if( m_MapEventInformation.find( id ) != m_MapEventInformation.end() )
   {
      return true;
   }
   else
   {
      return false;
   }
}

uint8_t DemTestAppEvent::getEventStatus( eventAppIdtype id )
{
   auto result = m_MapEventInformation[id]->GetEventStatus();

   if( result )
   {
      auto              status = result.Value();
      std::stringstream strStream;

      strStream << "GetEventStatus success : status=0x" << std::setw( 8 ) << std::setfill( '0' ) << std::hex << static_cast<std::uint32_t>( status.eventStatus );
      std::cout << strStream.str() << std::endl;

      return status.eventStatus;
   }
   else
   {
      auto err = result.Error();
      std::cout << "GetEventStatus (error code " << err.Value() << ") fail" << std::endl;

      return 0xFF;
   }
}

void onEventStatusChange( ara::diag::Event::EventStatusByte EventStatusByteNew )
{
   std::shared_ptr<DemTestAppEvent> eventWrapper                           = DemTestAppEvent::getInstanceOfDemTestAppEvent();
   auto                             kTestFailed_isBitSet                   = EventStatusByteNew.IsSet( ara::diag::EventStatusBit::kTestFailed );
   auto                             kTestFailedThisOperationCycle_isBitSet = EventStatusByteNew.IsSet( ara::diag::EventStatusBit::kTestFailedThisOperationCycle );

   eventWrapper->m_EventStatus.wasEventStatusChangedNotifierCalled = true;
   eventWrapper->m_EventStatus.status                              = EventStatusByteNew.eventStatus;

   std::stringstream strStream;

   strStream << "Event status changed to 0x" << std::setw( 2 ) << std::setfill( '0' ) << std::hex << static_cast<std::uint32_t>( EventStatusByteNew.eventStatus );
   std::cout << strStream.str() << std::endl;

   std::cout << "TestFailed is set to " << kTestFailed_isBitSet << std::endl;
   std::cout << "TestFailedThisOperationCycle is set to " << kTestFailedThisOperationCycle_isBitSet << std::endl;
}

} // namespace test

} // namespace diag

} // namespace ara
