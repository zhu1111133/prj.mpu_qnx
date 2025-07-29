//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef SENSORAPP_CPULOADAPP_H
#define SENSORAPP_CPULOADAPP_H

#include <ara/core/initialization.h>
#include <ara/core/instance_specifier.h>
#include <ara/diag/generic_data_identifier.h>
#include <ara/diag/monitor.h>
#include <bosch/vrte/dia/example/sensorapp/dataidentifier_cpuload.h>
#include <cstdint>


namespace bosch {

namespace vrte {

namespace dia {

namespace example {

namespace sensorapp {

//! This class implements the following:
//! 1. Calculate Cpu load.
//! 2. DataIdentifier (Read) to Read the cpu load.
//! 3. DataIdentifier (Read & Write) to set cpu load threshold.
//! 4. Monitor to periodically check that the cpu load does not the cpu load threshold.
class CpuLoadComponent
{
public:

   //! This class implements the Read method of DataIdentifier_CpuLoad interface to read the Cpu load.
   class CpuLoadReader
      : public DataIdentifier_CpuLoad
   {
public:
      //! Constructor
      CpuLoadReader( const ara::core::StringView& f_context );

      //! Override the Read method from the DataIdentifier_CpuLoad class.
      ara::core::Future<DataIdentifier_CpuLoad::Output> Read( const ara::diag::MetaInfo&, ara::diag::CancellationHandler ) override;
   };

   //! This class implements the DID to read/write the CPU load Threshold.
   class CpuThresholdReaderWriter
      : public ara::diag::GenericDataIdentifier
   {
public:
      //! Constructor
      CpuThresholdReaderWriter( const ara::core::StringView& f_context, CpuLoadComponent& f_cpuLoadComponent );

      //! Override the Read method from GenericDataIdentifier class.
      ara::core::Future<ara::diag::GenericDataIdentifier::OperationOutput> Read( std::uint16_t data_identifier, const ara::diag::MetaInfo& meta_info,
                                                                                 ara::diag::CancellationHandler cancellation_handler ) override;

      //! Override the Write method from GenericDataIdentifier class.
      ara::core::Future<void> Write( std::uint16_t data_identifier, ara::core::Span<const std::uint8_t> request_data, const ara::diag::MetaInfo& meta_info,
                                     ara::diag::CancellationHandler cancellation_handler ) override;

private:
      CpuLoadComponent& m_cpuLoadComponent;
   };

   //! This class implements the Monitor on the CpuLoad value: it compares that value and if the value is above the CpuThresold an error is sent.
   class CpuLoadMonitor
   {
private:
      int8_t                              m_fdc { 0 };
      ara::core::String                   m_instanceSpecifier;
      std::unique_ptr<ara::diag::Monitor> m_monitor;
      ara::diag::InitMonitorReason        m_initMonitorStatus { ara::diag::InitMonitorReason::kClear };
      CpuLoadComponent&                   m_cpuLoadComponent;

      void InitMonitorStatus( ara::diag::InitMonitorReason reason );

      int8_t FaultDetectionCounter();

      void reportMonitorAction( ara::diag::MonitorAction action );

      void CpuLoadMonitorThread();


public:
      CpuLoadMonitor( const ara::core::StringView& f_context, CpuLoadComponent& cpu_load_component );
   };

   //! Constructor
   CpuLoadComponent( const ara::core::StringView& f_context );

   //! Offer all the implemented services.
   void OfferService();

   //! Function to calculate the cpu load.
   static uint8_t GetCpuLoad();

   //! Variable to store the Cpu load threshold.
   uint8_t m_cpuThresholdValue;

private:

   //! Object of CpuLoadReader class
   CpuLoadReader m_cpuLoadReader;

   //! Object of CpuThreshold class
   CpuThresholdReaderWriter m_cpuThresholdReaderWriter;

   //! Object of CpuLoadMonitor class
   CpuLoadMonitor m_cpuLoadMonitor;
};

} // namespace sensorapp

} // namespace example

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // SENSORAPP_CPULOADAPP_H
