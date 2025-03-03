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
 * \copyright  (c) 2014-2021 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>

#include "dia_MockEngineServerConfiguration.h"
#include <dia_EngineServerConfiguration.h>

namespace dia {

namespace engine {

MockEngineServerConfiguration::MockEngineServerConfiguration( void )
   : EngineServerConfiguration( "dia_MockEngineServerConfiguration" )
{
}

tDiaResult MockEngineServerConfiguration::mock_enableManufacturerSupplierConfiguration()
{
   EngineServerConfiguration::mPermissionCheckManufacturerValue = true;
   EngineServerConfiguration::mPermissionCheckSupplierValue     = true;

   return DIA_SUCCESS;
}

tDiaResult MockEngineServerConfiguration::mock_disableManufacturerSupplierConfiguration()
{
   EngineServerConfiguration::mPermissionCheckManufacturerValue = false;
   EngineServerConfiguration::mPermissionCheckSupplierValue     = false;

   return DIA_SUCCESS;
}

} // namespace engine

} // namespace dia
