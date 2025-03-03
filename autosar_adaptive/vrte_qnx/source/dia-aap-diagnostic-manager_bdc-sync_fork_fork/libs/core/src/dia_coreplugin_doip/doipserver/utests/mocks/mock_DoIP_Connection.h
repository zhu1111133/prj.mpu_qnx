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
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef MOCK_DOIP_CONNECTION_H
#define MOCK_DOIP_CONNECTION_H

#include "gmock/gmock.h"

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

   MOCK_METHOD( void, vTraceStackDump, ( ), ( const ) );

   MOCK_METHOD( DoIPServerBase*, poGetDoIPServer, ( ) );
   MOCK_METHOD( bool, bRemove, ( DoIP_Channel* ) );

   MOCK_METHOD( void, vCommonTimerTick, ( ) );

   MOCK_METHOD( void, vConnectionOpen, ( ) );
   MOCK_METHOD( bool, bConnectionIsActive, ( ) );
   MOCK_METHOD( void, vConnectionClose, ( ) );

   MOCK_METHOD( bool, bChannel_Transmit, ( DoIP_Channel*, std::shared_ptr<ukernel::Message> ) );

   MOCK_METHOD( uint16_t, u16GetTesterAddress, ( ) );
   MOCK_METHOD( void, vRoutingActivationAuthenticationResp, ( bool, uint8_t* ) );
   MOCK_METHOD( bool, bCheckRoutingActivationRegistrationStatus, ( uint8_t ) );
   MOCK_METHOD( int, iGetSocket, ( ) );
   MOCK_METHOD( void, join, ( ) );
   MOCK_METHOD( bool, isDead, ( ), (const) );
   MOCK_METHOD( void, onAliveCheckResult, ( uint16_t, bool ) );
   MOCK_METHOD( DoIP_Lock&, getLock, ( ) );
   MOCK_METHOD( bool, readNextFrameTcp, ( ) );
   MOCK_METHOD( uint8_t, getTesterSA, ( ) );
   MOCK_METHOD( uint8_t, getTargetSA, ( ) );

   MOCK_METHOD( bool, bIsRoutingActivationTypeSupported, ( uint8_t ), ( override ) );
   MOCK_METHOD( bool, isAuthorizationRequired, ( ), ( const, override ) );

   DoIP_ActiveTesterCfg & access_m_activeTesterCfg()
   {
      return m_activeTesterCfg;
   }
};

} // namespace doip

} // namespace dia

#endif
