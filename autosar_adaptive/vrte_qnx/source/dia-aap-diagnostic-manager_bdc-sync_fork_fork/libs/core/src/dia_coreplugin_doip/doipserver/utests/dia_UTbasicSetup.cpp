/*!
 * \file
 *
 * \brief      comon basics for unit test of doip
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

// 3rd library headers
#include "gtest/gtest.h"

// \todo Substitute this ugly hack which is necessary for DoIP UTs by i.e. adapter classes
#define private     public
#define protected   public
#include "dia_utUtils.h"
#include "dia_UTbasicSetup.h"
#include "dia_DoIPFeatureToggle.h"
#undef private
#undef protected


// C++ standard library headers
// -

namespace dia {

namespace doip {

const std::vector<uint8_t> BasicSetup::s_defaultUserDataReq { 0x01U, 0x02U, 0x03U, 0x04U, 0x05U };

BasicSetup::BasicSetup()
{
   DIA_TR_SCOPE();

   m_targetAddress                  = 0x0747U;                               // our server
   m_testerAddress                  = 0x0767U;                               // the only configured tester
   m_routeId                        = DOIP_ROUTING_ACTIVATION_TYPE_DEFAULT;  // the only configured route
   m_busNumber                      = 1U;
   m_port                           = 1U;
   m_ethDeviceName                  = "ethDummy";
   m_localAddr                      = 0U;
   m_aliveCheckResponseTimeout      = 500U;
   m_generalInactivityTime          = 300000U;
   m_initialInactivityTime          = 2000U;
   m_initialVehicleAnnouncementTime = 100U;
   m_tcpBufferSize                  = s_defaultTcpBufferSize;
   m_tcpMaxMessageSize              = s_defaultTcpMaxMessageSize;
   m_udpBufferSize                  = 128U;
   m_vehicleAnnouncementInterval    = 500U;
   m_vehicleAnnouncementRepetition  = 3U;
   DoIP_TesterCfg testerCfg;

   testerCfg.numEchoBytesDiagAckNack = 0U;                        // no bytes of diagnosicMessage are copied to diagnosticAck
   DoIP_RoutingActivationTarget routingActivationTarget;

   routingActivationTarget.type           = DOIP_LOCAL;      // target is local, no gateway needed
   routingActivationTarget.targetSA       = m_targetAddress; // our address
   routingActivationTarget.targetBaseAddr = 0U;              // not used
   routingActivationTarget.targetAddrExt  = 0U;              // not used
   routingActivationTarget.busNumber      = m_busNumber;
   DoIP_RoutingActivationCfg routingActivationCfg;

   routingActivationCfg.bAuthRequ = false;                              // no authentication needed for route
   routingActivationCfg.targetCfg.push_back( routingActivationTarget ); // list of targets and aAuthRequest for a route
   testerCfg.oRouteActCfg[m_routeId] = routingActivationCfg;            // assign config to routeNumber 2
   m_testerCfgsMap[m_testerAddress]  = testerCfg;                       // assign route-config tester with address testerAddr
   m_protocol_p                      = nullptr;
   m_socket_p                        = new Mock_DoIP_Socket();
   m_ethernetBus_p                   = new Mock_tclEthernetBus( m_busNumber, m_ethDeviceName );
   m_mockDoiPServer_p                = new Mock_DoIP_Server( m_ethernetBus_p, m_targetAddress, (const char*) m_vinArray, 17U );
   m_connection_p                    = nullptr;
   m_doipHeaderStart.clear();
   ut::addU8( m_DOIP_PROTOCOL_VERSION, m_doipHeaderStart );
   ut::addU8( m_DOIP_PROTOCOL_VERSION_INV, m_doipHeaderStart );
   m_readReturn.m_valid = false;
   m_sendReturns.clear();
   m_userDataReq.clear();
   m_userDataRsp.clear();

   m_channel                = nullptr;
   m_tcpRcvThreadName       = "DoIP@TCP";
   m_tcpRcvThread_p         = new Mock_DoIP_Thread;
   m_tcpServerThreadName    = "DoIP@TCPServer";
   m_tcpServerThread        = new Mock_DoIP_Thread;
   m_udpServerThreadName    = "DoIP@UDP";
   m_udpServerThread        = new Mock_DoIP_Thread;
   m_udpBroadcastThreadName = "DoIP@UDP_bcast";
   m_udpBroadcastThread     = new Mock_DoIP_Thread;
}

void BasicSetup::init()
{
   DIA_TR_SCOPE();
   DoIP_Protocol::setEnableCommunication( true );

   m_userDataReq = std::vector<uint8_t>{ 0x01U, 0x02U, 0x03U, 0x04U };
   m_userDataRsp = std::vector<uint8_t>{ 0x08U, 0x07U, 0x06U, 0x05U, 0x04U, 0x03U };
   resetFakeReadCurIndex();
}

void BasicSetup::setAuthRequTrue()
{
   DIA_TR_SCOPE();
   m_testerCfgsMap[m_testerAddress].oRouteActCfg[m_routeId].bAuthRequ = true;
}

void BasicSetup::deinit()
{
   DIA_TR_SCOPE();
   m_socket_p = nullptr;

   if( m_connection_p )
   {
      //                  EXPECT_CALL(*socket, close()).WillRepeatedly(Return(true));
      delete m_connection_p;
      m_connection_p = nullptr;
   }

   DoIP_Protocol::setEnableCommunication( FeatureToggle::FEATURE_DOIP_AUTO_START );

   if( m_protocol_p )
   {
      delete m_protocol_p;
      m_protocol_p = nullptr;
   }

   if( m_ethernetBus_p )
   {
      delete m_ethernetBus_p;
      m_ethernetBus_p = nullptr;
   }

   if( m_tcpServerThread )
   {
      delete m_tcpServerThread;
      m_tcpServerThread = nullptr;
   }

   m_readReturn.m_valid = false;
   m_sendReturns.clear();
}

int BasicSetup::fakeRead( void* f_buffer, size_t f_numBytesRequested )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "f_numBytesRequested=%u", (uint32_t) f_numBytesRequested );
   EXPECT_EQ( true, m_readReturn.m_valid );

   if( !m_readReturn.m_valid )
   {
      return -1;
   }
   DIA_TR_INF( "START requested m_requestLen=%u m_responseLen=%u  m_res=%i dataLen=%u",
               (uint32_t) m_readReturn.m_requestLen, (uint32_t) m_readReturn.m_responseLen, (int32_t) m_readReturn.m_res, (uint32_t) m_readReturn.m_doIpBytes_p->getLen() );

   uint32_t numBytesToCopy { 0U };

   if( ( m_readReturn.m_res > 0U ) && ( nullptr != m_readReturn.m_doIpBytes_p ) )
   {
      std::vector<uint8_t> tempVector;
      uint32_t             numBytesTotal { m_readReturn.m_doIpBytes_p->serialize( tempVector ) };

      if( ( fakeReadCurIndex + f_numBytesRequested ) <= numBytesTotal )
      {
         numBytesToCopy = static_cast<uint32_t>( f_numBytesRequested );
      }
      else
      {
         if( numBytesTotal >= fakeReadCurIndex )
         {
            numBytesToCopy = numBytesTotal - fakeReadCurIndex;
         }
         else
         {
            // no more data
            numBytesToCopy = 0U;

            return -1;
         }
      }

      if( numBytesToCopy > 0U )
      {
         memcpy( f_buffer, &( tempVector[fakeReadCurIndex] ), numBytesToCopy );

         fakeReadCurIndex += numBytesToCopy;
      }
   }

   return static_cast<int>( numBytesToCopy );
}

int BasicSetup::fakeSend( void const* f_buffer, size_t f_len )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "START requested f_len=%u m_sendReturns.size()=%u", static_cast<uint32_t>( f_len ), static_cast<uint32_t>( m_sendReturns.size() ) );
   EXPECT_NE( 0U, static_cast<uint32_t>( m_sendReturns.size() ) );

   if( m_sendReturns.empty() )
   {
      DIA_TR_INF( "ERROR list empty" );

      return -1;
   }

   SocketReturn* sendReturn_p { m_sendReturns.front() };

   DIA_TR_INF( "sendReturn_p=%p", sendReturn_p );
   m_sendReturns.pop_front();
   std::vector<uint8_t> tempVector;
   DoipHeader           wantDoipHeader;

   if( nullptr == sendReturn_p )
   {
      DIA_TR_INF( "sendReturn_p is nullptr" );

      return -1;
   }

   if( nullptr == sendReturn_p->m_doIpBytes_p )
   {
      DIA_TR_INF( "sendReturn_p->m_doIpBytes_p is nullptr" );

      return -1;
   }

   wantDoipHeader.m_payloadType   = sendReturn_p->m_doIpBytes_p->getPayloadType();
   wantDoipHeader.m_payloadLength = sendReturn_p->m_doIpBytes_p->getLen();

   DoipBytes* wantDoipBytes_p { &wantDoipHeader };

   wantDoipBytes_p->serialize( tempVector );

   if( !ut::checkBuff( "fakeSend: check DoipHeader", 8, std::min( (uint32_t) 8U, (uint32_t) f_len ), &tempVector[0], (uint8_t*) f_buffer ) )
   {
      DIA_TR_INF( "END return -1 (DoipHeader wrong failed)" );

      return -1;
   }

   tempVector.clear();
   sendReturn_p->m_doIpBytes_p->serialize( tempVector );

   if( !ut::checkBuff( "fakeSend: check Payload", sendReturn_p->m_doIpBytes_p->getLen(), ( static_cast<uint32_t>( f_len ) - 8U ), &tempVector[0], (uint8_t*) f_buffer + 8U ) )
   {
      DIA_TR_INF( "END return -1 (payload wrong failed)" );

      return -1;
   }

   // m_res does not include 8 bytes of doip-header ...
   if( sendReturn_p->m_res == ( static_cast<uint32_t>( f_len ) - 8U ) )
   {
      DIA_TR_INF( "END return f_len==%u", (uint32_t) sendReturn_p->m_res );

      return static_cast<int>( f_len );
   }
   DIA_TR_INF( "END return m_res=%u", static_cast<uint32_t>( sendReturn_p->m_res ) );

   return (int) sendReturn_p->m_res;
}

DoIP_ActiveTesterCfg BasicSetup::fakeGetTesterConfig( uint16_t u16TesterAddr )
{
   std::map<uint16_t, DoIP_TesterCfg>::iterator iter = m_testerCfgsMap.find( u16TesterAddr );

   if( iter == m_testerCfgsMap.end() )
   {
      return DoIP_ActiveTesterCfg();
   }

   return DoIP_ActiveTesterCfg( iter->first, iter->second, true );
}

void BasicSetup::fakeRxIndication( uint8_t au8Data[], uint32_t u32Len )
{
   DIA_TR_SCOPE();
   ut::checkBuff( "check Data", (uint32_t) m_userDataReq.size(), u32Len, &m_userDataReq[0], au8Data );
}

} // namespace doip

} // namespace dia
