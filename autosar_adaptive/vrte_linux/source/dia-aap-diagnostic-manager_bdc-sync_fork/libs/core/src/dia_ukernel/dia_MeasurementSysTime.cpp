/*!
 * \file
 *
 * \brief      MeasurementSysTime
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#include <sys/time.h>

#include <dia_MeasurementSysTime.h>
#include <dia_utilities.h>

namespace dia {

namespace ukernel {

MeasurementSysTime::MeasurementSysTime()
   : Measurement()
{
}

MeasurementSysTime::~MeasurementSysTime()
{
}

void MeasurementSysTime::measure()
{
   DIA_TR_SCOPE_MIN();
   m_timeStamp = utils::ConvertTime();
   m_wallTime  = get_wall_time();
   m_cpuTime   = get_cpu_time();
}

//! returns [ms]
bool MeasurementSysTime::getElapsedTime( MeasurementSysTime const& startMeasurementSysTime, ProfilerElapsedTime& f_ElapsedTime ) const
{
   //DIA_TR_SCOPE();

   bool ret { false };

   if( ( m_wallTime >= startMeasurementSysTime.m_wallTime ) && ( m_cpuTime >= startMeasurementSysTime.m_cpuTime ) )
   {
      f_ElapsedTime.wallTime = ( m_wallTime - startMeasurementSysTime.m_wallTime ) * 1000.;
      f_ElapsedTime.cpuTime  = ( m_cpuTime - startMeasurementSysTime.m_cpuTime ) * 1000.;
      ret                    = true;
   }

   return ret;
}

double MeasurementSysTime::get_wall_time()
{
   struct timeval time;

   if( gettimeofday( &time, NULL ) )
   {
      //  Handle error
      return 0;
   }

   return (double) time.tv_sec + (double) time.tv_usec * .000001;
}

double MeasurementSysTime::get_cpu_time()
{
   return (double) clock() / CLOCKS_PER_SEC;
}

} // namespace ukernel

} // namespace dia
