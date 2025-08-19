/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2019 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include "dia_MessageBufferUDS.h"
#include "dia_MessageBufferUDSWrapper.h"
#include "dia_EngineUds.h"
#include "dia_defsUds.h"
#include <dia_InterfaceManager.h>
#include "dia_IResponsePendingNRC.h"
#include "dia_utilities.h"
#include <dia_Profiler.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace engine {

using namespace engine::defsUds;

// ------------------------------------------------------------------------------------------------

MessageBufferUDS::MessageBufferUDS(
   const uint8_t     byteBuffer[],
   uint32_t          length,
   tFuncSendResponse funcResponseSend,
   enBufferState     enState,
   tCookieType       cookie,
   const bool        f_IsInternal,
   const bool        f_IsValidationSuppressed
   )
   : MessageBuffer( byteBuffer, length, funcResponseSend, DIA_EN_PROTOCOL_UDS, enState, cookie, f_IsInternal, f_IsValidationSuppressed ),
     mAddrMode{ AddressingMode::PHYSICAL },
     mSPR{ false },
     m_SuppressResponse{ false },
     m_ConfirmationStatusType{ enConfirmationStatusType::EN_RES_POS_OK }
{
   DIA_TR_SCOPE();

   DIA_DBG_TR_INF( " IsInternal             == %u", isInternal() );
   DIA_DBG_TR_INF( " isValidationSuppressed == %u", isValidationSuppressed() );
}

// ------------------------------------------------------------------------------------------------

MessageBufferUDS::MessageBufferUDS(
   const std::vector<uint8_t>& byteBuffer,
   tFuncSendResponse           funcResponseSend,
   enBufferState               enState,
   tCookieType                 cookie,
   const bool                  f_IsInternal,
   const bool                  f_IsValidationSuppressed
   )
   : MessageBuffer( byteBuffer, funcResponseSend, DIA_EN_PROTOCOL_UDS, enState, cookie, f_IsInternal, f_IsValidationSuppressed ),
     mAddrMode{ AddressingMode::PHYSICAL },
     mSPR{ false },
     m_SuppressResponse{ false },
     m_ConfirmationStatusType{ enConfirmationStatusType::EN_RES_POS_OK }
{
   DIA_TR_SCOPE();

   DIA_DBG_TR_INF( " IsInternal             == %u", isInternal() );
   DIA_DBG_TR_INF( " isValidationSuppressed == %u", isValidationSuppressed() );
}

// ------------------------------------------------------------------------------------------------

MessageBufferUDS::MessageBufferUDS( std::shared_ptr<ukernel::Message> f_pMsg, const tFuncSendResponse pFuncResponseSend )
   : MessageBuffer( f_pMsg, pFuncResponseSend ),
     mAddrMode{ AddressingMode::PHYSICAL },
     mSPR{ false },
     m_SuppressResponse{ false },
     m_ConfirmationStatusType{ enConfirmationStatusType::EN_RES_POS_OK }
{
   DIA_TR_SCOPE();

   if( nullptr != f_pMsg )
   {
      bool isFunctionalAddressed { false };
      (void) f_pMsg->getPropertyBool( "FunctionalAddressed", isFunctionalAddressed );

      if( isFunctionalAddressed )
      {
         setAddressingMode( AddressingMode::FUNCTIONAL );
      }
   }

   DIA_DBG_TR_INF( " IsInternal             == %u", isInternal() );
   DIA_DBG_TR_INF( " isValidationSuppressed == %u", isValidationSuppressed() );
}

// ------------------------------------------------------------------------------------------------

MessageBufferUDS::~MessageBufferUDS()
{
}

// ------------------------------------------------------------------------------------------------

void MessageBufferUDS::vSetNegResp( uint8_t negRespCode )
{
   DIA_TR_SCOPE();
   const uint8_t posSID { 0U };

   //prepare neg. response
   if( nullptr != m_buffer_p )
   {
      m_bufferSize = 3U;
      uint8_t* const newBuffer_p { new uint8_t[m_bufferSize] };

      newBuffer_p[0U] = DIA_C_U8_UDS_SID_NEGATIVE_RESPONSE;
      newBuffer_p[1U] = m_buffer_p[posSID];
      newBuffer_p[2U] = negRespCode;

      DIA_TR_INF( "Setting negative response (m_buffer_p[%u] = 0x%02x) ###", posSID, m_buffer_p[posSID] );

      delete []m_buffer_p;

      m_buffer_p = newBuffer_p;
      m_state    = holds_response;
   }
   else
   {
      DIA_TR_FAT( "m_buffer_p is nullptr" );
   }
}

// ------------------------------------------------------------------------------------------------

uint8_t MessageBufferUDS::getNRC() const
{
   uint8_t           returnValue { 0U };
   constexpr uint8_t posNRC { 2U };

   if( containsNRC() && ( nullptr != m_buffer_p ) && ( posNRC < m_bufferSize ) )
   {
      returnValue = m_buffer_p[posNRC];
   }

   return returnValue;
}

// ------------------------------------------------------------------------------------------------

void MessageBufferUDS::vSetPosResp( void )
{
   DIA_TR_SCOPE();

   // convert req into resp, keep data unchanged - Set positive response bit and mask out subfuncID for SPRbit
   const uint8_t pos { 0U };
   const uint8_t subFuncPos { 1U };

   if( nullptr == m_buffer_p )
   {
      DIA_TR_ERR( "m_buffer_p is nullptr, but should not" );
   }
   else
   {
      DIA_TR_INF( "### SETTING POSITIVE RESPONSE (m_buffer_p[%u] = 0x%02x) ###", pos, m_buffer_p[pos] );

      uint8_t const sid { m_buffer_p[pos] };
      m_buffer_p[pos] |= DIA_C_U8_UDS_SID_POSITIVE_RESPONSE_MASK; // pos response SID+40
      const bool serviceHasSubfunc { MessageBufferUDSWrapper( this ).getServiceHasSubfunction( sid ) };

      DIA_TR_INF( "service has subfunc: %d", serviceHasSubfunc );

      if( serviceHasSubfunc )
      {
         m_buffer_p[subFuncPos] &= DIA_C_U8_UDS_SUBID_MASK; // mask out the SPR bit for subfunctions
      }

      m_state = holds_response;
   }
}

// ------------------------------------------------------------------------------------------------

uint8_t MessageBufferUDS::u8GetServiceId() const
{
   uint8_t       returnValue { 0U };
   uint8_t const pos { 0U };         // The service id is located at position 0

   if( ( pos < m_bufferSize ) && ( nullptr != m_buffer_p ) )
   {
      returnValue = m_buffer_p[pos];
      DIA_TR_INF( "The Service Id is 0x%02X (decimal %u)", returnValue, returnValue );
   }

   return returnValue;
}

// ------------------------------------------------------------------------------------------------

bool MessageBufferUDS::isWithSubfunction() const
{
   uint8_t const sid { u8GetServiceId() };

   if( 0U != sid )
   {
      bool const serviceHasSubfunc { MessageBufferUDSWrapper( this ).getServiceHasSubfunction( sid ) };

      DIA_TR_INF( "service has subfunc: %d", serviceHasSubfunc );

      return serviceHasSubfunc;
   }

   return false;
}

// ------------------------------------------------------------------------------------------------

uint8_t MessageBufferUDS::u8GetSubServiceId( bool const f_maskOutSprBit ) const
{
   uint8_t       returnValue { 0U };
   uint8_t const sid { u8GetServiceId() };

   if( 0u != sid )
   {
      uint8_t const pos { 1U };

      bool const serviceHasSubfunc { MessageBufferUDSWrapper( this ).getServiceHasSubfunction( sid ) };

      DIA_DBG_TR_INF( "service has subfunc: %d", serviceHasSubfunc );

      if( serviceHasSubfunc )
      {
         if( ( pos < m_bufferSize ) && ( nullptr != m_buffer_p ) )
         {
            returnValue = m_buffer_p[pos];

            if( f_maskOutSprBit )
            {
               returnValue &= defsUds::DIA_C_U8_UDS_SUBID_MASK;
            }
         }
      }
   }

   return returnValue;
}

// ------------------------------------------------------------------------------------------------

uint16_t MessageBufferUDS::u16GetDID() const
{
   uint16_t      retVal { 0U };
   uint8_t const posMSB { 1U };
   uint8_t const posLSB { 2U };

   if( ( nullptr != m_buffer_p ) && ( posMSB < m_bufferSize ) && ( posLSB < m_bufferSize ) )
   {
      retVal = static_cast<uint16_t>( ( static_cast<uint16_t>( m_buffer_p[posMSB] ) << 8 ) | static_cast<uint16_t>( m_buffer_p[posLSB] ) );
   }

   return retVal;
}

// ------------------------------------------------------------------------------------------------

uint16_t MessageBufferUDS::u16GetRoutineIdentifier() const
{
   uint16_t      retVal { 0U };
   uint8_t const posMSB { 2U };
   uint8_t const posLSB { 3U };

   if( ( nullptr != m_buffer_p ) && ( posMSB < m_bufferSize ) && ( posLSB < m_bufferSize ) )
   {
      retVal = static_cast<uint16_t>( ( static_cast<uint16_t>( m_buffer_p[posMSB] ) << 8 ) | static_cast<uint16_t>( m_buffer_p[posLSB] ) );
   }

   return retVal;
}

// ------------------------------------------------------------------------------------------------

uint8_t MessageBufferUDS::u8GetRequestServiceId() const
{
   uint8_t returnValue { 0U };
   uint8_t pos { 0U };

   if( ( pos < m_bufferSize ) && ( nullptr != m_buffer_p ) && ( holds_response == m_state ) )
   {
      if( containsNRC() )
      {
         pos         = 1U;
         returnValue = m_buffer_p[pos];
      }
      else
      {
         // pos == 0
         returnValue = static_cast<uint8_t>( m_buffer_p[pos] & ~DIA_C_U8_UDS_SID_POSITIVE_RESPONSE_MASK );
      }
   }

   return returnValue;
}

// ------------------------------------------------------------------------------------------------

void MessageBufferUDS::vSendResponse()
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "containsNRC = %u / needToSuppressPosResponse = %u isResponsePendingNRCSent = %u", containsNRC(), needToSuppressPosResponse(), isResponsePendingNRCSent() );

   DIA_TR_INF( "Response-Mnemonics: %s", MessageBufferUDSWrapper( this ).getTranslation() );

   if( nullptr != m_message_sp )
   {
      m_message_sp->setPropertyBool( static_cast<std::string>( "FunctionalAddressed" ), isFunctionalAddressed() );
      m_message_sp->setPropertyBool( static_cast<std::string>( "SuppressResponse" ), needToSuppressResponse() );
      m_message_sp->setPropertyBool( static_cast<std::string>( "CallingSendInternalResponse" ), isRequestInternal() );
      m_message_sp->setPropertyBool( static_cast<std::string>( "ResponsePendingSent" ), isResponsePendingNRCSent() );
   }

   if( MessageBufferUDSWrapper( this ).getTranslation() == "DSCPR 0x03" )
   {
      DIA_METERING_POINT( dia::ukernel::METERPT_HANDLE_UDS_REQUEST_ON_SEND_RESPONSE, METERPT_UDS_REQUEST_NAME_DSC );
   }

   // default is: send response
   enum tenCurrentState
   {
      EN_SEND_RESPONSE,
      EN_SUPPRESS_RESPONSE,
      EN_SUPPRESS_NOPROCESSING_RESPONSE
   } currentState = EN_SEND_RESPONSE;

   // Analyze if response should be suppressed in case of negative response
   if( containsNRC() ) //If negative response
   {
      const uint8_t nrc { getNRC() };

      //DIA_E_U8_UDS_NO_PROCESSING_NO_RESPONSE NRC is not sent to the tester
      if( nrc == DIA_E_U8_UDS_NO_PROCESSING_NO_RESPONSE )
      {
         currentState = EN_SUPPRESS_NOPROCESSING_RESPONSE;
      }
      // Check if it is functionally addressed
      else if( isFunctionalAddressed() )
      {
         // if functionally addressed an NRC must be suppressed in case of
         // ServiceNotSupported, SubfunctionNotSupported, RequestOutOfRange,ServiceNotSupportedInActiveSession and SubfunctionNotSupportedInActiveSession
         if( ( nrc == DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED ) ||
             ( nrc == DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED ) ||
             ( nrc == DIA_E_U8_UDS_OUT_OF_RANGE ) ||
             ( nrc == DIA_E_U8_UDS_SERVICE_NOT_SUPPORTED_IN_ACTIVE_SESSION ) ||
             ( nrc == DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED_IN_ACTIVE_SESSION )
              )
         {
            currentState = EN_SUPPRESS_RESPONSE;
         }
      }
   }
   else // Positive response handling
   {
      if( needToSuppressPosResponse() ) // check if SupressPosRspMsgIndication Bit is set or not
      {
         currentState = EN_SUPPRESS_RESPONSE;
      }
   }

   // Process
   if( EN_SUPPRESS_RESPONSE == currentState )
   {
      // if a Response pending NRC 0x78 is sent then the response should be sent anyways
      if( isResponsePendingNRCSent() )
      {
         DIA_TR_INF( "send response as NRC 0x78 (RCRRP) is already sent" );
         m_SuppressResponse = false;
      }
      else // Suppress the response
      {
         m_SuppressResponse = true;
      }
   }
   else if( EN_SUPPRESS_NOPROCESSING_RESPONSE == currentState )
   {
      // No processing response is always suppressed
      m_SuppressResponse = true;
      DIA_TR_INF( "No Processing response is suppressed" );
   }
   else if( EN_SEND_RESPONSE != currentState )
   {
      DIA_TR_ERR( "unhandled currentState" );
   }

   const tFuncSendResponse funcResponseSend { getFuncSendResponse() };

   if( funcResponseSend ) // send response back to Commchannel in all cases
   {
      std::string sStr = ukernel::utils::bin2str( m_buffer_p, static_cast<size_t>( m_bufferSize ), ' ', ukernel::utils::defaultMaxNumberOfBytesToBeTraced );
      DIA_TR_MIN( "Response bytes sent to CommChannel: %s  needToSuppress : %u", sStr, m_SuppressResponse );
      funcResponseSend( this );

      if( m_SuppressResponse )
      {
         if( containsNRC() )
         {
            const uint8_t nrc { getNRC() };

            //DIA_E_U8_UDS_NO_PROCESSING_NO_RESPONSE NRC is not sent to the tester
            if( nrc == DIA_E_U8_UDS_NO_PROCESSING_NO_RESPONSE )
            {
               m_ConfirmationStatusType = enConfirmationStatusType::EN_RES_NO_PROCESSING;
            }
            else
            {
               m_ConfirmationStatusType = enConfirmationStatusType::EN_RES_NEG_SUPPRESSED;
            }
         }
         else
         {
            m_ConfirmationStatusType = enConfirmationStatusType::EN_RES_POS_SUPPRESSED;
         }
      }
      else
      {
         if( containsNRC() )
         {
            m_ConfirmationStatusType = enConfirmationStatusType::EN_RES_NEG_OK;
         }
         else
         {
            m_ConfirmationStatusType = enConfirmationStatusType::EN_RES_POS_OK;
         }
      }
   }
}

// ------------------------------------------------------------------------------------------------

bool MessageBufferUDS::isResponsePendingNRCSent() const
{
   DIA_TR_SCOPE();
   bool retval { false };

   if( nullptr != m_message_sp )
   {
      (void) m_message_sp->getPropertyBool( std::basic_string<char>( "ResponsePendingSent" ), retval );
   }

//    IResponsePendingNRC* pRespPendingProvider = nullptr;
//    if ((DIA_SUCCESS == ukernel::queryInterface<IResponsePendingNRC>(&pRespPendingProvider)) && (nullptr != pRespPendingProvider))
//    {
//       retval = pRespPendingProvider->isResponsePendingNRCSent();
//    }

   return retval;
}

// ------------------------------------------------------------------------------------------------

} // namespace engine

} // namespace dia
