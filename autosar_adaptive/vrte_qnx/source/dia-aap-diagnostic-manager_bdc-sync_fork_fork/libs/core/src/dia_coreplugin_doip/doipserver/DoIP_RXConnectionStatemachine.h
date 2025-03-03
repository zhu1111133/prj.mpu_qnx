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
 * \todo       Replace with FSM in the future
 */
#ifndef DIA_PLUGIN_DOIP_DOIP_RX_CONNECTION_STATEMACHINE_H_INCLUDED
#define DIA_PLUGIN_DOIP_DOIP_RX_CONNECTION_STATEMACHINE_H_INCLUDED

// project headers
#include <dia_core_types.h>
#include "DoIP_Buffer.h"

// 3rd library headers

// C++ standard library headers
#include <cstring>

namespace dia {

namespace doip {

class DoIP_Connection;

constexpr uint32_t DOIP_MAX_HEADER_SIZE { 8U };

class DoIP_RXConnectionStatemachine
{
public:

   enum class State : uint8_t
   {
      idle                = 0x00U,
      lock                = 0x01U,
      receiving           = 0x02U,
      readyToSend         = 0x03U,
      waitForConfirmation = 0x04U
   };

   std::string getCurrentStateName()
   {
      std::string retValue { "N/A" };

      switch( m_state )
      {
         case State::idle:
            retValue = "idle";

            break;

         case State::lock:
            retValue = "lock";

            break;

         case State::receiving:
            retValue = "receiving";

            break;

         case State::readyToSend:
            retValue = "readyToSend";

            break;

         case State::waitForConfirmation:
            retValue = "waitForConfirmation";

            break;

         default:
            break;
      }

      return retValue;
   }

   DoIP_RXConnectionStatemachine( DoIP_Connection* f_connection_p, uint32_t const f_tcpMaxMessageSize, uint32_t const f_tcpBufferSize )
      : m_connection_p( f_connection_p )
   {
      setState( State::idle );
      setFrameCounter( 0U );
      setNextReadLen( 0U );
      m_recvBuffer.setReceiveBufferUsed( 0U );
      m_diagMsgTargetAddress = 0U;
      m_diagMsgSourceAddress = 0U;
      m_receptionStarted     = false;

      m_payloadBuffer.init( f_tcpMaxMessageSize );
      m_ackBuffer.init( f_tcpBufferSize );
      m_recvBuffer.init( f_tcpBufferSize );
      m_recvBufferHeader.init( DOIP_MAX_HEADER_SIZE );
   }

   virtual ~DoIP_RXConnectionStatemachine()
   {
   }

   // frame counter
   inline void setFrameCounter( uint32_t const f_value )
   {
      m_frameCounter = f_value;
   }

   inline uint32_t getFrameCounter() const
   {
      return m_frameCounter;
   }

   inline void incrementFrameCounter()
   {
      ++m_frameCounter;
   }

   // Source and Target address
   /// @brief init source- and target-address with content from payloadBuffer
   inline void initSourceAndTargetAddress()
   {
      m_diagMsgSourceAddress = m_payloadBuffer.getSourceAddress();
      m_diagMsgTargetAddress = m_payloadBuffer.getTargetAddress();
   }

   inline uint16_t getDiagMessageSourceAddress() const
   {
      return m_diagMsgSourceAddress;
   }

   inline void setDiagMsgSourceAddress( uint16_t const f_value )
   {
      m_diagMsgSourceAddress = f_value;
   }

   inline uint16_t getDiagMessageTargetAddress() const
   {
      return m_diagMsgTargetAddress;
   }

   inline void setDiagMsgTargetAddress( uint16_t const f_value )
   {
      m_diagMsgTargetAddress = f_value;
   }

   // next read length
   inline void setNextReadLen( uint32_t const f_value )
   {
      m_nextReadLen = f_value;
   }

   inline uint32_t getNextReadLen() const
   {
      return m_nextReadLen;
   }

   inline ReceiveBuffer & getRxBuffer()
   {
      return m_recvBuffer;
   }

   inline const ReceiveBuffer & getRxBufferHeader()
   {
      return m_recvBufferHeader;
   }

   inline AckBuffer & getAckBuffer()
   {
      return m_ackBuffer;
   }

   inline PayloadBuffer & getPayloadBuffer()
   {
      return m_payloadBuffer;
   }

   inline PayloadBuffer const & getPayloadBuffer() const
   {
      return m_payloadBuffer;
   }

   // State
   void setState( State const f_value )
   {
      // reset 'm_firstFrameWasSent' if state will be set to Idle
      if( State::idle == f_value )
      {
         m_receptionStarted = false;
      }
      m_state = f_value;
      DIA_TR_INF( "set state to %u %s", static_cast<uint8_t>( m_state ), getCurrentStateName() );
   }

   inline State getState() const
   {
      return m_state;
   }

   inline bool isInStateReadyToSend() const
   {
      return( State::readyToSend == m_state );
   }

   inline void setReceptionStarted()
   {
      m_receptionStarted = true;
   }

   inline bool getReceptionStarted() const
   {
      return m_receptionStarted;
   }

   inline tDiaResult copyReceiveBufferToPayloadBuffer()
   {
      return m_payloadBuffer.copyFromBuffer( m_payloadBuffer.getCounter(), m_recvBuffer, static_cast<size_t>( m_recvBuffer.getReceiveBufferUsed() ) );
   }

   //! check received payload
   void handleRxPayloadIndication( uint16_t const f_testerAddress, uint32_t const f_tcpBufferSize );

   void traceData() const;

   void vFsmHandleMessages( void* );
   void vFsmInitializeNextReadLen( void* );
   void vFsmHandleRxDoipHeaderInStateIdle( void* );
   void vFsmHandleRxDoipHeaderInStateReceiving( void* );
   void vFsmProcessNextFrame( void* );
   void vFsmPrepareNACK( void* );
   void vFsmHandleRxDiagMsg( void* );
   void vFsmReadNextFrameTcp( void* );
   void vFsmResetLoggedFrames( void* );

   bool readNextFrameTcp();

   // Guards
   bool bFsmIsErrorOccurred() const
   {
      return m_errorOccurred;
   }

protected:
   void vPrepareDiagnosticAcknowledgeMessage( uint8_t f_responseCode );

   State m_state { State::idle };

   //! frame counter
   uint32_t m_frameCounter { 0U };

   uint16_t m_diagMsgTargetAddress { 0U };
   uint16_t m_diagMsgSourceAddress { 0U };

   uint32_t m_nextReadLen { 0U };

   ReceiveBuffer m_recvBuffer { ReceiveBuffer() };
   ReceiveBuffer m_recvBufferHeader { ReceiveBuffer() };
   AckBuffer     m_ackBuffer { AckBuffer() };         //!< for receiving TCP frames
   PayloadBuffer m_payloadBuffer { PayloadBuffer() }; //!< stores the DoIP message header information

   bool m_receptionStarted { false };

   bool             m_errorOccurred { false };
   int32_t          m_receivedBytes { 0 };
   DoIP_Connection* m_connection_p { nullptr };
   uint32_t         m_numLoggedFrames { 0U };              //!< counter for logged frames
   bool             m_loggingOfFramesSuppressed { false }; //!< more traces of frames will be suppressed if this variable has the value 'true'
   const uint32_t   m_maxNumLoggedFrames { 3U };           //!< number of to be logged frames
};

} // namespace doip

} // namespace dia

#endif // DIA_PLUGIN_DOIP_DOIP_RX_CONNECTION_STATEMACHINE_H_INCLUDED
