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
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include "dia_CommChannelDoIP.h"

#include <dia_ConfigurationManager.h>
#include <dia_Factory.h>
#include <dia_InterfaceManager.h>
#include <dia_LockScope.h>
#include <dia_MicroCore.h>
#include <dia_PropertyManager.h>
#include <dia_utilities.h>

#include <dia_ServiceDetail.h>
#include <dia_Tracelogger.h>

#include <dia_ByteBuffer.h>
#include <dia_core.h>
#include <dia_Message.h>
#include <dia_Profiler.h>

namespace dia {

namespace doip {

CommChannelDoIP* CommChannelDoIP::mpInstance { nullptr };

DoIP_Channel* DoipChannelCreator::createChannel( const DoIPChannelCreationParams& chnCreationParams )
{
   DIA_TR_SCOPE();

   DoIPChannel* pDoIPChannel { nullptr };

   // 1.) create DoIP-channel according to DoIp-stack
   CommChannelDoIP* pCommChannel { getInstanceOfCommChannelDoIP() };

   if( nullptr != pCommChannel )
   {
      // It has been ensured outside that comm-channel is not in use yet.
      // Therefore there is no additional check here
      DIA_TR_MIN( "create channel from testerSA 0x%04X to targetSA 0x%04X", chnCreationParams.testerSA, chnCreationParams.targetSA );
      pDoIPChannel = new DoIPChannel( chnCreationParams.oConn, chnCreationParams.targetSA, *pCommChannel );

      if( pDoIPChannel->isPhysicalTA() )
      {
         pCommChannel->setSender( pDoIPChannel, chnCreationParams.testerSA );
      }
      else
      {
         // TODO: find corresponding physical channel
      }
   }
   else
   {
      DIA_TR_ERR( "pCommChannel is nullptr" );
   }

   return pDoIPChannel;
}

//-------------------------------------------------------------------------------------------------

CommChannelDoIP::CommChannelDoIP( UID uid, ukernel::Lock& doipLock )
   : ukernel::Object(),
     CommChannel( "CommChannelDoIP", uid ),
     IDoIPChannelListener(),
     m_uid{ uid },
     m_syncObj( doipLock ),
     m_cbRx{ nullptr },
     m_cbTxACK{ nullptr },
     m_cbNotification{ nullptr }
{
   DIA_TR_SCOPE();
}

//-------------------------------------------------------------------------------------------------

CommChannelDoIP::~CommChannelDoIP()
{
   DIA_TR_SCOPE();
   releaseSenderMapAll();
}

//-------------------------------------------------------------------------------------------------


t_CommChannelDoIPFP g_getInstanceOfCommChannelDoIPFP     = CommChannelDoIP::getInstance;
t_voidFP            g_releaseInstanceOfCommChannelDoIPFP = CommChannelDoIP::deleteInstance;

void setCommChannelDoIPFunctionPointers
(
   t_CommChannelDoIPFP getInstanceOfCommChannelDoIP,
   t_voidFP            releaseInstanceOfCommChannelDoIP
)
{
   DIA_TR_SCOPE();
   g_getInstanceOfCommChannelDoIPFP     = getInstanceOfCommChannelDoIP;
   g_releaseInstanceOfCommChannelDoIPFP = releaseInstanceOfCommChannelDoIP;
}

void getCommChannelDoIPFunctionPointers
(
   t_CommChannelDoIPFP& f_getInstanceOfCommChannelDoIP,
   t_voidFP&            f_releaseInstanceOfCommChannelDoIP
)
{
   f_getInstanceOfCommChannelDoIP     = g_getInstanceOfCommChannelDoIPFP;
   f_releaseInstanceOfCommChannelDoIP = g_releaseInstanceOfCommChannelDoIPFP;
}

CommChannelDoIP* getInstanceOfCommChannelDoIP()
{
   DIA_TR_SCOPE();

   return g_getInstanceOfCommChannelDoIPFP();
}

void releaseInstanceOfCommChannelDoIP()
{
   DIA_TR_SCOPE();
   g_releaseInstanceOfCommChannelDoIPFP();
}

//-----------------------------------------------------------------------------

tDiaResult CommChannelDoIP::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult CommChannelDoIP::tearDown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-------------------------------------------------------------------------------------------------

CommChannelDoIP* CommChannelDoIP::getInstance()
{
   DIA_TR_SCOPE();
   DoIP* doip_p { DoIP::getInstance() };

   if( ( nullptr == mpInstance ) && ( nullptr != doip_p ) )
   {
      mpInstance = new CommChannelDoIP( udd::UDD_CHANNEL_UID_UDS_DOIP, doip_p->getLock() );

      if( mpInstance->setup() != DIA_SUCCESS )
      {
         delete mpInstance;
         mpInstance = nullptr;
      }
   }

   return mpInstance;
}

//-------------------------------------------------------------------------------------------------

void CommChannelDoIP::deleteInstance()
{
   DIA_TR_SCOPE();

   if( nullptr != mpInstance )
   {
      (void) mpInstance->tearDown();
      delete mpInstance;
      mpInstance = nullptr;
   }
}

//-----------------------------------------------------------------------------

tDiaResult CommChannelDoIP::connect( UID /*f_uid*/ )
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
tDiaResult CommChannelDoIP::connect( UID /*f_uid*/, CbFuncStartOfReception f_startOfReception, CbFuncRx f_rxCBFunction, CbFuncNotification f_notifyCBFunction )
{
   DIA_TR_SCOPE();

   m_cbStartOfReception = f_startOfReception;
   m_cbRx               = f_rxCBFunction;
   m_cbNotification     = f_notifyCBFunction;

   return DIA_SUCCESS;
}

tDiaResult CommChannelDoIP::disconnect( UID /*f_uid*/ )
{
   DIA_TR_SCOPE();

   ukernel::LockScope mScopeLock( m_syncObj );

   // disconnection should be done by DoIP stack
   releaseSenderMapAll();
   m_cbRx           = nullptr;
   m_cbNotification = nullptr;

   return DIA_SUCCESS;
}

//! register reception callback
// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
tDiaResult CommChannelDoIP::registerCallbackNotification( UID /*f_uid*/, std::function<tDiaResult ( const eNotification f_info, uint16_t f_testerAddress, std::shared_ptr<ukernel::Message> f_msg_sp )> f_notifyCBFunction )
{
   m_cbNotification = f_notifyCBFunction;

   return DIA_SUCCESS;
}

//! register reception callback
// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
tDiaResult CommChannelDoIP::registerCallbackRxIndication( UID /*f_uid*/, std::function<tDiaResult ( std::shared_ptr<ukernel::Message> f_msgRx_sp )> f_rxCBFunction )
{
   m_cbRx = f_rxCBFunction;

   return DIA_SUCCESS;
}

//! async send with messages
// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
tDiaResult CommChannelDoIP::sendAsync( UID /*f_uid*/, std::shared_ptr<ukernel::Message> f_msgTx_sp, CbFuncAck f_cbFuncTxAck )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };
   bool       suppressResponse { false };
   bool       canceledRequest { false };
   bool       needToGenerateACK { true };

   if( ( nullptr != f_msgTx_sp ) && ( nullptr != f_msgTx_sp->getData() ) )
   {
      bool callingSendInternalResponse { false };
      (void) f_msgTx_sp->getPropertyBool( static_cast<std::string>( "CallingSendInternalResponse" ), callingSendInternalResponse );

      if( callingSendInternalResponse )
      {
         return sendInternalResponse( f_msgTx_sp );
      }

      uint64_t testerAddress { 0U };

      if( DIA_SUCCESS != f_msgTx_sp->getPropertyUInt64( static_cast<std::string>( "TesterAddress" ), testerAddress ) )
      {
         DIA_TR_WRN( "Cannot get TesterAddress from Message" );
      }
      DIA_TR_INF( "TesterAddress=0x%x", testerAddress );

      if( m_cbNotification )
      {
         // Added the REQUEST_PROCESSED notification to m_cbNotification, it use for evRequestProcessed event for the Conversation-FSM.
         (void) m_cbNotification( udd::udd_IDriver::eNotification::REQUEST_PROCESSED, static_cast<uint16_t>( testerAddress ), f_msgTx_sp );
      }

      if( false == f_msgTx_sp->isInternal() )
      {
         (void) f_msgTx_sp->getPropertyBool( static_cast<std::string>( "SuppressResponse" ), suppressResponse );
         (void) f_msgTx_sp->getPropertyBool( static_cast<std::string>( "CanceledRequest" ), canceledRequest );
         DIA_TR_MIN( "DoIP_TX: property %d %d", suppressResponse, canceledRequest );

         if( suppressResponse )
         {
            DIA_TR_MIN( "DoIP: UDS msg TX: suppressResponse value is set and hence response will not be transmitted " );
         }
         else if( canceledRequest )
         {
            DIA_TR_MIN( "DoIP: UDS msg TX: canceledRequest value is set and hence response will not be transmitted " );

            if( m_cbNotification )
            {
               // Added the RECEPTION_CANCELED notification to m_cbNotification.
               (void) m_cbNotification( udd::udd_IDriver::eNotification::RECEPTION_CANCELED, static_cast<uint16_t>( testerAddress ), f_msgTx_sp );
            }
         }
         else
         {
            // store callback function to be used for returning the TX confirmation
            m_cbTxACK = f_cbFuncTxAck;

            DIA_TR_MIN( "DoIP_TX: (%u bytes) %s", f_msgTx_sp->size(), ukernel::utils::bin2str( *( f_msgTx_sp->getData() ), ' ', ukernel::utils::defaultMaxNumberOfBytesToBeTraced ) );

            ukernel::LockScope mScopeLock( m_syncObj );

            if( m_senderMap.find( static_cast<uint16_t>( testerAddress ) ) != m_senderMap.end() )
            {
               IDoIPSender* pSender { m_senderMap[static_cast<uint16_t>( testerAddress )] };

               if( nullptr != pSender )
               {
                  DIA_TR_MIN( "Calling pSender->onDiagnosisResponse(messageBuffer, %u)", f_msgTx_sp->getData()->size() );
                  pSender->onDiagnosisResponse( f_msgTx_sp );

                  needToGenerateACK = false;
                  retCode           = DIA_SUCCESS;
               }
               else
               {
                  DIA_TR_WRN( "pSender is nullptr" );
               }
            }
            else
            {
               DIA_TR_WRN( "Not found IDoIPSender*" );
            }
         }
      }

      if( needToGenerateACK )
      {
         // we have either received an internal message or the response has to be suppressed
         DIA_TR_INF( "Internal message or the response has to be suppressed" );

         if( f_cbFuncTxAck )
         {
            (void) f_cbFuncTxAck( nullptr, DIA_SUCCESS, static_cast<uint16_t>( testerAddress ) );
         }
      }
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

uint32_t CommChannelDoIP::rxStartOfReception( DoIPChannel& f_channel, uint32_t f_len )
{
   (void) f_channel;

   DIA_TR_SCOPE();
   DIA_TR_INF( "Len = %u", f_len );

   if( m_cbStartOfReception )
   {
      std::shared_ptr<ukernel::Message> dummyMsg_sp { std::make_shared<ukernel::Message>() };

      // Note that at start of reception the content of the message is not available yet.
      // However, we can fill the TesterAddress to the dummy message. This TesterAddress is
      // needed in one of the subfunctions to decide, if this message belongs to the
      // current conversation or to another conversation.
      dummyMsg_sp->setPropertyUInt64( static_cast<std::string>( "TesterAddress" ), static_cast<uint64_t>( f_channel.getTesterAddress() ) );

      // set SID and subfunction information to dummyMsg_sp
      ReceiveBuffer const& receiveBuffer { f_channel.getReceiveBuffer() };

      uint8_t const sId { receiveBuffer.get( 4U ) };
      uint8_t const subfunctionId { receiveBuffer.get( 5U ) };
      DIA_TR_INF( "fill dummy Msg with sId: 0x%02x, Subfunc: 0x%02x and isFunctionalTA: %u", sId, subfunctionId, f_channel.isFunctionalTA() );
      std::vector<uint8_t> const data { sId, subfunctionId };

      dummyMsg_sp->assignData( std::make_shared<std::vector<uint8_t>>( data ) );
      dummyMsg_sp->setPropertyBool( static_cast<std::string>( "FunctionalAddressed" ), f_channel.isFunctionalTA() );

      tDiaResult result { m_cbStartOfReception( dummyMsg_sp, static_cast<size_t>( f_len ) ) };

      if( DIA_SUCCESS != result )
      {
         DIA_TR_WRN( "Callback function returned with Error: %x", result );

         if( DIA_E_RESPONSE_PENDING == result )
         {
            f_channel.m_startOfReceptionSucceeded = false;
         }
      }
   }

   return f_len;
}

// ----------------------------------------------------------------------------------------------------------------- //

void CommChannelDoIP::vRxIndication( const DoIPChannel& f_channel, uint8_t f_data[], uint32_t f_length )
{
   DIA_TR_SCOPE();

   // we don't want to log the whole message (could be huge). Thus logout is limited in order to see at least the beginning
   auto hexStr = ukernel::utils::bin2str( f_data, f_length, ' ', ukernel::utils::defaultMaxNumberOfBytesToBeTraced );

   DIA_TR_MIN( "DOIP-CHANNEL: UDS msg RX: Length: %u Data: %s", f_length, hexStr );
   DIA_TRC_QNX_EVENT( DIA_TRC_QNX_EVENT_RXINDICATION, "CommChannelDoIP::vRxIndication" );

   DIA_METERING_POINT( dia::ukernel::METERPT_HANDLE_UDS_REQUEST_RXINDICATION, METERPT_UDS_REQUEST_NAME_DSC );

   std::shared_ptr<ukernel::Message> messageRx_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( f_data, f_length ) ) };

   messageRx_sp->setProtocol( "UDS" );
   messageRx_sp->setCookie( tCookieType( &f_channel ) );

   messageRx_sp->setPropertyBool( static_cast<std::string>( "FunctionalAddressed" ), f_channel.isFunctionalTA() );
   messageRx_sp->setPropertyUInt64( static_cast<std::string>( "TargetAddress" ), f_channel.cu16TargetAddress );

   uint16_t testerAddress { f_channel.getTesterAddress() };

   DIA_TR_INF( "TesterAddress=0x%x", testerAddress );
   messageRx_sp->setPropertyUInt64( static_cast<std::string>( "TesterAddress" ), testerAddress );
   uint8_t testerPriority { f_channel.getTesterPriority() };

   DIA_TR_INF( "TesterPriority=%u", testerPriority );
   messageRx_sp->setPropertyUInt64( static_cast<std::string>( "TesterPriority" ), testerPriority );
   uint32_t maxMsgLen { std::max( f_channel.getTcpMaxMessageSize(), DEFAULT_MSGSZ ) };      // A minimum of 4 KB (ISO-TP) should be ensured.

   messageRx_sp->setPropertyUInt64( static_cast<std::string>( "MaximumMessageLength" ), maxMsgLen );

   uint64_t requestHandle { 0U };

   (void) messageRx_sp->getPropertyUInt64( static_cast<std::string>( "SerialNum" ), requestHandle );
   messageRx_sp->setPropertyUInt64( static_cast<std::string>( "RequestHandle" ), requestHandle );

   char        addressBuffer[INET_ADDRSTRLEN];
   sockaddr_in remoteAddr { f_channel.getRemoteAddr() };

   inet_ntop( AF_INET, &remoteAddr.sin_addr, addressBuffer, INET_ADDRSTRLEN );
   messageRx_sp->setPropertyString( static_cast<std::string>( "RemoteIPAddress" ), static_cast<std::string>( addressBuffer ) );
   sockaddr_in localAddr { f_channel.getLocalAddr() };

   inet_ntop( AF_INET, &localAddr.sin_addr, addressBuffer, INET_ADDRSTRLEN );
   messageRx_sp->setPropertyString( static_cast<std::string>( "LocalIPAddress" ), static_cast<std::string>( addressBuffer ) );
   uint16_t remotePortNumber { f_channel.getRemotePortNumber() };

   messageRx_sp->setPropertyUInt64( static_cast<std::string>( "RemotePortNumber" ), remotePortNumber );
   uint16_t localPortNumber { f_channel.getLocalPortNumber() };

   messageRx_sp->setPropertyUInt64( static_cast<std::string>( "LocalPortNumber" ), localPortNumber );

   // trace out the properties
   messageRx_sp->dumpProperties();

   if( m_cbRx )
   {
      tDiaResult result { m_cbRx( messageRx_sp ) };

      if( DIA_SUCCESS != result )
      {
         DIA_TR_WRN( "Callback function returned with Error: %x", result );
      }
   }
}

void CommChannelDoIP::vTxConfirmation( const DoIPChannel& f_channel, bool f_ok )
{
   DIA_TR_SCOPE();
   DIA_TR_MIN( "DOIP-CHANNEL: TxConfirmation - %s", ( f_ok ) ? "true" : "false" );
   uint16_t testerAddress { f_channel.getTesterAddress() };

   DIA_TR_INF( "TesterAddress=0x%x", testerAddress );

   if( m_isInternalResponseInProgress )
   {
      // TODO: trigger event to P2/TP state machine required?
      // This means that also the state machine has to be updated.
      // Currently there is no confirmation event defined
      m_isInternalResponseInProgress = false;
   }
   else
   {
      if( m_cbTxACK )
      {
         (void) m_cbTxACK( nullptr, ( f_ok ) ? DIA_SUCCESS : DIA_FAILED, static_cast<uint16_t>( testerAddress ) );
         m_cbTxACK = nullptr;
      }
   }
}

// ----------------------------------------------------------------------------

void CommChannelDoIP::vCallCancelEvent( const DoIPChannel& f_channel )
{
   DIA_TR_SCOPE();

   if( m_cbNotification )
   {
      uint16_t testerAddress { f_channel.getTesterAddress() };
      DIA_TR_INF( "TesterAddress=0x%x", testerAddress );
      // Added the CANCEL notification to m_cbNotification, it uses for evCancelRequest for the Conversation-FSM.
      (void) m_cbNotification( udd::udd_IDriver::eNotification::CANCEL, testerAddress, nullptr );
   }
}

// ----------------------------------------------------------------------------

void CommChannelDoIP::onDoipChnDestroy( DoIPChannel const& f_channel )
{
   DIA_TR_SCOPE();

   if( f_channel.isPhysicalTA() )
   {
      // only set to DefaultSession for physical channel because there might additionally be
      // several functional channels and DefaultSession should only be set once
      if( m_cbNotification )
      {
         uint16_t testerAddress { f_channel.getTesterAddress() };
         DIA_TR_INF( "TesterAddress=0x%x", testerAddress );
         // Added the IDLE notification to m_cbNotification, it use for evIdle event for the Conversation-FSM.
         (void) m_cbNotification( udd::udd_IDriver::eNotification::IDLE, testerAddress, nullptr );
      }
   }

   if( m_senderMap.find( f_channel.getTesterAddress() ) != m_senderMap.end() )
   {
      IDoIPSender const* const sender_p { m_senderMap[f_channel.getTesterAddress()] };

      if( sender_p == &f_channel )
      {
         m_senderMap[f_channel.getTesterAddress()] = nullptr;
      }
      else
      {
         DIA_TR_INF( "Not removing the sender as it is registered for another connection" );
      }
   }
   else
   {
      DIA_TR_WRN( "Not found IDoIPSender*" );
   }
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
tDiaResult CommChannelDoIP::sendInternalResponse( std::shared_ptr<ukernel::Message> f_msgTx )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   if( nullptr == f_msgTx )
   {
      DIA_TR_WRN( "f_msgTx is nullptr" );

      return retCode;
   }

   uint64_t testerAddress { 0U };

   if( DIA_SUCCESS != f_msgTx->getPropertyUInt64( static_cast<std::string>( "TesterAddress" ), testerAddress ) )
   {
      DIA_TR_WRN( "Cannot get TesterAddress from Message" );
   }
   DIA_TR_INF( "TesterAddress=0x%x", testerAddress );

   if( m_senderMap.find( static_cast<uint16_t>( testerAddress ) ) != m_senderMap.end() )
   {
      IDoIPSender* pSender { m_senderMap[static_cast<uint16_t>( testerAddress )] };

      if( nullptr != pSender )
      {
         ukernel::LockScope mScopeLock( m_syncObj );
         m_isInternalResponseInProgress = true;

         DIA_TR_INF( "Forwarding internal response to sender" );

         pSender->onDiagnosisResponse( f_msgTx );
         retCode = DIA_SUCCESS;
      }
      else
      {
         DIA_TR_WRN( "pSender is nullptr" );
      }
   }
   else
   {
      DIA_TR_WRN( "Not found IDoIPSender*" );
   }

   return retCode;
}

void CommChannelDoIP::releaseSenderMapAll()
{
   DIA_TR_SCOPE();

   for( auto iter = m_senderMap.begin(); iter != m_senderMap.end(); )
   {
      iter->second = nullptr;
      iter         = m_senderMap.erase( iter );
   }
}

} // namespace doip

} // namespace dia
