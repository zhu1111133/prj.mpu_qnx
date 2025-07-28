/*!
 * \file
 *
 * \brief      A DoIP connection reflects and manages the connection of this
 *             host and the DoIP tester. It contains the routing tables and
 *             instantiates channels on activation request.
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DOIP_DOIP_CONNECTION_H_INCLUDED
#define DIA_PLUGIN_DOIP_DOIP_CONNECTION_H_INCLUDED

// project headers
#include <dia_core_types.h>
#include "DoIP_ServerCfg.h"
#include "DoIP_Timer.h"
#include "DoIP_Protocol.h"
#include "DoIP_Lock.h"
#include "DoIP_Buffer.h"
#include "DoIP_AliveCheckStatemachine.h"
#include "DoIP_RoutingActivationStatemachine.h"
#include "DoIP_RXConnectionStatemachine.h"
#include "DoIP_TXConnection.h"

// 3rd library headers

// C++ standard library headers

namespace dia {

namespace doip {

class DoIP_Channel;
class DoIPServerBase;
class DoIP_Socket;
class DoIP_IThread;

class DoIP_Connection
{
public:
   enum class SocketConnectionState : uint8_t
   {
      offline                  = 0x00U,
      offlineOpenRequested     = 0x01U,
      online                   = 0x02U,
      onlineCloseNeeded        = 0x03U,
      onlineCloseRequested     = 0x04U,
      onlineSyncCloseRequested = 0x05U
   };

   class TimeoutAliveCheck
   {
   };
   class TimeoutInactivity
   {
   };
   class TimeoutRoutingActivationPoll
   {
   };
   class TimeoutHandleMessages
   {
   };

   // Must not be copied or assigned to prevent multiple close calls
   // for socketFd member in destructor.
   DoIP_Connection( const DoIP_Connection& obj ) = delete;

   DoIP_Connection& operator =( const DoIP_Connection& obj ) = delete;

   DoIP_Connection( DoIP_Factory& oFactory, DoIP_Protocol& oServer, DoIP_Socket* pSocket );

   virtual ~DoIP_Connection();

   virtual void vTraceStackDump() const;
   virtual DoIPServerBase* poGetDoIPServer();
   virtual bool bRemove( DoIP_Channel* f_channel_p );
   virtual void vConnectionOpen(); // immediate open for usage, called DoIP_Protocol on opened socket
   virtual bool bConnectionIsActive();
   virtual void vConnectionClose();
   virtual bool bChannel_Transmit( DoIP_Channel* poChannel, uint8_t const au8Data[], uint32_t u32Len );

   virtual uint16_t u16GetTesterAddress()
   {
      return m_activeTesterCfg.isValid() ? m_activeTesterCfg.getTesterAddr() : DOIP_TESTER_ADDRESS_INIT;
   }

   virtual uint8_t u8GetTesterPriority()
   {
      return m_activeTesterCfg.isValid() ? m_activeTesterCfg.getTesterPriority() : DoIP_ActiveTesterCfg::cu8TesterPriorityInit;
   }

   virtual void vRoutingActivationAuthenticationResp( bool Authentified, uint8_t* AuthenticationResData );
   virtual bool bCheckRoutingActivationRegistrationStatus( uint8_t registrationStatus );
   virtual int iGetSocket();
   virtual DoIP_Lock& getLock();
   virtual bool isDead() const;
   virtual void join();

   virtual void onAliveCheckResult( uint16_t sourceAddr, bool isAlive );
   virtual void onEvent( TimeoutAliveCheck& evt );
   virtual void onEvent( TimeoutInactivity& evt );
   virtual void onEvent( TimeoutRoutingActivationPoll& evt );
   virtual void onEvent( TimeoutHandleMessages& evt );

   // helper to assemble doip-header
   static void setDoipHeader( uint16_t payloadType, uint32_t payloadLength, DoIpBuffer& f_doipBuffer );

   bool bSendMessage( const uint8_t* data, bool isDiagMessage );
   void vSetGeneralInactivity();
   uint8_t u8CheckDiagMsgHeader();
   void vHandleMessagesTx();
   uint32_t getAckNackResponseLength();
   ssize_t readNBytes( uint8_t* f_destinationBuffer_p, uint32_t const f_numBytesRequested ) const;
   void vRoutingActivationPrepareResponse( uint8_t f_responseCode, const uint8_t* f_oem_p );
   bool bIsRoutingActivationTypeSupported( uint8_t activationType );
   void vCheckRoutingConfirmation( uint16_t sourceAddr, uint8_t activationType );

   // close the connection
   virtual void vConnectionCloseInternal( bool isSoConModeChg ,bool isRST = false);

   // dispatch complete doip-message accoding to payload-type
   void vHandleRxMsgComplete();
   void vAliveCheckRequest();
   void vChannelCloseAll();
   void vSetInitialInactivity();

   DoIP_ActiveTesterCfg const & getActiveTesterCfg() const
   {
      return m_activeTesterCfg;
   }

   void resetActiveRouteCfg()
   {
      m_activeRouteCfg = DoIP_ActiveRouteCfg();
   }

   void setActiveRouteCfg( uint8_t const f_route, DoIP_RoutingActivationCfg const& f_routingActivationCfg )
   {
      m_activeRouteCfg = DoIP_ActiveRouteCfg( f_route, f_routingActivationCfg );
   }

   DoIP_ActiveRouteCfg const & getActiveRouteCfg() const
   {
      return m_activeRouteCfg;
   }

   uint32_t getTcpBufferSize() const
   {
      return m_tcpBufferSize;
   }

   DoIP_Socket* getSocketPointer()
   {
      return m_socket_p;
   }

   SocketConnectionState const & getSocketConnectionState() const
   {
      return m_socketConnectionState;
   }

   const DoIP_Channel* getCurrentChannel() const
   {
      return m_currentChannel_p;
   }

   DoIP_Channel* getCurrentChannel()
   {
      return m_currentChannel_p;
   }

   void updateCurrentChannel( uint16_t const f_targetAddr )
   {
      m_currentChannel_p = poFindChannel( f_targetAddr );
   }

   bool bCheckHeader( uint8_t const f_protVer, uint8_t const f_invProtVer, uint16_t const f_payloadType, uint32_t const f_payloadLength, uint8_t& f_respCode, bool const f_isTP )
   {
      return m_protocol.bCheckHeader( f_protVer, f_invProtVer, f_payloadType, f_payloadLength, f_respCode, f_isTP );
   }

   bool bIsSourceAddressRegisteredToOtherConnection( DoIP_Connection* f_connection_p, uint16_t const f_sourceAddr, DoIP_Connection** f_connection_pp )
   {
      return m_protocol.bIsSourceAddressRegisteredToOtherConnection( f_connection_p, f_sourceAddr, f_connection_pp );
   }

   bool bIsSourceAddressNotYetRegistered( uint16_t const f_sourceAddr )
   {
      return m_protocol.bIsSourceAddressNotYetRegistered( f_sourceAddr );
   }

   bool isAuthorizationRequired() const
   {
      return m_protocol.isAuthorizationRequired();
   }

   bool isConfirmationRequired() const
   {
      return m_protocol.isConfirmationRequired();
   }

   DoIPServerBase* getDoIPServer()
   {
      return m_protocol.poGetDoIPServer();
   }

   static const uint32_t TCPSOCKET_LISTENER_STACKSIZE = ( 96U * 1024U );

protected:
   // check received doip-header (start of each doip-message)
   void vHandleRxDoipHeader();

   // handle doip-meesage DOIP_PAYLOAD_TYPE_ROUTING_ACTIVATION_REQ
   void vHandleRxRoutingActivationRequest();

   // handle doip-meesage DOIP_PAYLOAD_TYPE_DIAG_MSG
   void vHandleRxAliveCheckResp();

   DoIP_Channel* poFindChannel( uint16_t targetAddr );

   void vOpenTCP();
   void vCloseTCP();

   bool bCheckTaConfiguration();   // check if target address is contained in activated route
   bool bCheckTaAtConfiguration(); // check if route to target is activated
   void vDiagnosticMessageAcknowledgeTxConfirmation();
   void vDiagnosticMessageTxConfirmation();
   void vGenericAcknowledgeTxConfirmation();

   void vRoutingActivationTxConfirmation();

   void vAliveCheckTxPrepareRequest();
   void vAliveCheckRxHandle();
   bool bAliveCheckIsActive();

   bool readNextFrameTcp();

   static void* s_tcpReadThread( void* f_parent_p );

   // member variables

   DoIP_ActiveTesterCfg m_activeTesterCfg;
   DoIP_ActiveRouteCfg  m_activeRouteCfg;

   std::list<DoIP_Channel*> m_activeChannels;       //!< targets that are activated by current route and connection is established
   DoIP_Channel*            m_currentChannel_p;
   sockaddr_in              m_remoteAddr;
   sockaddr_in6             m_remoteAddrIpv6;

   // TCP socked connection state
   SocketConnectionState m_socketConnectionState;

   DoIP_AliveCheckStatemachine        m_AC;
   DoIP_RoutingActivationStatemachine m_RA;
   std::shared_ptr<TxConnection>      m_txConnection_sp { nullptr };
   DoIP_RXConnectionStatemachine      m_RX;

   /// @brief Pointer to main thread for reading messages.
   ///        Uses thread function s_tcpReadThread
   DoIP_IThread* m_tcpReadThread_p;

   DoIP_Protocol& m_protocol;
   DoIP_Factory&  m_factory;
   DoIP_Socket*   m_socket_p;

   //! duration until first timeout in milliseconds
   static uint32_t const s_timerHandleMessagesMs { 10U };

   // timer
   DoIP_Timer<DoIP_Connection, TimeoutAliveCheck>            m_timerAliveCheck;
   DoIP_Timer<DoIP_Connection, TimeoutInactivity>            m_timerInactivity;
   DoIP_Timer<DoIP_Connection, TimeoutRoutingActivationPoll> m_timerRoutingActivationPoll;
   DoIP_Timer<DoIP_Connection, TimeoutHandleMessages>        m_timerHandleMessages;

   const uint32_t m_generalInactivityTime;
   const uint32_t m_initialInactivityTime;
   const uint32_t m_aliveCheckResponseTimeout;
   const uint32_t m_tcpMaxRequestSize;
   const uint32_t m_tcpBufferSize;

   int32_t m_threadPrio { dia::DIA_DEFAULT_THREAD_PRIORITY };    //!< Priority  which shall be used for thread creation step (can be overwritten via ConfigItem)
   int32_t m_threadSched { dia::DIA_DEFAULT_THREAD_SCHEDULER };  //!< Scheduler which shall be used for thread creation step (can be overwritten via ConfigItem)
};

} // namespace doip

} // namespace dia

#endif // DIA_PLUGIN_DOIP_DOIP_CONNECTION_H_INCLUDED
