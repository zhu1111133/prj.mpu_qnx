/*!
 * \file
 *
 * \brief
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

/****************************************************************************
| includes
|--------------------------------------------------------------------------*/
#include <cstdarg>
#include <string>

#include "DoIP_ServerCfg.h"
#include "DoIP_DoIPServerBase.h"
#include "DoIP_Channel.h"
#include "DoIP_Connection.h"
#include "DoIP_EthernetBus.h"

namespace dia {

namespace doip {

DoIPServerBase::DoIPServerBase( tclEthernetBus* poBus, uint16_t u16LocalAddr, char const acVIN[], uint8_t u8VINlen )
   : cu16LocalAddr( u16LocalAddr ),
     m_pEthBus( poBus )
{
   if( nullptr != m_pEthBus )
   {
      (void) m_pEthBus->bRegister( this, acVIN, u8VINlen );
   }
   else
   {
      DIA_TR_ERR( "m_pEthBus is nullptr" );
   }
}

DoIPServerBase::~DoIPServerBase()
{
   if( nullptr != m_pEthBus )
   {
      (void) m_pEthBus->bRemove( this );
   }
   else
   {
      DIA_TR_ERR( "m_pEthBus is nullptr" );
   }
}

uint8_t DoIPServerBase::u8GetBusNumber()
{
   DIA_TR_SCOPE();

   if( nullptr != m_pEthBus )
   {
      return m_pEthBus->cu8BusNumber;
   }

   return 0xFFU;
}

/**
 * to be implemented by derived class in user process
 * this is the template how it may be done
 *
   void DoIPServerBase::vAddDoIPChannel(tclDoIPServerChannel* poConn)
   {
   oConnections.push_back(poConn);
   }

   void DoIPServerBase::vRemoveDoIPChannel(tclDoIPServerChannel* poChan)
   {
   std::list<tclDiaServerConnection*>::iterator conn;
   for(conn = oConnections.begin(); conn != oConnections.end(); conn++)
   {
      if(*conn == poChan) //TODO does this pointer comparison work???
      {
         oConnections.erase(conn);
         break;
      }
   }
   }
 */

void DoIPServerBase::vPowerModeResponse( uint8_t powerState )
{
   if( nullptr != m_pEthBus->poGetDoIPProtocol() )
   {
      m_pEthBus->poGetDoIPProtocol()->vPowerModeResponse( powerState );
   }
}

void DoIPServerBase::vRoutingActivationAuthenticationResp( bool Authentified, uint8_t* AuthenticationResData )
{
   if( nullptr != m_pEthBus->poGetDoIPProtocol() )
   {
      m_pEthBus->poGetDoIPProtocol()->vRoutingActivationAuthenticationResp( Authentified, AuthenticationResData );
   }
}

#if 0
void DoIPServerBase::vRoutingActivationConfirmationResp( bool Confirmed, uint8_t* ConfirmedResData )
{
   std::list<tclDiaServerConnection*>::iterator conn;

   for( conn = oConnections.begin(); conn != oConnections.end(); conn++ )
   {
   }
}
#endif

} // namespace doip

} // namespace dia
