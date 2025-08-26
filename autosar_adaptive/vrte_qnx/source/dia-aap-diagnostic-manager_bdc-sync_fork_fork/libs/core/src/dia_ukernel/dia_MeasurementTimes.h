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
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UKERNEL_DIA_MEASUREMENT_TIMES_H_INCLUDED
#define DIA_UKERNEL_DIA_MEASUREMENT_TIMES_H_INCLUDED
// project headers
#include <dia_Measurement.h>
#include <dia_ProfilerTypes.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

class MeasurementTimes
   : public Measurement
{
public:
   MeasurementTimes();

   ~MeasurementTimes() override;

   //! start the measurement for this measurement point. subclasses will know what to measure
   void measure() override;

   void trace() const override
   {
      DIA_TR_INF( "m_timeStamp = %s", m_timeStamp );
      DIA_TR_INF( "m_wallTime  = %.3f", m_wallTime );
      DIA_TR_INF( "m_cpuTime   = %.3f", m_cpuTime );
   }

   ProfilerTimestamp getTimeStamp() const
   {
      return m_timeStamp;
   }

   //! \return time in ms
   bool getElapsedTime( MeasurementTimes const& f_startMeasurementTimes, ProfilerElapsedTime& f_elapsedTime ) const;

protected:
   ProfilerTimestamp m_timeStamp;

   double m_wallTime { 0. };
   double m_cpuTime { 0. };

   double getWallTime();
   double getCpuTime();
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UKERNEL_DIA_MEASUREMENT_TIMES_H_INCLUDED
