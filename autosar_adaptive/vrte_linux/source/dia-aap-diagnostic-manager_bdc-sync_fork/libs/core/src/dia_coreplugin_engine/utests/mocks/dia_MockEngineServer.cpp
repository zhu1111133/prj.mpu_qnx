/*!
 * \file
 *
 * \brief      Mock for the EngineServer class
 *
 * \details    Mock for the EngineServer class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2014-2019 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>

#include "dia_MockEngineServer.h"
#include <dia_EngineServer.h>

namespace dia {

namespace engine {

dia_MockEngineServer::dia_MockEngineServer( const char* name, EngineServerConfiguration& config )
   : EngineServer( name, config )
{
   // Set default behavior
   //ON_CALL( *this, getDispatchers( ) ).WillByDefault( [ this ]( ) -> std::vector<ServiceDispatcher*> {
   //   return mock_call_nonmock_getDispatchers( );
   //} );
}

} // namespace engine

} // namespace dia
