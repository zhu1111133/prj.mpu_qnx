/*!
 * \file
 *
 * \brief      Statemachine for routing activation.
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// project headers
#include <DoIP_RoutingActivationStatemachine.h>
#include <DoIP_ServerUtils.h>
#include <DoIP_Protocol.h>
#include <DoIP_Connection.h>
#include <DoIP_DoIPServerBase.h>

// 3rd library headers

// C++ standard library headers

namespace dia {

namespace doip {

void DoIP_RoutingActivationStatemachine::prepareResponse( uint8_t const f_responseCode, uint8_t const* f_oem_p, uint16_t const f_nodeAddress, bool const f_useOemSpecificRoutingActRespBytes, uint8_t const f_doIpProtocolVersion, uint8_t const f_doIpProtocolVersionInv )
{
   m_buffer[DOIP_MSG_POS_PROTOCOL_VERSION]     = f_doIpProtocolVersion;
   m_buffer[DOIP_MSG_POS_INV_PROTOCOL_VERSION] = f_doIpProtocolVersionInv;
   DoIP_ServerUtils::setU16( &m_buffer[DOIP_MSG_POS_PAYLOAD_TYPE], DOIP_PAYLOAD_TYPE_ROUTING_ACTIVATION_RESP );

   // \todo The next lines should be better used line behind (DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_RESP_13) is needed for proper usage of the UTs
   // The UTs have to be changed in general if 'payloadLength' shall be used here.

   /*
      uint32_t payloadLength = DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_RESP_9;

      if( f_useOemSpecificRoutingActRespBytes )
      {
         payloadLength = DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_RESP_13;
      }

      DoIP_ServerUtils::setU32( &m_buffer[DOIP_MSG_POS_PAYLOAD_LENGTH], payloadLength );
    */
   DoIP_ServerUtils::setU32( &m_buffer[DOIP_MSG_POS_PAYLOAD_LENGTH], (uint32_t) DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_RESP_13 );

   // Routing Activation Response
   // LogicalAddressTester
   DoIP_ServerUtils::setU16( &m_buffer[8U], m_receivedMessage.getTesterAddress() );
   DoIP_ServerUtils::setU16( &m_buffer[10U], f_nodeAddress );

   m_buffer[12U] = f_responseCode;
   m_buffer[13U] = 0x00U;   //ISO
   m_buffer[14U] = 0x00U;   //ISO
   m_buffer[15U] = 0x00U;   //ISO
   m_buffer[16U] = 0x00U;   //ISO

   if( f_useOemSpecificRoutingActRespBytes )
   {
      if( nullptr == f_oem_p )
      {
         m_buffer[17U] = 0x00U;     //OEM
         m_buffer[18U] = 0x00U;     //OEM
         m_buffer[19U] = 0x00U;     //OEM
         m_buffer[20U] = 0x00U;     //OEM
      }
      else
      {
         //don't change endianess/byte order of the OEM field
         (void) memcpy( &m_buffer[17U], f_oem_p, static_cast<size_t>( 4U ) );
      }
   }
}

// ------------------------------------------------------------------------------------------------

/// @brief check if we have an activated routingActivation and that testerAddress of received message matches
bool DoIP_RoutingActivationStatemachine::isValid( uint16_t const f_testerAddress ) const
{
   return( ( m_testerAddress == f_testerAddress ) &&
           ( ( m_status & DOIP_RA_STATUS_ROUTE_REG_MASK ) == DOIP_RA_STATUS_ROUTE_REGISTERED ) &&
           ( ( m_status & DOIP_RA_STATUS_ROUTE_ACTIVE_MASK ) == DOIP_RA_STATUS_ROUTE_ACTIVE ) );
}

// ------------------------------------------------------------------------------------------------

void DoIP_RoutingActivationStatemachine::vFsmRxHandleRequest( void* )
{
   DIA_TR_SCOPE();

   DoIP_Connection* otherConn_p { nullptr };

   if( nullptr == m_connection_p )
   {
      DIA_TR_ERR( "m_connection_p is nullptr" );

      return;
   }

   DIA_TR_INF( "TesterAddr[0x%02X]: srcaddr=0x%02X acttype=0x%02X hasOem=%d",
               m_connection_p->getActiveTesterCfg().getTesterAddr(), m_receivedMessage.getTesterAddress(), m_receivedMessage.getActivationType(), m_receivedMessage.getHasOem() );
   
   //check if another Tester exists withe higher or same priority
   if( m_connection_p->bIsHigherPriorityTesterExists() )
   {
      // if exists close this connection
      m_connection_p->vRoutingActivationPrepareResponse( DOIP_RA_RESPCODE_NO_FREE_SOCKET, (uint8_t*) NULL );

      return;
   }

   //check if SA is correct
   if( ( m_receivedMessage.getTesterAddress() != m_connection_p->getActiveTesterCfg().getTesterAddr() ) ||
       !m_connection_p->getActiveTesterCfg().isAddressValid() )
   {
      // if not, replay with response code 0x00
      DIA_TR_INF( "Set routing activation response to 'DOIP_RA_RESPCODE_UNKNOWN_SA'" );
      m_connection_p->vRoutingActivationPrepareResponse( DOIP_RA_RESPCODE_UNKNOWN_SA, (uint8_t*) NULL );
      // close socket after tx
   }
   // check if activation type is supported
   else if( !m_connection_p->bIsRoutingActivationTypeSupported( m_receivedMessage.getActivationType() ) )
   {
      //if not, replay with response code 0x06
      DIA_TR_INF( "Set routing activation response to 'DOIP_RA_RESPCODE_UNKNOWN_TYPE'" );
      m_connection_p->vRoutingActivationPrepareResponse( DOIP_RA_RESPCODE_UNKNOWN_TYPE, (uint8_t*) NULL );
      //close socket after tx
   }
   //check if our connection is registered to another SA
   else if( isConnectionAlreadyAssignedToOtherTesterAddress( m_receivedMessage.getTesterAddress() ) )
   {
      //if it is, reply with response code 0x02
      DIA_TR_INF( "Set routing activation response to 'DOIP_RA_RESPCODE_CONNECTION_IN_USE'" );
      m_connection_p->vRoutingActivationPrepareResponse( DOIP_RA_RESPCODE_CONNECTION_IN_USE, (uint8_t*) NULL );
      //close socket after tx
   }
   //check if SA is used in another connection
   //hint: if an alive check timeout occurred we will not enter this part again as the socket gets closed and registration is freed
   else if( m_connection_p->bIsSourceAddressRegisteredToOtherConnection( m_connection_p, m_receivedMessage.getTesterAddress(), &otherConn_p ) )
   {
      if( DoIP_RoutingActivationStatemachine::State::received == getState() )
      {
         if( nullptr != otherConn_p )
         {
            otherConn_p->vAliveCheckRequest();
            setState( DoIP_RoutingActivationStatemachine::State::waitForAliveCheck );
         }
         else
         {
            DIA_TR_ERR( "otherConn_p is nullptr" );
         }
      }
   }
   else
   {
      //check if SA is used in own/current connection or if SA is free
      if( isSourceAddressRegistered( m_receivedMessage.getTesterAddress() ) ||
          m_connection_p->bIsSourceAddressNotYetRegistered( m_receivedMessage.getTesterAddress() ) )
      {
         //activation Type changed -> reset activation state
         if( isSourceAddressRegisteredToConnectionWithAnotherActivationType( m_receivedMessage.getTesterAddress(), m_receivedMessage.getActivationType() ) )
         {
            DIA_TR_WRN( "activation type change from 0x%02X to 0x%02X",
                        getType(), m_receivedMessage.getActivationType() );
            m_status = s_statusInit;
            m_connection_p->vChannelCloseAll();
         }

         //save oem bytes for later use
         if( m_receivedMessage.getHasOem() )
         {
            // request buffer
            (void) memcpy( m_oemBufferReq, m_receivedMessage.getOem(), 4U );
            // response buffer
            (void) memcpy( m_oemBufferResp, m_receivedMessage.getOem(), 4U );
         }
         else
         {
            // request buffer
            (void) memset( m_oemBufferReq, 0, static_cast<size_t>( 4U ) );
            // response buffer
            (void) memset( m_oemBufferResp, 0, static_cast<size_t>( 4U ) );
         }
         uint8_t tempAuth { static_cast<uint8_t>( DOIP_RA_STATUS_AUTH_SUCCESS ) };

         if( m_connection_p->isAuthorizationRequired() )
         {
            tempAuth = static_cast<uint8_t>( m_status & DOIP_RA_STATUS_AUTH_MASK );

            // ask for authentication
            if( ( DOIP_RA_STATUS_AUTH_NOT_CHECKED == tempAuth ) || ( DOIP_RA_STATUS_AUTH_PENDING == tempAuth ) )
            {
               vCheckRoutingAuthentication( m_receivedMessage.getTesterAddress(), m_receivedMessage.getActivationType() );
            }
            // update temp variable
            tempAuth = static_cast<uint8_t>( m_status & DOIP_RA_STATUS_AUTH_MASK );
         }

         bool const isConfirmationRequired { m_connection_p->isConfirmationRequired() };
         uint8_t    tempConf { static_cast<uint8_t>( DOIP_RA_STATUS_CONF_SUCCESS ) };

         if( isConfirmationRequired )
         {
            tempConf = ( m_status & DOIP_RA_STATUS_CONF_MASK );
         }

         if( isConfirmationRequired && ( DOIP_RA_STATUS_AUTH_SUCCESS == tempAuth ) )
         {
            //ask for confirmation
            if( ( DOIP_RA_STATUS_CONF_NOT_CHECKED == tempConf ) || ( DOIP_RA_STATUS_CONF_PENDING == tempConf ) )
            {
               m_connection_p->vCheckRoutingConfirmation( m_receivedMessage.getTesterAddress(), m_receivedMessage.getActivationType() );
            }
            //update temp variable
            tempConf = static_cast<uint8_t>( m_status & DOIP_RA_STATUS_CONF_MASK );
         }

         if( DOIP_RA_STATUS_AUTH_FAILED == tempAuth )
         {
            //no routing activation
            //response code 0x04 DOIP_RA_RESPCODE_AUTH_FAILED
            //route not active
            //route registered

            DIA_TR_INF( "authentication failed" );

            vSetRoutingActivationStatus( false, true, m_receivedMessage.getTesterAddress(), m_receivedMessage.getActivationType() );
            m_connection_p->vRoutingActivationPrepareResponse( DOIP_RA_RESPCODE_AUTH_FAILED, m_oemBufferResp );
         }
         else if( DOIP_RA_STATUS_CONF_FAILED == tempConf )
         {
            //no routing activation
            //response code 0x05 DOIP_RA_RESPCODE_CONF_FAILED
            //route not active
            //route not registered
            //close socket -> handled in DoIP_HandleRoutingActivationRespAfterTransmission

            DIA_TR_INF( "confirmation failed" );

            vSetRoutingActivationStatus( false, false, m_receivedMessage.getTesterAddress(), m_receivedMessage.getActivationType() );
            m_connection_p->vRoutingActivationPrepareResponse( DOIP_RA_RESPCODE_CONF_FAILED, m_oemBufferResp );
         }
         else if( ( DOIP_RA_STATUS_AUTH_PENDING == tempAuth ) || ( DOIP_RA_STATUS_CONF_PENDING == tempConf ) )
         {
            //routing activation is still pending
            //response code 0x11 DOIP_RA_RESPCODE_CONF_PENDING
            //route not active
            //route registered

            vSetRoutingActivationStatus( false, true, m_receivedMessage.getTesterAddress(), m_receivedMessage.getActivationType() );
            m_connection_p->vRoutingActivationPrepareResponse( DOIP_RA_RESPCODE_CONF_PENDING, m_oemBufferResp );
         }
         else if( ( DOIP_RA_STATUS_AUTH_SUCCESS == tempAuth ) && ( DOIP_RA_STATUS_CONF_SUCCESS == tempConf ) )
         {
            //routing activation successful
            //response code 0x10
            //route active
            //route registered

            DIA_TR_INF( "activation successful" );

            vSetRoutingActivationStatus( true, true, m_receivedMessage.getTesterAddress(), m_receivedMessage.getActivationType() );
            m_connection_p->vRoutingActivationPrepareResponse( DOIP_RA_RESPCODE_SUCCESS, m_oemBufferResp );
         }
         else
         {
            //should never be reached
         }
      }
   }
}

// ------------------------------------------------------------------------------------------------

void DoIP_RoutingActivationStatemachine::vFsmRoutingActivationPollResults( void* )
{
   bool const isAuthorizationRequired { m_connection_p->isAuthorizationRequired() };
   uint8_t    tempAuth { DOIP_RA_STATUS_AUTH_SUCCESS };

   if( isAuthorizationRequired )
   {
      tempAuth = static_cast<uint8_t>( m_status & DOIP_RA_STATUS_AUTH_MASK );
   }

   bool const isConfirmationRequired { m_connection_p->isConfirmationRequired() };
   uint8_t    tempConf { DOIP_RA_STATUS_CONF_SUCCESS };

   if( isConfirmationRequired )
   {
      tempConf = static_cast<uint8_t>( m_status & DOIP_RA_STATUS_CONF_MASK );
   }
   else
   {
      setRAConfirmationStatus( DOIP_RA_STATUS_CONF_SUCCESS );
   }

   if( DOIP_RA_STATUS_AUTH_PENDING == tempAuth )
   {
      vCheckRoutingAuthentication( m_testerAddress, m_type );
      tempAuth = static_cast<uint8_t>( m_status & DOIP_RA_STATUS_AUTH_MASK );
   }

   if( isConfirmationRequired && ( DOIP_RA_STATUS_AUTH_SUCCESS == tempAuth ) )
   {
      if( m_connection_p->bIsRoutingActivationTypeSupported( m_type ) )     // possible that it has not yet been checked
      {
         if( ( DOIP_RA_STATUS_CONF_NOT_CHECKED == tempConf ) || ( DOIP_RA_STATUS_CONF_PENDING == tempConf ) )
         {
            m_connection_p->vCheckRoutingConfirmation( m_testerAddress, m_type );
         }
      }
      else
      {
         setRAConfirmationStatus( DOIP_RA_STATUS_CONF_SUCCESS );
      }
      tempConf = static_cast<uint8_t>( m_status & DOIP_RA_STATUS_CONF_MASK );
   }

   if( DOIP_RA_STATUS_AUTH_FAILED == tempAuth )
   {
      // no routing activation
      // response code 0x04 DOIP_RA_RESPCODE_AUTH_FAILED
      // route not active
      // route registered

      DIA_TR_INF( "authentication failed" );

      updateRAStatus( false, true );
      m_connection_p->vRoutingActivationPrepareResponse( DOIP_RA_RESPCODE_AUTH_FAILED, m_oemBufferResp );
   }
   else if( tempConf == DOIP_RA_STATUS_CONF_FAILED )
   {
      // no routing activation
      // response code 0x05 DOIP_RA_RESPCODE_CONF_FAILED
      // route not active
      // route not registered
      // close socket -> handled in DoIP_HandleRoutingActivationRespAfterTransmission

      DIA_TR_INF( "confirmation failed" );

      updateRAStatus( false, false );
      m_connection_p->vRoutingActivationPrepareResponse( DOIP_RA_RESPCODE_CONF_FAILED, m_oemBufferResp );
   }
   else if( ( tempAuth == DOIP_RA_STATUS_AUTH_SUCCESS ) && ( tempConf == DOIP_RA_STATUS_CONF_SUCCESS ) )
   {
      // routing activation successful
      // response code 0x10
      // route active
      // route registered

      DIA_TR_INF( "activation successful" );

      updateRAStatus( true, true );
      m_connection_p->vRoutingActivationPrepareResponse( DOIP_RA_RESPCODE_SUCCESS, m_oemBufferResp );
   }
   else
   {
      // can be reached by pending
   }
}

void DoIP_RoutingActivationStatemachine::vCheckRoutingAuthentication( uint16_t f_sourceAddr, uint8_t f_activationType )
{
   DIA_TR_SCOPE();

   uint8_t tempAuth { static_cast<uint8_t>( m_status & DOIP_RA_STATUS_AUTH_MASK ) };

   if( DOIP_RA_STATUS_AUTH_NOT_CHECKED == tempAuth )
   {
      setRAAuthenticationStatus( DOIP_RA_STATUS_AUTH_PENDING );

      std::map<uint8_t, DoIP_RoutingActivationCfg>::const_iterator config = m_connection_p->getActiveTesterCfg().getTesterCfg().oRouteActCfg.find( f_activationType );

      if( config != m_connection_p->getActiveTesterCfg().getTesterCfg().oRouteActCfg.end() )
      {
         if( config->second.bAuthRequ )
         {
            if( nullptr != m_connection_p->getDoIPServer() )
            {
               // extend the inactivity timeout for application response
               m_connection_p->vSetInitialInactivity();

               DIA_TR_INF( "asking application" );
               m_connection_p->getDoIPServer()->vRoutingActivationAuthenticationReq( f_sourceAddr, f_activationType, m_oemBufferReq );
            }
            else
            {
               DIA_TR_INF( "no application present" );
               routingActivationAuthenticationResp( false, m_oemBufferReq );
            }
         }
         else
         {
            DIA_TR_INF( "no authentication required" );
            // there is no authentification required -> accept it
            routingActivationAuthenticationResp( true, m_oemBufferReq );
         }
      }
   }
}

/// @brief Set the routing activation status of RoutingActivation statemachine
/// @param f_active
/// @param f_registered
/// @param f_sourceAddr
/// @param f_activationType
/// \todo Check if this method could be moved to RoutingActivationStatemachine
void DoIP_RoutingActivationStatemachine::vSetRoutingActivationStatus( bool f_active, bool f_registered, uint16_t f_sourceAddr, uint8_t f_activationType )
{
   m_status &= static_cast<uint8_t>( ~( DOIP_RA_STATUS_ROUTE_REG_MASK | DOIP_RA_STATUS_ROUTE_ACTIVE_MASK ) );

   if( f_active )
   {
      m_status |= DOIP_RA_STATUS_ROUTE_ACTIVE;
   }
   else
   {
      m_status |= DOIP_RA_STATUS_ROUTE_NOT_ACTIVE;
   }

   if( f_registered )
   {
      m_status       |= DOIP_RA_STATUS_ROUTE_REGISTERED;
      m_testerAddress = f_sourceAddr;
      m_type          = f_activationType;

      if( m_connection_p->getActiveTesterCfg().isValid() )
      {
         m_connection_p->resetActiveRouteCfg();
         std::map<uint8_t, DoIP_RoutingActivationCfg>::const_iterator iter =
            m_connection_p->getActiveTesterCfg().getTesterCfg().oRouteActCfg.find( m_type );

         if( iter != m_connection_p->getActiveTesterCfg().getTesterCfg().oRouteActCfg.end() )
         {
            m_connection_p->setActiveRouteCfg( iter->first, iter->second );
         }
      }
   }
   else
   {
      m_status |= DOIP_RA_STATUS_ROUTE_NOT_REG;
   }
}

} // namespace doip

} // namespace dia
