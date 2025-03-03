//! @copyright 2018-2023 Robert Bosch GmbH. All rights reserved.

#include <iomanip>
#include <sstream>
#include <DemTestAppDtcInformation.h>
#include <thread>

namespace ara {

namespace diag {

namespace test {

void DemTestAppDTCInformation::setNotifier( dtcAppIdtype id,
                                            std::function<void ( std::uint32_t dtc, ara::diag::DTCInformation::UdsDtcStatusByteType udsStatusByteOld,
                                                                 ara::diag::DTCInformation::UdsDtcStatusByteType udsStatusByteNew )>
                                            notifier )
{
   auto result = m_MapDtcInformation[id]->SetDTCStatusChangedNotifier( notifier );
}

uint8_t DemTestAppDTCInformation::clear( dtcAppIdtype id, std::uint32_t dtc_group, std::uint8_t msgRcvdExpectResult )
{
   std::cout << "Clear DTC Group " << dtc_group << std::endl;

   auto result = ara::core::Result<void>::FromValue();

   // special handling for the case when it is desired to test the kBusy error returned by Clear
   if( 0x6d == msgRcvdExpectResult )
   {
      // test kBusy case
      // create 2 threads running Clear and the second one is expected to return kBusy
      std::future<ara::core::Result<void>> futureClear1 = std::async( std::launch::async, std::bind( &DTCInformation::Clear, m_MapDtcInformation[id], dtc_group ) );

      // execute sleep for 1 ms to be sure that the first thread is in execution at the moment the second thread is created
      std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );

      std::future<ara::core::Result<void>> futureClear2 = std::async( std::launch::async, std::bind( &DTCInformation::Clear, m_MapDtcInformation[id], dtc_group ) );

      result = futureClear2.get();
   }
   else
   {
      result = m_MapDtcInformation[id]->Clear( dtc_group );
   }

   if( result.HasValue() )
   {
      std::cout << "Clear DTC Group successful" << std::endl;

      return 0;
   }
   auto err = result.Error();

   std::cout << "Clear DTC Group Failed with error code " << err.Value() << std::endl;

   return static_cast<uint8_t>( err.Value() );
}

uint8_t DemTestAppDTCInformation::getCurrentStatus( dtcAppIdtype id, std::uint32_t dtc )
{
   auto result = m_MapDtcInformation[id]->GetCurrentStatus( dtc );

   std::stringstream strStream;

   if( result )
   {
      auto status = result.Value();

      strStream << "GetCurrentStatus(dtc:0x" << std::setw( 8 ) << std::setfill( '0' ) << std::hex << dtc << "  success : status=0x" << static_cast<std::uint32_t>( status.udsDtcStatus );
      std::cout << strStream.str() << std::endl;

      return status.udsDtcStatus;
   }
   else
   {
      auto err = result.Error();

      strStream << "GetCurrentStatus(dtc:0x" << std::setw( 8 ) << std::setfill( '0' ) << std::hex << dtc << " error code " << std::dec << err.Value() << " fail";
      std::cout << strStream.str() << std::endl;

      return 0;
   }
}

bool DemTestAppDTCInformation::checkIdValidity( dtcAppIdtype id )
{
   if( m_MapDtcInformation.find( id ) != m_MapDtcInformation.end() )
   {
      return true;
   }
   else
   {
      return false;
   }
}

void onDTCStatusChange( std::uint32_t dtc, ara::diag::DTCInformation::UdsDtcStatusByteType udsStatusByteOld,
                        ara::diag::DTCInformation::UdsDtcStatusByteType udsStatusByteNew )
{
   std::shared_ptr<DemTestAppDTCInformation> dtcInformation = DemTestAppDTCInformation::getInstanceOfDemTestAppDTCInformation();

   std::stringstream strStream;

   strStream << "DTC 0x" << std::setw( 8 ) << std::setfill( '0' ) << std::hex << dtc << " changed from 0x" << std::setw( 2 ) << static_cast<std::uint32_t>( udsStatusByteOld.udsDtcStatus ) << " to 0x" << static_cast<std::uint32_t>( udsStatusByteNew.udsDtcStatus );
   std::cout << strStream.str() << std::endl;

   dtcInformation->m_DtcStatus.wasDTCStatusChangedNotifierCalled = true;
   dtcInformation->m_DtcStatus.dtc                               = dtc;
   dtcInformation->m_DtcStatus.status                            = udsStatusByteNew.udsDtcStatus;
}

} // namespace test

} // namespace diag

} // namespace ara
