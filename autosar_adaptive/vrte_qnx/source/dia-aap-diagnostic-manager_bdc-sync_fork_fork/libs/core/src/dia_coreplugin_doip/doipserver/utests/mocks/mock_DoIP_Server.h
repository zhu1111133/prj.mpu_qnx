/*!
 * \file
 *
 * \brief      mock for DoIP_Server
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
#ifndef MOCK_DOIP_SERVER_H
#define MOCK_DOIP_SERVER_H
#include "gmock/gmock.h"

#include "DoIP_DoIPServerBase.h"

namespace dia {

namespace doip {

class DoIP_Connection;

class Mock_DoIP_Server
   : public DoIPServerBase
{
public:
   Mock_DoIP_Server( tclEthernetBus* poBus, uint16_t u16LocalAddr, char const acVIN[], uint8_t u8VINlen )
      : DoIPServerBase( poBus, u16LocalAddr, acVIN, u8VINlen )
   {
   }

   ~Mock_DoIP_Server() override
   {
   }

   MOCK_METHOD0( u8GetBusNumber, uint8_t() );

   MOCK_METHOD1( vAddDoIPChannel, void (DoIP_Channel*) );
   MOCK_METHOD1( vRemoveDoIPChannel, void (DoIP_Channel*) );

   MOCK_METHOD0( vPowerModeRequest, void() );
   MOCK_METHOD3( vRoutingActivationAuthenticationReq, void (uint16_t /* sourceAddr */, uint8_t /* activationType */, uint8_t* /* AuthenticationReqData */) );

   MOCK_METHOD1( vPowerModeResponse, void (uint8_t) );
   MOCK_METHOD2( vRoutingActivationAuthenticationResp, void (bool /* Confirmed */, uint8_t* /* ConfirmedResData */) );
};

} // namespace doip

} // namespace dia

#endif
