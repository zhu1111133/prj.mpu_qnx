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
#ifndef UT_BASIC_SETUP_H
#define UT_BASIC_SETUP_H

#include <dia_DoIP.h>
#include "mocks/mock_DoIP_Protocol.h"
#include "mocks/mock_DoIP_Server.h"
#include "mocks/mock_DoIP_Factory.h"
#include "mocks/mock_DoIP_Channel.h"
#include "mocks/mock_DoIP_Connection.h"
#include "mocks/mock_DoIP_EthernetBus.h"
#include "mocks/mock_DoIP_Socket.h"
#include "mocks/mock_DoIP_Thread.h"

#include "dia_utUtils.h"

namespace dia {

namespace doip {

class BasicSetup
{
public:
   BasicSetup();

   virtual ~BasicSetup()
   {
   }

   void init();

   void deinit();

   void setAuthRequTrue();


   int fakeRead( void* buf, size_t len );

   uint32_t fakeReadCurIndex { 0U };

   void resetFakeReadCurIndex()
   {
      fakeReadCurIndex = 0U;
   }

   int fakeSend( void const* buf, size_t len );

   DoIP_ActiveTesterCfg fakeGetTesterConfig( uint16_t u16TesterAddr );
   void fakeRxIndication( uint8_t au8Data[], uint32_t u32Len );

   uint8_t                            m_busNumber { 0U };
   DoIPLocalCfg                       m_localCfg;
   uint16_t                           m_localAddr { 0U };
   uint32_t                           m_aliveCheckResponseTimeout { 0U };
   uint32_t                           m_generalInactivityTime { 0U };
   uint32_t                           m_initialInactivityTime { 0U };
   uint32_t                           m_initialVehicleAnnouncementTime { 0U };
   uint32_t                           m_tcpBufferSize { 0U };
   uint32_t                           m_udpBufferSize { 0U };
   uint32_t                           m_vehicleAnnouncementInterval { 0U };
   uint8_t                            m_vehicleAnnouncementRepetition { 0U };
   const char*                        m_ethDeviceName { "BLA" };
   uint8_t                            m_vinArray[17U] = { 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U, 0x07U, 0x08U, 0x09U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U, 0x07U, 0x08U };
   uint16_t                           m_targetAddress { 0U }; // our server
   uint8_t                            m_udpBuffer[100U];
   uint16_t                           m_testerAddress { 0U }; // the only configured tester
   uint8_t                            m_routeId { 0U };       // the only configured route
   std::map<uint16_t, DoIP_TesterCfg> m_testerCfgsMap;
   Mock_tclEthernetBus*               m_ethernetBus_p { nullptr };
   Mock_DoIP_Server*                  m_mockDoiPServer_p { nullptr };
   Mock_DoIP_Socket*                  m_socket_p { nullptr };
   Mock_DoIP_Factory                  m_factory;
   Mock_DoIP_Protocol*                m_protocol_p { nullptr };
   std::string                        m_tcpRcvThreadName { "" };
   Mock_DoIP_Thread*                  m_tcpRcvThread_p { nullptr };

   std::string       m_tcpServerThreadName { "" };
   Mock_DoIP_Thread* m_tcpServerThread { nullptr };

   std::string       m_udpServerThreadName { "" };
   Mock_DoIP_Thread* m_udpServerThread { nullptr };

   std::string       m_udpBroadcastThreadName { "" };
   Mock_DoIP_Thread* m_udpBroadcastThread { nullptr };

   DoIP_Connection*         m_connection_p { nullptr };
   uint16_t                 m_port { 0U };
   SocketReturn             m_readReturn;
   std::list<SocketReturn*> m_sendReturns;
   std::vector<uint8_t>     m_doipHeaderStart;
   const uint8_t            m_DOIP_PROTOCOL_VERSION { 2U };
   const uint8_t            m_DOIP_PROTOCOL_VERSION_INV { 0xFDU };
   Mock_DoIP_Channel*       m_channel { nullptr };

   std::vector<uint8_t> m_userDataRsp;

   void setUserDataRequest( std::vector<uint8_t> const f_newVector )
   {
      m_userDataReq = f_newVector;
   }

protected:
   static constexpr uint32_t         s_defaultTcpBufferSize { 131072U };
   static constexpr uint32_t         s_defaultTcpMaxMessageSize { 1048596U };
   static const std::vector<uint8_t> s_defaultUserDataReq;

   std::vector<uint8_t> m_userDataReq;
   uint32_t             m_tcpMaxMessageSize { 0U };
};

} // namespace doip

} // namespace dia

#endif
