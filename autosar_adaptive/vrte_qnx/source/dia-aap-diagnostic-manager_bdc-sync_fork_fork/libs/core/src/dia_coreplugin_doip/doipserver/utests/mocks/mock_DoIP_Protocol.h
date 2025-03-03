/*!
 * \file
 *
 * \brief      mock for DoIP_Protocol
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
#ifndef DIA_PLUGIN_DOIP_MOCK_DOIP_PROTOCOL_H_INCLUDED
#define DIA_PLUGIN_DOIP_MOCK_DOIP_PROTOCOL_H_INCLUDED

#include "gmock/gmock.h"

#include "DoIP_Protocol.h"

namespace dia {

namespace doip {

class DoIP_Connection;

class Mock_DoIP_Protocol
   : public DoIP_Protocol
{
public:
   Mock_DoIP_Protocol( DoIP_Factory& oDoIPFactory, tclEthernetBus& oBus, DoIPLocalCfg const& localCfg )
      : DoIP_Protocol( oDoIPFactory, oBus, localCfg )
   {
      DIA_TR_SCOPE();
   }

   ~Mock_DoIP_Protocol() override
   {
      DIA_TR_SCOPE();
   }

   MOCK_CONST_METHOD0( vTraceStackDump, void() override );
   MOCK_METHOD0( getNodeAddress, uint16_t() override );

   MOCK_CONST_METHOD2( vGetEIDGID, void (uint8_t*, uint8_t* ) override );
   MOCK_METHOD2( vSetStaticVIN, void (uint8_t const acVIN[], uint8_t ) override );
   MOCK_CONST_METHOD0( isConfirmationRequired, bool() override );
   MOCK_CONST_METHOD0( isAuthorizationRequired, bool() override );

   MOCK_METHOD1( rGetTesterCfg, DoIP_ActiveTesterCfg( uint16_t ) override );

   MOCK_METHOD1( bRegister, bool (DoIPServerBase*) override );
   MOCK_METHOD1( bRemove, bool (DoIPServerBase*) override );
   MOCK_METHOD0( poGetDoIPServer, DoIPServerBase * ( ) override );
   //   MOCK_METHOD1(vCloseTCPSocket , void (int));
   MOCK_METHOD1( vPowerModeResponse, void (uint8_t) override );
   MOCK_METHOD2( vRoutingActivationAuthenticationResp, void (bool, uint8_t* ) override );
   MOCK_METHOD3( bIsSourceAddressRegisteredToOtherConnection, bool (DoIP_Connection*, uint16_t, DoIP_Connection * * ) override );
   MOCK_METHOD1( bIsSourceAddressNotYetRegistered, bool (uint16_t) override );
   MOCK_METHOD3( bCheckHeader, bool (uint8_t*, uint8_t&, bool) override );
   MOCK_METHOD6( bCheckHeader, bool (uint8_t, uint8_t, uint16_t, uint32_t, uint8_t&, bool) override );

   MOCK_METHOD2( vPrepareResponse, void (uint8_t*, uint8_t) override );
};

} // namespace doip

} // namespace dia

#endif // DIA_PLUGIN_DOIP_MOCK_DOIP_PROTOCOL_H_INCLUDED
