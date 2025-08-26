/*!
 * \file
 *
 * \brief      this is the main protocol handler which implements the UDP
 *             part of DoIP and handles TCP connection requests.
 *             All TCP connections are forked out into DoIP_Connection
 *             entities from here.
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
#ifndef DIA_PLUGIN_DOIP_DOIP_PROTOCOL_H_INCLUDED
#define DIA_PLUGIN_DOIP_DOIP_PROTOCOL_H_INCLUDED

// project headers
#include "DoIP_Buffer.h"
#include "DoIP_EthernetBus.h"
#include "DoIP_Event.h"
#include "DoIP_ServerCfg.h"
#include "DoIP_ServerUtils.h"
#include "DoIP_Timer.h"

// 3rd library headers

// C++ standard library headers
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <sys/socket.h>

#include <list>
#include <map>


namespace dia {

namespace doip {

class DoIP_Connection;
class DoIPServerBase;
class DoIP_Factory;
class DoIP_Socket;
class DoIP_Lock;
class DoIP_IThread;

class DoIP_ActiveTesterCfg
{
public:
   DoIP_ActiveTesterCfg()
   {
   }

   DoIP_ActiveTesterCfg( uint16_t f_testerAddr, DoIP_TesterCfg const& f_testerCfg, bool f_isAddressValid )
      : m_testerAddr( f_testerAddr ),
        m_testerCfg( &f_testerCfg ),
        m_isAddressValid( f_isAddressValid )
   {
   }

   DoIP_TesterCfg const& getTesterCfg() const
   {
      if( m_testerCfg )
      {
         return *m_testerCfg;
      }

      return m_defaultTesterCfg;
   }

   void setTesterAddr( uint16_t f_testerAddr )
   {
      m_testerAddr = f_testerAddr;
   }

   uint16_t getTesterAddr() const
   {
      return m_testerAddr;
   }

   //! Get the priority of the active tester from configuration if m_testerCfg is non-nullptr, default value otherwise.
   //!
   //! \retval if m_testerCfg non-nullptr -- priority from configuration
   //! \retval if m_testerCfg nullptr     -- s_testerPriorityInit
   uint8_t getTesterPriority() const
   {
      uint8_t testerPriority { s_testerPriorityInit };

      if( nullptr != m_testerCfg )
      {
         testerPriority = m_testerCfg->priority;
      }

      return testerPriority;
   }

   //! Check if the active tester configuration is valid.
   bool isValid() const
   {
      return( m_testerCfg != nullptr );
   }

   //! Set the address validity flag.
   void setIsAddressValid( bool f_value )
   {
      m_isAddressValid = f_value;
   }

   //! Check if the address is valid.
   bool isAddressValid() const
   {
      return m_isAddressValid;
   }

   static const uint8_t s_testerPriorityInit { 0U };  //!< Initial value for tester priority.

private:
   static const DoIP_TesterCfg m_defaultTesterCfg;
   uint16_t                    m_testerAddr { DOIP_TESTER_ADDRESS_INIT };
   DoIP_TesterCfg const*       m_testerCfg { nullptr };
   bool                        m_isAddressValid { false };
};

class DoIP_ActiveRouteCfg
{
public:
   DoIP_ActiveRouteCfg()
      : mRoutingActivationCfg( &m_defaultRoutingActivationCfg )
   {
   }

   DoIP_ActiveRouteCfg( uint8_t f_route, DoIP_RoutingActivationCfg const& f_routingActivationCfg )
      : mRoute( f_route ),
        mRoutingActivationCfg( &f_routingActivationCfg )
   {
   }

   DoIP_RoutingActivationCfg const& getRoutingActivationCfg() const
   {
      if( mRoutingActivationCfg )
      {
         return *mRoutingActivationCfg;
      }

      return m_defaultRoutingActivationCfg;
   }

   bool isValid() const
   {
      return( mRoutingActivationCfg != &m_defaultRoutingActivationCfg );
   }

   uint8_t getRoute() const
   {
      return mRoute;
   }

private:
   static const DoIP_RoutingActivationCfg m_defaultRoutingActivationCfg;
   uint8_t                                mRoute { 0U };
   DoIP_RoutingActivationCfg const*       mRoutingActivationCfg { nullptr };
};

class DoIP_Protocol
{
public:
   class TimeoutVehicleAnnouncement
   {
   };

   class TimeoutCheckIP
   {
   };

   class EventConnectionDead
   {
   };

   // Must not be copied or assigned to prevent multiple close calls
   // for iSocket_* members in destructor.
   DoIP_Protocol( const DoIP_Protocol& obj ) = delete;

   DoIP_Protocol& operator =( const DoIP_Protocol& obj ) = delete;

   DoIP_Protocol( DoIP_Factory& oDoIPFactory, tclEthernetBus& oBus, DoIPLocalCfg const& localCfg );

   virtual void shutdown();

   virtual ~DoIP_Protocol();

   virtual void vTraceStackDump( void ) const;

   virtual uint16_t getNodeAddress()
   {
      return cu16NodeAddress;
   }

   static uint8_t getDoIpProtocolVersion()
   {
      return m_doIpProtocolVersion;
   }

   static uint8_t getDoIpProtocolVersionInv()
   {
      return m_doIpProtocolVersionInv;
   }

private:
   const uint16_t    cu16NodeAddress;
   const uint32_t    m_vehicleAnnouncementInterval;
   const uint32_t    m_generalInactivityTime;
   const uint32_t    m_initialInactivityTime;
   const uint32_t    m_aliveCheckResponseTimeout;
   const uint8_t     m_vehicleAnnouncementRepetition;
   const uint32_t    m_tcpBufferSize;
   const uint32_t    m_tcpMaxMessageSize;
   const uint32_t    m_udpBufferSize;
   const uint32_t    m_initialVehicleAnnouncementTime;
   static uint8_t    m_doIpProtocolVersion;
   static uint8_t    m_doIpProtocolVersionInv;
   const std::string m_EthernetInterface;

public:
   virtual void vGetEIDGID( uint8_t* au8EID, uint8_t* au8GID ) const;
   virtual void vSetStaticVIN( uint8_t const acVIN[], uint8_t u8VINlen );
   virtual bool isConfirmationRequired() const;
   virtual bool isAuthorizationRequired() const;
   virtual DoIP_TesterCfg* poAddTesterCfg( uint16_t u16TesterAddr, uint16_t u16NumBytesAckNack, uint8_t u8Priority );
   virtual DoIP_ActiveTesterCfg rGetTesterCfg( uint16_t u16TesterAddr );
   virtual bool useOemSpecificRoutingActRespBytes() const;
   virtual bool useGIDVINStatusByte() const;
   virtual uint32_t getAliveCheckResponseTimeout() const;
   virtual uint32_t getGeneralInactivityTime() const;
   virtual uint32_t getInitialInactivityTime() const;
   virtual uint32_t getTCPBufferSize() const;
   virtual uint32_t getTCPMaxMessageSize() const;

   virtual void vLocalIpAddrAssignmentChg( bool bConnected, sockaddr_in IPv4, sockaddr_in IPv4_bcast, sockaddr_in6 IPv6 ); // called by EthernetBus on IP change or if-up / if-down

   //   virtual void vCloseTCPSocket(int iSocket);
   virtual bool bRegister( DoIPServerBase* poServer );
   virtual bool bRemove( DoIPServerBase* poServer );
   virtual DoIPServerBase* poGetDoIPServer();

   virtual void vPowerModeResponse( uint8_t powerState );
   virtual void vRoutingActivationAuthenticationResp( bool Authentified, uint8_t* AuthenticationResData );

   virtual bool bIsSourceAddressRegisteredToOtherConnection( DoIP_Connection* poThis, uint16_t sourceAddr, DoIP_Connection** poOther );

   virtual bool bIsHigherPriorityTesterExists( DoIP_Connection* poThis );

   //! checked connection gives the alive-check-result.
   //! Forward the result to the connection that requested the alive check
   virtual void notifyAliveCheckResult( DoIP_Connection* poThis, uint16_t sourceAddr, bool isAlive );

   virtual bool bIsSourceAddressNotYetRegistered( uint16_t sourceAddr );

   virtual bool bCheckHeader( uint8_t* buffer, uint8_t& respCode, bool isTP );
   virtual bool bCheckHeader( uint8_t protVer, uint8_t invProtVer, uint16_t payloadType, uint32_t payloadLength, uint8_t& respCode, bool isTP );

   virtual void vPrepareResponse( uint8_t* buffer, uint8_t responseCode );

   virtual DoIP_Lock& getLock();

   //! timeout to periodically send vehicle-announcement on startup
   virtual void onEvent( TimeoutVehicleAnnouncement& evt );

   //! timeout to check periodically if our ip-address has changed
   virtual void onEvent( TimeoutCheckIP& evt );

   //! Event to delete a connection
   virtual void onEvent( EventConnectionDead& evt );

   //! Connection notifies that it is closed now.
   //! we must not delete the connection directly since it is still on the stack.
   //! send EventConnectionDead to ourself to delete the Connection in our thread-context.
   virtual void onConnectionClosed( DoIP_Connection* connection );

   //! get the timer-manager of the DoIp-stack.
   virtual DoIP_TimerManager& getTimerManager()
   {
      return m_timerManager;
   }

protected:
   void vConnectionCloseAll();

   void vOpenUDP();
   void vCloseUDP();
   void vHandleMessages();
   void vSendMessage( uint8_t queueIdx );
   void vEntityStatus_HandleRequest( uint8_t const f_queueIdx );
   void vPowermode_HandleRequest( uint8_t queueIdx );
   void vVehicleIdentification_HandleRequest( uint8_t queueIdx );
   void vVehicleIdentification_HandleEIDRequest( uint8_t queueIdx );
   void vVehicleIdentification_HandleVINRequest( uint8_t queueIdx );
   void vVehicleIdentification_PrepareMessage( uint8_t* buffer );

   static bool bCheckVersionInfo( uint8_t protVer, uint8_t invProtVer, uint16_t payloadType );
   static bool bCheckPayloadType( uint16_t payloadType, bool isTP );
   static bool bCheckPayloadLength( uint16_t payloadType, uint32_t payloadLength );
   void vRxIndication( uint8_t au8UdpBuffer[], uint32_t u32RecvBytes, sockaddr_in& remoteaddr );

   uint8_t getMaxTesterConnections();

   DoIP_Connection* FindConnection( int iSocket, bool bRemove = false );

   static const uint8_t  cu8UDPThreadPriority       = 40U;
   static const uint8_t  cu8TCPThreadPriority       = 41U;
   static const uint32_t TCPSOCKET_SERVER_STACKSIZE = ( 8U * 4096U ); // 32K bytes

public:

   //! Write DoIp header information into buffer (uint8_t array)
   //!
   //! \param[in] f_payloadType
   //! \param[in] f_payloadLength
   //! \param[out] f_doipHeader_p
   static void setDoipHeader( uint16_t f_payloadType, uint32_t f_payloadLength, uint8_t* f_doipHeader_p );

   //! Write DoIp header information into buffer
   //!
   //! \param[in] f_payloadType
   //! \param[in] f_payloadLength
   //! \param[out] f_doipHeader_p
   static void setDoipHeader( uint16_t f_payloadType, uint32_t f_payloadLength, DoIpBuffer& f_doipBuffer );

   //! join and delete a thread
   static void vDeleteThread( DoIP_IThread*& doipThread );

   //! enable or disable communication
   //!
   //! \param[in] f_value -- true to enable communication, false to disable
   static void setEnableCommunication( bool f_value )
   {
      DIA_TR_SCOPE();
      DIA_TR_INF( "Setting communication to %s", f_value ? "enabled" : "disabled" );
      s_enableCommunication = f_value;
   }

   //! Get status of communication
   //!
   //! \retval true  Communication is enabled
   //! \retval false Communication is disabled
   static bool getEnableCommunication()
   {
      return s_enableCommunication;
   }

private:
   tclEthernetBus& oEthBus;
   DoIP_Factory&   oFactory;
   sockaddr_in     IPv4;
   sockaddr_in     IPv4_bcast;
   sockaddr_in6    IPv6;

   std::list<DoIP_Connection*> oDoIP_Connections; //!< list of possible testers and their instances including routing config

   DoIPServerBase* poDoIP_Server;                 //!< active DoIP server from local application, may be NULL, if none exists

   DoIP_ConfigType DoIPConfig;

   static bool s_shutdownActive;

   // maximum number of configured tester connections. It is initialized with 0U to see when it has been read from the properties.
   // The value which is read via properties will always be != 0U, i.e. this allows us to only read the property once.
   uint8_t m_maxTesterConnections { 0U };

   void vStartServers();

   static void setShutdownFlag( bool f_flag = true )
   {
      DIA_TR_SCOPE();
      s_shutdownActive = f_flag;
   }

   // UDP
   void vStartUDPServer();
   void vStartUDPBroadcastServer();

   DoIP_Socket* m_socketUdp_p { nullptr };      /*!< Socket file descriptor UDP connection */
   DoIP_Socket* m_socketUdpBcast_p { nullptr }; /*!< Socket file descriptor UDP broadcast connection */

   uint8_t udpState;

   uint8_t DoIPUDPDiscoveryCounter;
   typedef struct
   {
      uint8_t*    buffer;
      uint8_t     udpQueueState;
      sockaddr_in remoteAddr;
   } tUDPQueue;
   tUDPQueue arUDPQueue[DOIP_CFG_MaxUDPQueueSize];

   static uint32_t const s_ipCheckInterval { 1000U }; //ms
   static bool           s_enableCommunication;

   // TCP
   void vStartTCPServer();

   DoIP_Socket*     m_socketTcpServer_p { nullptr };
   DoIP_IThread*    m_tcpServerThread_p { nullptr };    /*!< Thread to handle the Ethernet server*/
   DoIP_IThread*    m_udpReadThread_p { nullptr };      /*!< Thread to handle the Ethernet read,write,Rx and Tx states*/
   DoIP_IThread*    m_udpBroadcastThread_p { nullptr }; /*!< Thread to handle the Ethernet read,write,Rx and Tx states*/
   DoIP_EventThread m_eventThread;                      /*!< Thread to handle internal events */

   DoIP_TimerManager                                     m_timerManager;
   DoIP_Timer<DoIP_Protocol, TimeoutVehicleAnnouncement> m_timerVehicleAnnouncement;
   DoIP_Timer<DoIP_Protocol, TimeoutCheckIP>             m_timerCheckIp;
   DoIP_Event<DoIP_Protocol, EventConnectionDead>        m_eventConnectionDead;

   bool bReadNextFrameUDP( DoIP_Socket* f_socket_p );

   bool bAcceptNextConnectionTCP();

   static void* pvTCPServerThread( void* f_parent_p );

   static void* pvUDPReadThread( void* f_parent_p );

   static void* pvUDPBroadcastThread( void* f_parent_p );

   //! This function sends the vehicle announcement response message
   //! to the socket address given by f_RemoteAddr via UDP channel
   void sendVehicleAnnouncementMsg( sockaddr_in f_remoteAddr );

   //! This function sends the vehicle announcement message via
   //! one broadcast message per active network device
   void sendVehicleAnnouncementMsgOnAllNetworkDevices();

   //! This function returns a socket address which can be used for UDP broadcasts
   sockaddr_in getUdpBroadcastAddr();

   bool sendUdp( uint8_t* f_buffer_p, uint32_t f_payLoadLength, sockaddr_in& f_remoteAddr_r );
};

} // namespace doip

} // namespace dia

#endif // DIA_PLUGIN_DOIP_DOIP_PROTOCOL_H_INCLUDED
