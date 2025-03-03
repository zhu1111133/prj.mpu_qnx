/*!
 * \file
 *
 * \brief      mock for DoIP_Connection
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef MOCK_DOIP_CONNECTION_H
#define MOCK_DOIP_CONNECTION_H

#include "gmock/gmock.h"
#include "mock_types.h"


#include "DoIP_Connection.h"

namespace dia {

namespace doip {

class Mock_DoIP_Connection
   : public DoIP_Connection
{
public:
   Mock_DoIP_Connection( DoIP_Factory& oFactory, DoIP_Protocol& oServer, DoIP_Socket* psocket )
      : DoIP_Connection( oFactory, oServer, psocket )
   {
      DIA_TR_SCOPE();
   }

   ~Mock_DoIP_Connection() override
   {
      DIA_TR_SCOPE();
   }

   MOCK_CONST_METHOD0( vTraceStackDump, void() );

   MOCK_METHOD0( poGetDoIPServer, DoIPServerBase * ( ) );
   MOCK_METHOD1( bRemove, bool (DoIP_Channel*) );

   MOCK_METHOD0( vCommonTimerTick, void() );

   MOCK_METHOD0( vConnectionOpen, void() );
   MOCK_METHOD0( bConnectionIsActive, bool() );
   MOCK_METHOD0( vConnectionClose, void() );

   MOCK_METHOD3( bChannel_Transmit, bool (DoIP_Channel*, uint8_t const [] /*au8Data*/, uint32_t /* u32Len*/) );

   MOCK_METHOD0( u16GetTesterAddress, uint16_t() );
   MOCK_METHOD2( vRoutingActivationAuthenticationResp, void (bool, uint8_t*) );
   MOCK_METHOD1( bCheckRoutingActivationRegistrationStatus, bool (uint8_t) );
   MOCK_METHOD0( iGetSocket, int() );
   MOCK_METHOD0( join, void() );
   MOCK_CONST_METHOD0( isDead, bool() );
   MOCK_METHOD2( onAliveCheckResult, void (uint16_t, bool) );
   MOCK_METHOD0( getLock, DoIP_Lock & ( ) );
   MOCK_METHOD0( readNextFrameTcp, bool() );
};

} // namespace doip

} // namespace dia

#endif
