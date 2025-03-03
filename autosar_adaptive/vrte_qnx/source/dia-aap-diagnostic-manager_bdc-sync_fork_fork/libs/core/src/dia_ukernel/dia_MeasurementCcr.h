/*!
 * \file
 *
 * \brief      MeasurementCcr
 *
 * \details    Measurement of CriticalComputerResources
 *             (CPU-time, memory usage, ...)
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UKERNEL_DIA_MEASUREMENTCCR_H_INCLUDED
#define DIA_UKERNEL_DIA_MEASUREMENTCCR_H_INCLUDED
// project headers
#include <dia_Measurement.h>

// 3rd library headers

// C++ standard library headers
#include <sys/resource.h>
#include <unistd.h>

namespace dia {

namespace ukernel {

class MeasurementCcr
   : public Measurement
{
public:
   MeasurementCcr();

   ~MeasurementCcr() override;

   //! start the measurement for this measurement point. subclasses will know what to measure
   void measure() override;

   void trace() const override
   {
      // DIA_TR_SCOPE_MIN();
   }

   bool get_vmUsageDiff( MeasurementCcr const& f_startMeasurementCcr, double& f_diff ) const;
   bool get_residentDiff( MeasurementCcr const& f_startMeasurementCcr, double& f_diff ) const;

protected:
   bool processMemUsage( double& f_vmUsageInKiloBytes, double& f_residentSetInKiloBytes );

   bool m_available { false };
   struct rusage m_usage {};
   double m_vmUsageInKB { 0.0 };
   double m_residentSetInKB { 0.0 };
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UKERNEL_DIA_MEASUREMENTCCR_H_INCLUDED
