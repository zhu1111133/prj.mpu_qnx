/*!
 * \file
 *
 * \brief      mock for DoIP_Factory
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2019-2023 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH. All rights reserved.
 */
#ifndef MOCK_DOIP_FACTORY_H
#define MOCK_DOIP_FACTORY_H

#include "gmock/gmock.h"

#include "DoIP_Factory.h"
#include "DoIP_IThread.h"

namespace dia {

namespace doip {

/**
 * @brief Mock_DoIP_Factory is a mock implementation of the DoIP_Factory class.
 *
 * This class is used for testing purposes to create mock objects of DoIP_Protocol, DoIP_Connection,
 * DoIP_Socket, DoIP_IThread, DoIP_OsTimer, and DoIP_Channel.
 * It provides methods to create these objects and allows setting up expectations for their behavior.
 */
class Mock_DoIP_Factory
   : public DoIP_Factory
{
public:
   MOCK_METHOD( DoIP_Protocol*, createProtocol, ( tclEthernetBus & f_ethernetbus, DoIPLocalCfg const& f_localCfg ) );
   MOCK_METHOD( DoIP_Connection*, createConnection, ( DoIP_Protocol & f_protocol, DoIP_Socket * f_socket_p ) );
   MOCK_METHOD( DoIP_Socket*, createSocket, ( ) );
   MOCK_METHOD( DoIP_IThread*, createThread, ( std::string const& f_threadName ) );
   MOCK_METHOD( DoIP_OsTimer*, createTimer, ( ) );
   MOCK_METHOD( DoIP_Channel*, createChannel, ( DoIP_Connection & f_conn, DoIP_ChannelType f_type, uint8_t f_busNumber, uint16_t f_testerSA, uint16_t f_targetSA, uint32_t f_baseaddr, uint8_t f_addrext ) );
};

} // namespace doip

} // namespace dia

#endif
