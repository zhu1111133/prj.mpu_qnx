/*!
 * \file
 *
 * \brief      FitnessFunctionUdsRequest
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
#ifndef DIA_UCORE_FITNESSFUNCTION_UDS_REQUEST_H_INCLUDED
#define DIA_UCORE_FITNESSFUNCTION_UDS_REQUEST_H_INCLUDED

#include <dia_FitnessFunction.h>
#include <dia_ProfilerTypes.h>

namespace dia {

namespace ukernel {

class FitnessFunctionUdsRequest
   : public FitnessFunction,
     virtual public std::enable_shared_from_this<FitnessFunctionUdsRequest>
{
public:
   FitnessFunctionUdsRequest()
      : std::enable_shared_from_this<FitnessFunctionUdsRequest>(),
        FitnessFunction(
         {
//            METERPT_HANDLE_UDS_REQUEST_RXMSGCOMPLETE,
//            METERPT_HANDLE_UDS_REQUEST_DIAGACKTXCONF,
//            METERPT_HANDLE_UDS_REQUEST_SENDMSG,
//            METERPT_HANDLE_UDS_REQUEST_RXINDICATION
            METERPT_HANDLE_UDS_REQUEST_ON_DIAG_REQUEST,
            METERPT_HANDLE_UDS_REQUEST_ON_SEND_RESPONSE
         } )
   {
   }

   ~FitnessFunctionUdsRequest() override
   {
   }

   UID getUid() const override
   {
      return METERPT_FITNESS_FUNC_UDS_REQUEST;
   }

//   void registerFitnessFunction () override {
//      Profiler::registerFitnessParameterListener(shared_from_this(),m_observedUIDs);
//   }

   void logCsv( std::stringstream& f_sStream ) const override;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_FITNESSFUNCTION_UDS_REQUEST_H_INCLUDED
