/*!
 * \file
 *
 * \brief      MeasurementTimes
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
#include <dia_MeasurementTimes.h>
#include <dia_utilities.h>
#include <dia_ProfilerTypes.h>

// 3rd library headers

// C++ standard library headers
#include <sys/time.h>


namespace dia {

namespace ukernel {

MeasurementTimes::MeasurementTimes()
   : Measurement( MEASUREMENT_TYPE_TIMES )
{
}

MeasurementTimes::~MeasurementTimes()
{
}

void MeasurementTimes::measure()
{
   m_timeStamp = utils::ConvertTime();
   m_wallTime  = getWallTime();
   m_cpuTime   = getCpuTime();
   DIA_TR_MIN( "Time Measurement: timestamp = '%s', walltime = %lf, cputime = %lf", m_timeStamp.c_str(), m_wallTime, m_cpuTime );
}

// ------------------------------------------------------------------------------------------------

bool MeasurementTimes::getElapsedTime( MeasurementTimes const& f_startMeasurementTimes, ProfilerElapsedTime& f_elapsedTime ) const
{
   bool ret { false };

   if( ( m_wallTime >= f_startMeasurementTimes.m_wallTime ) && ( m_cpuTime >= f_startMeasurementTimes.m_cpuTime ) )
   {
      f_elapsedTime.wallTime = ( m_wallTime - f_startMeasurementTimes.m_wallTime ) * 1000.;
      f_elapsedTime.cpuTime  = ( m_cpuTime - f_startMeasurementTimes.m_cpuTime ) * 1000.;
      ret                    = true;
   }

   return ret;
}

// ------------------------------------------------------------------------------------------------

double MeasurementTimes::getWallTime()
{
   struct timeval time;

   if( gettimeofday( &time, NULL ) )
   {
      //  Handle error
      return 0.;
   }

   return (double) time.tv_sec + (double) time.tv_usec * .000001;
}

// ------------------------------------------------------------------------------------------------

double MeasurementTimes::getCpuTime()
{
   return (double) clock() / CLOCKS_PER_SEC;
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
