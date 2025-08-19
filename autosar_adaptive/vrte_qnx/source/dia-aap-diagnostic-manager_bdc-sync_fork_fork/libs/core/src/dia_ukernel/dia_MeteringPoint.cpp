/*!
 * \file
 *
 * \brief      MeteringPoint
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>
#include <dia_Measurement.h>
#include <dia_MeteringPoint.h>
#include <dia_HashCalculator.h>
#include <dia_Profiler.h>
#include <dia_ProfilerTypes.h>
#include <dia_MeasurementSysTime.h>
#include <dia_MeasurementCcr.h>

// 3rd library headers

// C++ standard library headers
#include <typeinfo>


namespace dia {

namespace ukernel {

// ------------------------------------------------------------------------------------------------

uint32_t MeteringPoint::s_serial;

// ------------------------------------------------------------------------------------------------

MeteringPoint::MeteringPoint( UID f_uid )
   : m_uid{ f_uid },
     m_serialNum{ ++s_serial }
{
}

// ------------------------------------------------------------------------------------------------

MeteringPoint::MeteringPoint( UID f_uid, std::vector<uint8_t> const f_data )
   : m_uid{ f_uid },
     m_serialNum{ ++s_serial },
     m_data{ f_data }
{
}

// ------------------------------------------------------------------------------------------------

MeteringPoint::MeteringPoint( std::string const f_name )
   : m_uid{ getHashCodeFromString( f_name ) },
     m_serialNum{ ++s_serial }
{
}

// ------------------------------------------------------------------------------------------------

MeteringPoint::MeteringPoint( std::string const f_name, std::vector<uint8_t> const f_data )
   : m_uid{ getHashCodeFromString( f_name ) },
     m_serialNum{ ++s_serial },
     m_data{ f_data }
{
}

// ------------------------------------------------------------------------------------------------

MeteringPoint::~MeteringPoint()
{
}

// ------------------------------------------------------------------------------------------------

void MeteringPoint::measure()
{
   DIA_TR_INF( "Performing Measurements for Metering Point with UID 0x%08x (serial number %d)", this->m_uid, this->m_serialNum );

   for( auto& measurement_p : m_measurements )
   {
      if( nullptr != measurement_p )
      {
         measurement_p->measure();
      }
   }
}

// ------------------------------------------------------------------------------------------------

void MeteringPoint::addMeasurement( UID const /*f_uid*/, std::unique_ptr<Measurement> f_measurement_up )
{
   m_measurements.push_back( std::move( f_measurement_up ) );
}

// ------------------------------------------------------------------------------------------------

void MeteringPoint::trace()
{
   DIA_TR_INF( "m_serialNum = %u", m_serialNum );
   DIA_TR_INF( "m_uid       = 0x%08x (%s)", m_uid, Profiler::getStringFromMeterPtUidMap( m_uid ).c_str() );
   DIA_TR_INF( "Measurements:" );

   for( auto& measurement_p : m_measurements )
   {
      if( nullptr != measurement_p )
      {
         measurement_p->trace();
      }
   }
}

// ------------------------------------------------------------------------------------------------

MeasurementTimes const* MeteringPoint::getMeasurementTimes() const
{
   auto itr = std::find_if(
      m_measurements.begin(),
      m_measurements.end(),
      [&](const auto& val_p)
         {
            if( nullptr != val_p )
            {
               return( MEASUREMENT_TYPE_TIMES == val_p->getMeasurementId() );
            }
            else
            {
               return false;
            }
         }
      );

   return ( m_measurements.end() != itr ) ? static_cast<MeasurementTimes*>( ( *itr ).get() ) : nullptr;
}

// ------------------------------------------------------------------------------------------------

MeasurementCcr const* MeteringPoint::getMeasurementCcr() const
{
   auto itr = std::find_if(
      m_measurements.begin(),
      m_measurements.end(),
      [&](const auto& val_p)
         {
            if( nullptr != val_p )
            {
               return MEASUREMENT_TYPE_CCR == val_p->getMeasurementId();
            }
            else
            {
               return false;
            }
         }
      );

   return ( m_measurements.end() != itr ) ? static_cast<MeasurementCcr*>( ( *itr ).get() ) : nullptr;
}

// ------------------------------------------------------------------------------------------------

bool MeteringPoint::getElapsedTime( MeteringPoint const& f_startMeteringPoint, ProfilerElapsedTime& f_elapsedTime )
{
   bool                    ret { false };
   MeasurementTimes const* startMeasurementTimes_p { f_startMeteringPoint.getMeasurementTimes() };
   MeasurementTimes const* measurementTimes_p { getMeasurementTimes() };

   if( ( nullptr != startMeasurementTimes_p ) && ( nullptr != measurementTimes_p ) )
   {
      ret = measurementTimes_p->getElapsedTime( *startMeasurementTimes_p, f_elapsedTime );
   }

   return ret;
}

// ------------------------------------------------------------------------------------------------

bool MeteringPoint::getCcrDiff( MeteringPoint const& f_startMeteringPoint, ProfilerCcrDiff& f_ccrDiff )
{
   bool                  ret { false };
   MeasurementCcr const* startMeasurementCcr_p { f_startMeteringPoint.getMeasurementCcr() };
   MeasurementCcr const* measurementCcr_p { getMeasurementCcr() };

   if( ( nullptr != startMeasurementCcr_p ) && ( nullptr != measurementCcr_p ) )
   {
      ret  = true;
      ret &= measurementCcr_p->get_vmUsageDiff( *startMeasurementCcr_p, f_ccrDiff.vmUsageInKB );
      ret &= measurementCcr_p->get_residentDiff( *startMeasurementCcr_p, f_ccrDiff.residentSetInKB );
   }

   return ret;
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
