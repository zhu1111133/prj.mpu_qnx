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
 */
#include <typeinfo>

#include <dia_core.h>
#include <dia_Measurement.h>
#include <dia_MeteringPoint.h>
#include <dia_HashCalculator.h>
#include <dia_Profiler.h>
#include <dia_ProfilerTypes.h>
#include <dia_MeasurementSysTime.h>
#include <dia_MeasurementCCR.h>

namespace dia {

namespace ukernel {

uint32_t MeteringPoint::m_serial;

MeteringPoint::MeteringPoint( UID uid )
   : m_UID{ uid },
     m_serialNum{ ++m_serial }
{
}

MeteringPoint::MeteringPoint( const std::string& name )
   : m_UID{ getHashCodeFromString( name ) },
     m_serialNum{ ++m_serial }
{
}

MeteringPoint::~MeteringPoint()
{
}

void MeteringPoint::evaluate()
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "Performing Measurements for Metering Point with UID 0x%08x (serial number %d)", this->m_UID, this->m_serialNum );

   for( auto& pMeasurement : m_Measurements )
   {
      pMeasurement.second->measure();
   }
}

void MeteringPoint::addMeasurement( UID const uid, std::unique_ptr<Measurement> pMeasurement )
{
   DIA_TR_SCOPE();
   m_Measurements[uid] = std::move( pMeasurement );
}

void MeteringPoint::trace()
{
   DIA_TR_INF( "m_serialNum = %u", m_serialNum );
   DIA_TR_INF( "m_UID       = 0x%08x (%s)", m_UID, Profiler::getStringFromMeterPtUidMap( m_UID ).c_str() );
   DIA_TR_INF( "Measurements:" );

   for( auto& measurement : m_Measurements )
   {
      measurement.second->trace();
   }
}

MeasurementSysTime const* MeteringPoint::getMeasurementSysTime() const
{
   auto it = m_Measurements.find( METERPT_TYPE_SYSTIME );

   if( m_Measurements.end() != it )
   {
      return static_cast<MeasurementSysTime*>( it->second.get() );
   }

   return nullptr;
}

MeasurementCCR const* MeteringPoint::getMeasurementCCR() const
{
   auto it = m_Measurements.find( METERPT_TYPE_CCR );

   if( m_Measurements.end() != it )
   {
      return static_cast<MeasurementCCR*>( it->second.get() );
   }

   return nullptr;
}

bool MeteringPoint::getElapsedTime( MeteringPoint const& startMeteringPoint, ProfilerElapsedTime& f_ElapsedTime )
{
   // DIA_TR_SCOPE();

   bool                      ret { false };
   MeasurementSysTime const* pStartMeasurementSysTime { startMeteringPoint.getMeasurementSysTime() };
   MeasurementSysTime const* pMeasurementSysTime { getMeasurementSysTime() };

   if( ( nullptr != pStartMeasurementSysTime ) && ( nullptr != pMeasurementSysTime ) )
   {
      ret = pMeasurementSysTime->getElapsedTime( *pStartMeasurementSysTime, f_ElapsedTime );
   }

   return ret;
}

bool MeteringPoint::getCCRdiff( MeteringPoint const& startMeteringPoint, ProfilerCCRdiff& f_CCRdiff )
{
   //DIA_TR_SCOPE();

   bool                  ret { true };
   MeasurementCCR const* pStartMeasurementCCR { startMeteringPoint.getMeasurementCCR() };
   MeasurementCCR const* pMeasurementCCR { getMeasurementCCR() };

   if( ( nullptr != pStartMeasurementCCR ) && ( nullptr != pMeasurementCCR ) )
   {
      ret &= pMeasurementCCR->get_vmUsageDiff( *pStartMeasurementCCR, f_CCRdiff.vmUsageInKB );
      ret &= pMeasurementCCR->get_residentDiff( *pStartMeasurementCCR, f_CCRdiff.residentSetInKB );
   }
   else
   {
      ret = false;
   }

   return ret;
}

} // namespace ukernel

} // namespace dia
