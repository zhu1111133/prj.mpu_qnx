/*!
 * \file
 *
 * \brief      FitnessFunctionShutdown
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
#include <dia_FitnessFunctionShutdown.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

void FitnessFunctionShutdown::logCsv( std::stringstream& f_sStream ) const
{
   DIA_TR_SCOPE();
   auto meteringPointUids = sort( m_meteringPointUids );

   // Application
   logMeteringPointUidsVector_csv
   (
      f_sStream,
      meteringPointUids,
      METERPT_GRP_APP,
      { { METERPT_APP_SHUTDOWN, METERPT_APP_EXIT } }
   );

   // Plugin
   logMeteringPointUidsVector_csv
   (
      f_sStream,
      meteringPointUids,
      METERPT_GRP_PLUGIN,
         {
            { METERPT_PLUGIN_DEACTIVATE_ENTER, METERPT_PLUGIN_DEACTIVATE_EXIT },
            { METERPT_PLUGIN_DEINSTALL_ENTER, METERPT_PLUGIN_DEINSTALL_EXIT },
            { METERPT_PLUGIN_SHUTDOWN_ENTER, METERPT_PLUGIN_SHUTDOWN_EXIT }
         }
   );
}

} // namespace ukernel

} // namespace dia
