/*!
 * \file
 *
 * \brief      FitnessFunctionUdsRequest
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_FitnessFunctionUdsRequest.h>
#include <dia_MeteringPoint.h>
#include <dia_utilities.h>

// 3rd library headers

// C++ standard library headers

namespace dia {

namespace ukernel {

static constexpr uint8_t  MIN_METERPT_DOIP_MSG_RECEIVED_DATA_SIZE { 4U };
static constexpr uint8_t  MIN_METERPT_DOIP_MSG_SENT_DATA_SIZE { 14U };

void FitnessFunctionUdsRequest::logCsv( std::stringstream& f_sStream ) const
{
   DIA_TR_SCOPE();

   std::vector<std::tuple<uint32_t, std::shared_ptr<FitnessData>>> fitnessData;

   DIA_TR_INF( "Creating tuples for sorting the measurements" );

   // Copy key-value pair from Map to vector of pairs
   for(auto const& it : m_measurementData)
   {
      std::tuple<uint32_t, std::shared_ptr<FitnessData>> tmp { it.first, it.second };

      DIA_TR_INF( "UDS Request (Key = 0x%08x): counter = %lu, a_cpuTime = %lf, a_wallTime = %lf, HistCpuTime=[%d,%d,%d,%d,%d,%d,%d,%d], HistSysTime=[%d,%d,%d,%d,%d,%d,%d,%d]",
                  it.first, it.second->m_counter, it.second->m_averageCpuTime, it.second->m_averageWallTime,
                  it.second->m_histogramDataCpuTime[0U], it.second->m_histogramDataCpuTime[1U], it.second->m_histogramDataCpuTime[2U], it.second->m_histogramDataCpuTime[3U], it.second->m_histogramDataCpuTime[4U], it.second->m_histogramDataCpuTime[5U], it.second->m_histogramDataCpuTime[6U], it.second->m_histogramDataCpuTime[7U],
                  it.second->m_histogramDataSysTime[0U], it.second->m_histogramDataSysTime[1U], it.second->m_histogramDataSysTime[2U], it.second->m_histogramDataSysTime[3U], it.second->m_histogramDataSysTime[4U], it.second->m_histogramDataSysTime[5U], it.second->m_histogramDataSysTime[6U], it.second->m_histogramDataSysTime[7U]
                  );

      fitnessData.push_back( tmp );
   }

   // Sort using comparator function
   std::sort( fitnessData.begin(), fitnessData.end(), [] (
                 std::tuple<uint32_t, std::shared_ptr<FitnessData>>& a,
                 std::tuple<uint32_t, std::shared_ptr<FitnessData>>& b)
         {
            return std::get<0>( a ) < std::get<0>( b );
         }
              );

   DIA_TR_INF( "UDS Request Times (after sorting)" );

   for( auto const& elem : fitnessData )
   {
      if( nullptr == std::get<1>( elem ) )
      {
         continue;
      }

      auto const  key             = std::get<0>( elem );
      auto const  averageWallTime = std::get<1>( elem )->m_averageWallTime;
      auto const  averageCpuTime  = std::get<1>( elem )->m_averageCpuTime;
      auto const  counter         = std::get<1>( elem )->m_counter;
      auto const& histDataCpuTime = std::get<1>( elem )->m_histogramDataCpuTime;
      auto const& histDataSysTime = std::get<1>( elem )->m_histogramDataSysTime;

      DIA_TR_INF( "  + UDS Request (Key = 0x%08x): counter = %lu, a_cpuTime = %lf, a_wallTime = %lf, HistCpuTime=[%d,%d,%d,%d,%d,%d,%d,%d], HistSysTime=[%d,%d,%d,%d,%d,%d,%d,%d]",
                  key, counter, averageCpuTime, averageWallTime,
                  histDataCpuTime[0U], histDataCpuTime[1U], histDataCpuTime[2U], histDataCpuTime[3U], histDataCpuTime[4U], histDataCpuTime[5U], histDataCpuTime[6U], histDataCpuTime[7U],
                  histDataSysTime[0U], histDataSysTime[1U], histDataSysTime[2U], histDataSysTime[3U], histDataSysTime[4U], histDataSysTime[5U], histDataSysTime[6U], histDataSysTime[7U]
                  );

      uint8_t  sid { static_cast<uint8_t>( key >> 16U ) };
      uint16_t subid { static_cast<uint16_t>( key ) };
      // uint8_t  subidLen { 1U };

      // Column "Name"
      switch( sid )
      {
         case 0x10U:
         case 0x11U:
         case 0xBAU:
         case 0xBBU:
         case 0xBEU:
         {
            f_sStream << "UDS Request (SID=0x" << std::setfill( '0' ) << std::setw( 2U ) << std::hex << static_cast<int>( sid ) << ", SubFunc=0x" << std::setw( 2U ) << subid << ");";
         }
         break;

         case 0x22U:
         case 0x2EU:
         {
            f_sStream << "UDS Request (SID=0x" << std::setfill( '0' ) << std::setw( 2U ) << std::hex << static_cast<int>( sid ) << ", DID=0x" << std::setw( 4U ) << subid << ");";
         }
         break;

         case 0x2FU:
         {
            f_sStream << "UDS Request (SID=0x" << std::setfill( '0' ) << std::setw( 2U ) << std::hex << static_cast<int>( sid ) << ", IOCTRLID=0x" << std::setw( 4U ) << subid << ");";
         }
         break;

         case 0x31U:
         {
            f_sStream << "UDS Request (SID=0x" << std::setfill( '0' ) << std::setw( 2U ) << std::hex << static_cast<int>( sid ) << ", RID=0x" << std::setw( 4U ) << subid << ");";
         }
         break;

         default:
            break;
      }

      // Column "ElapsedCpuTime_ms"
      // Column "ElapsedSystemTime_ms"
      f_sStream << std::fixed << std::setprecision( 6U ) << averageCpuTime << ";" << averageWallTime << ";";

      // Column "residentSet_kb"
      // Column "vmUsage_kb"
      f_sStream << ";;";

      // Column "Phase" and "Type"
      f_sStream << "UdsRequest;UdsRequest;";

      f_sStream << "HistCpuTime=[" << std::dec << histDataCpuTime[0U];

      for( size_t i { 1U }; i < FitnessData::NUM_OF_HISTOGRAM_COLUMNS; ++i )
      {
         f_sStream << "," << histDataCpuTime[i];
      }
      f_sStream << "], HistSysTime=[" << histDataSysTime[0U];

      for( size_t i { 1U }; i < FitnessData::NUM_OF_HISTOGRAM_COLUMNS; ++i )
      {
         f_sStream << "," << histDataSysTime[i];
      }
      f_sStream << "];";

      // End line
      f_sStream << std::endl;
   }
}

// ------------------------------------------------------------------------------------------------

void FitnessFunctionUdsRequest::onFitnessParameterUpdate( std::shared_ptr<MeteringPoint> f_meteringPoint_sp )
{
   if( nullptr == f_meteringPoint_sp )
   {
      DIA_TR_WRN( "MeteringPoint is a nullptr." );

      return;
   }

   DIA_TR_INF( "FitnessFunctionUdsRequest: Received update for metering point baseUID 0x%08x name %s", f_meteringPoint_sp->getBaseUid(), f_meteringPoint_sp->getMeteringPointName().c_str() );

   if( !f_meteringPoint_sp->getAttachedData().empty() )
   {
      auto vecData = f_meteringPoint_sp->getAttachedData();
      DIA_TR_INF( "Attached Data: '%s'", dia::ukernel::utils::bin2str( vecData, ' ', 32U ).c_str() );

      if( vecData.size() >= MIN_METERPT_DOIP_MSG_RECEIVED_DATA_SIZE )
      {
         if( METERPT_HANDLE_DOIP_MSG_RECEIVED == f_meteringPoint_sp->getBaseUid() )
         {
            // check for received diagnostic message (ignore ACK and other kind of messages)
            if( ( 0x80U == vecData[2U] ) && ( 0x01U == vecData[3U] ) )
            {
               DIA_TR_INF( "Start Measurement" );
               m_meteringPointStart_sp = f_meteringPoint_sp;
               m_isMeasurementStarted  = true;
            }
         }
         else if( METERPT_HANDLE_DOIP_MSG_SENT == f_meteringPoint_sp->getBaseUid() )
         {
            if( m_isMeasurementStarted )
            {
               // check if response for diagnostic message is sent (ignore ACK and other kind of messages)
               if( ( 0x80U == vecData[2U] ) && ( 0x01U == vecData[3U] ) )
               {
                  DIA_TR_INF( "Stop Measurement" );
                  m_isMeasurementStarted = false;
                  m_meteringPointEnd_sp  = f_meteringPoint_sp;

                  ukernel::ProfilerElapsedTime elapsedTime;

                  if( vecData.size() >= MIN_METERPT_DOIP_MSG_SENT_DATA_SIZE )
                  {
                     if( ( nullptr != m_meteringPointStart_sp ) && ( nullptr != m_meteringPointEnd_sp ) )
                     {
                        if( m_meteringPointEnd_sp->getElapsedTime( *m_meteringPointStart_sp, elapsedTime ) )
                        {
                           DIA_TR_INF( "Elapsed CPU Time: %lf", elapsedTime.cpuTime );
                           DIA_TR_INF( "Elapsed SYS Time: %lf", elapsedTime.wallTime );

                           uint8_t const sid { static_cast<uint8_t>( vecData[12U] - static_cast<uint8_t>( 0x40U ) ) };
                           uint16_t      subid { 0U };
                           switch( sid )
                           {
                              case 0x10U:
                              case 0xBAU:
                              case 0xBBU:
                              case 0xBEU:
                                 subid = static_cast<uint16_t>( vecData[13U] );
                                 break;

                              default:
                                 break;
                           }

                           uint32_t const key { ( static_cast<uint32_t>( sid ) << 16U ) + static_cast<uint32_t>( subid ) };

                           auto iter = m_measurementData.find( key );

                           if( iter != m_measurementData.end() )
                           {
                              DIA_TR_INF( "data record for key 0x%08x found. Updating data record", key );
                              iter->second->addTimeMeasurement( elapsedTime );
                           }
                           else
                           {
                              DIA_TR_INF( "create data record for key 0x%08x", key );
                              std::shared_ptr<FitnessData> data_sp { std::make_shared<FitnessData>() };

                              data_sp->addTimeMeasurement( elapsedTime );
                              m_measurementData[key] = data_sp;
                           }
                        }
                     }
                     else
                     {
                        DIA_TR_INF( "Invalid Measurement Points Detected" );
                     }
                  }
                  else
                  {
                     DIA_TR_INF( "Data size is less than 14" );
                  }

                  m_meteringPointStart_sp = nullptr;
                  m_meteringPointEnd_sp   = nullptr;
               }
               else
               {
                  DIA_TR_INF( "Ignoring Measurement (no diagnostic response)" );
               }
            }
            else
            {
               DIA_TR_INF( "Ignoring Measurement (Start Point Not Available)" );
            }
         }
         else
         {
            DIA_TR_INF( "Ignoring MeteringPoint (None of the observed metering points)" );
         }
      }
      else
      {
         DIA_TR_INF( "Data size is less than 4" );
      }
   }
   else
   {
      DIA_TR_INF( "No attached data." );
   }
}

// ------------------------------------------------------------------------------------------------

void FitnessFunctionUdsRequest::FitnessData::addTimeMeasurement( ProfilerElapsedTime const& f_measurement )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "adding new time measurement: wallTime[ms] = %lf, cpuTime[ms] = %lf", f_measurement.wallTime, f_measurement.cpuTime );

   // update the average times

   // get back the sum of previous measurements
   m_averageWallTime *= m_counter;
   m_averageCpuTime  *= m_counter;
   // calculate new sum of measurements
   m_averageWallTime += f_measurement.wallTime;
   m_averageCpuTime  += f_measurement.cpuTime;

   ++m_counter;

   // calculate new average times
   m_averageWallTime /= m_counter;
   m_averageCpuTime  /= m_counter;

   DIA_TR_INF( "updated average times (count = %d): avWallTime[ms] = %lf, avCpuTime[ms] = %lf", m_counter, m_averageWallTime, m_averageCpuTime );

   static std::vector<double> vecThresholds = {
      HISTOGRAM_THRESHOLD_IN_MILLISECS_1, HISTOGRAM_THRESHOLD_IN_MILLISECS_2, HISTOGRAM_THRESHOLD_IN_MILLISECS_3,
      HISTOGRAM_THRESHOLD_IN_MILLISECS_4, HISTOGRAM_THRESHOLD_IN_MILLISECS_5, HISTOGRAM_THRESHOLD_IN_MILLISECS_6,
      HISTOGRAM_THRESHOLD_IN_MILLISECS_7
   };

   updateHistogram( f_measurement.wallTime, vecThresholds, m_histogramDataSysTime, NUM_OF_HISTOGRAM_COLUMNS );
   updateHistogram( f_measurement.cpuTime, vecThresholds, m_histogramDataCpuTime, NUM_OF_HISTOGRAM_COLUMNS );
}

// ------------------------------------------------------------------------------------------------

void FitnessFunctionUdsRequest::FitnessData::updateHistogram( double f_value, const std::vector<double>& f_thresholds, uint32_t f_histogram[], uint32_t f_histogramSize )
{
   DIA_TR_SCOPE();

   if( ( f_thresholds.size() != ( NUM_OF_HISTOGRAM_COLUMNS - 1U ) ) && ( f_histogramSize != NUM_OF_HISTOGRAM_COLUMNS ) )
   {
      DIA_TR_ERR( "Invalid histogram thresholds or histogram dimension!" );

      return;
   }

   bool aboveUpperEnd { true };

   for( auto i { 0U }; i < ( NUM_OF_HISTOGRAM_COLUMNS - 1U ); ++i )
   {
      if( f_thresholds[i] > f_value )
      {
         f_histogram[i] += 1U;
         aboveUpperEnd   = false;
         break;
      }
   }

   if( aboveUpperEnd )
   {
      ++f_histogram[NUM_OF_HISTOGRAM_COLUMNS - 1U];
   }
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
