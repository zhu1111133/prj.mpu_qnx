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
   DoIPChannel* pDoIPChannel { nullptr };

   // 1.) create DoIP-channel according to DoIp-stack
   CommChannelDoIP* pCommChannel { getInstanceOfCommChannelDoIP() };

   if( nullptr != pCommChannel )
   {
      // It has been ensured outside that comm-channel is not in use yet.
      // Therefore there is no additional check here
      DIA_TR_MIN( "create channel from testerSA %u to targetSA %u", chnCreationParams.testerSA, chnCreationParams.targetSA );
      pDoIPChannel = new DoIPChannel( chnCreationParams.oConn, chnCreationParams.targetSA, *pCommChannel );

      if( nullptr != pDoIPChannel )
      {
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
         DIA_TR_ERR( "poDoIPChannel is nulltpr" );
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
     m_connected{ false },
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
   DoIP* doip = DoIP::getInstance();

   if( !mpInstance && doip )
   {
      mpInstance = new CommChannelDoIP( udd::UDD_CHANNEL_UID_UDS_DOIP, doip->getLock() );

      if( mpInstance )
      {
         if( mpInstance->setup() != DIA_SUCCESS )
         {
            delete mpInstance;
            mpInstance = nullptr;
         }
      }
   }

   return mpInstance;
}

//-------------------------------------------------------------------------------------------------

void CommChannelDoIP::deleteInstance()
{
   DIA_TR_SCOPE();

   if( mpInstance )
   {
      (void) mpInstance->tearDown();
      delete mpInstance;
      mpInstance = nullptr;
   }
}

//-----------------------------------------------------------------------------

tDiaResult CommChannelDoIP::connect( UID /*uid*/ )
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

tDiaResult CommChannelDoIP::disconnect( UID /*uid*/ )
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
tDiaResult CommChannelDoIP::registerCallbackNotification( UID /*uid*/, std::function<tDiaResult ( const eNotification info, uint16_t testerAddress, std::shared_ptr<ukernel::Message> f_msg )> f_notifyCBFunction )
{
   m_cbNotification = f_notifyCBFunction;

   return DIA_SUCCESS;
}

//! register reception callback
// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
tDiaResult CommChannelDoIP::registerCallbackRxIndication( UID /*uid*/, std::function<tDiaResult ( std::shared_ptr<ukernel::Message> msgRx )> f_rxCBFunction )
{
   m_cbRx = f_rxCBFunction;

   return DIA_SUCCESS;
}

//! async send with messages
// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
tDiaResult CommChannelDoIP::sendAsync( UID /*f_Uid*/, std::shared_ptr<ukernel::Message> f_MsgTx, CbFuncAck f_CbFuncTxACK )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };
   bool       suppressResponse { false };
   bool       canceledRequest { false };
   bool       needToGenerateACK { true };

   if( ( nullptr != f_MsgTx ) && ( nullptr != f_MsgTx->getData() ) )
   {
      bool callingSendInternalResponse { false };
      (void) f_MsgTx->getPropertyBool( "calling_send_internal_response", callingSendInternalResponse );

      if( callingSendInternalResponse )
      {
         return sendInternalResponse( f_MsgTx );
      }

      uint64_t testerAddress { 0U };

      if( DIA_SUCCESS != f_MsgTx->getPropertyUInt64( "TesterAddress", testerAddress ) )
      {
         DIA_TR_WRN( "Cannot get TesterAddress from Message" );
      }
      DIA_TR_INF( "TesterAddress=0x%x", testerAddress );

      if( m_cbNotification )
      {
         // Added the REQUEST_PROCESSED notification to m_cbNotification, it use for evRequestProcessed event for the Conversation-FSM.
         (void) m_cbNotification( udd::udd_IDriver::eNotification::REQUEST_PROCESSED, static_cast<uint16_t>( testerAddress ), f_MsgTx );
      }

      if( false == f_MsgTx->isInternal() )
      {
         (void) f_MsgTx->getPropertyBool( "suppress_response", suppressResponse );
         (void) f_MsgTx->getPropertyBool( "canceled_request", canceledRequest );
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
               (void) m_cbNotification( udd::udd_IDriver::eNotification::RECEPTION_CANCELED, static_cast<uint16_t>( testerAddress ), f_MsgTx );
            }
         }
         else
         {
            // store callback function to be used for returning the TX confirmation
            m_cbTxACK = f_CbFuncTxACK;

            DIA_TR_MIN( "DoIP_TX: (%u bytes) %s", f_MsgTx->size(), ukernel::utils::bin2str( *( f_MsgTx->getData() ), ' ', ukernel::utils::defaultMaxNumberOfBytesToBeTraced ).c_str() );

            ukernel::LockScope mScopeLock( m_syncObj );

            if( m_senderMap.find( static_cast<uint16_t>( testerAddress ) ) != m_senderMap.end() )
            {
               IDoIPSender* pSender { m_senderMap[static_cast<uint16_t>( testerAddress )] };

               if( nullptr != pSender )
               {
                  DIA_TR_MIN( "Calling pSender->onDiagnosisResponse(messageBuffer, %u)", f_MsgTx->getData()->size() );
                  pSender->onDiagnosisResponse( f_MsgTx->getData()->data(), static_cast<uint32_t>( f_MsgTx->getData()->size() ) );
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

         if( f_CbFuncTxACK )
         {
            (void) f_CbFuncTxACK( nullptr, DIA_SUCCESS, static_cast<uint16_t>( testerAddress ) );
         }
      }
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

uint32_t CommChannelDoIP::rxStartOfReception( DoIPChannel const& f_channel, uint32_t f_len )
{
   (void) f_channel;

   DIA_TR_SCOPE();
   DIA_TR_INF( "Len = %u", f_len );

   if( m_cbStartOfReception )
   {
      std::shared_ptr<ukernel::Message> dummy_sp;
      tDiaResult                        result { m_cbStartOfReception( dummy_sp, static_cast<size_t>( f_len ) ) };

      if( DIA_SUCCESS != result )
      {
         DIA_TR_WRN( "Callback function returned with Error: %x", result );
      }
   }

   return f_len;
}

// ----------------------------------------------------------------------------------------------------------------- //

void CommChannelDoIP::vRxIndication( const DoIPChannel& f_channel, uint8_t f_data[], uint32_t f_length )
{
   DIA_TR_SCOPE();
   DIA_TR_MIN( "DOIP-CHANNEL: UDS msg RX: Length: %d Data: %s", f_length, ukernel::utils::bin2str( f_data, f_length, ' ', ukernel::utils::defaultMaxNumberOfBytesToBeTraced ).c_str() );
   DIA_TRC_QNX_EVENT( DIA_TRC_QNX_EVENT_RXINDICATION, "CommChannelDoIP::vRxIndication" );

   DIA_METERING_POINT( dia::ukernel::METERPT_HANDLE_UDS_REQUEST_RXINDICATION, METERPT_UDS_REQUEST_NAME_DSC );

   std::shared_ptr<ukernel::Message> pMessageRx { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( f_data, f_length ) ) };

   if( nullptr != pMessageRx )
   {
      pMessageRx->setProtocol( "UDS" );
      pMessageRx->setCookie( tCookieType( &f_channel ) );

      if( f_channel.isFunctionalTA() )
      {
         (void) pMessageRx->setPropertyBool( "functional_addressed", true );
      }

      uint16_t testerAddress { f_channel.getTesterAddress() };
      DIA_TR_INF( "TesterAddress=0x%x", testerAddress );
      pMessageRx->setPropertyUInt64( "TesterAddress", testerAddress );
      uint8_t testerPriority { f_channel.getTesterPriority() };
      DIA_TR_INF( "TesterPriority=%u", testerPriority );
      pMessageRx->setPropertyUInt64( "TesterPriority", testerPriority );
      uint32_t maxMsgLen { UINT32_MAX };  // TODO: This value should be set via configuration. And when reading from config, a minimum of 4 KB (ISO-TP) should be ensured.
      pMessageRx->setPropertyUInt64( "MaximumMessageLength", maxMsgLen );

      if( m_cbRx )
      {
         tDiaResult result { m_cbRx( pMessageRx ) };

         if( DIA_SUCCESS != result )
         {
            DIA_TR_WRN( "Callback function returned with Error: %x", result );
         }
      }
   }
   else
   {
      DIA_TR_FAT( "Out of memory when trying to generate Message." );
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
tDiaResult CommChannelDoIP::sendInternalResponse( std::shared_ptr<ukernel::Message> f_MsgTx )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   uint64_t testerAddress { 0U };

   if( DIA_SUCCESS != f_MsgTx->getPropertyUInt64( "TesterAddress", testerAddress ) )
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

         pSender->onDiagnosisResponse( f_MsgTx->getData()->data(), static_cast<uint32_t>( f_MsgTx->getData()->size() ) );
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
