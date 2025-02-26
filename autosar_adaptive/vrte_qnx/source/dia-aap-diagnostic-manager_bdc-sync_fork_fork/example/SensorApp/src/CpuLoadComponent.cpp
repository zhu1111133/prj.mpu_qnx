//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "CpuLoadComponent.h"
#include <ara/core/promise.h>
#include <ara/core/string.h>
#include <ara/diag/diag_uds_nrc_error_domain.h>
#include <thread>


namespace bosch {

namespace vrte {

namespace dia {

namespace example {

namespace sensorapp {

namespace {

constexpr std::chrono::seconds CPU_LOAD_MONITOR_INTERVAL_IN_SEC { 10U };

}

CpuLoadComponent::CpuLoadReader::CpuLoadReader( const ara::core::StringView& f_context )
   : DataIdentifier_CpuLoad( ara::core::InstanceSpecifier( ara::core::String( f_context ) + "/pCpuLoad" ) )
{
}

ara::core::Future<DataIdentifier_CpuLoad::Output> CpuLoadComponent::CpuLoadReader::Read( const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   ara::core::Promise<DataIdentifier_CpuLoad::Output> promise;

   DataIdentifier_CpuLoad::Output output {};

   uint8_t cpuLoad = CpuLoadComponent::GetCpuLoad();

   std::cout << "CPU Usage: " << cpuLoad << " %" << std::endl;

   output.value = cpuLoad;
   promise.set_value( output );

   return promise.get_future();
}

CpuLoadComponent::CpuLoadComponent( const ara::core::StringView& f_context )
   : m_cpuThresholdValue( 70 ),
     m_cpuLoadReader( f_context ),
     m_cpuThresholdReaderWriter( f_context, *this ),
     m_cpuLoadMonitor( f_context, *this )
{
};

void CpuLoadComponent::OfferService()
{
   m_cpuLoadReader.Offer();
   m_cpuThresholdReaderWriter.Offer();
}

uint8_t CpuLoadComponent::GetCpuLoad()
{
   std::string command = "top -bn1 | grep \'%Cpu\' | tail -1 | grep -P \'(....|...) us,\' | awk \'{print $2 }\'";

   char        buffer[128];
   std::string result { "" };

   // Open pipe to file
   FILE* pipe = popen( command.c_str(), "r" );

   if( !pipe )
   {
      std::cerr << "popen failed!" << std::endl;

      return 0;
   }

   // read till end of process:
   while( !feof( pipe ) )
   {
      // use buffer to read and add to result
      if( fgets( buffer, 128, pipe ) != nullptr )
      {
         result += buffer;
      }
   }

   pclose( pipe );

   auto cpuLoad = static_cast<uint8_t>( std::stof( result ) );

   return cpuLoad;
}

CpuLoadComponent::CpuThresholdReaderWriter::CpuThresholdReaderWriter( const ara::core::StringView& f_context, CpuLoadComponent& f_cpuLoadComponent )
   : GenericDataIdentifier( ara::core::InstanceSpecifier( ara::core::String( f_context ) + "/pCpuThreshold" ) ),
     m_cpuLoadComponent( f_cpuLoadComponent )
{
}

ara::core::Future<ara::diag::GenericDataIdentifier::OperationOutput> CpuLoadComponent::CpuThresholdReaderWriter::Read( std::uint16_t,
                                                                                                                       const ara::diag::MetaInfo&,
                                                                                                                       ara::diag::CancellationHandler )
{
   ara::core::Promise<ara::diag::GenericDataIdentifier::OperationOutput, ara::core::ErrorCode> promise;
   ara::diag::GenericDataIdentifier::OperationOutput                                           output;

   output.responseData.push_back( m_cpuLoadComponent.m_cpuThresholdValue );

   promise.set_value( output );

   return promise.get_future();
}

ara::core::Future<void> CpuLoadComponent::CpuThresholdReaderWriter::Write( std::uint16_t, ara::core::Span<const std::uint8_t> request_data,
                                                                           const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   ara::core::Promise<void, ara::core::ErrorCode>    promise;
   ara::diag::GenericDataIdentifier::OperationOutput operationOutput;

   if( request_data[0] <= 100 )
   {
      m_cpuLoadComponent.m_cpuThresholdValue = request_data[0];
      promise.set_value();
   }
   else
   {
      promise.SetError( ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect );
   }

   return promise.get_future();
}

CpuLoadComponent::CpuLoadMonitor::CpuLoadMonitor( const ara::core::StringView& f_context, CpuLoadComponent& cpu_load_component )
   : m_cpuLoadComponent( cpu_load_component )
{
   auto initMonitorCallback           = std::bind( &CpuLoadMonitor::InitMonitorStatus, this, std::placeholders::_1 );
   auto faultDetectionCounterCallback = std::bind( &CpuLoadMonitor::FaultDetectionCounter, this );

   m_monitor = std::make_unique<ara::diag::Monitor>( ara::core::InstanceSpecifier( ara::core::String( f_context ) + "/pCpuLoadMonitor" ), initMonitorCallback, faultDetectionCounterCallback );
   // The CpuLoadMonitorThread compares the CpuLoad with the CpuThreshold every CPU_LOAD_MONITOR_INTERVALL_IN_SEC seconds.
   CpuLoadMonitor::CpuLoadMonitorThread();
}

void CpuLoadComponent::CpuLoadMonitor::CpuLoadMonitorThread()
{
   std::thread( [ = ]()
                  {
                     while( true )
                     {
                        uint8_t value = CpuLoadComponent::GetCpuLoad();
                        std::cout << value << std::endl;

                        if( value > m_cpuLoadComponent.m_cpuThresholdValue )
                        {
                           std::cout << "Error! The CpuLoad is greater than the CpuThreshold. (CpuLoad: " << int (value) << " %, CpuThreshold: " << int (m_cpuLoadComponent.m_cpuThresholdValue) << " %)." << std::endl;
                           reportMonitorAction( ara::diag::MonitorAction::kFailed );
                        }
                        else
                        {
                           reportMonitorAction( ara::diag::MonitorAction::kPassed );
                        }
                        std::this_thread::sleep_for( CPU_LOAD_MONITOR_INTERVAL_IN_SEC );
                     }
                  } ).detach();
}

void CpuLoadComponent::CpuLoadMonitor::InitMonitorStatus( ara::diag::InitMonitorReason reason )
{
   std::cout << "The InitMonitorStatus has been called for reason " << static_cast<uint32_t>( reason );
   m_initMonitorStatus = reason;
}

int8_t CpuLoadComponent::CpuLoadMonitor::FaultDetectionCounter()
{
   return m_fdc;
}

void CpuLoadComponent::CpuLoadMonitor::reportMonitorAction( ara::diag::MonitorAction action )
{
   m_monitor->ReportMonitorAction( action );
}

} // namespace sensorapp

} // namespace example

} // namespace dia

} // namespace vrte

} // namespace bosch
