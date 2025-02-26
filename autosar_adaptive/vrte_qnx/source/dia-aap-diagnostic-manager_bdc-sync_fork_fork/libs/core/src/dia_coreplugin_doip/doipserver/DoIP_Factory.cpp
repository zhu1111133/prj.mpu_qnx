/*!
 * \file
 *
 * \brief      Factory base-class to create various doip-objects
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include "DoIP_Factory.h"
#include "DoIP_Protocol.h"
#include "DoIP_Connection.h"
#include "DoIP_Channel.h"
#include "DoIP_Socket.h"
#include "DoIP_Timer.h"

// 3rd library headers

// C++ standard library headers

namespace dia {
namespace doip {

//-----------------------------------------------------------------------------

DoIP_Protocol* DoIP_Factory::createProtocol( tclEthernetBus& f_bus, DoIPLocalCfg const& f_localCfg )
{
   return new DoIP_Protocol( *this, f_bus, f_localCfg );
}

//-----------------------------------------------------------------------------

DoIP_Connection* DoIP_Factory::createConnection( DoIP_Protocol& f_server, DoIP_Socket* f_socket_p )
{
   return new DoIP_Connection( *this, f_server, f_socket_p );
}

//-----------------------------------------------------------------------------

DoIP_Socket* DoIP_Factory::createSocket()
{
   return new DoIP_Socket();
}

//-----------------------------------------------------------------------------

DoIP_OsTimer* DoIP_Factory::createTimer()
{
   return new DoIP_OsTimer();
}

} // namespace doip
} // namespace dia

