/*!
 * \file
 *
 * \brief      Base class for a DoIPServer. It is the proxy of an internal DoIP
 *             node instance to which a route may be activated.
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef DOIP_SERVER_BASE_H
#define DOIP_SERVER_BASE_H

#include "DoIP_ServerCfg.h"
#include "DoIP_EthernetBus.h"

namespace dia {

namespace doip {

class DoIP_Channel;

class DoIPServerBase
{
   /* a DoIPServerBase is a specific channel that routes to API applications instead of other internal protocols and networks */
public:
   DoIPServerBase( tclEthernetBus* poBus, uint16_t u16LocalAddr, char const acVIN[], uint8_t u8VINlen );

   virtual ~DoIPServerBase();

   DoIPServerBase( DoIPServerBase& ) = delete;

   DoIPServerBase( DoIPServerBase&& ) = delete;

   DoIPServerBase & operator=( DoIPServerBase& )  = delete;
   DoIPServerBase & operator=( DoIPServerBase&& ) = delete;

   virtual uint8_t u8GetBusNumber();

   // static uint32_t const cu32MaxDataLen { 1048596U }; // 1 MB + 20 Bytes

   virtual void vAddDoIPChannel( DoIP_Channel* poChan )    = 0;
   virtual void vRemoveDoIPChannel( DoIP_Channel* poChan ) = 0;

   virtual void vPowerModeRequest( void )                                                                                          = 0;
   virtual void vRoutingActivationAuthenticationReq( uint16_t sourceAddr, uint8_t activationType, uint8_t* AuthenticationReqData ) = 0;

   #if 0
   virtual void vRoutingActivationConfirmationReq( uint16_t sourceAddr, uint8_t activationType, uint8_t* ConfirmedReqData ) = 0;
   #endif

   virtual void vPowerModeResponse( uint8_t powerState );
   virtual void vRoutingActivationAuthenticationResp( bool Authentified, uint8_t* AuthenticationResData );

   #if 0
   void vRoutingActivationConfirmationResp( bool Confirmed, uint8_t* ConfirmedResData );
   #endif

   const uint16_t cu16LocalAddr;

private:
   tclEthernetBus* m_pEthBus;
};

} // namespace doip

} // namespace dia

#endif // DOIP_SERVER_BASE_H
