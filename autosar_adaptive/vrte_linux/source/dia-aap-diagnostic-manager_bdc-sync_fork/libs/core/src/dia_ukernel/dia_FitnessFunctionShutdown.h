/*!
 * \file
 *
 * \brief      FitnessFunctionShutdown
 *
 * \details    Observes a set of metering points. Once all information
 *             is available it will evaluate the measurements to calculate
 *             a fitness. The result will be logged in the fitness report.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_FITNESSFUNCTION_SHUTDOWN_H_INCLUDED
#define DIA_UCORE_FITNESSFUNCTION_SHUTDOWN_H_INCLUDED
// C++ standard library headers

// 3rd library headers

// project headers
#include <dia_FitnessFunction.h>
#include <dia_ProfilerTypes.h>


namespace dia {

namespace ukernel {

class FitnessFunctionShutdown
   : public FitnessFunction,
     virtual public std::enable_shared_from_this<FitnessFunctionShutdown>
{
public:
   FitnessFunctionShutdown()
      : std::enable_shared_from_this<FitnessFunctionShutdown>(),
        FitnessFunction(
         {
            METERPT_APP_SHUTDOWN,
            METERPT_APP_EXIT,
            METERPT_PLUGIN_DEACTIVATE_ENTER,
            METERPT_PLUGIN_DEACTIVATE_EXIT,
            METERPT_PLUGIN_DEINSTALL_ENTER,
            METERPT_PLUGIN_DEINSTALL_EXIT,
            METERPT_PLUGIN_SHUTDOWN_ENTER,
            METERPT_PLUGIN_SHUTDOWN_EXIT
         } )
   {
   }

   ~FitnessFunctionShutdown() override
   {
   }

   UID getUid() const override
   {
      return METERPT_FITNESS_FUNC_SHUTDOWN;
   }

//   void registerFitnessFunction () override {
//      Profiler::registerFitnessParameterListener(shared_from_this(),m_observedUIDs);
//   }

   void logCsv( std::stringstream& f_sStream ) const override;

private:
   bool m_isAppStateShutdownEntered { false };
   bool m_isMainExited { false };
   bool m_isDemBaseDeactivateEnterd { false };
   bool m_isDemBaseShutdownEntered { false };
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_FITNESSFUNCTION_SHUTDOWN_H_INCLUDED
