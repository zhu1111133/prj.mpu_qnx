/*!
 * \file
 *
 * \brief      MeasurementCCR
 *
 * \details    Measurement of CriticalComputerResources
 *             (CPU-time, memory usage, ...)
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef LIBS_CORE_SRC_DIA_UKERNEL_DIA_MEASUREMENTCCR_H_
#define LIBS_CORE_SRC_DIA_UKERNEL_DIA_MEASUREMENTCCR_H_

#include <dia_Measurement.h>
#include <sys/resource.h>
#include <unistd.h>

namespace dia {

namespace ukernel {

class MeasurementCCR
   : public Measurement
{
public:
   MeasurementCCR();

   ~MeasurementCCR() override;

   //! start the measurement for this measurement point. subclasses will know what to measure
   void measure() override;

   void trace() override
   {
      // DIA_TR_SCOPE_MIN();
   }

   bool get_vmUsageDiff( MeasurementCCR const& startMeasurementCCR, double& diff ) const;
   bool get_residentDiff( MeasurementCCR const& startMeasurementCCR, double& diff ) const;

protected:
   bool processMemUsage( double& vmUsageInKiloBytes, double& residentSetInKiloBytes );

   bool m_available { false };
   struct rusage m_usage {};
   double m_vmUsageInKB { 0.0 };
   double m_residentSetInKB { 0.0 };
};

} // namespace ukernel

} // namespace dia

#endif /* LIBS_CORE_SRC_DIA_UKERNEL_DIA_MEASUREMENTCCR_H_ */
