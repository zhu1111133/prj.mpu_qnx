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
 * \copyright  (c) 2018 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DOIP_DOIP_PROTOCOL_H_INCLUDED
#define DIA_PLUGIN_DOIP_DOIP_PROTOCOL_H_INCLUDED

// project headers
#include "DoIP_ServerCfg.h"
#include "DoIP_ServerUtils.h"
#include "DoIP_Timer.h"
#include "DoIP_Event.h"
#include "ethernetbus.h"
#include "DoIP_Buffer.h"

// 3rd library headers

// C++ standard library headers
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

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
private:

   static const DoIP_TesterCfg mDefaultTesterCfg;
   uint16_t                    mTesterAddr { DOIP_TESTER_ADDRESS_INIT };
   DoIP_TesterCfg const*       mTesterCfg { nullptr };
   bool                        mAddressValid { false };

public:
   static const uint8_t cu8TesterPriorityInit = 0U;

   DoIP_ActiveTesterCfg( bool isvalidAddress = false )
      : mAddressValid( isvalidAddress )
   {
   }

   DoIP_ActiveTesterCfg( uint16_t testerAddr, DoIP_TesterCfg const& testerCfg, bool isvalidAddress )
      : mTesterAddr( testerAddr ),
        mTesterCfg( &testerCfg ),
        mAddressValid( isvalidAddress )
   {
   }

   DoIP_TesterCfg const& getTesterCfg() const
   {
      if( mTesterCfg )
      {
         return *mTesterCfg;
      }

      return mDefaultTesterCfg;
   }

   uint16_t getTesterAddr() const
   {
      return mTesterAddr;
   }

   uint8_t getTesterPriority() const
   {
      uint8_t testerPriority { cu8TesterPriorityInit };

      if( nullptr != mTesterCfg )
      {
         testerPriority = mTesterCfg->priority;
      }

      return testerPriority;
   }

   bool isValid() const
   {
      return mTesterCfg != nullptr;
   }

   bool isAddressValid() const
   {
      return mAddressValid;
   }
};

class DoIP_ActiveRouteCfg
{
private:
   static const DoIP_RoutingActivationCfg mDefaultRoutingActivationCfg;
   uint8_t                                mRoute { 0U };
   DoIP_RoutingActivationCfg const*       mRoutingActivationCfg { nullptr };

public:
   DoIP_ActiveRouteCfg()
      : mRoutingActivationCfg( &mDefaultRoutingActivationCfg )
   {
   }

   DoIP_ActiveRouteCfg( uint8_t route, DoIP_RoutingActivationCfg const& routingActivationCfg )
      : mRoute( route ),
        mRoutingActivationCfg( &routingActivationCfg )
   {
   }

   DoIP_RoutingActivationCfg const& getRoutingActivationCfg() const
   {
      if( mRoutingActivationCfg )
      {
         return *mRoutingActivationCfg;
      }

      return mDefaultRoutingActivationCfg;
   }

   bool isValid() const
   {
      return mRoutingActivationCfg != &mDefaultRoutingActivationCfg;
   }

   uint8_t getRoute() const
   {
      return mRoute;
   }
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

public:
   DoIP_Protocol( DoIP_Factory& oDoIPFactory, tclEthernetBus& oBus, DoIPLocalCfg const& localCfg );

   virtual void shutdown();

   virtual ~DoIP_Protocol();

   virtual void vTraceStackDump( void ) const;

   virtual uint16_t getNodeAddress()
   {
      return cu16NodeAddress;
   }
   const std::string m_EthernetNameParent;
   const std::string m_EthernetInterface;
   const uint16_t cu16NodeAddress;
   const uint32_t m_vehicleAnnouncementInterval;
   const uint32_t m_generalInactivityTime;
   const uint32_t m_initialInactivityTime;
   const uint32_t m_aliveCheckResponseTimeout;
   const uint8_t  m_vehicleAnnouncementRepetition;
   const uint32_t m_tcpBufferSize;
   const uint32_t m_tcpMaxRequestSize;
   const uint32_t m_udpBufferSize;
   const uint32_t m_initialVehicleAnnouncementTime;
   static uint8_t m_doIpProtocolVersion;
   static uint8_t m_doIpProtocolVersionInv;

   virtual void vGetEIDGID( uint8_t* au8EID, uint8_t* au8GID ) const;
   virtual void vSetVIN( uint8_t const acVIN[], uint8_t u8VINlen );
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
   virtual uint32_t getTCPMaxRequestSize() const;

   virtual void vLocalIpAddrAssignmentChg( bool bConnected, sockaddr_in IPv4, sockaddr_in IPv4_bcast, sockaddr_in6 IPv6 ); // called by EthernetBus on IP change or if-up / if-down

   //   virtual void vCloseTCPSocket(int iSocket);
   virtual bool bRegister( DoIPServerBase* poServer );
   virtual bool bRemove( DoIPServerBase* poServer );
   virtual DoIPServerBase* poGetDoIPServer();

   virtual void vPowerModeResponse( uint8_t powerState );
   virtual void vRoutingActivationAuthenticationResp( bool Authentified, uint8_t* AuthenticationResData );

   virtual bool bIsSourceAddressRegisteredToOtherConnection( DoIP_Connection* poThis, uint16_t sourceAddr, DoIP_Connection** poOther );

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

   //! get the timer-manager of the doip-stack.
   virtual DoIP_TimerManager& getTimerManager()
   {
      return mTimerManager;
   }

protected:
   void vConnectionCloseAll( void );

   void vOpenUDP();
   void vCloseUDP();
   void vHandleMessages();
   void vSendMessage( uint8_t queueIdx );
   void vEntityStatus_HandleRequest( uint8_t queueIdx );
   void vPowermode_HandleRequest( uint8_t queueIdx );
   void vVehicleIdentification_HandleRequest( uint8_t queueIdx );
   void vVehicleIdentification_HandleEIDRequest( uint8_t queueIdx );
   void vVehicleIdentification_HandleVINRequest( uint8_t queueIdx );
   void vVehicleIdentification_PrepareMessage( uint8_t* buffer );

   static bool bCheckVersionInfo( uint8_t protVer, uint8_t invProtVer, uint16_t payloadType );
   static bool bCheckPayloadType( uint16_t payloadType, bool isTP );
   static bool bCheckPayloadLength( uint16_t payloadType, uint32_t payloadLength );
   void vRxIndication( uint8_t au8UdpBuffer[], uint32_t u32RecvBytes, sockaddr_in& remoteaddr );

   DoIP_Connection* FindConnection( int iSocket, bool bRemove = false );

   static const uint8_t  cu8UDPThreadPriority       = 40U;
   static const uint8_t  cu8TCPThreadPriority       = 41U;
   static const uint32_t TCPSOCKET_SERVER_STACKSIZE = ( 2U * 4096U );  // 8192 bytes

public:

   static void setDoipHeader( uint16_t payloadType, uint32_t payloadLength, uint8_t* doipHeader );
   static void setDoipHeader( uint16_t payloadType, uint32_t payloadLength, DoIpBuffer& f_doipBuffer );

   //! join and delete a thread
   static void vDeleteThread( DoIP_IThread*& doipThread );

private:
   tclEthernetBus& oEthBus;
   DoIP_Factory&   oFactory;
   sockaddr_in     IPv4;
   sockaddr_in     IPv4_bcast;
   sockaddr_in6    IPv6;

   std::list<DoIP_Connection*> oDoIP_Connections; //!< list of possible testers and their instances including routing config

   DoIPServerBase* poDoIP_Server;                 //!< active DoIP server from local application, may be NULL, if none exists

   DoIP_ConfigType DoIPConfig;

   void vStartServers();

   // UDP
   void vStartUDPServer();
   void vStartUDPBroadcastServer();

   DoIP_Socket* iSocket_UDP;       /*!< Socket file descriptor UDP connection */
   DoIP_Socket* iSocket_UDP_bcast; /*!< Socket file descriptor UDP broadcast connection */

   uint8_t udpState;

   uint8_t DoIPUDPDiscoveryCounter;
   typedef struct
   {
      uint8_t*    buffer;
      uint8_t     udpQueueState;
      sockaddr_in remoteAddr;
   } tUDPQueue;
   tUDPQueue arUDPQueue[DOIP_CFG_MaxUDPQueueSize];

   static uint32_t const cu32IPCheckInterval { 1000U }; //ms

   // TCP
   void vStartTCPServer();

   DoIP_Socket* iSocket_TCP_Server;

   DoIP_IThread*    pTCPServerThread;    /*!< Thread to handle the Ethernet server*/
   DoIP_IThread*    pUDPReadThread;      /*!< Thread to handle the Ethernet read,write,Rx and Tx states*/
   DoIP_IThread*    pUDPBroadcastThread; /*!< Thread to handle the Ethernet read,write,Rx and Tx states*/
   DoIP_EventThread mEventThread;        /*!< Thread to handle internal events */

   DoIP_TimerManager                                     mTimerManager;
   DoIP_Timer<DoIP_Protocol, TimeoutVehicleAnnouncement> mTimerVehicleAnnouncement;
   DoIP_Timer<DoIP_Protocol, TimeoutCheckIP>             mTimerCheckIP;
   DoIP_Event<DoIP_Protocol, EventConnectionDead>        mEventConnectionDead;

   bool bReadNextFrameUDP( DoIP_Socket* socket );
   bool bAcceptNextConnectionTCP( void );
   static void* pvTCPServerThread( void* pvParent );
   static void* pvUDPReadThread( void* pvParent );
   static void* pvUDPBroadcastThread( void* pvParent );

   //! This function sends the vehicle announcement response message
   //! to the socket address given by f_RemoteAddr via UDP channel
   void sendVehicleAnnouncementMsg( sockaddr_in f_RemoteAddr );

   //! This function sends the vehicle announcement message via
   //! one broadcast message per active network device
   void sendVehicleAnnouncementMsgOnAllNetworkDevices();

   //! This function returns a socket address which can be used for UDP broadcasts
   sockaddr_in getUdpBroadcastAddr();

   bool sendUdp( uint8_t* buffer, uint32_t payLoadLength, sockaddr_in& remoteAddr );
};

} // namespace doip

} // namespace dia

#endif // DIA_PLUGIN_DOIP_DOIP_PROTOCOL_H_INCLUDED
