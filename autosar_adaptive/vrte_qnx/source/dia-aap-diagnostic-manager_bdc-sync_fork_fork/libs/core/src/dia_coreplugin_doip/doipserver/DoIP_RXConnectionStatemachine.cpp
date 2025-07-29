/*!
 * \file
 *
 * \brief      Statemachine for processing received messages.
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
#include <DoIP_RXConnectionStatemachine.h>
#include "DoIP_Connection.h"
#include "DoIP_Channel.h"
#include "DoIP_Socket.h"
#include <dia_utilities.h>
#include <dia_Tracelogger.h>
#include <DoIP_P2PeakMeasurementHandler.h>
#include <dia_Profiler.h>

// 3rd library headers

// C++ standard library headers

namespace dia {

namespace doip {

// ------------------------------------------------------------------------------------------------

void DoIP_RXConnectionStatemachine::handleRxPayloadIndication( uint16_t const f_testerAddress, uint32_t const f_tcpBufferSize )
{
   DIA_TR_SCOPE();
   DIA_TR_VRB( "START: connection=0x%02X len=%u m_RX.state=%u m_RX.getCounter()=%u m_RX.m_nextReadLen=%u m_RX.payloadLength=%u m_RX.m_frameCounter=%u",
               f_testerAddress, m_recvBuffer.getReceiveBufferUsed(), m_state, m_payloadBuffer.getCounter(), m_nextReadLen, m_payloadBuffer.getLength(), m_frameCounter );
   assert( m_recvBuffer.getReceiveBufferUsed() == m_nextReadLen );

   copyReceiveBufferToPayloadBuffer();
   m_payloadBuffer.setCounter( m_payloadBuffer.getCounter() + m_recvBuffer.getReceiveBufferUsed() );

   m_nextReadLen = std::min( ( m_payloadBuffer.getLength() - m_payloadBuffer.getCounter() ), f_tcpBufferSize );

   DIA_TR_VRB( "RX.m_nextReadLen=%u", m_nextReadLen );
}

// ------------------------------------------------------------------------------------------------

void DoIP_RXConnectionStatemachine::traceData() const
{
   DIA_TR_INF( "\t\t\tstate = %u", getState() );
   DIA_TR_INF( "\t\t\tsourceAddr = %u", m_diagMsgSourceAddress );
   DIA_TR_INF( "\t\t\ttargetAddr = %u", m_diagMsgTargetAddress );
   DIA_TR_INF( "\t\t\tpayloadBufferLength = %u", getPayloadBuffer().getLength() );
   DIA_TR_INF( "\t\t\tpayloadBufferType = %u", getPayloadBuffer().getType() );
   DIA_TR_INF( "\t\t\tframeCounter()=%u", getFrameCounter() );
}

// ------------------------------------------------------------------------------------------------

/// Initialize NextReadLen with DoIP Header size (8 Bytes) when current state is Idle.
/// This is the case when message reading is starting.
void DoIP_RXConnectionStatemachine::vFsmInitializeNextReadLen( void* )
{
   DIA_TR_SCOPE();
   m_errorOccurred = false;
   m_nextReadLen   = DOIP_HEADER_SIZE;
}

// ------------------------------------------------------------------------------------------------

void DoIP_RXConnectionStatemachine::vFsmHandleRxDoipHeaderInStateIdle( void* )
{
   DIA_TR_SCOPE();
   m_errorOccurred = false;

   DIA_TR_INF( "connection=0x%02X RX.state=%u", m_connection_p->getActiveTesterCfg().getTesterAddr(), m_state );

   m_payloadBuffer.setCounter( 0U );
   m_payloadBuffer.setType( m_recvBuffer.getType() );
   m_payloadBuffer.setLength( m_recvBuffer.getLength() );
}

// ------------------------------------------------------------------------------------------------

void DoIP_RXConnectionStatemachine::vFsmHandleRxDoipHeaderInStateReceiving( void* )
{
   DIA_TR_SCOPE();
   m_errorOccurred = false;

   // header check
   m_nextReadLen = std::min( ( m_payloadBuffer.getLength() ), m_connection_p->getTcpBufferSize() );

   // copy the received DoIP header into the payload buffer
   (void) m_recvBufferHeader.copyFromBuffer( 0U, m_recvBuffer,
                                             static_cast<size_t>( m_recvBuffer.getReceiveBufferUsed() ) );
   uint8_t responseCode { 0U };

   if( !m_connection_p->bCheckHeader( m_recvBuffer.getProtocolVersion(), m_recvBuffer.getInverseProtocolVersion(),
                                      m_payloadBuffer.getType(), m_payloadBuffer.getLength(), responseCode, true ) )
   {
      DIA_TR_INF( "Header data wrong => send negative Acknowledge" );
      // Header data wrong => send negative Acknowledge
      m_connection_p->setDoipHeader( DOIP_PAYLOAD_TYPE_GENERIC_HEADER_NACK, DOIP_PAYLOAD_LENGTH_GENERIC_HEADER_NACK, m_ackBuffer );
      m_ackBuffer.setResponseCode8( responseCode );

      // \todo move functionality to fsm file
      setState( DoIP_RXConnectionStatemachine::State::readyToSend );
   }
   DIA_TR_INF( "responseCode=0x%02x", responseCode );
}

// ------------------------------------------------------------------------------------------------

void DoIP_RXConnectionStatemachine::vFsmProcessNextFrame( void* )
{
   DIA_TR_SCOPE();
   m_errorOccurred = false;

   if( !m_receptionStarted )
   {
      m_receptionStarted = true;

      // sdu = ServiceDataUnit
      uint32_t const sduLength { m_payloadBuffer.getLength() - DOIP_PAYLOAD_LENGTH_DIAG_MSG_MIN };

      (void) m_payloadBuffer.copyFromBuffer( m_payloadBuffer.getCounter(), m_recvBuffer,
                                             static_cast<size_t>( m_recvBuffer.getReceiveBufferUsed() ) );

      m_diagMsgSourceAddress = m_payloadBuffer.getSourceAddress();
      m_diagMsgTargetAddress = m_payloadBuffer.getTargetAddress();

      m_connection_p->updateCurrentChannel( m_diagMsgTargetAddress );

      if( nullptr == m_connection_p->getCurrentChannel() )
      {
         DIA_TR_WRN( "channel 0x%02X not found", m_diagMsgTargetAddress );
      }
      else
      {
         uint32_t const startOfReceptionResult { m_connection_p->getCurrentChannel()->rxStartOfReception( sduLength ) };

         if( startOfReceptionResult < sduLength )
         {
            // the request's PDU size exceeds the target channel's max PDU size
            // Msg too large => send negative Acknowledge
            m_errorOccurred = true;
         }
      }
   }
}

// ------------------------------------------------------------------------------------------------

void DoIP_RXConnectionStatemachine::vFsmPrepareNACK( void* )
{
   DIA_TR_SCOPE();
   m_errorOccurred = false;

   m_connection_p->setDoipHeader( DOIP_PAYLOAD_TYPE_GENERIC_HEADER_NACK, DOIP_PAYLOAD_LENGTH_GENERIC_HEADER_NACK, m_ackBuffer );
   m_ackBuffer.setResponseCode8( DOIP_DM_NACKCODE_MSG_TOO_LARGE );
}

// ------------------------------------------------------------------------------------------------

/// @brief Method for processing Diagnostic messages.
///        Is a subfunction of vHandleRxMsgComplete()
void DoIP_RXConnectionStatemachine::vFsmHandleRxDiagMsg( void* )
{
   DIA_TR_SCOPE();
   m_errorOccurred = false;

   // prepare response / acknowledgment message
   m_diagMsgSourceAddress = m_payloadBuffer.getSourceAddress();
   m_diagMsgTargetAddress = m_payloadBuffer.getTargetAddress();

   // nullptr check for m_connection_p is performed in vFsmHandleMessages
   uint8_t respCode { m_connection_p->u8CheckDiagMsgHeader() };

   do
   {
      if( ( nullptr != m_connection_p->getCurrentChannel() ) &&
          !m_connection_p->getCurrentChannel()->m_startOfReceptionSucceeded )
      {
         vPrepareDiagnosticAcknowledgeMessage( static_cast<uint8_t>( DOIP_DM_NACKCODE_TP_ERROR ) );
         DIA_TR_INF( "NACK 0x08 sent, because of a previous error in startOfReception()" );
         m_connection_p->getCurrentChannel()->m_startOfReceptionSucceeded = true;
         // acknowledgement data already saved when received
         setState( DoIP_RXConnectionStatemachine::State::readyToSend );
         respCode = DOIP_DM_NACKCODE_TP_ERROR;
         break;
      }

      if( respCode != DOIP_DM_ACKCODE_SUCCESS )
      {
         vPrepareDiagnosticAcknowledgeMessage( respCode );
         // acknowledgment data already saved when received
         setState( DoIP_RXConnectionStatemachine::State::readyToSend );
         break;
      }
      m_connection_p->updateCurrentChannel( m_diagMsgTargetAddress );

      if( nullptr == m_connection_p->getCurrentChannel() )
      {
         DIA_TR_WRN( "channel 0x%02X not found", m_diagMsgTargetAddress );
         vPrepareDiagnosticAcknowledgeMessage( DOIP_DM_NACKCODE_TA_UNREACHABLE );
         // acknowledgment data already saved when received
         setState( DoIP_RXConnectionStatemachine::State::readyToSend );
         break;
      }

#ifdef DIA_DBG_ENABLE_P2_PEAK_MEASUREMENT
      mP2PeakMeasurementHandler.onRxMsg( m_connection_p->getCurrentChannel() );
#endif

      vPrepareDiagnosticAcknowledgeMessage( DOIP_DM_ACKCODE_SUCCESS );
      // acknowledgment data already saved when received
      setState( DoIP_RXConnectionStatemachine::State::readyToSend );
      DIA_TR_INF( "send SUCCESS response" );
   } while( 0 );

   // directly proceed with ACKNACK and consecutive message indication to application
   vFsmHandleMessages( nullptr );
   m_connection_p->vHandleMessagesTx();
}

// ------------------------------------------------------------------------------------------------

/// @brief Method for preparation of a diagnostic acknowledge message.
///        Fills the 'ackbuffer' of ReceiveConnection statemachine.
///        Sets the state of ReceiveConnection statemachine to 'readyToSend'
/// \todo Check if this method can be moved to ReceiveConnection statemachine.
/// @param f_responseCode
void DoIP_RXConnectionStatemachine::vPrepareDiagnosticAcknowledgeMessage( uint8_t f_responseCode )
{
   uint16_t const payloadType = ( f_responseCode == DOIP_DM_ACKCODE_SUCCESS ) ? DOIP_PAYLOAD_TYPE_DIAG_MSG_ACK : DOIP_PAYLOAD_TYPE_DIAG_MSG_NACK;
   uint32_t const ackLen { std::min( m_payloadBuffer.getLength(), m_connection_p->getAckNackResponseLength() ) };

   DIA_TR_VRB( "responseCode=%02x ackLen=%u", f_responseCode, ackLen );

   // DoIP Header
   m_connection_p->setDoipHeader( payloadType, DOIP_PAYLOAD_LENGTH_DIAG_MSG_MIN + 1U + ackLen, m_ackBuffer );

   m_ackBuffer.setSourceAddress( m_diagMsgSourceAddress );
   m_ackBuffer.setTargetAddress( m_diagMsgTargetAddress );
   m_ackBuffer.setResponseCode12( f_responseCode );
   m_ackBuffer.setPayload( m_payloadBuffer, ackLen );
}

// ------------------------------------------------------------------------------------------------

void DoIP_RXConnectionStatemachine::vFsmReadNextFrameTcp( void* )
{
   DIA_TR_SCOPE();
   m_errorOccurred = false;

   // read 'm_nextReadLen' bytes and store them into 'm_recBuffer'
   // store the number of received bytes in 'numReceivedBytes'
   m_receivedBytes = static_cast<int32_t>( m_connection_p->readNBytes( m_recvBuffer.getWritable(), m_nextReadLen ) );

   if( static_cast<uint32_t>( m_receivedBytes ) != m_nextReadLen )
   {
      // DOIP_CON_ONLINE_SYNCCLOSE_REQUESTED means that close has been requested
      // from owner (DoIP_Protocol)
      // In this case owner has already locked DoIP, it cannot be locked in the
      // context of the rx-thread.
      bool const lockNeeded { DoIP_Connection::SocketConnectionState::onlineSyncCloseRequested != m_connection_p->getSocketConnectionState() };

      if( lockNeeded )
      {
         m_connection_p->getLock().lock();
      }
      DIA_TR_VRB( "closing connection socket=%u m_nextReadLen=%u receivedBytes=%i",
                  m_connection_p->getSocketPointer()->getFd(), m_nextReadLen, m_receivedBytes );

      m_connection_p->vConnectionCloseInternal( true );

      if( lockNeeded )
      {
         m_connection_p->getLock().unlock();
      }
      m_errorOccurred = true;
   }
}

// ------------------------------------------------------------------------------------------------

void DoIP_RXConnectionStatemachine::vFsmResetLoggedFrames( void* )
{
   m_numLoggedFrames           = 0U;
   m_loggingOfFramesSuppressed = false;
}

// ------------------------------------------------------------------------------------------------

bool DoIP_RXConnectionStatemachine::readNextFrameTcp()
{
   DIA_TR_SCOPE();
   m_errorOccurred = false;

   DOIP_ASSERT_RETURN_VAL( m_connection_p->getSocketPointer() != nullptr, false );

   ++m_frameCounter;

   if( getState() == DoIP_RXConnectionStatemachine::State::idle )
   {
      vFsmInitializeNextReadLen( nullptr );

#if defined ( DIA_DBG_ENABLE_GLOBAL_STOPWATCH )
      // Example for starting the StopWatch when a message was received completely
      mStopWatchHandler.onRxInIdle();
#endif
   }
   DIA_TR_VRB( "m_nextReadLen=%u m_frameCounter=%u", m_nextReadLen, m_frameCounter );

   vFsmReadNextFrameTcp( nullptr );

   if( m_errorOccurred )
   {
      return false;
   }

   DoIP_LockScope lockScope( m_connection_p->getLock() );

   //! reset number of logged frames in state DOIP_TCP_IDLE
   if( getState() == DoIP_RXConnectionStatemachine::State::idle )
   {
      vFsmResetLoggedFrames( nullptr );
   }

   if( m_numLoggedFrames < m_maxNumLoggedFrames )
   {
      DIA_TR_INF( "ReadNextFrameTCP m_frameCounter=%i: [%u] %s",
                  m_frameCounter,
                  m_receivedBytes,
                  dia::ukernel::utils::bin2str( m_recvBuffer.get(), static_cast<uint32_t>( m_receivedBytes ), ' ', 12U ).c_str() );
      ++m_numLoggedFrames;
   }
   else
   {
      if( !m_loggingOfFramesSuppressed )
      {
         DIA_TR_INF( "rest of logging frames suppressed ..." );
         m_loggingOfFramesSuppressed = true;
      }
   }

   m_recvBuffer.setReceiveBufferUsed( static_cast<uint32_t>( m_receivedBytes ) );
   auto hexString = dia::ukernel::utils::bin2str( m_recvBuffer.get(), static_cast<uint32_t>( m_receivedBytes ), ' ', 32U );
   DIA_TR_INF1( "DoIP_RX (%u bytes): %s", static_cast<uint32_t>( m_receivedBytes ), hexString );

   switch( getState() )
   {
      case DoIP_RXConnectionStatemachine::State::idle:
         vFsmHandleRxDoipHeaderInStateIdle( nullptr );
         setState( DoIP_RXConnectionStatemachine::State::receiving );
         vFsmHandleRxDoipHeaderInStateReceiving( nullptr );
         vFsmHandleMessages( nullptr );

         // \todo This piece of code should be better located in class DoIP_Connection
         m_connection_p->vHandleMessagesTx();

         break;

      case DoIP_RXConnectionStatemachine::State::receiving:
         vFsmProcessNextFrame( nullptr );

         if( bFsmIsErrorOccurred() )
         {
            vFsmPrepareNACK( nullptr );
            setState( DoIP_RXConnectionStatemachine::State::readyToSend );

            setState( DoIP_RXConnectionStatemachine::State::lock );
            m_connection_p->vHandleRxMsgComplete();
            setState( DoIP_RXConnectionStatemachine::State::idle );

            return false;
         }

         handleRxPayloadIndication( m_connection_p->getActiveTesterCfg().getTesterAddr(), m_connection_p->getTcpBufferSize() );
         break;

      default:
         break;
   }

   if( 0U == m_nextReadLen )
   {
      DIA_TR_INF( "Calling vHandleRxMsgComplete()" );
      DIA_TRC_QNX_EVENT( DIA_TRC_QNX_EVENT_HANDLE_RXMSGCOMPLETE, "Calling vHandleRxMsgComplete()" );

#if defined ( DIA_DBG_ENABLE_GLOBAL_STOPWATCH )
      mStopWatchHandler.onRxMsgComplete();
#endif

      setState( DoIP_RXConnectionStatemachine::State::lock );
      m_connection_p->vHandleRxMsgComplete();
      setState( DoIP_RXConnectionStatemachine::State::idle );
   }

   return true;
}

// ------------------------------------------------------------------------------------------------

void DoIP_RXConnectionStatemachine::vFsmHandleMessages( void* )
{
   DIA_TR_SCOPE();
   m_errorOccurred = false;

   // First check RX (GenericAcknowledge, DM-Ack and NAck)
   if( getState() == DoIP_RXConnectionStatemachine::State::readyToSend )
   {
      setState( DoIP_RXConnectionStatemachine::State::waitForConfirmation );

      if( nullptr == m_connection_p )
      {
         DIA_TR_FAT( "m_connection_p is nullptr" );
         m_errorOccurred = true;

         return;
      }

      DIA_TR_INF( "send RX.m_ackBuffer_p" );

      if( m_connection_p->bSendMessage( m_ackBuffer.get(), false ) )
      {
         if( 0U != m_nextReadLen )
         {
            setState( DoIP_RXConnectionStatemachine::State::receiving );
            m_payloadBuffer.setType( DOIP_PAYLOAD_TYPE_GENERIC_HEADER_NACK );
         }
         else
         {
            setState( DoIP_RXConnectionStatemachine::State::idle );
         }
      }
      else
      {
         setState( DoIP_RXConnectionStatemachine::State::readyToSend ); // sending failed, try again at next cycle
      }
   }
}

// ------------------------------------------------------------------------------------------------

} // namespace doip

} // namespace dia
