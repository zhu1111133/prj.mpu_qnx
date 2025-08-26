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
 * \copyright  (c) 2017-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "doipcommon/DoIP_RoutingActivation.h"
#include "DoIP_Channel.h"
#include "DoIP_Connection.h"
#include "DoIP_DoIPServerBase.h"
#include "DoIP_Factory.h"
#include "DoIP_IThread.h"
#include "DoIP_ServerCfg.h"
#include "DoIP_Socket.h"

#include <dia_ConfigurationManager.h>
#include <dia_Logger.h>
#include <dia_Profiler.h>
#include <dia_ThreadMonitor.h>
#include <dia_Tracelogger.h>
#include <dia_utilities.h>
#include <DoIP_P2PeakMeasurementHandler.h>

// 3rd library headers

// C++ standard library headers
#include <algorithm>
#include <cerrno>
#include <cstring>
#include <sched.h>
#include <string.h>

namespace dia {

namespace doip {

// ------------------------------------------------------------------------------------------------

DoIP_Connection::DoIP_Connection( DoIP_Factory& f_factory_r, DoIP_Protocol& f_protocol_r, DoIP_Socket* f_socket_p )
   : m_RA( this ),
     m_RX( this, f_protocol_r.getTCPMaxMessageSize(), f_protocol_r.getTCPBufferSize() ),
     m_protocol( f_protocol_r ),
     m_factory( f_factory_r ),
     m_socket_p( f_socket_p ),
     m_timerAliveCheck( "timerAliveCheck", f_protocol_r.getTimerManager(), *this ),
     m_timerInactivity( "timerInactivity", f_protocol_r.getTimerManager(), *this ),
     m_timerRoutingActivationPoll( "timerRoutingActivationPoll", f_protocol_r.getTimerManager(), *this ),
     m_timerHandleMessages( "timerHandleMessages", f_protocol_r.getTimerManager(), *this ),
     m_generalInactivityTime( f_protocol_r.getGeneralInactivityTime() ),
     m_initialInactivityTime( f_protocol_r.getInitialInactivityTime() ),
     m_aliveCheckResponseTimeout( f_protocol_r.getAliveCheckResponseTimeout() ),
     m_tcpMaxMessageSize( f_protocol_r.getTCPMaxMessageSize() ),
     m_tcpBufferSize( f_protocol_r.getTCPBufferSize() )
{
   // assert if 'm_socket_p' is nullptr
   DOIP_ASSERT( m_socket_p != nullptr );

   // store 'sockaddr_in' and 'sockaddr_in6' in member variables
   memset( &m_remoteAddr, 0, sizeof( sockaddr_in ) );
   memset( &m_remoteAddrIpv6, 0, sizeof( sockaddr_in6 ) );

   // Create main thread for reading messages from socket.
   m_tcpReadThread_p = m_factory.createThread( "DoIP@TCP" );
   DOIP_ASSERT( nullptr != m_tcpReadThread_p );

   DIA_TR_INF( "DoIP_Connection::DoIP_Connection()this=%p\n", this );

   // initialize TxConnectionStateMachine
   m_txConnection_sp = std::make_shared<TxConnection>( "TxConnectionStateMachine", this, m_tcpMaxMessageSize );
   m_txConnection_sp->setup();

   // Try to overwrite default thread prio and scheduler policy by values from ConfigItem
   //  - if no values are provided we will use default values defined for all threads
   auto const threadInfo_ConfigItem { dia::ukernel::queryConfigurationItem( { "DoIP", "Server", "Thread" } ) };

   if( nullptr != threadInfo_ConfigItem )
   {
      threadInfo_ConfigItem->getAttributeByID( "Priority", m_threadPrio );
      DIA_TR_INF( "DoIP Connection Thread Priority  == %d", m_threadPrio );
      threadInfo_ConfigItem->getAttributeByID( "Scheduler", m_threadSched );
      DIA_TR_INF( "DoIP Connection Thread Scheduler == %d", m_threadSched );
   }
}

// ------------------------------------------------------------------------------------------------

/// @brief Destructor
DoIP_Connection::~DoIP_Connection()
{
   DIA_TR_SCOPE();

   m_txConnection_sp->tearDown();

   // close connection
   vConnectionCloseInternal( false );

   // cleanup socket memory
   delete m_socket_p;
   m_socket_p = nullptr;

   // cleanup read thread memory
   delete m_tcpReadThread_p;
   m_tcpReadThread_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

/// @brief cancellation function called when other higher prio tester comes
/// @return
void DoIP_Connection::vCancelConnection()
{
   DIA_TR_SCOPE();

   for( auto channel_it = m_activeChannels.begin(); channel_it != m_activeChannels.end(); ++channel_it )
   {
      ( *channel_it )->vCallCancelEvent();
      break;
   }
}

// ------------------------------------------------------------------------------------------------

/// @brief Trace method
void DoIP_Connection::vTraceStackDump() const
{
   DIA_TR_SCOPE();

   if( !m_activeTesterCfg.isValid() )
   {
      DIA_TR_INF( "\t\t\tDoIP_Connection: m_activeTesterCfg invalid" );
   }
   else
   {
      uint16_t u16ActiveRoute = ( m_activeRouteCfg.isValid() ) ? m_activeRouteCfg.getRoute() : 0x100U;

      DIA_TR_INF( "\t\t\tDoIP_Connection: addr=0x%02X actroute=0x%02X actchans=%zu",
                  m_activeTesterCfg.getTesterAddr(), u16ActiveRoute, m_activeChannels.size() );

      std::map<uint8_t, DoIP_RoutingActivationCfg>::const_iterator cfg;

      for( cfg = m_activeTesterCfg.getTesterCfg().oRouteActCfg.begin(); cfg != m_activeTesterCfg.getTesterCfg().oRouteActCfg.end(); cfg++ )
      {
         DIA_TR_INF( "\t\t\t\tRoute: actnum=0x%02X authrequ=%u targets=%zu",
                     cfg->first, cfg->second.bAuthRequ, cfg->second.targetCfg.size() );
      }
   }

   std::list<DoIP_Channel*>::const_iterator channel;

   for( channel = m_activeChannels.begin(); channel != m_activeChannels.end(); channel++ )
   {
      ( *channel )->vTraceStackDump();
   }

   DIA_TR_INF( "\t\t\tsocketConnectionState=%u", m_socketConnectionState );

   DIA_TR_INF( "\t\t\troutingActivation.routingActivationState=%u", m_RA.getState() );
   DIA_TR_INF( "\t\t\troutingActivation.routingActivationStatus=%u", m_RA.getRAStatus() );
   DIA_TR_INF( "\t\t\troutingActivation.m_testerAddress=0x%04x", m_RA.getTesterAddress() );
   DIA_TR_INF( "\t\t\troutingActivation.m_type=%u", m_RA.getType() );
   m_RX.traceData();
   DIA_TR_INF( "\t\t\taliveCheck.m_state=%u", m_AC.getState() );
}

// ------------------------------------------------------------------------------------------------

/// @brief getter for DoIPServer from protocol object
/// @return pointer to doIPServer
DoIPServerBase* DoIP_Connection::poGetDoIPServer()
{
   return m_protocol.poGetDoIPServer();
}

// ------------------------------------------------------------------------------------------------

/// @brief remove method for channels
/// @param f_channel_p pointer to the to be removed channel
/// @return true if channel was removed, otherwise false
bool DoIP_Connection::bRemove( DoIP_Channel* f_channel_p )
{
   DIA_TR_SCOPE();
   DOIP_ASSERT_RETURN_VAL( f_channel_p, false );
   DIA_TR_INF( "channel=0x%02X", f_channel_p->cu16TargetAddress );

   std::list<DoIP_Channel*>::iterator channel;

   for( channel = m_activeChannels.begin(); channel != m_activeChannels.end(); channel++ )
   {
      if( *channel == f_channel_p )
      {
         m_activeChannels.erase( channel );

         return true;
      }
   }

   return false;
}

// ------------------------------------------------------------------------------------------------

/// @brief method to open a tcp socket connection
void DoIP_Connection::vConnectionOpen()
{
   DIA_TR_SCOPE();
   DOIP_ASSERT_RETURN( m_socket_p != nullptr );
   DIA_TR_INF( "socketConnectionState=%u socket=%p socketfd=%d", m_socketConnectionState, m_socket_p, m_socket_p->getFd() );

   if( SocketConnectionState::offline == m_socketConnectionState )
   {
      int       error_code;
      socklen_t error_code_size = sizeof( error_code );

      if( m_socket_p->getsockopt( SOL_SOCKET, SO_ERROR, &error_code, &error_code_size ) == 0 )
      {
         int optval = 1;

         if( m_socket_p->setsockopt( IPPROTO_TCP, TCP_NODELAY, &optval, sizeof( optval ) ) < 0 )
         {
            DIA_TR_WRN( "Cannot change TCP_NODELAY" );
         }

         if( nullptr != m_tcpReadThread_p )
         {
            m_tcpReadThread_p->setStackSize( TCPSOCKET_LISTENER_STACKSIZE + m_tcpBufferSize );

            /* start the reading thread for the TCP sockets */
            m_tcpReadThread_p->setScheduler( m_threadSched );
            m_tcpReadThread_p->setPriority( m_threadPrio );

            if( m_tcpReadThread_p->start( DoIP_Connection::s_tcpReadThread, this ) )
            {
               DIA_TR_INF( "Thread created with Name %s", m_tcpReadThread_p->getName().c_str() );
               const std::string thName_str = "DoIP@TCP " + std::to_string( m_tcpReadThread_p->getThreadID() );
               m_tcpReadThread_p->setName( thName_str );
               vOpenTCP();
               m_socketConnectionState = SocketConnectionState::online;
            }
            else
            {
               DIA_TR_FAT( "DoIP TCP Thread is not started" );
            }
         }
      }
      else
      {
         DIA_TR_FAT( "DoIP TCP socket=%d has errors", m_socket_p->getFd() );
      }
   }
}

// ------------------------------------------------------------------------------------------------

/// @brief Checks if socket connection state is 'online'
/// @return true if connection is online, otherwise false
bool DoIP_Connection::bConnectionIsActive()
{
   return( SocketConnectionState::online == m_socketConnectionState );
}

// ------------------------------------------------------------------------------------------------

/// @brief Method for closing the connection
void DoIP_Connection::vConnectionClose()
{
   // Owner (DoIP_Protocol) requests closing of connection.
   // Owner needs us to terminate sync since it will wait for join of our rx-thread
   m_socketConnectionState = SocketConnectionState::onlineSyncCloseRequested;
   vConnectionCloseInternal( false );
}

// ------------------------------------------------------------------------------------------------

void DoIP_Connection::vConnectionCloseInternal( bool isSoConModeChg, bool isRST )
{
   DIA_TR_SCOPE();

   DOIP_ASSERT_RETURN( m_socket_p != nullptr );
   DIA_TR_WRN( "socket=%d modechg=%u socketConnectionState=%u", m_socket_p->getFd(), isSoConModeChg, m_socketConnectionState );

   m_RA.vSetRoutingActivationStatus( false, false, 0, 0 );

   if( DoIP_AliveCheckStatemachine::State::idle != m_AC.getState() )
   {
      // some other connection requested for our SA
      m_protocol.notifyAliveCheckResult( this, m_activeTesterCfg.getTesterAddr(), false );
   }

   /* Socket is online, close could result for 2 reasons */
   /* 1) a close could be requested internally */
   /* 2) a close could be closed from SoAd (error) */

   if( ( SocketConnectionState::online == m_socketConnectionState ) || ( SocketConnectionState::onlineSyncCloseRequested == m_socketConnectionState ) )
   {
      if( SocketConnectionState::online == m_socketConnectionState )
      {
         m_socketConnectionState = SocketConnectionState::onlineCloseRequested;
      }

      /* Connection (in SoAd) may still be open, but from DoIP point of view there closed and internal states are reset */
      vChannelCloseAll();
      vCloseTCP();

      if( !isSoConModeChg )
      {
         if( isRST )
         {
            struct linger lingerCfg;
            lingerCfg.l_onoff  = 1;
            lingerCfg.l_linger = 0;
            auto errorCode = m_socket_p->setsockopt( SOL_SOCKET, SO_LINGER, &lingerCfg, sizeof( lingerCfg ) );

            if( errorCode != 0 )
            {
               DIA_TR_INF( "SO_LINGER could not be set due to error %d", errorCode );
            }

            m_socket_p->close();
         }
         else
         {
            /* Socket in SoAd is open, send close-request to SoAd */
            int retCode = m_socket_p->shutdown( SHUT_RDWR );

            if( 0 != retCode )
            {
               DIA_TR_WRN( "errno %d as string %s ", errno, std::strerror( errno ) );
            }
            else
            {
               DIA_TR_INF( "Socket shutdown done." );
            }
         }
      }
   }

   /* Close for socket was requested and now is closed in SoAd (read thread failed) */
   if( ( isSoConModeChg ) && ( ( SocketConnectionState::onlineCloseRequested == m_socketConnectionState ) || ( SocketConnectionState::onlineSyncCloseRequested == m_socketConnectionState ) ) )
   {
      DIA_TR_INF( "DOIP_CON_ONLINE_CLOSE_REQUESTED." );
      bool const isSyncClose = ( SocketConnectionState::onlineSyncCloseRequested == m_socketConnectionState );
      m_socketConnectionState = SocketConnectionState::offline;

      if( !isSyncClose )
      {
         m_protocol.onConnectionClosed( this );
      }
      m_socket_p->shutdown( SHUT_RDWR );
      m_socket_p->close();
   }
}

// ------------------------------------------------------------------------------------------------

/// @brief Initialize TCP socket if connection is currently inactive
void DoIP_Connection::vOpenTCP()
{
   if( !bConnectionIsActive() )
   {
      // switch RoutingActivation statemachine to 'idle'
      m_RA.resetToIdle();

      // switch AliveCheck statemachine to 'idle'
      m_AC.setState( DoIP_AliveCheckStatemachine::State::idle );

      // init ReceiveConnection statemachine
      // \todo: can we call m_RX.reset() here? Or does this reset too many values?
      m_RX.getPayloadBuffer().setType( 0U );
      m_RX.getPayloadBuffer().setLength( 0U );
      m_RX.setState( DoIP_RXConnectionStatemachine::State::idle );

      // init inactivity timer
      vSetInitialInactivity();
   }
}

// ------------------------------------------------------------------------------------------------

/// @brief Method for closing the TCP socket
void DoIP_Connection::vCloseTCP()
{
   DIA_TR_SCOPE();

   // Reset TCP socket
   if( nullptr != m_currentChannel_p )
   {
      m_currentChannel_p->vTxConfirmation( false );
      m_currentChannel_p = nullptr;
   }
   m_activeTesterCfg = DoIP_ActiveTesterCfg();
   m_activeRouteCfg  = DoIP_ActiveRouteCfg();
   m_RA.resetToIdle();

   // switch AliveCheck statemachine to 'idle'
   m_AC.setState( DoIP_AliveCheckStatemachine::State::idle );
   m_timerAliveCheck.stop();
   // switch ReceiveConnection statemachine to 'idle'
   m_RX.setState( DoIP_RXConnectionStatemachine::State::idle );
}

// ------------------------------------------------------------------------------------------------

void DoIP_Connection::vSetGeneralInactivity()
{
   // \todo check why here m_RA.getTesterAddress( ) will be checked against itself
   if( m_RA.isValid( m_RA.getTesterAddress() ) )
   {
      m_timerInactivity.start( m_generalInactivityTime );
   }
}

// ------------------------------------------------------------------------------------------------

void DoIP_Connection::vSetInitialInactivity()
{
   m_timerInactivity.start( m_initialInactivityTime );
}

// ------------------------------------------------------------------------------------------------

void DoIP_Connection::vHandleMessagesTx()
{
   m_txConnection_sp->acceptEvent( DoIP_TXConnectionFSM::FsmEvent::evHandleMessages, nullptr, DIA_SUCCESS );

   if( m_RX.isInStateReadyToSend() || m_txConnection_sp->isInStateReadyToSend() )
   {
      m_timerHandleMessages.start( s_timerHandleMessagesMs );
   }
}

// ------------------------------------------------------------------------------------------------

bool DoIP_Connection::bSendMessage( uint8_t const* f_data_p, bool f_isDiagMessage )
{
   DIA_TR_SCOPE();
   bool isExecuted { false };

   DOIP_ASSERT_RETURN_VAL( m_socket_p != nullptr, isExecuted );

   // Copy values from buffer
   uint16_t payloadType { DoIP_ServerUtils::getU16( &f_data_p[DOIP_MSG_POS_PAYLOAD_TYPE] ) };
   uint32_t payloadLength { DoIP_ServerUtils::getU32( &f_data_p[DOIP_MSG_POS_PAYLOAD_LENGTH] ) };

   int32_t s32BufferLen { static_cast<int32_t>( payloadLength + DOIP_HEADER_SIZE ) };

   DIA_TR_VRB( "payloadType=%04x payloadLength=%u", payloadType, payloadLength );

   auto hexString { dia::ukernel::utils::bin2str( f_data_p, s32BufferLen, ' ', 32U ) };

   switch( payloadType )
   {
      case DOIP_PAYLOAD_TYPE_DIAG_MSG_ACK:
         DIA_TR_MIN( "DoIP_TX_MSG_ACK (%u bytes): %s", s32BufferLen, hexString );
         break;

      case DOIP_PAYLOAD_TYPE_DIAG_MSG_NACK:
         DIA_TR_MIN( "DoIP_TX_MSG_NACK (%u bytes): %s", s32BufferLen, hexString );
         break;

      default:
         DIA_TR_MIN( "DoIP_TX (%u bytes): %s", s32BufferLen, hexString );
         break;
   }

#ifdef DIA_DBG_ENABLE_P2_PEAK_MEASUREMENT
   mP2PeakMeasurementHandler.onSendMsg( s32BufferLen, f_data_p );
#endif
#if defined ( DIA_DBG_ENABLE_GLOBAL_STOPWATCH )
   mStopWatchHandler.onSendMsgPre( s32BufferLen, f_data_p );
#endif

   if( m_socket_p->send( f_data_p, s32BufferLen ) != s32BufferLen )
   {
      DIA_TR_WRN( "failed (isDiag=%u)", f_isDiagMessage );

      if( f_isDiagMessage )
      {
         m_RX.setState( DoIP_RXConnectionStatemachine::State::idle );

         if( m_currentChannel_p != nullptr )
         {
            m_currentChannel_p->vTxConfirmation( false );
            m_currentChannel_p = nullptr;
         }
      }
      else
      {
         vConnectionCloseInternal( false );
      }
   }
   else
   {
      DIA_TR_MIN( "Msg sent via DoIP successfully" );

      // Set inactivity timer once TxConfirmation for any transmission is received
      vSetGeneralInactivity();

      switch( payloadType )
      {
         case DOIP_PAYLOAD_TYPE_GENERIC_HEADER_NACK:
            vGenericAcknowledgeTxConfirmation();
            break;

         case DOIP_PAYLOAD_TYPE_DIAG_MSG_ACK: // fallthrough
         case DOIP_PAYLOAD_TYPE_DIAG_MSG_NACK:
            DIA_TR_INF( "Call of vDiagnosticMessageAcknowledgeTxConfirmation()" );
            vDiagnosticMessageAcknowledgeTxConfirmation();
            break;

         case DOIP_PAYLOAD_TYPE_DIAG_MSG:
            DIA_TR_INF( "Call of vDiagnosticMessageTxConfirmation();" );
            vDiagnosticMessageTxConfirmation();
            break;

         default:
            DIA_TR_INF( "DO nothing" );
            break;
      }

      isExecuted = true;
   }

#if defined ( DIA_DBG_ENABLE_GLOBAL_STOPWATCH )
   mStopWatchHandler.onSendMsgPost( s32BufferLen, f_data_p );
#endif

   // create metering point and attach max 32 bytes of the message which was sent
   std::vector<uint8_t> dataVec( f_data_p, f_data_p + std::min( std::size_t( s32BufferLen ), std::size_t( 32U ) ) );
   DIA_METERING_POINT_WITH_DATA( dia::ukernel::METERPT_HANDLE_DOIP_MSG_SENT, dataVec );

   return isExecuted;
}

// ------------------------------------------------------------------------------------------------

bool DoIP_Connection::bChannel_Transmit( DoIP_Channel* f_channel_p, std::shared_ptr<ukernel::Message> f_msgTx )
{
   DOIP_ASSERT_RETURN_VAL( f_channel_p != nullptr, false );

   if( ( nullptr == f_msgTx ) || ( nullptr == f_msgTx->getData() ) )
   {
      DIA_TR_WRN( "f_msgTx or f_msgTx->getData() is nullptr" );

      return false;
   }

   const uint32_t len { static_cast<uint32_t>( f_msgTx->getData()->size() ) };

   DIA_TR_INF( "TargetAddress[0x%04X]: TX.txState=%u len=%u", f_channel_p->cu16TargetAddress, m_txConnection_sp->getState(), len );
   DIA_TR_VRB( "(%u bytes): %s", len, dia::ukernel::utils::bin2str( f_msgTx->getData()->data(), len, ' ', 32U ).c_str() );

   bool res = false;

   if( !getLock().amIOwner() )
   {
      DIA_TR_WRN( "not lock-owner" );
   }
   else if( !m_activeRouteCfg.isValid() )
   {
      DIA_TR_WRN( "m_activeRouteCfg not valid" );
   }
   else if( !m_txConnection_sp->isInStateIdle() )
   {
      DIA_TR_WRN( "TargetAddress[0x%02X]: failed (invalid TX.txState=%s)",
                  f_channel_p->cu16TargetAddress, m_txConnection_sp->getState() );
   }
   else if( ( len + DOIP_PAYLOAD_LENGTH_DIAG_MSG_MIN + DOIP_HEADER_SIZE ) > m_tcpMaxMessageSize )
   {
      DIA_TR_WRN( "TargetAddress[0x%02X]: failed (invalid len=%u)",
                  f_channel_p->cu16TargetAddress, len );
   }
   else
   {
      if( ( nullptr != m_currentChannel_p ) && ( m_currentChannel_p != f_channel_p ) )
      {
         DIA_TR_WRN( "TargetAddress[0x%02X]: other application [0x%02X] Tx request during processing!",
                     m_currentChannel_p->cu16TargetAddress, f_channel_p->cu16TargetAddress );
      }
      m_currentChannel_p = f_channel_p;

      // Do lock stuff
      PrepareTxMessageParam param( f_msgTx, m_currentChannel_p->cu16TargetAddress, m_activeTesterCfg.getTesterAddr() );

      m_txConnection_sp->acceptEvent( DoIP_TXConnectionFSM::FsmEvent::evLock, &param, DIA_SUCCESS );

      // directly try to send this message now or retry from main loop
      m_RX.vFsmHandleMessages( nullptr );
      vHandleMessagesTx();

      res = true;
      // will be sent from main loop
   }

   return res;
}

// ------------------------------------------------------------------------------------------------

// check DoIp-Header.
// basic handling: eval size of payload
// error-handling:
// - in case of "fatal" errors, send nack and drop connection
// - for other errors: do error-handling after complete message is received

// ------------------------------------------------------------------------------------------------


/// @brief Method for fill out the DoIP header
/// @param payloadType
/// @param payloadLength
/// @param doipHeader Pointer to the to be filled data
/// \todo  Improve safety of parameter doipHeader, there is neither a guarantee that the array has enough elements
///        nor is there an information how many elements are in the array.
void DoIP_Connection::setDoipHeader( uint16_t payloadType, uint32_t payloadLength, DoIpBuffer& f_doipBuffer )
{
   DoIP_Protocol::setDoipHeader( payloadType, payloadLength, f_doipBuffer );
}

// ------------------------------------------------------------------------------------------------

/// @brief Process message after it was read completely. Depended from the payload type,
///        different methods will be called. After processing the message, the status
///        of the ReceiveConnection statemachine will be set back to 'idle'.
void DoIP_Connection::vHandleRxMsgComplete()
{
   DIA_TR_SCOPE();

   // for evaluation by a fitness function we attach max 16 bytes of the received request
   std::vector<uint8_t> dataVec( m_RX.getRxBufferHeader().get(), m_RX.getRxBufferHeader().get() + 8U ); // doip header has a fixed size of 8 bytes
   std::vector<uint8_t> dataVecPayload( m_RX.getPayloadBuffer().get(), m_RX.getPayloadBuffer().get() + std::min( static_cast<std::size_t>( m_RX.getPayloadBuffer().getLength() ), static_cast<std::size_t>( 8U ) ) );
   dataVec.insert( dataVec.end(), dataVecPayload.begin(), dataVecPayload.end() );

   // create metering point and attach max 16 bytes of the received DoIP message
   DIA_METERING_POINT_WITH_DATA( dia::ukernel::METERPT_HANDLE_DOIP_MSG_RECEIVED, dataVec );

   DIA_TR_INF( "connection=0x%02X RX.state=%u RX.getPayloadType()=%u START", m_activeTesterCfg.getTesterAddr(), m_RX.getState(),
               m_RX.getPayloadBuffer().getType() );

   switch( m_RX.getPayloadBuffer().getType() )
   {
      case DOIP_PAYLOAD_TYPE_ROUTING_ACTIVATION_REQ:
      {
         vHandleRxRoutingActivationRequest();
      }
      break;

      case DOIP_PAYLOAD_TYPE_ALIVE_CHECK_RESP:
      {
         vHandleRxAliveCheckResp();
      }
      break;

      case DOIP_PAYLOAD_TYPE_DIAG_MSG:
      {
         m_RX.vFsmHandleRxDiagMsg( nullptr );
      }
      break;

      default:
         // Response has already been sent, no action here
         break;
   }
}

/// @brief Method for processing RoutingActivation messages.
///        Is a subfunction of vHandleRxMsgComplete()
void DoIP_Connection::vHandleRxRoutingActivationRequest()
{
   DIA_TR_SCOPE();
   DIA_TR_VRB( "DOIP_PAYLOAD_TYPE_ROUTING_ACTIVATION_REQ: actState=%d len=%u", m_RA.getState(), m_RX.getPayloadBuffer().getLength() );

   if(
      ( ( m_RX.getPayloadBuffer().getLength() == DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_REQ_11 ) || ( m_RX.getPayloadBuffer().getLength() == DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_REQ_7 ) )
      &&  // TODO RA: Remove below check when adapting RA handling
      ( DoIP_RoutingActivationStatemachine::State::idle == m_RA.getState() )
      )
   {
      auto& rxMessage = m_RA.getReceivedMessage();

      // in case the payloadBuffer length is DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_REQ_11 'oem data' is available
      // in the other case (DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_REQ_7) 'oem data' is not available
      rxMessage.setHasOem( m_RX.getPayloadBuffer().getLength() == DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_REQ_11 );

      // \todo Move code for interpretation of RoutingActivation message to class PayloadBuffer
      rxMessage.setTesterAddress( m_RX.getPayloadBuffer().getSourceAddress() );
      rxMessage.setActivationType( m_RX.getPayloadBuffer().get()[2U] );
      (void) memcpy( rxMessage.getIso(), &m_RX.getPayloadBuffer().get()[3U], static_cast<size_t>( 4U ) );

      if( rxMessage.getHasOem() )
      {
         //don't change endianess/byte order of the OEM field
         (void) memcpy( rxMessage.getOem(), &m_RX.getPayloadBuffer().get()[7U], 4U ); //oem specific
      }
      DIA_TR_INF( "received u16TesterAddr=0x%04x", rxMessage.getTesterAddress() );
      DIA_TR_INF( "m_activeTesterCfg.getTesterAddr()=0x%04x", m_activeTesterCfg.getTesterAddr() );

      if( m_activeTesterCfg.getTesterAddr() != rxMessage.getTesterAddress() )
      {
         // this connection was just instantiated and is virgin, load the routing activation config
         m_activeTesterCfg = m_protocol.rGetTesterCfg( rxMessage.getTesterAddress() );
         DIA_TR_INF( "tester 0x%02X identified (>>0x%02X)", rxMessage.getTesterAddress(), m_activeTesterCfg.getTesterAddr() );
      }
      m_RX.getPayloadBuffer().setCounter( 0U );

      m_RA.setState( DoIP_RoutingActivationStatemachine::State::received );
      m_RA.vFsmRxHandleRequest( nullptr );
   }
   else
   {
      DIA_TR_INF( "len or state not ok" );
   }
}

// ------------------------------------------------------------------------------------------------

/// @brief Method for processing AliveCheck response messages.
///        Is a subfunction of vHandleRxMsgComplete()
void DoIP_Connection::vHandleRxAliveCheckResp()
{
   DIA_TR_VRB( "DOIP_PAYLOAD_TYPE_ALIVE_CHECK_RESP" );

   if( m_RX.getPayloadBuffer().getLength() == DOIP_PAYLOAD_LENGTH_ALIVE_CHECK_RESP )
   {
      uint16_t const startAddress { m_RX.getPayloadBuffer().getU16( 0U ) };
      m_AC.getBuffer().setU16( DOIP_MSG_POS_CONTENT, startAddress );
      m_AC.setState( DoIP_AliveCheckStatemachine::State::received );
      m_RX.getPayloadBuffer().setCounter( 0U );
      vAliveCheckRxHandle();
   }
}

// ------------------------------------------------------------------------------------------------

/// @brief Method for determination of the response length for an ACK / NACK message.
/// @return The determined length.
uint32_t DoIP_Connection::getAckNackResponseLength()
{
   DIA_TR_SCOPE();
   //For negativ response the configuration of the tester (numEchoBytesDiagAckNack) is relevant
   DIA_TR_VRB( "config=%u", m_activeTesterCfg.getTesterCfg().numEchoBytesDiagAckNack );
   DIA_TR_VRB( "want=%u",
               m_tcpBufferSize - ( DOIP_HEADER_SIZE + DOIP_PAYLOAD_LENGTH_DIAG_MSG_MIN + 1U ) );

   uint32_t res { std::min( m_activeTesterCfg.getTesterCfg().numEchoBytesDiagAckNack, static_cast<uint16_t>( m_tcpBufferSize - ( DOIP_HEADER_SIZE + DOIP_PAYLOAD_LENGTH_DIAG_MSG_MIN + 1U ) ) ) };

   DIA_TR_VRB( "res=%u", res );

   return res;
}

// ------------------------------------------------------------------------------------------------

/// @brief Method for checking the message header
/// @return ACK- or NACK-code dependent from the check result
uint8_t DoIP_Connection::u8CheckDiagMsgHeader()
{
   DIA_TR_SCOPE();

   uint8_t retVal { DOIP_DM_NACKCODE_UNDEFINED };

   do
   {
      //check tester start adress is registered to established connection -> nack code 0x02, close socket
      if( !m_RA.isValid( m_RX.getDiagMessageSourceAddress() ) )
      {
         retVal = DOIP_DM_NACKCODE_INVALID_SA;
         break;
      }

      //check TA & SA are connected with current activation -> nack 0x03, discard msg
      if( !bCheckTaConfiguration() )
      {
         retVal = DOIP_DM_NACKCODE_UNKNOWN_TA;
         break;
      }

      //check payload length is bigger than doIPMaxMessageBytes-DOIP_HEADER_SIZE -> nack 0x04, discard msg
      if( ( m_RX.getPayloadBuffer().getLength() + DOIP_HEADER_SIZE ) > m_tcpMaxMessageSize )
      {
         retVal = DOIP_DM_NACKCODE_MSG_TOO_LARGE;
         break;
      }

      //check buffer size is not big enough -> nack 0x05, discard msg

      /*
         else if( doip buffer < pPduInfoType->SduLength )
         {
         retVal = DOIP_DM_NACKCODE_OUT_OF_MEM;
         }
       */
      //check TA is activated -> nack 0x06, discard msg
      if( !bCheckTaAtConfiguration() )
      {
         retVal = DOIP_DM_NACKCODE_TA_UNREACHABLE;
         break;
      }

      retVal = DOIP_DM_ACKCODE_SUCCESS;
   } while( 0 );

   return retVal;
}

// ------------------------------------------------------------------------------------------------

/// @brief Method for checking the target configuration
/// @return true if config is ok, otherwise false
bool DoIP_Connection::bCheckTaConfiguration()
{
   bool retVal = false;

   std::list<DoIP_RoutingActivationTarget>::const_iterator cfg = m_activeRouteCfg.getRoutingActivationCfg().targetCfg.begin();

   if( !m_activeRouteCfg.getRoutingActivationCfg().targetCfg.size() )
   {
      DIA_TR_VRB( "No active routes" );
   }

   for( cfg = m_activeRouteCfg.getRoutingActivationCfg().targetCfg.begin(); ( !retVal && ( cfg != m_activeRouteCfg.getRoutingActivationCfg().targetCfg.end() ) ); ++cfg )
   {
      if( cfg->targetSA == m_RX.getDiagMessageTargetAddress() )
      {
         retVal = true;
      }
   }

   if( !retVal )
   {
      DIA_TR_VRB( "No route to target Address found" );
   }

   return retVal;
}

// ------------------------------------------------------------------------------------------------

/// @brief Checks if diag message target address is contained in active channels list
/// @return true if address was found, otherwise false
bool DoIP_Connection::bCheckTaAtConfiguration()
{
   bool retVal = false;

   std::list<DoIP_Channel*>::iterator channel;

   if( !m_activeChannels.size() )
   {
      DIA_TR_VRB( "No active channels" );
   }

   for( channel = m_activeChannels.begin(); !retVal && channel != m_activeChannels.end(); channel++ )
   {
      if( ( *channel )->cu16TargetAddress == m_RX.getDiagMessageTargetAddress() )
      {
         retVal = true;
      }
   }

   return retVal;
}

// ------------------------------------------------------------------------------------------------

void DoIP_Connection::vDiagnosticMessageAcknowledgeTxConfirmation()
{
   DIA_TR_SCOPE();

   uint8_t const responseCode { m_RX.getAckBuffer().getResponseCode12() };

   switch( responseCode )
   {
      case DOIP_DM_NACKCODE_INVALID_SA:
         vConnectionCloseInternal( false );
         break;

      case DOIP_DM_ACKCODE_SUCCESS:

         if( m_currentChannel_p != nullptr )
         {
            DIA_TRC_QNX_EVENT( DIA_TRC_QNX_EVENT_DIAGACKTXCONF, "DOIP_DM_ACKCODE_SUCCESS" );

            DIA_METERING_POINT( dia::ukernel::METERPT_HANDLE_UDS_REQUEST_DIAGACKTXCONF, METERPT_UDS_REQUEST_NAME_DSC );

            // !!! writable access of PayloadBuffer will be used (only for compatibility)
            m_currentChannel_p->vRxIndication( m_RX.getPayloadBuffer().getWritable() + DOIP_PAYLOAD_LENGTH_DIAG_MSG_MIN, m_RX.getPayloadBuffer().getLength() - DOIP_PAYLOAD_LENGTH_DIAG_MSG_MIN );
            m_currentChannel_p = nullptr;
         }
         break;

      case DOIP_DM_NACKCODE_TP_ERROR:

         if( m_currentChannel_p != nullptr )
         {
            //vRxIndication(pdurPdu, NTFRSLT_E_NOT_OK);
            m_currentChannel_p->vRxError( 0 );
            m_currentChannel_p = nullptr;
         }
         break;

      default:
         break;
   }

   if( 0U == m_RX.getNextReadLen() )
   {
      m_RX.setState( DoIP_RXConnectionStatemachine::State::idle );
   }
}

// ------------------------------------------------------------------------------------------------

void DoIP_Connection::vDiagnosticMessageTxConfirmation()
{
   if( nullptr != m_currentChannel_p )
   {
      m_currentChannel_p->vTxConfirmation( true );
      m_currentChannel_p = nullptr;
   }
   else
   {
      DIA_TR_ERR( "m_currentChannel_p is a nullptr!" );
   }
}

// ------------------------------------------------------------------------------------------------

void DoIP_Connection::vGenericAcknowledgeTxConfirmation()
{
   uint8_t const responseCode { m_RX.getAckBuffer().getResponseCode8() };

   switch( responseCode )
   {
      case DOIP_GA_RESPCODE_INVALID_PROTOCOL:
      case DOIP_GA_RESPCODE_INVALID_PAYLOAD_LENGTH_TYPE:
         vConnectionCloseInternal( false );
         break;

      default:

         if( 0U == m_RX.getNextReadLen() )
         {
            m_RX.setState( DoIP_RXConnectionStatemachine::State::idle );
         }
         break;
   }
}

// ------------------------------------------------------------------------------------------------

void DoIP_Connection::vRoutingActivationTxConfirmation()
{
   DIA_TR_SCOPE();

   uint8_t const responseCode { m_RA.getResponseCode() };

   DIA_TR_INF( "responseCode:%u", responseCode );
   switch( responseCode )
   {
      case DOIP_RA_RESPCODE_AUTH_FAILED:
      case DOIP_RA_RESPCODE_CONF_FAILED:
      case DOIP_RA_RESPCODE_SUCCESS:
         m_RA.setState( DoIP_RoutingActivationStatemachine::State::idle );
         break;

      case DOIP_RA_RESPCODE_CONF_PENDING:
         m_RA.setState( DoIP_RoutingActivationStatemachine::State::pending );

         // here we still need polling
         m_timerRoutingActivationPoll.start( 10U, 10U );
         break;

      case DOIP_RA_RESPCODE_UNKNOWN_SA:
      case DOIP_RA_RESPCODE_NO_FREE_SOCKET:
      case DOIP_RA_RESPCODE_CONNECTION_IN_USE:
      case DOIP_RA_RESPCODE_SA_IN_USE:
      case DOIP_RA_RESPCODE_UNKNOWN_TYPE:
      default:
         vConnectionCloseInternal( false );
         break;
   }
}

// ------------------------------------------------------------------------------------------------

/// @brief Prepares response message of RoutingActivation statemachine and sends the message over a socket.
/// @param f_responseCode
/// @param f_oem_p
void DoIP_Connection::vRoutingActivationPrepareResponse( uint8_t f_responseCode, const uint8_t* f_oem_p )
{
   m_RA.prepareResponse( f_responseCode, f_oem_p, m_protocol.getNodeAddress(),
                         m_protocol.useOemSpecificRoutingActRespBytes(), DoIP_Protocol::getDoIpProtocolVersion(), DoIP_Protocol::getDoIpProtocolVersionInv() );

   // Set inactivity timer once routing activation request is received
   vSetGeneralInactivity();

   if( bSendMessage( m_RA.getBuffer(), false ) )
   {
      vRoutingActivationTxConfirmation();
   }
}

// ------------------------------------------------------------------------------------------------

/// @brief Checks if a specific routing activation type is supported by the tester configuration.
/// @param activationType
/// @return true if type is supported, otherwise false
/// \todo check if this method can be moved to DoIP_ActiveTesterCfg
bool DoIP_Connection::bIsRoutingActivationTypeSupported( uint8_t activationType )
{
   bool                                                         retVal = false;
   std::map<uint8_t, DoIP_RoutingActivationCfg>::const_iterator config;

   for( config = m_activeTesterCfg.getTesterCfg().oRouteActCfg.begin(); config != m_activeTesterCfg.getTesterCfg().oRouteActCfg.end(); ++config )
   {
      if( config->first == activationType )
      {
         retVal = true;
         break;
      }
   }

   return retVal;
}

// ------------------------------------------------------------------------------------------------

void DoIP_Connection::vRoutingActivationAuthenticationResp( bool f_authentified, uint8_t* f_authenticationResData_p )
{
   DIA_TR_SCOPE();
   m_RA.routingActivationAuthenticationResp( f_authentified, f_authenticationResData_p );
}

// ------------------------------------------------------------------------------------------------

void DoIP_Connection::vCheckRoutingConfirmation( uint16_t /*sourceAddr*/, uint8_t activationType )
{
   DIA_TR_SCOPE();

   bool isConfirmationRequired = m_protocol.isConfirmationRequired();

   if( !isConfirmationRequired )
   {
      m_RA.setRAConfirmationStatus( DOIP_RA_STATUS_CONF_SUCCESS );
   }
   else
   {
      uint8_t tempConf = static_cast<uint8_t>( m_RA.getRAStatus() & DOIP_RA_STATUS_CONF_MASK );

      if( DOIP_RA_STATUS_CONF_NOT_CHECKED == tempConf )
      {
         m_RA.setRAConfirmationStatus( DOIP_RA_STATUS_CONF_PENDING );

         std::map<uint8_t, DoIP_RoutingActivationCfg>::const_iterator rRouteCfg = m_activeTesterCfg.getTesterCfg().oRouteActCfg.find( activationType );

         if( rRouteCfg != m_activeTesterCfg.getTesterCfg().oRouteActCfg.end() )
         {
            DIA_TR_INF( "allocating %lu channels", rRouteCfg->second.targetCfg.size() );

            // try to activate each channel now
            std::list<DoIP_RoutingActivationTarget>::const_iterator targetIter;

            for( targetIter = rRouteCfg->second.targetCfg.begin(); targetIter != rRouteCfg->second.targetCfg.end(); targetIter++ )
            {
               DoIP_RoutingActivationTarget const& target = *targetIter;

               DIA_TR_VRB( "type=%u bus=%u tester=0x%04X target=0x%04X base=%0x04X ext=0x%04X",
                           target.type, target.busNumber, m_activeTesterCfg.getTesterAddr(), target.targetSA, target.targetBaseAddr, target.targetAddrExt );

               if( nullptr == poFindChannel( target.targetSA ) )
               {
                  DoIP_Channel* poChannel = m_factory.createChannel( *this, target.type, target.busNumber,
                                                                     m_activeTesterCfg.getTesterAddr(), target.targetSA,
                                                                     target.targetBaseAddr, (uint8_t) target.targetAddrExt );
                  DIA_TR_VRB( "created channel %p", poChannel );

                  if( nullptr != poChannel )
                  {
                     m_activeChannels.push_back( poChannel );
                  }
                  else
                  {
                     DIA_TR_VRB( "No channel created" );
                     // TODO how to react when a channel fails???
                  }
               }
               else
               {
                  DIA_TR_VRB( "No channel created because it is already part of oActiveChannels" );
               }
            }

         #if 0
            if( nullptr != m_protocol.poGetDoIPServer() )
            {
               m_protocol.poGetDoIPServer()->vRoutingActivationConfirmationReq( sourceAddr, activationType, routingActivation.m_oemBufferReq );
            }
            else
         #endif
            {
               m_RA.setRAConfirmationStatus( DOIP_RA_STATUS_CONF_SUCCESS );
            }
         }
         else
         {
            DIA_TR_WRN( "route 0x%02X not found", activationType );
            m_RA.setRAConfirmationStatus( DOIP_RA_STATUS_CONF_FAILED );
         }
      }
   }
}

// ------------------------------------------------------------------------------------------------

/// @brief Get file descriptor of socket
/// @return
int DoIP_Connection::iGetSocket()
{
   DOIP_ASSERT_RETURN_VAL( m_socket_p != nullptr, -1 );

   return m_socket_p->getFd();
}

// ------------------------------------------------------------------------------------------------

/// @brief Get DoIP lock
/// @return reference on DoIP lock
DoIP_Lock& DoIP_Connection::getLock()
{
   return m_protocol.getLock();
}

// ------------------------------------------------------------------------------------------------

/// @brief Checks if socket connection state is 'offline'
/// @return true if state is 'offline' otherwise true
bool DoIP_Connection::isDead() const
{
   return SocketConnectionState::offline == m_socketConnectionState;
}

// ------------------------------------------------------------------------------------------------

/// @brief Calls join() on tcpReadThread
void DoIP_Connection::join()
{
   if( nullptr != m_tcpReadThread_p )
   {
      m_tcpReadThread_p->join();
   }
   else
   {
      DIA_TR_ERR( "Cannot join tcpReadThread because m_tcpReadThread_p is nullptr" );
   }
}

// ------------------------------------------------------------------------------------------------

void DoIP_Connection::onAliveCheckResult( uint16_t sourceAddr, bool isAlive )
{
   // result from other connection that was using same SA
   if( m_RA.getReceivedMessage().getTesterAddress() == sourceAddr )
   {
      if( DoIP_RoutingActivationStatemachine::State::waitForAliveCheck == m_RA.getState() )
      {
         if( isAlive )
         {
            vRoutingActivationPrepareResponse( DOIP_RA_RESPCODE_SA_IN_USE, static_cast<uint8_t*>( nullptr ) );
         }
         else
         {
            // for the time beeing, use old main-function
            m_RA.setState( DoIP_RoutingActivationStatemachine::State::received );
            m_RA.vFsmRxHandleRequest( nullptr );
         }
      }
   }
}

// ------------------------------------------------------------------------------------------------

bool DoIP_Connection::bCheckRoutingActivationRegistrationStatus( uint8_t registrationStatus )
{
   return m_RA.checkRoutingActivationRegistrationStatus( registrationStatus );
}

// ------------------------------------------------------------------------------------------------

/// @brief Prepare AliveCheck transmit request
void DoIP_Connection::vAliveCheckTxPrepareRequest()
{
   // DoIP Header
   DoIP_Connection::setDoipHeader( DOIP_PAYLOAD_TYPE_ALIVE_CHECK_REQ, DOIP_PAYLOAD_LENGTH_ALIVE_CHECK_REQ, m_AC.getBuffer() );
}

// ------------------------------------------------------------------------------------------------

void DoIP_Connection::vAliveCheckRxHandle()
{
   uint16_t sourceAddr { m_AC.getSourceAddress() };

   if( m_RA.isSourceAddressRegistered( sourceAddr ) )
   {
      /* Set inactivity timer once alive check response is received */
      m_timerAliveCheck.stop();
      vSetGeneralInactivity();
      m_AC.setState( DoIP_AliveCheckStatemachine::State::idle );
      m_protocol.notifyAliveCheckResult( this, sourceAddr, true );
   }
   else
   {
      vConnectionCloseInternal( false );
   }
}

// ------------------------------------------------------------------------------------------------

/// @brief Check if AliveCheckStateMachine state is 'idle'
/// @return true if state is 'idle' otherwise false
/// \todo This method could be moved into AliveCheckStateMachine
bool DoIP_Connection::bAliveCheckIsActive()
{
   return( ( m_AC.getState() != DoIP_AliveCheckStatemachine::State::idle ) );
}

// ------------------------------------------------------------------------------------------------

/// @brief Send AliveCheck request
void DoIP_Connection::vAliveCheckRequest()
{
   if( !bAliveCheckIsActive() )
   {
      vAliveCheckTxPrepareRequest();

      if( bSendMessage( m_AC.getBuffer().get(), false ) )
      {
         /* Set the timer to the configured timeout */
         m_timerAliveCheck.start( m_aliveCheckResponseTimeout );
         /* Set state to waiting for tester response */
         m_AC.setState( DoIP_AliveCheckStatemachine::State::waitForResponse );
      }
   }
}

// ------------------------------------------------------------------------------------------------

/// @brief Closes and deletes all channels
void DoIP_Connection::vChannelCloseAll()
{
   DIA_TR_SCOPE();
   m_activeRouteCfg   = DoIP_ActiveRouteCfg();
   m_currentChannel_p = nullptr;

   while( !m_activeChannels.empty() )
   {
      DIA_TR_VRB( "delete channel" );
      DoIP_Channel* poTemp = m_activeChannels.front();
      m_activeChannels.pop_front(); //remove from list first before deleting
      delete poTemp;
      poTemp = nullptr;
   }
}

// ------------------------------------------------------------------------------------------------

/// @brief Search for a specific channel in active channels list
/// @param targetAddr Target address of channel to be searched for
/// @return (writable!) pointer to the channel into active channels list.
DoIP_Channel* DoIP_Connection::poFindChannel( uint16_t targetAddr )
{
   DoIP_Channel* channel_p { nullptr };

   for( auto channel_it = m_activeChannels.begin(); channel_it != m_activeChannels.end(); ++channel_it )
   {
      if( ( *channel_it )->cu16TargetAddress == targetAddr )
      {
         channel_p = *channel_it;
         break;
      }
   }

   return channel_p;
}

// ------------------------------------------------------------------------------------------------

/// @brief This method reads 'f_numBytesRequested' bytes from socket.
/// @param f_destinationBuffer_p Destination for the read bytes
/// @param f_numBytesRequested Number of bytes to read
/// @return The value of 'f_numBytesRequested' or -1 in case that 'm_socket_p' is nullptr
/// \todo Check why the method returns the non touched value of 'f_numBytesRequested'. Wouldn't it be better to return
///       the number of bytes which are really read?
ssize_t DoIP_Connection::readNBytes( uint8_t* f_destinationBuffer_p, uint32_t const f_numBytesRequested ) const
{
   DOIP_ASSERT_RETURN_VAL( m_socket_p != nullptr, -1 );
   uint32_t bytesLeft { f_numBytesRequested };

   while( true )
   {
      ssize_t bytesRead = m_socket_p->read( f_destinationBuffer_p + f_numBytesRequested - bytesLeft, static_cast<size_t>( bytesLeft ) );

      if( bytesRead == -1 )
      {
         if( errno == EINTR )
         {
            DIA_TR_VRB( "DoIP_Connection::readNBytes(f_numBytesRequested=%u bytesLeft=%u): got EINTR",
                        f_numBytesRequested, bytesLeft );
            continue;
         }
         else
         {
            DIA_TR_VRB( "DoIP_Connection::readNBytes(f_numBytesRequested=%u bytesLeft=%u): FAILED:%s",
                        f_numBytesRequested, bytesLeft, strerror( errno ) );

            return -1;
         }
      }

      if( ( 0U != f_numBytesRequested ) && ( 0 == bytesRead ) )
      {
         DIA_TR_VRB( "DoIP_Connection::readNBytes(f_numBytesRequested=%u bytesLeft=%u): return 0, peer closed connection",
                     f_numBytesRequested, bytesLeft );

         return -1;
      }

      if( bytesLeft >= static_cast<uint32_t>( bytesRead ) )
      {
         bytesLeft -= static_cast<uint32_t>( bytesRead );
      }
      else
      {
         DIA_TR_FAT( "Programming Error: bytesLeft is negative" );

         return -1;
      }

      if( 0U == bytesLeft )
      {
         break;
      }
   }

   return static_cast<ssize_t>( f_numBytesRequested );
}

// ------------------------------------------------------------------------------------------------

/// @brief Main method for reading messages. Will be called from s_tcpReadThread in a loop until it returns false
/// @return false if iRecvBytes != m_RX.getNextReadLen(), otherwise true
/// \todo Due to the fact that readNBytes always returns the value of m_RX.getNextReadLen() and returning false only
///       occurs when the return value is different from m_RX.getNextReadLen(), it seems that this method never
///       returns false => to be checked
bool DoIP_Connection::readNextFrameTcp()
{
   DIA_TR_SCOPE();

   return m_RX.readNextFrameTcp();
}

// ------------------------------------------------------------------------------------------------

/// @brief Main thread function for reading messages.
///        It calls 'readNextFrameTcp' in a loop as long as the return value
///        of the method is true. In case of returning false the thread will
///        be finished.
void* DoIP_Connection::s_tcpReadThread( void* f_parent_p )
{
   dia::ukernel::registerThread( "DoIP@TCP" );

   DIA_TR_INF( "TCPReadThread: START" );
   DoIP_Connection* poThis = static_cast<DoIP_Connection*>( f_parent_p );

   DOIP_ASSERT_RETURN_VAL( poThis != nullptr, nullptr );
   {
      // wait until creator releases the lock
      DoIP_LockScope lockScope( poThis->getLock() );
   }
   DIA_TR_WRN( "TCPReadThread: WORKING" );

   while( poThis->readNextFrameTcp() )
   {
      ;
   }

   DIA_TR_WRN( "TCPReadThread has ended" );
   dia::ukernel::unregisterThread( "DoIP@TCP" );

   return nullptr;
}

// ------------------------------------------------------------------------------------------------

void DoIP_Connection::onEvent( DoIP_Connection::TimeoutAliveCheck& /* evt */ )
{
   DIA_TR_INF( "DoIP_Connection::onEvent(TimeoutAliveCheck)" );
   vConnectionCloseInternal( true, true );
}

// ------------------------------------------------------------------------------------------------

void DoIP_Connection::onEvent( DoIP_Connection::TimeoutInactivity& /*evt */ )
{
   DIA_TR_WRN( "DoIP_Connection::onEvent(TimeoutInactivity): RX.m_frameCounter=%u", m_RX.getFrameCounter() );
   vConnectionCloseInternal( false );
}

// ------------------------------------------------------------------------------------------------

void DoIP_Connection::onEvent( DoIP_Connection::TimeoutRoutingActivationPoll& /* evt */ )
{
   DIA_TR_WRN( "DoIP_Connection::onEvent(TimeoutRoutingActivationPoll): RX.m_frameCounter=%u", m_RX.getFrameCounter() );
   m_RA.vFsmRoutingActivationPollResults( nullptr );

   if( DoIP_RoutingActivationStatemachine::State::pending != m_RA.getState() )
   {
      m_timerRoutingActivationPoll.stop();
   }

   vConnectionCloseInternal( false );
}

// ------------------------------------------------------------------------------------------------

void DoIP_Connection::onEvent( DoIP_Connection::TimeoutHandleMessages& /* evt */ )
{
   /* TCP */
   /* Messages */
   /* Is connection still active ? */
   if( bConnectionIsActive() )
   {
      m_RX.vFsmHandleMessages( nullptr );
      vHandleMessagesTx();
   }
}

} // namespace doip

} // namespace dia
