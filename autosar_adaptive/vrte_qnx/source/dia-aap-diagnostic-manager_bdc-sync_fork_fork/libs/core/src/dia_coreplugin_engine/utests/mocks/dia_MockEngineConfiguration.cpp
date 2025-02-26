/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2013-2019 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>

#include "dia_MockEngineConfiguration.h"
#include <dia_EngineConfiguration.h>
#include <dia_ServiceAccessInfo.h>

namespace dia {

namespace engine {

dia_MockEngineConfiguration::dia_MockEngineConfiguration( void )
   : EngineConfiguration( "dia_MockEngineConfiguration" )
{
}

} // namespace engine

} // namespace dia
