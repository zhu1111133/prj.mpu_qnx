/*!
 * \file
 *
 * \brief      FitnessFunctionStartup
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
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_FITNESSFUNCTION_STARTUP_H_INCLUDED
#define DIA_UCORE_FITNESSFUNCTION_STARTUP_H_INCLUDED
// project headers
#include <dia_FitnessFunction.h>
#include <dia_ProfilerTypes.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

class FitnessFunctionStartup
   : public FitnessFunction,
     virtual public std::enable_shared_from_this<FitnessFunctionStartup>
{
public:
   FitnessFunctionStartup()
      : std::enable_shared_from_this<FitnessFunctionStartup>(),
        FitnessFunction(
           "FitnessFunctionStartup",
         {
            METERPT_APP_ENTER,
            METERPT_APP_RUNNING,
            METERPT_LOAD_CONFIG_ENTER,
            METERPT_LOAD_CONFIG_EXIT,
            METERPT_PLUGIN_SETUP_ENTER,
            METERPT_PLUGIN_SETUP_EXIT,
            METERPT_PLUGIN_INSTALL_ENTER,
            METERPT_PLUGIN_INSTALL_EXIT,
            METERPT_PLUGIN_ACTIVATE_ENTER,
            METERPT_PLUGIN_ACTIVATE_EXIT
         } )
   {
   }

   ~FitnessFunctionStartup() override
   {
   }

   UID getFitnessFunctionUid() const override
   {
      return METERPT_FITNESS_FUNC_STARTUP;
   }

//   void registerFitnessFunction () override {
//      Profiler::registerFitnessParameterListener(shared_from_this(),m_observedUIDs);
//   }

   void logCsv( std::stringstream& f_sStream ) const override;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_FITNESSFUNCTION_STARTUP_H_INCLUDED
