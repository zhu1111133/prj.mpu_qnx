//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <iomanip>
#include <sstream>
#include <DemTestAppEvent.h>

namespace ara {

namespace diag {

namespace test {

bool DemTestAppEvent::checkIdValidity( eventAppIdtype f_id )
{
   if( m_MapEventInformation.find( f_id ) != m_MapEventInformation.end() )
   {
      return true;
   }
   else
   {
      return false;
   }
}

uint8_t DemTestAppEvent::getEventStatus( eventAppIdtype f_id )
{
   auto result { m_MapEventInformation[f_id]->GetEventStatus() };

   if( result )
   {
      auto              status { result.Value() };
      std::stringstream strStream;

      strStream << "GetEventStatus success : status=0x" << std::setw( 8 ) << std::setfill( '0' ) << std::hex << static_cast<std::uint32_t>( status.eventStatus );
      std::cout << strStream.str() << std::endl;

      return status.eventStatus;
   }
   else
   {
      auto err { result.Error() };
      std::cout << "GetEventStatus (error code " << err.Value() << ") fail" << std::endl;

      return 0xFFU;
   }
}

int8_t DemTestAppEvent::getFaultDetectionCounter( eventAppIdtype f_id )
{
   auto result { m_MapEventInformation[f_id]->GetFaultDetectionCounter() };

   if( result )
   {
      auto fdc { result.Value() };
      std::cout << "GetFaultDetectionCounter success, FDC = " << static_cast<int16_t>( fdc ) << std::endl;

      return fdc;
   }
   else
   {
      auto err { result.Error() };
      std::cout << "GetFaultDetectionCounter (error code " << err.Value() << ") fail" << std::endl;

      return 0x0U;
   }
}

uint8_t DemTestAppEvent::getDebouncingStatus( eventAppIdtype f_id )
{
   auto result { m_MapEventInformation[f_id]->GetDebouncingStatus() };

   if( result )
   {
      auto debouncingStatus { static_cast<uint8_t>( result.Value() ) };

      std::cout << "GetDebouncingStatus success, debouncingStatus = " << static_cast<uint16_t>( debouncingStatus ) << std::endl;

      return debouncingStatus;
   }
   else
   {
      auto err { result.Error() };
      std::cout << "GetDebouncingStatus (error code " << err.Value() << ") fail" << std::endl;

      return 0xFFU;
   }
}

void onEventStatusChange( ara::diag::Event::EventStatusByte f_eventStatusByteNew )
{
   std::shared_ptr<DemTestAppEvent> eventWrapper_sp { DemTestAppEvent::getInstanceOfDemTestAppEvent() };
   auto                             kTestFailed_isBitSet { f_eventStatusByteNew.IsSet( ara::diag::EventStatusBit::kTestFailed ) };
   auto                             kTestFailedThisOperationCycle_isBitSet { f_eventStatusByteNew.IsSet( ara::diag::EventStatusBit::kTestFailedThisOperationCycle ) };

   eventWrapper_sp->m_EventStatus.wasEventStatusChangedNotifierCalled = true;
   eventWrapper_sp->m_EventStatus.status                              = f_eventStatusByteNew.eventStatus;

   std::stringstream strStream;

   strStream << "Event status changed to 0x" << std::setw( 2 ) << std::setfill( '0' ) << std::hex << static_cast<std::uint32_t>( f_eventStatusByteNew.eventStatus );
   std::cout << strStream.str() << std::endl;

   std::cout << "TestFailed is set to " << kTestFailed_isBitSet << std::endl;
   std::cout << "TestFailedThisOperationCycle is set to " << kTestFailedThisOperationCycle_isBitSet << std::endl;
}

} // namespace test

} // namespace diag

} // namespace ara
