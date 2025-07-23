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
 * \copyright  (c) 2014-2019 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>

#include "dia_MockEngineBody.h"
#include <dia_EngineBody.h>

namespace dia {

namespace engine {

dia_MockEngineBody::dia_MockEngineBody( void )
{
}

dia_MockEngineBody::dia_MockEngineBody( /*const*/ Engine& engine )
   : EngineBody( engine )
{
}

} // namespace engine

} // namespace dia
