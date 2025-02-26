/*!
 * \file
 *
 * \brief      FitnessFunctionStartup
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <dia_FitnessFunctionStartup.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

void FitnessFunctionStartup::logCsv( std::stringstream& f_sStream ) const
{
   DIA_TR_SCOPE();
   auto meteringPointUids = sort( m_meteringPointUids );

   // Application
   logMeteringPointUidsVector_csv
   (
      f_sStream,
      meteringPointUids,
      METERPT_GRP_APP,
      { { METERPT_APP_ENTER, METERPT_APP_RUNNING } }
   );

   // Plugin
   logMeteringPointUidsVector_csv
   (
      f_sStream,
      meteringPointUids,
      METERPT_GRP_PLUGIN,
         {
            { METERPT_PLUGIN_SETUP_ENTER, METERPT_PLUGIN_SETUP_EXIT },
            { METERPT_PLUGIN_INSTALL_ENTER, METERPT_PLUGIN_INSTALL_EXIT },
            { METERPT_PLUGIN_ACTIVATE_ENTER, METERPT_PLUGIN_ACTIVATE_EXIT }
         }
   );

   // Parser
   logMeteringPointUidsVector_csv
   (
      f_sStream,
      meteringPointUids,
      METERPT_GRP_PARSER,
      { { METERPT_LOAD_CONFIG_ENTER, METERPT_LOAD_CONFIG_EXIT } }
   );
}

} // namespace ukernel

} // namespace dia
