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
 * \copyright  (c) 2017 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include "DoIP_DoIPServerBase.h"
#include "DoIP_ServerUtils.h"
#include "DoIP_Protocol.h"
#include "DoIP_Connection.h"
#include "DoIP_Socket.h"
#include "DoIP_Factory.h"
#include "DoIP_Lock.h"
#include "DoIP_IThread.h"
#include "doipcommon/DoIP_RoutingActivation.h"

#include <dia_Tracelogger.h>
#include <dia_ThreadMonitor.h>
#include <dia_Profiler.h>
#include <dia_Logger.h>

// 3rd library headers

// C++ standard library headers
#include <ifaddrs.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <string.h>
#include <errno.h>

namespace dia {

namespace doip {

//#define LOOPBACKSUPPORT_ENABLED
//#define LOOPBACKDISCOVERYPORT_DISABLED

constexpr uint8_t validProtocolVersion1 { 0x02U };
constexpr uint8_t validProtocolVersion2 { 0x03U };

const DoIP_TesterCfg            DoIP_ActiveTesterCfg::mDefaultTesterCfg;
const DoIP_RoutingActivationCfg DoIP_ActiveRouteCfg::mDefaultRoutingActivationCfg;

uint8_t DoIP_Protocol::m_doIpProtocolVersion { 0xFFU };
uint8_t DoIP_Protocol::m_doIpProtocolVersionInv { 0x00U };

DoIP_Protocol::DoIP_Protocol( DoIP_Factory& oDoIPFactory, tclEthernetBus& oBus, DoIPLocalCfg const& localCfg )
   : cu16NodeAddress( localCfg.localTargetSA ),
     m_vehicleAnnouncementInterval( localCfg.vehicleAnnouncementInterval ),
     m_generalInactivityTime( localCfg.generalInactivityTime ),
     m_initialInactivityTime( localCfg.initialInactivityTime ),
     m_aliveCheckResponseTimeout( localCfg.aliveCheckResponseTimeout ),
     m_vehicleAnnouncementRepetition( localCfg.vehicle_Announcement_Repetition ),
     m_tcpBufferSize( localCfg.tcpBufferSize ),
     m_tcpMaxRequestSize( localCfg.tcpMaxRequestSize ),
     m_udpBufferSize( localCfg.udpBufferSize ),
     m_initialVehicleAnnouncementTime( localCfg.initialVehicleAnnouncementTime ),
     oEthBus( oBus ),
     oFactory( oDoIPFactory ),
     poDoIP_Server( NULL ),
     DoIPConfig( localCfg ),
     iSocket_UDP( new DoIP_Socket ),
     iSocket_UDP_bcast( new DoIP_Socket ),
     iSocket_TCP_Server( new DoIP_Socket ),
     pTCPServerThread( nullptr ),
     pUDPReadThread( nullptr ),
     pUDPBroadcastThread( nullptr ),
     mEventThread( oBus.getLock(), "DoIp@Events", TCPSOCKET_SERVER_STACKSIZE ),
     mTimerManager( oBus.getLock(), mEventThread, oDoIPFactory.createTimer() ),
     mTimerVehicleAnnouncement( "TimerVehicleAnnouncement", mTimerManager, *this ),
     mTimerCheckIP( "TimerCheckIP", mTimerManager, *this ),
     mEventConnectionDead( *this ),
     m_EthernetNameParent(localCfg.ethernetNameParent),
     m_EthernetInterface(localCfg.ethInterfaceName)
{
   DIA_TR_SCOPE();

   if( ( validProtocolVersion1 == localCfg.doIpProtocolVersion ) || ( validProtocolVersion2 == localCfg.doIpProtocolVersion ) )
   {
      DIA_TR_INF( " Configured Protocol Version = %u", localCfg.doIpProtocolVersion );
      m_doIpProtocolVersion = localCfg.doIpProtocolVersion;
   }
   else
   {
      DIA_TR_INF( "Wrong Configured Protocol Version = %u, using default Version = %u", localCfg.doIpProtocolVersion, validProtocolVersion2 );
      m_doIpProtocolVersion = validProtocolVersion2;
   }

   m_doIpProtocolVersionInv = static_cast<uint8_t>( ~static_cast<uint8_t>( m_doIpProtocolVersion ) );

   DOIP_ASSERT( nullptr != iSocket_UDP );
   DOIP_ASSERT( nullptr != iSocket_UDP_bcast );
   DOIP_ASSERT( nullptr != iSocket_TCP_Server );

   memset( &IPv4, 0, sizeof( sockaddr_in ) );
   memset( &IPv4_bcast, 0, sizeof( sockaddr_in ) );
   memset( &IPv6, 0, sizeof( sockaddr_in6 ) );

   // UDP
   udpState                = DOIP_UDP_IDLE;
   DoIPUDPDiscoveryCounter = 0;

   sockaddr_in sockaddrIn {};

   for( uint16_t queueIdx = 0; queueIdx < DOIP_CFG_MaxUDPQueueSize; queueIdx++ )
   {
      arUDPQueue[queueIdx].udpQueueState = DOIP_UDP_DATA_EMPTY;
      arUDPQueue[queueIdx].buffer        = new uint8_t [m_tcpBufferSize];
      arUDPQueue[queueIdx].remoteAddr    = sockaddrIn;
   }
   mEventThread.start();
   mTimerCheckIP.start( cu32IPCheckInterval, cu32IPCheckInterval );
}

void DoIP_Protocol::shutdown()
{
   DIA_TR_SCOPE();
   vConnectionCloseAll();
}

DoIP_Protocol::~DoIP_Protocol()
{
   DIA_TR_SCOPE();
}

// ----------------------------------------------------------------------------------------------------------------- //

void DoIP_Protocol::vTraceStackDump() const
{
   DIA_TR_INF( "\t\tDoIP: port=%u addr=0x%02X conns=%lu",
               DoIPConfig.getPortNumber(),
               cu16NodeAddress, oDoIP_Connections.size() );
   DoIPConfig.vTrace();

   for( std::list<DoIP_Connection*>::const_iterator conn = oDoIP_Connections.begin(); conn != oDoIP_Connections.end(); conn++ )
   {
      ( *conn )->vTraceStackDump();
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

DoIP_TesterCfg* DoIP_Protocol::poAddTesterCfg( uint16_t u16TesterAddr, uint16_t u16NumBytesAckNack, uint8_t u8Priority )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "tester=0x%02X numbytesacknack=%u priority=%u", u16TesterAddr, u16NumBytesAckNack, u8Priority );

   DoIPConfig.oTesters.emplace( std::piecewise_construct,
                                std::forward_as_tuple( u16TesterAddr ),
                                std::forward_as_tuple( u16NumBytesAckNack, u8Priority ) );

   return &DoIPConfig.oTesters.find( u16TesterAddr )->second;
}

DoIP_ActiveTesterCfg DoIP_Protocol::rGetTesterCfg( uint16_t u16TesterAddr )
{
   std::map<uint16_t, DoIP_TesterCfg>::iterator iter = DoIPConfig.oTesters.find( u16TesterAddr );

   if( iter == DoIPConfig.oTesters.end() )
   {
      return DoIP_ActiveTesterCfg( );
   }

   return DoIP_ActiveTesterCfg( iter->first, iter->second, true );
}

void DoIP_Protocol::vGetEIDGID( uint8_t* au8EID, uint8_t* au8GID ) const
{
   // TODO: Values are not changed if config does not contain valid values. Is this ok or should we deliver default values?
   if( !DoIPConfig.bFillEID( au8EID ) &&
       oEthBus.bHasValidMacAddress() )
   {
      /* MAC shall be used as EID */
      memcpy( au8EID, oEthBus.pu8GetMacAddress(), 6 );
   }

   (void) DoIPConfig.bFillGID( au8GID );
}

void DoIP_Protocol::vSetVIN( uint8_t const acVIN[], uint8_t u8VINlen )
{
   DoIPConfig.vSetVIN( acVIN, u8VINlen );
}

bool DoIP_Protocol::isConfirmationRequired() const
{
   return DoIPConfig.isConfirmationRequired();
}

bool DoIP_Protocol::isAuthorizationRequired() const
{
   return DoIPConfig.isAuthorizationRequired();
}

bool DoIP_Protocol::useOemSpecificRoutingActRespBytes() const
{
   return DoIPConfig.useOemSpecificRoutingActRespBytes();
}

bool DoIP_Protocol::useGIDVINStatusByte() const
{
   return DoIPConfig.useGIDVINStatusByte();
}

uint32_t DoIP_Protocol::getAliveCheckResponseTimeout() const
{
   return m_aliveCheckResponseTimeout;
}

uint32_t DoIP_Protocol::getGeneralInactivityTime() const
{
   return m_generalInactivityTime;
}

uint32_t DoIP_Protocol::getInitialInactivityTime() const
{
   return m_initialInactivityTime;
}

uint32_t DoIP_Protocol::getTCPBufferSize() const
{
   return m_tcpBufferSize;
}

uint32_t DoIP_Protocol::getTCPMaxRequestSize() const
{
   return m_tcpMaxRequestSize;
}

bool DoIP_Protocol::bRegister( DoIPServerBase* poServer )
{
   if( poDoIP_Server == NULL && poServer->cu16LocalAddr == cu16NodeAddress )
   {
      poDoIP_Server = poServer;

      return true;
   }

   return false;
}

bool DoIP_Protocol::bRemove( DoIPServerBase* poServer )
{
   if( poDoIP_Server == poServer )
   {
      poDoIP_Server = NULL;

      return true;
   }

   return false;
}

DoIPServerBase* DoIP_Protocol::poGetDoIPServer()
{
   return poDoIP_Server;
}

void DoIP_Protocol::vStartServers()
{
   /* Open TCP and UDP Connection */
   if( ( nullptr != iSocket_UDP ) && ( iSocket_UDP->getFd() == -1 ) )
   {
      vStartUDPServer();
   }

   if( ( nullptr != iSocket_UDP_bcast ) && ( iSocket_UDP_bcast->getFd() == -1 ) )
   {
      vStartUDPBroadcastServer(); // an additional socket for incoming broadcasts is required - Linux requires separate instances
   }

   if( ( nullptr != iSocket_TCP_Server ) && ( iSocket_TCP_Server->getFd() == -1 ) )
   {
      vStartTCPServer();
   }
}

void DoIP_Protocol::vLocalIpAddrAssignmentChg( bool bConnected, sockaddr_in rIPv4, sockaddr_in rIPv4_bcast, sockaddr_in6 rIPv6 )
{
   if( !getLock().amIOwner() )
   {
      return;
   }

   {
      char addressBuffer[INET_ADDRSTRLEN] = "???";
      inet_ntop( AF_INET, &rIPv4.sin_addr, addressBuffer, INET_ADDRSTRLEN );
      char addressBufferBcast[INET_ADDRSTRLEN] = "!!!";
      inet_ntop( AF_INET, &rIPv4_bcast.sin_addr, addressBufferBcast, INET_ADDRSTRLEN );
      DIA_TR_WRN( "connected=%u IPv4=%s IPv4_bcast=%s",
                  bConnected, addressBuffer, addressBufferBcast );
   }

   if( bConnected )
   {
      this->IPv4       = rIPv4;
      this->IPv4_bcast = rIPv4_bcast;
      this->IPv6       = rIPv6;

      vStartServers();

      vOpenUDP();
      oEthBus.setEnableTickTimer( true );
   }
   else
   {
      oEthBus.setEnableTickTimer( false );
      vConnectionCloseAll();
   }
}

void DoIP_Protocol::vDeleteThread( DoIP_IThread*& doipThread )
{
   if( nullptr != doipThread )
   {
      doipThread->join();
      delete doipThread;
      doipThread = nullptr;
   }
}

void DoIP_Protocol::vConnectionCloseAll( void )
{
   DIA_TR_SCOPE();
   DoIP_LockScope lockScope( getLock() );

   DIA_TR_INF( "closing sockets" );
   // stop timer to control joining of threads from here
   vCloseUDP();

   DOIP_ASSERT_RETURN( iSocket_TCP_Server != nullptr );
   iSocket_TCP_Server->shutdown( SHUT_RDWR );
   iSocket_TCP_Server->close();

   DOIP_ASSERT_RETURN( iSocket_UDP != nullptr );
   iSocket_UDP->shutdown( SHUT_RDWR );
   iSocket_UDP->close();

   DOIP_ASSERT_RETURN( iSocket_UDP_bcast != nullptr );
   iSocket_UDP_bcast->shutdown( SHUT_RDWR );
   iSocket_UDP_bcast->close();

   DIA_TR_INF( "delete threads" );
   vDeleteThread( pTCPServerThread );
   vDeleteThread( pUDPReadThread );
   vDeleteThread( pUDPBroadcastThread );

   DIA_TR_INF( "request connections to close" );
   std::list<DoIP_Connection*>::iterator conn;
   {
      DoIP_LockScope lockScope( getLock() );

      for( conn = oDoIP_Connections.begin(); conn != oDoIP_Connections.end(); conn++ )
      {
         if( *conn != nullptr )
         {
            ( *conn )->vConnectionClose();
         }
      }
   }

   DIA_TR_INF( "joining tcp-threads of connections" );

   for( conn = oDoIP_Connections.begin(); conn != oDoIP_Connections.end(); conn = oDoIP_Connections.erase( conn ) )
   {
      if( *conn != nullptr )
      {
         ( *conn )->join();
         delete( *conn );

         *conn = nullptr;
      }
   }
}

void DoIP_Protocol::vOpenUDP()
{
   DIA_TR_SCOPE();
   /* At startup prepare socket for vehicle discovery message */
   udpState = DOIP_UDP_DISCOVERY;

   /* start the initial announcements now */
   DoIPUDPDiscoveryCounter = 1; // set to 1, because at end of this function the first VehicleAnnouncement message is sent
   mTimerVehicleAnnouncement.start( m_vehicleAnnouncementInterval, m_vehicleAnnouncementInterval );

   sendVehicleAnnouncementMsgOnAllNetworkDevices();
}

sockaddr_in DoIP_Protocol::getUdpBroadcastAddr()
{
   sockaddr_in broadcastAddr;

   memset( &broadcastAddr, 0, sizeof( sockaddr_in ) );
   broadcastAddr.sin_family      = AF_INET;
   broadcastAddr.sin_addr.s_addr = INADDR_BROADCAST;
   broadcastAddr.sin_port        = htons( DoIPConfig.getPortNumber() );

   return broadcastAddr;
}

void DoIP_Protocol::vCloseUDP()
{
   udpState = DOIP_UDP_IDLE;
   mTimerVehicleAnnouncement.stop();
}

void DoIP_Protocol::vHandleMessages()
{
   uint16_t payLoadType;

   /* Loop over all queue elements */
   for( uint8_t queueIdx = 0; queueIdx < DOIP_CFG_MaxUDPQueueSize; queueIdx++ )
   {
      /* Check if new message was received */
      if( arUDPQueue[queueIdx].udpQueueState == DOIP_UDP_DATA_RECEIVED )
      {
         /* Handle data in queue according to payload */
         memcpy( &payLoadType, &arUDPQueue[queueIdx].buffer[DOIP_MSG_POS_PAYLOAD_TYPE], DOIP_MSG_SIZE_PAYLOAD_TYPE );

         switch( payLoadType )
         {
            case DOIP_PAYLOAD_TYPE_VEHICLE_ID_REQ:
               vVehicleIdentification_HandleRequest( queueIdx );
               break;

            case DOIP_PAYLOAD_TYPE_VEHICLE_ID_EID_REQ:
               vVehicleIdentification_HandleEIDRequest( queueIdx );
               break;

            case DOIP_PAYLOAD_TYPE_VEHICLE_ID_VIN_REQ:
               vVehicleIdentification_HandleVINRequest( queueIdx );
               break;

            case DOIP_PAYLOAD_TYPE_ENTITY_STATUS_REQ:
               vEntityStatus_HandleRequest( queueIdx );
               break;

            case DOIP_PAYLOAD_TYPE_DIAG_POWERMODE_REQ:
               vPowermode_HandleRequest( queueIdx );
               break;

            default:
               break;
         }
      }

      /* Send message if ready */
      if( arUDPQueue[queueIdx].udpQueueState == DOIP_UDP_DATA_READY )
      {
         vSendMessage( queueIdx );
      }
   }
}

void DoIP_Protocol::vSendMessage( uint8_t queueIdx )
{
   DOIP_ASSERT_RETURN( iSocket_UDP != nullptr );
   uint32_t payLoadLength;

   DoIP_ServerUtils::vMemCopyWithEndianessConversion( &payLoadLength,
                                                      &arUDPQueue[queueIdx].buffer[DOIP_MSG_POS_PAYLOAD_LENGTH],
                                                      DOIP_MSG_SIZE_PAYLOAD_LENGTH );

   {
      char addressBuffer[INET_ADDRSTRLEN] = "???";
      inet_ntop( AF_INET, &arUDPQueue[queueIdx].remoteAddr.sin_addr, addressBuffer, INET_ADDRSTRLEN );
      DIA_TR_VRB( "Message[%s]: payloadlength=%u", addressBuffer, payLoadLength );
   }

   if( sendUdp( arUDPQueue[queueIdx].buffer, ( payLoadLength + DOIP_HEADER_SIZE ),
                arUDPQueue[queueIdx].remoteAddr ) )
   {
      /* Clear the queue*/
      arUDPQueue[queueIdx].udpQueueState = DOIP_UDP_DATA_EMPTY;
   }
}

bool DoIP_Protocol::sendUdp( uint8_t* buffer, uint32_t payLoadLength, sockaddr_in& remoteAddr )
{
   DIA_TR_SCOPE();
   bool res = false;

   if( buffer )
   {
      ssize_t const sockRes = iSocket_UDP->sendto( buffer,
                                                   payLoadLength,
                                                   0,
                                                   (sockaddr*) &remoteAddr,
                                                   sizeof( sockaddr_in ) );

      if( sockRes >= 0 )
      {
         res = true;
      }
      else
      {
         DIA_TR_INF( "iSocket_UDP->sendto() failed" );
      }
   }

   return res;
}

// deprecated
void DoIP_Protocol::setDoipHeader( uint16_t payloadType, uint32_t payloadLength, uint8_t* doipHeader )
{
   doipHeader[DOIP_MSG_POS_PROTOCOL_VERSION]     = m_doIpProtocolVersion;
   doipHeader[DOIP_MSG_POS_INV_PROTOCOL_VERSION] = m_doIpProtocolVersionInv;
   DoIP_ServerUtils::setU16( &doipHeader[DOIP_MSG_POS_PAYLOAD_TYPE], payloadType );
   DoIP_ServerUtils::setU32( &doipHeader[DOIP_MSG_POS_PAYLOAD_LENGTH], payloadLength );
}

void DoIP_Protocol::setDoipHeader( uint16_t payloadType, uint32_t payloadLength, DoIpBuffer& f_doipBuffer )
{
   f_doipBuffer.set( DOIP_MSG_POS_PROTOCOL_VERSION, m_doIpProtocolVersion );
   f_doipBuffer.set( DOIP_MSG_POS_INV_PROTOCOL_VERSION, m_doIpProtocolVersionInv );
   f_doipBuffer.setU16( DOIP_MSG_POS_PAYLOAD_TYPE, payloadType );
   f_doipBuffer.setU32( DOIP_MSG_POS_PAYLOAD_LENGTH, payloadLength );
}

void DoIP_Protocol::vEntityStatus_HandleRequest( uint8_t queueIdx )
{
   DIA_TR_SCOPE();

   setDoipHeader( DOIP_PAYLOAD_TYPE_ENTITY_STATUS_RESP, DOIP_PAYLOAD_LENGTH_ENTITY_STATUS_RESP, arUDPQueue[queueIdx].buffer );

   arUDPQueue[queueIdx].buffer[8]  = DOIP_CFG_NodeType;
   arUDPQueue[queueIdx].buffer[9]  = (uint8_t) std::min( (int) DoIPConfig.oTesters.size(), 255 );
   arUDPQueue[queueIdx].buffer[10] = (uint8_t) std::min( (int) oDoIP_Connections.size(), 255 );
   #if ( DOIP_CFG_EntityStatusMaxByteFieldUse != false )
   uint32_t maxSize = m_udpBufferSize;
   DoIP_ServerUtils::vMemCopyWithEndianessConversion( &arUDPQueue[queueIdx].buffer[11], &maxSize, 4 );
   #endif
   arUDPQueue[queueIdx].udpQueueState = DOIP_UDP_DATA_READY;
   vHandleMessages();

   {
      char addressBuffer[INET_ADDRSTRLEN] = "???";
      inet_ntop( AF_INET, &arUDPQueue[queueIdx].remoteAddr.sin_addr, addressBuffer, INET_ADDRSTRLEN );
      DIA_TR_INF( "remote=%s", addressBuffer );
   }
}

void DoIP_Protocol::vPowermode_HandleRequest( uint8_t queueIdx )
{
   DIA_TR_SCOPE();

   arUDPQueue[queueIdx].udpQueueState = DOIP_UDP_DATA_WAITING_POWER_MODE;

   {
      char addressBuffer[INET_ADDRSTRLEN] = "???";
      inet_ntop( AF_INET, &arUDPQueue[queueIdx].remoteAddr.sin_addr, addressBuffer, INET_ADDRSTRLEN );
      DIA_TR_INF( "remote=%s", addressBuffer );
   }

   if( poDoIP_Server != NULL )
   {
      // ask application how to respond
      poDoIP_Server->vPowerModeRequest();
      //vPowerModeResponse(DOIP_READY);
   }
   else
   {
      vPowerModeResponse( DOIP_NOT_SUPPORTED );
   }
}

void DoIP_Protocol::vPowerModeResponse( uint8_t powerState )
{
   DIA_TR_SCOPE();
   // this is PowerMode response from application
   uint8_t queueIdx;

   DIA_TR_INF( "powerState=%u", powerState );

   for( queueIdx = 0; queueIdx < DOIP_CFG_MaxUDPQueueSize; queueIdx++ )
   {
      if( arUDPQueue[queueIdx].udpQueueState == DOIP_UDP_DATA_WAITING_POWER_MODE )
      {
         setDoipHeader( DOIP_PAYLOAD_TYPE_DIAG_POWERMODE_RESP, DOIP_PAYLOAD_LENGTH_DIAG_POWERMODE_RESP, arUDPQueue[queueIdx].buffer );

         DoIP_ServerUtils::vMemCopyWithEndianessConversion( &arUDPQueue[queueIdx].buffer[8], &powerState, 1 );
         arUDPQueue[queueIdx].udpQueueState = DOIP_UDP_DATA_READY;
      }
   }
   vHandleMessages();
}

void DoIP_Protocol::vRoutingActivationAuthenticationResp( bool Authentified, uint8_t* AuthenticationResData )
{
   std::list<DoIP_Connection*>::iterator conn;

   for( conn = oDoIP_Connections.begin(); conn != oDoIP_Connections.end(); conn++ )
   {
      ( *conn )->vRoutingActivationAuthenticationResp( Authentified, AuthenticationResData );
   }
}

void DoIP_Protocol::vVehicleIdentification_HandleRequest( uint8_t queueIdx )
{
   DIA_TR_SCOPE();
   {
      char addressBuffer[INET_ADDRSTRLEN] = "???";
      inet_ntop( AF_INET, &arUDPQueue[queueIdx].remoteAddr.sin_addr, addressBuffer, INET_ADDRSTRLEN );
      DIA_TR_INF( "remote=%s", addressBuffer );
   }

   usleep( m_initialVehicleAnnouncementTime * 1000 ); // [ms]
   sendVehicleAnnouncementMsg( arUDPQueue[queueIdx].remoteAddr );
   arUDPQueue[queueIdx].udpQueueState = DOIP_UDP_DATA_EMPTY;
}

void DoIP_Protocol::vVehicleIdentification_HandleEIDRequest( uint8_t queueIdx )
{
   DIA_TR_SCOPE();
   {
      char addressBuffer[INET_ADDRSTRLEN] = "???";
      inet_ntop( AF_INET, &arUDPQueue[queueIdx].remoteAddr.sin_addr, addressBuffer, INET_ADDRSTRLEN );
      DIA_TR_INF( "remote=%s", addressBuffer );
   }

   uint8_t EID[6] { DOIP_EID_BYTE0, DOIP_EID_BYTE1, DOIP_EID_BYTE2, DOIP_EID_BYTE3, DOIP_EID_BYTE4, DOIP_EID_BYTE5 };

   if( !DoIPConfig.bFillEID( EID ) &&
       oEthBus.bHasValidMacAddress() )
   {
      memcpy( EID, oEthBus.pu8GetMacAddress(), sizeof( EID ) );
   }

   /*If the elements compared are equal, memory comparision function returns false, else a non zero value */
   if( memcmp( EID, &arUDPQueue[queueIdx].buffer[DOIP_HEADER_SIZE], 6 ) == 0x0 )
   {
      /* Frame Vehicle Announcement Message */
      usleep( m_initialVehicleAnnouncementTime * 1000 ); // [ms]
      sendVehicleAnnouncementMsg( arUDPQueue[queueIdx].remoteAddr );
   }
   arUDPQueue[queueIdx].udpQueueState = DOIP_UDP_DATA_EMPTY;
}

void DoIP_Protocol::sendVehicleAnnouncementMsg( sockaddr_in f_RemoteAddr )
{
   DIA_TR_SCOPE();
   constexpr uint32_t l_MsgSize { 40U };
   constexpr uint32_t l_MsgStatusBytes { 1U };
   uint8_t            vehicleAnnouncementMsg[l_MsgSize + l_MsgStatusBytes];

   vVehicleIdentification_PrepareMessage( vehicleAnnouncementMsg );

   uint32_t payLoadLength = l_MsgSize;

   if( useGIDVINStatusByte() )
   {
      payLoadLength += l_MsgStatusBytes;
   }
   char addressBuffer[INET_ADDRSTRLEN] = "";

   inet_ntop( AF_INET, &( f_RemoteAddr.sin_addr ), addressBuffer, INET_ADDRSTRLEN );
   DIA_TR_INF( "Send VehicleAnnouncement via broadcast IP: %s", addressBuffer );
   sendUdp( vehicleAnnouncementMsg, payLoadLength, f_RemoteAddr );
}

// ------------------------------------------------------------------------------------------------

void DoIP_Protocol::sendVehicleAnnouncementMsgOnAllNetworkDevices()
{
   DIA_TR_SCOPE();

   if( oEthBus.bIsListenToAllDevicesRequested() )
   {
      struct ifaddrs* ifAddrStruct { nullptr };
      struct ifaddrs* ifa { nullptr };
      sockaddr_in     tmpIpv4;

      getifaddrs( &ifAddrStruct );

      for( ifa = ifAddrStruct; ifa != nullptr; ifa = ifa->ifa_next )
      {
         if( nullptr != ifa->ifa_addr )
         {
            // in case of a Loopback interface we do not need to inform others
            if( strcmp( ifa->ifa_name, "lo" ) == 0 )
            {
               continue;
            }

            if( AF_INET == ifa->ifa_addr->sa_family )
            {
               tmpIpv4 = *( (struct sockaddr_in*) ifa->ifa_addr );

               if( nullptr != ifa->ifa_netmask )
               {
                  tmpIpv4.sin_addr.s_addr |= ~( ( (struct sockaddr_in*) ifa->ifa_netmask )->sin_addr.s_addr );
               }
               else
               {
                  DIA_TR_WRN( "ifa->ifa_netmask is a nullptr." );
               }
               tmpIpv4.sin_port = htons( DoIPConfig.getPortNumber() );
               sendVehicleAnnouncementMsg( tmpIpv4 );
            }
         }
      }

      if( nullptr != ifAddrStruct )
      {
         freeifaddrs( ifAddrStruct );
      }
   }
   else
   {
      sockaddr_in l_RemoteAddress { getUdpBroadcastAddr() };
      sendVehicleAnnouncementMsg( l_RemoteAddress );
   }
}

void DoIP_Protocol::vVehicleIdentification_HandleVINRequest( uint8_t queueIdx )
{
   DIA_TR_SCOPE();
   {
      char addressBuffer[INET_ADDRSTRLEN] = "???";
      inet_ntop( AF_INET, &arUDPQueue[queueIdx].remoteAddr.sin_addr, addressBuffer, INET_ADDRSTRLEN );
      DIA_TR_INF( "remote=%s", addressBuffer );
   }

   /*If the elements compared are equal, memory comparision function returns false, else a non zero value */
   if( memcmp( DoIPConfig.m_acVIN, &arUDPQueue[queueIdx].buffer[DOIP_HEADER_SIZE], 17 ) == 0x0 )
   {
      /* Frame Vehicle Announcement Message */
      usleep( m_initialVehicleAnnouncementTime * 1000 ); // [ms]
      sendVehicleAnnouncementMsg( arUDPQueue[queueIdx].remoteAddr );
   }
   arUDPQueue[queueIdx].udpQueueState = DOIP_UDP_DATA_EMPTY;
}

void DoIP_Protocol::vVehicleIdentification_PrepareMessage( uint8_t* buffer )
{
   uint8_t EID[6];
   uint8_t GID[6];

   EID[0] = DOIP_EID_BYTE0;
   EID[1] = DOIP_EID_BYTE1;
   EID[2] = DOIP_EID_BYTE2;
   EID[3] = DOIP_EID_BYTE3;
   EID[4] = DOIP_EID_BYTE4;
   EID[5] = DOIP_EID_BYTE5;

   GID[0] = DOIP_GID_BYTE0;
   GID[1] = DOIP_GID_BYTE1;
   GID[2] = DOIP_GID_BYTE2;
   GID[3] = DOIP_GID_BYTE3;
   GID[4] = DOIP_GID_BYTE4;
   GID[5] = DOIP_GID_BYTE5;

   // Header
   setDoipHeader( DOIP_PAYLOAD_TYPE_VEHICLE_ID_RESP, useGIDVINStatusByte() ? DOIP_PAYLOAD_LENGTH_VEHICLE_ID_RESP_33 : DOIP_PAYLOAD_LENGTH_VEHICLE_ID_RESP_32, buffer );

   /* Content */
   /* Vin */
   memcpy( &buffer[DOIP_MSG_POS_CONTENT], DoIPConfig.m_acVIN, 17 );

   DoIP_ServerUtils::vMemCopyWithEndianessConversion( &buffer[25], &cu16NodeAddress, 2 );//DOIP_CFG_LogicalAddress;

   vGetEIDGID( EID, GID );

   memcpy( &buffer[27], &EID[0], 6 );
   memcpy( &buffer[33], &GID[0], 6 );

   /* Further Action byte */
   buffer[39] = DoIPConfig.u8VehicleIdentification_GetFurtherActionByte();

   /* VIN / GID Synchronisation Status Code */
   if( useGIDVINStatusByte() )
   {
      buffer[40] = DoIPConfig.u8VehicleIdentification_GetGIDVINStatusByte();
   }
}

/*Function for UDP Connections */
void DoIP_Protocol::vRxIndication( uint8_t au8UdpBuffer[], uint32_t u32RecvBytes, sockaddr_in& remoteaddr )
{
   DIA_TRC_QNX_EVENT( DIA_TRC_QNX_EVENT_SENDMSG, "DoIP_Protocol::vRxIndication" );

   DIA_METERING_POINT( dia::ukernel::METERPT_HANDLE_UDS_REQUEST_SENDMSG, METERPT_UDS_REQUEST_NAME_DSC );

   bool     isInvalidRequest = false;
   uint8_t  respCode         = 0;
   uint8_t  queueIdx         = 1;
   uint16_t payLoadType;
   uint32_t payLoadLength;
   uint32_t totCopiedLength = 0;

   /* Loop through the queue till,
    * the queue is not parsed completely and if all the requests are not copied completely and no error is found*/
   for( queueIdx = 1; queueIdx < DOIP_CFG_MaxUDPQueueSize; queueIdx++ )
   {
      if( ( totCopiedLength < u32RecvBytes ) && ( isInvalidRequest == false ) )
      {
         if( arUDPQueue[queueIdx].udpQueueState == DOIP_UDP_DATA_EMPTY )
         {
            /* Parse the received UDP request here and also trigger the transmission of response from here */
            if( u32RecvBytes >= DOIP_HEADER_SIZE )
            {
               /*coping the files to corresponding buffer positionen  */
               arUDPQueue[queueIdx].remoteAddr = remoteaddr;

               DoIP_ServerUtils::vMemCopyWithEndianessConversion(
                  &arUDPQueue[queueIdx].buffer[DOIP_MSG_POS_PROTOCOL_VERSION],
                  &au8UdpBuffer[totCopiedLength + DOIP_MSG_POS_PROTOCOL_VERSION],
                  DOIP_MSG_SIZE_PROTOCOL_VERSION );
               DoIP_ServerUtils::vMemCopyWithEndianessConversion(
                  &arUDPQueue[queueIdx].buffer[DOIP_MSG_POS_INV_PROTOCOL_VERSION],
                  &au8UdpBuffer[totCopiedLength + DOIP_MSG_POS_INV_PROTOCOL_VERSION],
                  DOIP_MSG_SIZE_INV_PROTOCOL_VERSION );
               DoIP_ServerUtils::vMemCopyWithEndianessConversion(
                  &arUDPQueue[queueIdx].buffer[DOIP_MSG_POS_PAYLOAD_TYPE],
                  &au8UdpBuffer[totCopiedLength + DOIP_MSG_POS_PAYLOAD_TYPE],
                  DOIP_MSG_SIZE_PAYLOAD_TYPE );
               DoIP_ServerUtils::vMemCopyWithEndianessConversion(
                  &arUDPQueue[queueIdx].buffer[DOIP_MSG_POS_PAYLOAD_LENGTH],
                  &au8UdpBuffer[totCopiedLength + DOIP_MSG_POS_PAYLOAD_LENGTH],
                  DOIP_MSG_SIZE_PAYLOAD_LENGTH );

               if( !bCheckHeader( arUDPQueue[queueIdx].buffer, respCode, false ) )
               {
                  vPrepareResponse( arUDPQueue[queueIdx].buffer, respCode );
                  arUDPQueue[queueIdx].udpQueueState = DOIP_UDP_DATA_READY;
                  vHandleMessages();

                  isInvalidRequest = true;
               }
               else
               {
                  DoIP_ServerUtils::vMemCopyWithEndianessConversion( &payLoadType,
                                                                     &au8UdpBuffer[totCopiedLength + DOIP_MSG_POS_PAYLOAD_TYPE],
                                                                     DOIP_MSG_SIZE_PAYLOAD_TYPE );
                  DoIP_ServerUtils::vMemCopyWithEndianessConversion( &payLoadLength,
                                                                     &au8UdpBuffer[totCopiedLength + DOIP_MSG_SIZE_PAYLOAD_LENGTH],
                                                                     DOIP_MSG_SIZE_PAYLOAD_LENGTH );

                  switch( payLoadType )
                  {
                     case DOIP_PAYLOAD_TYPE_VEHICLE_ID_REQ:
                     case DOIP_PAYLOAD_TYPE_ENTITY_STATUS_REQ:
                     case DOIP_PAYLOAD_TYPE_DIAG_POWERMODE_REQ:
                        arUDPQueue[queueIdx].udpQueueState = DOIP_UDP_DATA_RECEIVED;
                        /* Payload length is 0*/
                        totCopiedLength += DOIP_HEADER_SIZE;
                        vHandleMessages();
                        break;

                     case DOIP_PAYLOAD_TYPE_VEHICLE_ID_VIN_REQ:
                     case DOIP_PAYLOAD_TYPE_VEHICLE_ID_EID_REQ:
                        arUDPQueue[queueIdx].udpQueueState = DOIP_UDP_DATA_RECEIVED;
                        memcpy( &( arUDPQueue[queueIdx].buffer[DOIP_HEADER_SIZE] ),
                                &( au8UdpBuffer[totCopiedLength + DOIP_HEADER_SIZE] ),
                                payLoadLength );
                        totCopiedLength += ( payLoadLength + DOIP_HEADER_SIZE );
                        vHandleMessages();
                        break;

                     /* Silently ignore if requests other than UDP is received*/
                     case DOIP_PAYLOAD_TYPE_GENERIC_HEADER_NACK:
                     case DOIP_PAYLOAD_TYPE_VEHICLE_ID_RESP:
                     case DOIP_PAYLOAD_TYPE_ENTITY_STATUS_RESP:
                     case DOIP_PAYLOAD_TYPE_DIAG_POWERMODE_RESP:
                     default:
                        break;
                  }
               }
            }
            else
            {
               /* Any UDP frame is expected to be at least 8 bytes - Protocol Version (1 byte), Inverse Protocol Version (1 byte), Payload Type (2 bytes) and Payload Length (4 bytes) */
               vPrepareResponse( &( arUDPQueue[queueIdx].buffer[0] ), DOIP_NACK_PROTOCOL_INFO_INCORRECT );
               arUDPQueue[queueIdx].udpQueueState = DOIP_UDP_DATA_READY;
               vHandleMessages();

               isInvalidRequest = true;
            }
         }
      }
      else
      {
         break;
      }
   }

   /* If buffer is full and the message is not copied completly*/
   if( ( totCopiedLength < u32RecvBytes ) && ( queueIdx == DOIP_CFG_MaxUDPQueueSize ) && ( isInvalidRequest == false ) )
   {
      /* 0th position of the queue is used for storing the NACK buffer overflow*/
      vPrepareResponse( &( arUDPQueue[0].buffer[0] ), DOIP_NACK_OUT_OF_MEMORY );
      arUDPQueue[0].udpQueueState = DOIP_UDP_DATA_READY;
      vHandleMessages();
   }
}

bool DoIP_Protocol::bIsSourceAddressRegisteredToOtherConnection( DoIP_Connection* poThis, uint16_t sourceAddr, DoIP_Connection** poOther )
{
   bool retVal = false;

   std::list<DoIP_Connection*>::iterator conn;

   for( conn = oDoIP_Connections.begin(); conn != oDoIP_Connections.end(); conn++ )
   {
      if( ( *conn ) != poThis )
      {
         if( ( *conn )->bConnectionIsActive() &&
             ( ( *conn )->u16GetTesterAddress() == sourceAddr ) &&
             ( *conn )->bCheckRoutingActivationRegistrationStatus( DOIP_RA_STATUS_ROUTE_REGISTERED ) )
         {
            retVal   = true;
            *poOther = ( *conn );
            break;
         }
      }
   }

   return retVal;
}

void DoIP_Protocol::notifyAliveCheckResult( DoIP_Connection* poThis, uint16_t sourceAddr, bool isAlive )
{
   std::list<DoIP_Connection*>::iterator iter;

   for( iter = oDoIP_Connections.begin(); iter != oDoIP_Connections.end(); ++iter )
   {
      DoIP_Connection* conn = *iter;

      if( nullptr != conn && conn != poThis )
      {
         if( conn->bConnectionIsActive() && ( conn->u16GetTesterAddress() == sourceAddr ) )
         {
            conn->onAliveCheckResult( sourceAddr, isAlive );
         }
      }
   }
}

bool DoIP_Protocol::bIsSourceAddressNotYetRegistered( uint16_t sourceAddr )
{
   bool retVal = true;

   std::list<DoIP_Connection*>::iterator conn;

   for( conn = oDoIP_Connections.begin(); conn != oDoIP_Connections.end(); conn++ )
   {
      if( ( *conn )->bConnectionIsActive() && ( ( *conn )->u16GetTesterAddress() == sourceAddr ) &&
          ( *conn )->bCheckRoutingActivationRegistrationStatus( DOIP_RA_STATUS_ROUTE_REGISTERED ) )
      {
         retVal = false;
         break;
      }
   }

   return retVal;
}

bool DoIP_Protocol::bCheckVersionInfo( uint8_t protVer, uint8_t invProtVer, uint16_t payloadType )
{
   bool retVal = true;

   /* Check: Protocol information is correct */
   if( protVer != (uint8_t) ( ~invProtVer ) )
   {
      retVal = false;
   }
   else
   {
      if( ( payloadType == DOIP_PAYLOAD_TYPE_VEHICLE_ID_REQ ) || ( payloadType == DOIP_PAYLOAD_TYPE_VEHICLE_ID_EID_REQ ) ||
          ( payloadType == DOIP_PAYLOAD_TYPE_VEHICLE_ID_VIN_REQ ) )
      {
         /* For vehicle identification request also default header is allowed */
         if( ( protVer != m_doIpProtocolVersion ) && ( protVer != DOIP_PROTOCOL_VERSION_DEFAULT ) )
         {
            retVal = false;
         }
      }
      else
      {
         if( protVer != m_doIpProtocolVersion )
         {
            retVal = false;
         }
      }
   }

   return retVal;
}

bool DoIP_Protocol::bCheckPayloadType( uint16_t payloadType, bool isTP )
{
   bool retVal = true;

   if( isTP )
   {
      if( ( DOIP_PAYLOAD_TYPE_ROUTING_ACTIVATION_REQ != payloadType ) &&
          ( DOIP_PAYLOAD_TYPE_ALIVE_CHECK_RESP != payloadType ) &&
          ( DOIP_PAYLOAD_TYPE_DIAG_MSG != payloadType ) &&
          ( DOIP_PAYLOAD_TYPE_GENERIC_HEADER_NACK != payloadType ) )
      {
         retVal = false;
      }
   }
   else
   {
      /* Allowed messages for UDP */
      if( ( DOIP_PAYLOAD_TYPE_VEHICLE_ID_REQ != payloadType ) &&
          ( DOIP_PAYLOAD_TYPE_VEHICLE_ID_EID_REQ != payloadType ) &&
          ( DOIP_PAYLOAD_TYPE_VEHICLE_ID_VIN_REQ != payloadType ) &&
          ( DOIP_PAYLOAD_TYPE_ENTITY_STATUS_REQ != payloadType ) &&
          ( DOIP_PAYLOAD_TYPE_DIAG_POWERMODE_REQ != payloadType ) )
      {
         /* Should invalid UDP messages be ignored */
         if( DOIP_CFG_GenericHeaderIgnoreInvalidUDP )
         {
            if( ( DOIP_PAYLOAD_TYPE_GENERIC_HEADER_NACK != payloadType ) &&
                ( DOIP_PAYLOAD_TYPE_VEHICLE_ID_RESP != payloadType ) &&
                ( DOIP_PAYLOAD_TYPE_ENTITY_STATUS_RESP != payloadType ) &&
                ( DOIP_PAYLOAD_TYPE_DIAG_POWERMODE_RESP != payloadType ) )
            {
               retVal = false;
            }
         }
         else
         {
            retVal = false;
         }
      }
   }

   return retVal;
}

bool DoIP_Protocol::bCheckPayloadLength( uint16_t payloadType, uint32_t payloadLength )
{
   bool retVal = true;

   // check: payload length is not valid for payloadType: nack 0x04, close socket
   switch( payloadType )
   {
      case DOIP_PAYLOAD_TYPE_VEHICLE_ID_REQ:
      {
         if( payloadLength != DOIP_PAYLOAD_LENGTH_VEHICLE_ID_REQ )
         {
            retVal = false;
         }
         break;
      }

      case DOIP_PAYLOAD_TYPE_ROUTING_ACTIVATION_REQ:
      {
         if( ( payloadLength != DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_REQ_7 ) &&
             ( payloadLength != DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_REQ_11 ) )
         {
            retVal = false;
         }
         break;
      }

      case DOIP_PAYLOAD_TYPE_ALIVE_CHECK_RESP:
      {
         if( payloadLength != DOIP_PAYLOAD_LENGTH_ALIVE_CHECK_RESP )
         {
            retVal = false;
         }
         break;
      }

      case DOIP_PAYLOAD_TYPE_DIAG_MSG:
      {
         if( payloadLength < DOIP_PAYLOAD_LENGTH_DIAG_MSG_MIN )
         {
            retVal = false;
         }
         break;
      }

      case DOIP_PAYLOAD_TYPE_VEHICLE_ID_EID_REQ:
      {
         if( payloadLength != DOIP_PAYLOAD_LENGTH_VEHICLE_ID_EID_REQ )
         {
            retVal = false;
         }
         break;
      }

      case DOIP_PAYLOAD_TYPE_VEHICLE_ID_VIN_REQ:
      {
         if( payloadLength != DOIP_PAYLOAD_LENGTH_VEHICLE_ID_VIN_REQ )
         {
            retVal = false;
         }
         break;
      }

      case DOIP_PAYLOAD_TYPE_ENTITY_STATUS_REQ:
      {
         if( payloadLength != DOIP_PAYLOAD_LENGTH_ENTITY_STATUS_REQ )
         {
            retVal = false;
         }
         break;
      }

      case DOIP_PAYLOAD_TYPE_DIAG_POWERMODE_REQ:
      {
         if( payloadLength != DOIP_PAYLOAD_LENGTH_DIAG_POWERMODE_REQ )
         {
            retVal = false;
         }
         break;
      }

      default:
      {
         break;
      }
   }

   return retVal;
}

bool DoIP_Protocol::bCheckHeader( uint8_t protVer, uint8_t invProtVer, uint16_t payloadType, uint32_t payloadLength, uint8_t& respCode, bool isTP )
{
   bool retVal = false;

   if( !bCheckVersionInfo( protVer, invProtVer, payloadType ) )
   {
      DIA_TR_INF( "%s: Wrong version" );
      respCode = DOIP_GA_RESPCODE_INVALID_PROTOCOL;
   }
   //check: payload type is not supported: nack 0x01, discard
   //only check allowed incoming payloads
   else if( !bCheckPayloadType( payloadType, isTP ) )
   {
      DIA_TR_INF( "%s: Unsupported payload" );
      respCode = DOIP_GA_RESPCODE_PAYLOAD_TYPE_UNSUPPORTED;
   }
   //check: payload exceeds DoIPMaxRequestBytes: nack 0x02, discard
   else if( payloadLength > ( isTP ? ( m_tcpMaxRequestSize ) : m_udpBufferSize ) )
   {
      DIA_TR_INF( "%s: Payload too long" );
      respCode = DOIP_GA_RESPCODE_EXCEEDS_MAX_REQ_BYTES;
   }
   else if( !bCheckPayloadLength( payloadType, payloadLength ) )
   {
      DIA_TR_INF( "%s: Payload has wrong length" );
      respCode = DOIP_GA_RESPCODE_INVALID_PAYLOAD_LENGTH_TYPE;
   }
   else
   {
      retVal = true;
   }

   //check: start of reception buffer size exceeds doip buffer: nack 0x03, discard

   //uncheckable because we don't have a buffer
   return retVal;
}

bool DoIP_Protocol::bCheckHeader( uint8_t* buffer, uint8_t& respCode, bool isTP )
{
   uint16_t payloadType;
   uint32_t payloadLength;
   uint8_t  protVer;
   uint8_t  invProtVer;

   memcpy( &payloadType, &buffer[DOIP_MSG_POS_PAYLOAD_TYPE], DOIP_MSG_SIZE_PAYLOAD_TYPE );
   memcpy( &payloadLength, &buffer[DOIP_MSG_POS_PAYLOAD_LENGTH], DOIP_MSG_SIZE_PAYLOAD_LENGTH );
   memcpy( &protVer, &buffer[DOIP_MSG_POS_PROTOCOL_VERSION], DOIP_MSG_SIZE_PROTOCOL_VERSION );
   memcpy( &invProtVer, &buffer[DOIP_MSG_POS_INV_PROTOCOL_VERSION], DOIP_MSG_SIZE_INV_PROTOCOL_VERSION );

   return bCheckHeader( protVer, invProtVer, payloadType, payloadLength, respCode, isTP );
}

void DoIP_Protocol::vPrepareResponse( uint8_t* buffer, uint8_t responseCode )
{
   // DoIP Header
   setDoipHeader( DOIP_PAYLOAD_TYPE_GENERIC_HEADER_NACK, DOIP_PAYLOAD_LENGTH_GENERIC_HEADER_NACK, buffer );

   // buffer[8] - response code
   buffer[DOIP_MSG_POS_CONTENT] = responseCode;
}

DoIP_Lock& DoIP_Protocol::getLock()
{
   return oEthBus.getLock();
}

DoIP_Connection* DoIP_Protocol::FindConnection( int iSocket, bool bRemove )
{
   DIA_TR_SCOPE();
   DoIP_Connection* poConn = NULL;
   // first search for a connection that uses this socket already
   std::list<DoIP_Connection*>::iterator conn;

   for( conn = oDoIP_Connections.begin(); ( iSocket != -1 ) && ( conn != oDoIP_Connections.end() ); conn++ )
   {
      if( ( *conn ) != nullptr && ( *conn )->iGetSocket() == iSocket )
      {
         poConn = ( *conn ); // found it!
         DIA_TR_VRB( "found connection:%p", poConn );

         if( bRemove )
         {
            DIA_TR_VRB( "removing connection:%p", poConn );
            oDoIP_Connections.erase( conn );
         }
         break;
      }
   }

   return poConn;
}

void DoIP_Protocol::vStartUDPServer()
{
   DIA_TR_SCOPE();

   DOIP_ASSERT_RETURN( iSocket_UDP != nullptr );

   /*open a UDP unicast server connection */

   /* Open UDP socket for receiving data */
   if( iSocket_UDP->create( AF_INET, SOCK_DGRAM, IPPROTO_UDP ) < 0 )
   {
      DIA_TR_FAT( "sockfdUDP1 = socket(PF_INET,SOCK_DGRAM,IPPROTO_UDP))< 0" );
   }
   else
   {
      //Socket option : allow multiple sockets to use the same ports
      int optval = 1;

      if( iSocket_UDP->setsockopt( SOL_SOCKET, SO_REUSEADDR, &optval, sizeof( optval ) ) < 0 )
      {
         DIA_TR_WRN( "It is not able to change SO_REUSEADDR" );
      }

      //Set Broadcast options on
      int broadcastEnable = 1;

      if( iSocket_UDP->setsockopt( SOL_SOCKET, SO_BROADCAST, &broadcastEnable, sizeof( broadcastEnable ) ) < 0 )
      {
         DIA_TR_ERR( "It is not able to change SO_BROADCAST" );
      }

       //Set SO_DONTROUTE options on
      int dontRoute = 1;
      auto errorCode = iSocket_UDP->setsockopt( SOL_SOCKET, SO_DONTROUTE, &dontRoute, sizeof( dontRoute ) );
      if(  errorCode < 0 )
      {
         DIA_TR_ERR( "It is not possible to set SO_DONTROUTE  option on socket:: %s", std::strerror( errno));
      }

      //Set SO_BINDTODEVICE options on
      DIA_TR_INF("Ethernet name %s ", this->m_EthernetInterface);
      errorCode = iSocket_UDP->setsockopt( SOL_SOCKET, SO_BINDTODEVICE, &this->m_EthernetInterface,( this->m_EthernetInterface.length() + 1 ) );
      if( errorCode < 0 )
      {
         DIA_TR_ERR( "It is not possible to set SO_BINDTODEVICE on socket %s " , std::strerror( errno ));
      }

      struct sockaddr_in address = IPv4;
      address.sin_port = htons( DoIPConfig.getPortNumber() );

      if( iSocket_UDP->bind( (struct sockaddr*) &address, sizeof( address ) ) < 0 )
      {
         /*Do here the Error handling */
         DIA_TR_FAT( "It is not possible to bind the socket. Error code : %s \n", std::strerror( errno ) );
      }
      else
      {
         pUDPReadThread = oFactory.createThread( "DoIP@UDP" );

         if( nullptr != pUDPReadThread )
         {
            pUDPReadThread->setStackSize( TCPSOCKET_SERVER_STACKSIZE );

            if( !pUDPReadThread->start( DoIP_Protocol::pvUDPReadThread, this ) )
            {
               DIA_TR_FAT( "DoIP UDP Thread is not started" );
            }
         }
         else
         {
            DIA_TR_FAT( "DoIP UDP Thread is not created" );
         }
      }
   }
}

void DoIP_Protocol::vStartUDPBroadcastServer()
{
   DIA_TR_SCOPE();

   DOIP_ASSERT_RETURN( iSocket_UDP_bcast != nullptr );

   /*open a UDP broadcast server connection */

   /* Open UDP socket for receiving data */
   if( iSocket_UDP_bcast->create( AF_INET, SOCK_DGRAM, IPPROTO_UDP ) < 0 )
   {
      DIA_TR_FAT( "sockfdUDP1 = socket(PF_INET,SOCK_DGRAM,IPPROTO_UDP))< 0" );
   }
   else
   {
      //Socket option : allow multiple sockets to use the same ports
      int optval = 1;

      if( iSocket_UDP_bcast->setsockopt( SOL_SOCKET, SO_REUSEADDR, &optval, sizeof( optval ) ) < 0 )
      {
         DIA_TR_WRN( "It is not able to change SO_REUSEADDR" );
      }

      //Set Broadcast options on
      int broadcastEnable = 1;

      if( iSocket_UDP_bcast->setsockopt( SOL_SOCKET, SO_BROADCAST, &broadcastEnable, sizeof( broadcastEnable ) ) < 0 )
      {
         DIA_TR_ERR( "It is not able to change SO_BROADCAST" );
      }

      struct sockaddr_in address = IPv4_bcast;
      address.sin_port = htons( DoIPConfig.getPortNumber() );
      if( iSocket_UDP_bcast->bind( (struct sockaddr*) &address, sizeof( address ) ) < 0 )
      {
         /*Do here the Error handling */
         DIA_TR_FAT( "It is not possible to bind the socket. Error code : %s \n", std::strerror( errno ) );
      }
      else
      {
         pUDPBroadcastThread = oFactory.createThread( "DoIP@UDP_bcast" );

         if( nullptr != pUDPBroadcastThread )
         {
            pUDPBroadcastThread->setStackSize( TCPSOCKET_SERVER_STACKSIZE );

            if( !pUDPBroadcastThread->start( DoIP_Protocol::pvUDPBroadcastThread, this ) )
            {
               DIA_TR_FAT( "DoIP UDP Thread is not started" );
            }
         }
         else
         {
            DIA_TR_FAT( "DoIP UDP Thread is not created" );
         }
      }
   }
}

void DoIP_Protocol::vStartTCPServer()
{
   DIA_TR_SCOPE();

   DOIP_ASSERT_RETURN( iSocket_TCP_Server != nullptr );

   if( iSocket_TCP_Server->create( AF_INET, SOCK_STREAM, IPPROTO_TCP ) < 0 )
   {
      /*Do here the Error handling */
      DIA_TR_FAT( "It is not possible to create the socket" );
   }
   else
   {
      //allow multiple sockets to use the same port
      int optval = 1;

      if( iSocket_TCP_Server->setsockopt( SOL_SOCKET, SO_REUSEADDR, &optval, sizeof( optval ) ) < 0 )
      {
         DIA_TR_WRN( "Can not change SO_REUSEADDR" );
      }
      optval = 1;

      if( iSocket_TCP_Server->setsockopt( IPPROTO_TCP, TCP_NODELAY, &optval, sizeof( optval ) ) < 0 )
      {
         DIA_TR_WRN( "Can not change TCP_NODELAY" );
      }

      struct sockaddr_in address = IPv4;
      address.sin_port = htons( DoIPConfig.getPortNumber() );

      if( iSocket_TCP_Server->bind( (struct sockaddr*) &address, sizeof( address ) ) < 0 )
      {
         /*Do here the Error handling */
         DIA_TR_FAT( "It is not possible to bind the socket. Error code : %s \n", std::strerror( errno ) );
         iSocket_TCP_Server->close();
      }
      else
      {
         if( iSocket_TCP_Server->listen( 3 ) == -1 )
         {
            DIA_TR_FAT( "It is not possible to listen on socket" );
         }
         else
         {
            pTCPServerThread = oFactory.createThread( "DoIP@TCPServer" );

            if( nullptr != pTCPServerThread )
            {
               /* start the reading thread for the TCP sockets */
               pTCPServerThread->setStackSize( TCPSOCKET_SERVER_STACKSIZE );

               if( !pTCPServerThread->start( DoIP_Protocol::pvTCPServerThread, this ) )
               {
                  DIA_TR_FAT( "DoIP TCP Thread is not started" );
               }
            }
            else
            {
               DIA_TR_FAT( "DoIP TCP Thread is not created" );
            }
         }
      }
   }
}

bool DoIP_Protocol::bAcceptNextConnectionTCP( void )
{
   DIA_TR_SCOPE();
   DOIP_ASSERT_RETURN_VAL( iSocket_TCP_Server != nullptr, false );

   //handle new connections
   struct sockaddr_in remoteaddr; //client address
   socklen_t          socketaddrlen = sizeof remoteaddr;

   int newfd = iSocket_TCP_Server->accept( (struct sockaddr*) &remoteaddr, &socketaddrlen );

   if( newfd != -1 )
   {
      DoIP_LockScope lockScope( getLock() );
      {
         char addressBuffer[INET_ADDRSTRLEN];
         inet_ntop( AF_INET, &remoteaddr.sin_addr, addressBuffer, INET_ADDRSTRLEN );
         DIA_TR_INF( "new connection=%s socket=%i", addressBuffer, newfd );
      }

      DoIP_Socket* newSocket = new DoIP_Socket( newfd );
      int          optval    = 1;

      if( newSocket->setsockopt( IPPROTO_TCP, TCP_NODELAY, &optval, sizeof( optval ) ) < 0 )
      {
         DIA_TR_WRN( "Can not change TCP_NODELAY" );
      }

      DoIP_Connection* poConn = oFactory.createConnection( *this, newSocket );

      if( poConn != NULL )
      {
         oEthBus.bEnterCriticalSection();
         oDoIP_Connections.push_back( poConn );
         poConn->vConnectionOpen();
         oEthBus.bLeaveCriticalSection();
      }
      else
      {
         close( newfd );
      }
   }
   else
   {
      DIA_TR_INF( "DONE: false" );

      return false;
   }
   DIA_TR_INF( "DONE: true" );

   return true;
}

bool DoIP_Protocol::bReadNextFrameUDP( DoIP_Socket* socket )
{
   DOIP_ASSERT_RETURN_VAL( socket != nullptr, false );
   struct sockaddr_in remoteaddr; //client address
   socklen_t          slen = sizeof( remoteaddr );

   uint8_t au8UdpBuffer[m_udpBufferSize];
   size_t  iRecvBytes = socket->recvfrom( au8UdpBuffer, m_udpBufferSize, 0, (struct sockaddr*) &remoteaddr, &slen );

   {
      char addressBuffer[INET_ADDRSTRLEN];
      inet_ntop( AF_INET, &remoteaddr.sin_addr, addressBuffer, INET_ADDRSTRLEN );
      DIA_TR_INF( "addressBuffer[%s][%i]: [%lu] %02X%02X%02X%02X%02X%02X%02X%02X%02X%02X",
                  addressBuffer, socket->getFd(), iRecvBytes,
                  au8UdpBuffer[0], au8UdpBuffer[1], au8UdpBuffer[2], au8UdpBuffer[3], au8UdpBuffer[4],
                  au8UdpBuffer[5], au8UdpBuffer[6], au8UdpBuffer[7], au8UdpBuffer[8], au8UdpBuffer[9] );
   }

   if( iRecvBytes > 0 )
   {
      DoIP_LockScope lockScope( getLock() );

      if( remoteaddr.sin_addr.s_addr != IPv4.sin_addr.s_addr ) // avoid loopbacks
      {
         vRxIndication( au8UdpBuffer, (uint32_t) iRecvBytes, remoteaddr );
      }
#ifdef LOOPBACKSUPPORT_ENABLED
      else
      {
         /* local communication */

         /* UDP server port range */
         if( ntohs( remoteaddr.sin_port ) >= DOIP_UDP_PORT_MIN )
         {
            DIA_TR_INF( "ALLOW loopback for receive ports starting with %d, remote %s:%d local %s:%d", DOIP_UDP_PORT_MIN, inet_ntoa( remoteaddr.sin_addr ), ntohs( remoteaddr.sin_port ), inet_ntoa( IPv4.sin_addr ), ntohs( IPv4.sin_port ) );
            vRxIndication( au8UdpBuffer, (uint32_t) iRecvBytes, remoteaddr );
         }
         /* UDP DISCOVERY PORT */
#ifdef LOOPBACKDISCOVERYPORT_ENABLED
         else if( ntohs( remoteaddr.sin_port ) == DOIP_UDP_PORT_DISCOVERY )
         {
            //DIA_TR_INF("ALLOW possible loopback for RECOVERY port %d, remote %s:%d local %s:%d", DOIP_UDP_PORT_DISCOVERY, inet_ntoa(remoteaddr.sin_addr),ntohs(remoteaddr.sin_port), inet_ntoa(IPv4.sin_addr),ntohs(IPv4.sin_port));
            vRxIndication( au8UdpBuffer, (uint32_t) iRecvBytes, remoteaddr );
         }
#endif
         else
         {
            DIA_TR_INF( "AVOID possible unacceptable loopback, remote %s:%d local %s:%d", inet_ntoa( remoteaddr.sin_addr ), ntohs( remoteaddr.sin_port ), inet_ntoa( IPv4.sin_addr ), ntohs( IPv4.sin_port ) );
         }
      }
#endif
   }
   else
   {
      return false;
   }

   return true;
}

void* DoIP_Protocol::pvTCPServerThread( void* poPar )
{
   dia::ukernel::registerThread( "DoIP@TCPServer" );
   DoIP_Protocol* poParent = (DoIP_Protocol*) poPar;

   while( poParent->bAcceptNextConnectionTCP() )
   {
      ;
   }

   DIA_TR_WRN( "DoIP@TCPServer has ended" );
   dia::ukernel::unregisterThread( "DoIP@TCPServer" );

   return nullptr;
}

void* DoIP_Protocol::pvUDPReadThread( void* poPar )
{
   dia::ukernel::registerThread( "DoIP@UDP" );
   DoIP_Protocol* poParent = (DoIP_Protocol*) poPar;

   while( poParent->bReadNextFrameUDP( poParent->iSocket_UDP ) )
   {
      ;
   }

   DIA_TR_WRN( "DoIP@UDP has ended" );
   dia::ukernel::unregisterThread( "DoIP@UDP" );

   return nullptr;
}

void* DoIP_Protocol::pvUDPBroadcastThread( void* poPar )
{
   dia::ukernel::registerThread( "DoIP@UDP_bcast" );
   DoIP_Protocol* poParent = (DoIP_Protocol*) poPar;

   while( poParent->bReadNextFrameUDP( poParent->iSocket_UDP_bcast ) )
   {
      ;
   }

   DIA_TR_WRN( "DoIP@UDP_bcast has ended" );
   dia::ukernel::unregisterThread( "DoIP@UDP_bcast" );

   return nullptr;
}

void DoIP_Protocol::onEvent( DoIP_Protocol::TimeoutVehicleAnnouncement& /* evt */ )
{
   DIA_TR_SCOPE();
   ++DoIPUDPDiscoveryCounter;

   if( DoIPUDPDiscoveryCounter >= m_vehicleAnnouncementRepetition )
   {
      mTimerVehicleAnnouncement.stop();
      udpState = DOIP_UDP_IDLE;
   }

   sendVehicleAnnouncementMsgOnAllNetworkDevices();
}

void DoIP_Protocol::onEvent( DoIP_Protocol::EventConnectionDead& /* evt */ )
{
   DIA_TR_SCOPE();

   for( auto connIter = oDoIP_Connections.begin(); connIter != oDoIP_Connections.end(); )
   {
      // move the iterator before executing the tick, because the subsequent calls may remove this one and invalidate
      DoIP_Connection* connection = *connIter;

      if( connection->isDead() )
      {
         DIA_TR_INF( "delete dead connection:%p num=%u",
                     connection, (uint32_t) oDoIP_Connections.size() );
         connIter = oDoIP_Connections.erase( connIter );
         connection->join();
         DIA_TR_INF( "joined" );
         delete connection;
         connection = nullptr;
      }
      else
      {
         ++connIter;
      }
   }
}

void DoIP_Protocol::onEvent( DoIP_Protocol::TimeoutCheckIP& /* evt */ )
{
   DIA_TR_SCOPE();

   bool bIsIPv4AllocatedPre = oEthBus.bIsIPv4Allocated();

   oEthBus.checkIPAssignment();

   if( bIsIPv4AllocatedPre && oEthBus.bIsIPv4Allocated() )
   {
      vStartServers();
   }
}

void DoIP_Protocol::onConnectionClosed( DoIP_Connection* /* connection */ )
{
   DIA_TR_SCOPE();
   mEventThread.post( mEventConnectionDead );
}

} // namespace doip

} // namespace dia
