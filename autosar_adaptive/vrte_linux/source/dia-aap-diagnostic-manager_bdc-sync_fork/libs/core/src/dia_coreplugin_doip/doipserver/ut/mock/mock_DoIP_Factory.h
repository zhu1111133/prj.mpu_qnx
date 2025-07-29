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
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef MOCK_DOIP_FACTORY_H
#define MOCK_DOIP_FACTORY_H

#include "gmock/gmock.h"
#include "mock_types.h"


#include "DoIP_Factory.h"
#include "DoIP_IThread.h"

namespace dia {

namespace doip {

class Mock_DoIP_Factory
   : public DoIP_Factory
{
public:
   Mock_DoIP_Factory()
      : DoIP_Factory()
   {
   }

   virtual ~Mock_DoIP_Factory()
   {
   }

   MOCK_METHOD2( createProtocol, DoIP_Protocol * ( tclEthernetBus&, DoIPLocalCfg const& ) );
   MOCK_METHOD2( createConnection, DoIP_Connection * ( DoIP_Protocol&, DoIP_Socket* ) );
   MOCK_METHOD7( createChannel, DoIP_Channel * ( DoIP_Connection&, DoIP_ChannelType, uint8_t, uint16_t, uint16_t, uint32_t, uint8_t ) );
   MOCK_METHOD0( createSocket, DoIP_Socket * ( ) );
   MOCK_METHOD1( createThread, DoIP_IThread * ( std::string const& ) );
   MOCK_METHOD0( createTimer, DoIP_OsTimer * ( ) );
};

} // namespace doip

} // namespace dia

#endif
