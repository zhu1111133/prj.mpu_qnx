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
#ifndef DIA_PLUGIN_DOIP_DOIP_FACTORY_H_INCLUDED
#define DIA_PLUGIN_DOIP_DOIP_FACTORY_H_INCLUDED
// project headers
#include "DoIP_ServerCfg.h"

// 3rd library headers

// C++ standard library headers

namespace dia {

namespace doip {

class DoIP_Connection;
class DoIP_IThread;
class DoIP_Protocol;
class DoIP_Channel;
class DoIP_Socket;
class DoIP_OsTimer;
class tclEthernetBus;

class DoIP_Factory
{
public:

   DoIP_Factory() = default;

   virtual ~DoIP_Factory() = default;

   virtual DoIP_Protocol* createProtocol( tclEthernetBus&     f_ethernetbus,
                                          DoIPLocalCfg const& f_localCfg );

   virtual DoIP_Connection* createConnection( DoIP_Protocol& f_protocol,
                                              DoIP_Socket*   f_socket_p );

   virtual DoIP_Channel* createChannel( DoIP_Connection& f_conn,
                                        DoIP_ChannelType f_type,
                                        uint8_t          f_busNumber,
                                        uint16_t         f_testerSA,
                                        uint16_t         f_targetSA,
                                        uint32_t         f_baseaddr,
                                        uint8_t          f_addrext ) = 0;

   virtual DoIP_Socket* createSocket();
   virtual DoIP_IThread* createThread( std::string const& f_threadName = "DoIP" ) = 0;
   virtual DoIP_OsTimer* createTimer();
};

} // namespace doip

} // namespace dia

#endif // DIA_PLUGIN_DOIP_DOIP_FACTORY_H_INCLUDED
