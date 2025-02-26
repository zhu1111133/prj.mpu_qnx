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
#ifndef LIBS_CORE_SRC_DIA_UKERNEL_DIA_MEASUREMENTSYSTIME_H_
#define LIBS_CORE_SRC_DIA_UKERNEL_DIA_MEASUREMENTSYSTIME_H_

#include <dia_Measurement.h>
#include <dia_ProfilerTypes.h>

namespace dia {

namespace ukernel {

class MeasurementSysTime
   : public Measurement
{
public:
   MeasurementSysTime();

   ~MeasurementSysTime() override;

   //! start the measurement for this measurement point. subclasses will know what to measure
   void measure() override;

   void trace() override
   {
      DIA_TR_INF( "m_timeStamp = %s", m_timeStamp );
      DIA_TR_INF( "m_wallTime  = %.3f", m_wallTime );
      DIA_TR_INF( "m_cpuTime   = %.3f", m_cpuTime );
   }

   ProfilerTimestamp getTimeStamp() const
   {
      return m_timeStamp;
   }

   bool getElapsedTime( MeasurementSysTime const& startMeasurementSysTime, ProfilerElapsedTime& f_ElapsedTime ) const;

protected:
   ProfilerTimestamp m_timeStamp;

   double m_wallTime { 0. };
   double m_cpuTime { 0. };

   double get_wall_time();
   double get_cpu_time();
};

} // namespace ukernel

} // namespace dia

#endif /* LIBS_CORE_SRC_DIA_UKERNEL_DIA_MEASUREMENTSYSTIME_H_ */
