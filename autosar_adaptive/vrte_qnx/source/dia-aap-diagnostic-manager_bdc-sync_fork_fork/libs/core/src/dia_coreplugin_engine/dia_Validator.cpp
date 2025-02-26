/*!
 * \file
 *
 * \brief      Base class for for diagnostic service validation.
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_Validator.h>
#include <dia_defsUds.h>
#include <dia_ServiceAccessInfo.h>
#include <dia_MessageBuffer.h>
#include <dia_InterfaceManager.h>
#include <dia_IValidationResultListener.h>
#include "dia_EngineServer.h"
#include "dia_EngineServerConfiguration.h"
#include "dia_EngineManager.h"
#include <dia_EngineUds.h>
#include "dia_LookupKey.h"

// 3rd library headers

// C++ standard library headers
#include <memory>

namespace dia {

namespace engine {

// some constants to avoid magic numbers
constexpr uint32_t LENGTH_OF_ONE_BYTE    = 1U;
constexpr uint32_t LENGTH_OF_TWO_BYTES   = 2U;
constexpr uint32_t LENGTH_OF_THREE_BYTES = 3U;
constexpr uint32_t LENGTH_OF_FOUR_BYTES  = 4U;
constexpr uint32_t LENGTH_OF_FIVE_BYTES  = 5U;

using namespace defsUds;

//! injected callback function used to deliver the validation result
std::function<void ( tDiaResult validationResult )> Validator::m_OnValidationResultCallbackFunction { nullptr };
uint8_t                                             Validator::m_activeSessionID { 0U };
Session*                                            Validator::m_activeSession_p { nullptr };
std::list<std::shared_ptr<security::SecurityLevel>> Validator::m_activeSecurityLevels;
std::shared_ptr<ServiceAccessInfo>                  Validator::m_accessInfoServiceLevel_sp { nullptr };
tDiaResult                                          Validator::m_ErrorCodeAccessInfoServiceLevel { DIA_FAILED };
std::shared_ptr<ServiceAccessInfo>                  Validator::m_accessInfoSubFuncLevel_sp { nullptr };
tDiaResult                                          Validator::m_ErrorCodeAccessInfoSubFuncLevel { DIA_FAILED };
MessageBuffer*                                      Validator::m_diagRequest_p { nullptr };

void Validator::sendValidationResult( tDiaResult f_Result )
{
   DIA_TR_SCOPE();

   if( m_OnValidationResultCallbackFunction )
   {
      m_OnValidationResultCallbackFunction( f_Result );
   }
}

void Validator::onTimeout()
{
   DIA_TR_SCOPE();
   DIA_TR_WRN( "Validation timed out (no action performed)" );
}

void Validator::onCancel()
{
   DIA_TR_SCOPE();
   DIA_TR_WRN( "Validation cancel (no action performed)" );
}

//---------------------------------------------------------------------------------------------------------------------

tDiaResult Validator::validateProtocol( Validator const& /*validator*/, MessageBuffer const& f_Request )
{
   DIA_TR_SCOPE();

   return ( f_Request.getProtocol() == DIA_EN_PROTOCOL_UDS ) ? DIA_SUCCESS : DIA_FAILED;
}

//---------------------------------------------------------------------------------------------------------------------

tDiaResult Validator::validateTotalLength( Validator const& validator, MessageBuffer const& request )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_FAILED };

   if( request.isInternal() && request.isValidationSuppressed() )
   {
      DIA_TR_INF( "message is internal and suppressed => no further checks" );
      retCode = DIA_SUCCESS;
   }
   else
   {
      auto pAccessInfo = Validator::getAccessInformationSubFuncLevel();

      if( pAccessInfo )
      {
         uint32_t const length { request.u32GetDataLength() };
         uint8_t const  subFunction { static_cast<uint8_t>( request.u8GetSubServiceId() & dia::engine::defsUds::DIA_C_U8_UDS_SUBID_MASK ) };
         uint32_t const minBytes { pAccessInfo->getMinBytes( subFunction ) };
         uint32_t const maxBytes { pAccessInfo->getMaxBytes( subFunction ) };

         DIA_TR_INF( "len=%u min=%u max=%u (subfunction idx %u)", length, minBytes, maxBytes, subFunction );

         // check if the message length is within the predefine range
         if( ( length < minBytes ) || ( maxBytes < length ) )
         {
            DIA_TR_ERR( "msg length out of range: min=%u len=%u max=%u", minBytes, length, maxBytes );
            retCode = DIA_E_ACCESS_INVALID_FORMAT;
         }
         else
         {
            retCode = DIA_SUCCESS;
         }
      }
      else
      {
         DIA_TR_ERR( "pAccessInfo is nullptr" );
      }
   }
   DIA_TR_INF( "Validator \"%s\": result: %s", validator.getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

   return retCode;
}

//---------------------------------------------------------------------------------------------------------------------

/**
 * \todo for some services a modulo 2 check is needed, but currently missing
 * \todo we need 2 minimum checks (one with 2 bytes) and one specific,
 *       maybe the sequences have to be adapted.
 *
 * see also problem WI 37469
 *
 */
tDiaResult Validator::validateMinimumLength( Validator const& validator, MessageBuffer const& request )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   uint8_t const  svcId { request.u8GetServiceId() };
   uint32_t const length { request.u32GetDataLength() };

   uint32_t minLength { 0U };
   bool     useHardcodedValue { true };

   // The below cases provide the minimum length to be checked for every service
   switch( svcId )
   {
      case DIA_C_U8_UDS_SID_TRANSFER_EXIT:
         minLength = LENGTH_OF_ONE_BYTE;
         break;

      case DIA_C_U8_UDS_SID_SESSION_CONTROL:
      case DIA_C_U8_UDS_SID_ECU_RESET:
      case DIA_C_U8_UDS_SID_SECURITY_ACCESS:
      case DIA_C_U8_UDS_SID_CONTROL_DTC_SETTING:
      case DIA_C_U8_UDS_SID_TRANSFER_DATA:
      case DIA_C_U8_UDS_SID_READ_DTC_INFO: // subfunction 3 only has 2 bytes in the request
      case DIA_C_U8_UDS_SID_TESTER_PRESENT:
         minLength = LENGTH_OF_TWO_BYTES;
         break;

      case DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER: // Currently multiple DIDs are not supported for read data byID
//      case DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE: // \todo: This is an internal service and could have variable length, keep it commented out for future reference
         minLength = LENGTH_OF_THREE_BYTES;
         break;

      case DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO:
      case DIA_C_U8_UDS_SID_ROUTINE_CONTROL:
      case DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER:
         minLength = LENGTH_OF_FOUR_BYTES;
         break;

      case DIA_C_U8_UDS_SID_REQUEST_FILE_TRANSFER:
      case DIA_C_U8_UDS_SID_REQUEST_DATA_UPLOAD:
      case DIA_C_U8_UDS_SID_REQUEST_DATA_DOWNLOAD:
         minLength = LENGTH_OF_FIVE_BYTES;
         break;

      default:
         useHardcodedValue = false;
         break;
   }

   // compare the length of the complete UDS message (including ServiceId and DID) with the determined
   // length values.
   if( useHardcodedValue )
   {
      if( length < minLength )
      {
         // minimum check active and the message length is too short
         DIA_TR_INF( "minimum length check failed! length(%u) < minLength(%u)", length, minLength );
         retCode = DIA_E_ACCESS_INVALID_FORMAT;
      }
   }
   else
   {
      // determine compare value from SubDIDSize + 1
      auto pAccessInfo = Validator::getAccessInformationServiceLevel();

      if( nullptr != pAccessInfo )
      {
         minLength = uint8_t( pAccessInfo->getSubDIDSize() + 1U );   // sid + did

         if( length < static_cast<uint32_t>( minLength ) )
         {
            DIA_TR_INF( "AccessInfo length check failed! length(%u) < minLength(%u)", length, minLength );
            retCode = DIA_E_ACCESS_INVALID_FORMAT;
         }
      }
   }

   if( DIA_SUCCESS != retCode )
   {
      IValidationResultListener* pListener { nullptr };

      if( ( DIA_SUCCESS == ukernel::queryListener<IValidationResultListener>( &pListener ) ) && ( nullptr != pListener ) )
      {
         DIA_TR_INF( "Calling listener" );
         pListener->vOnValidatedRequestResult( retCode, request );
      }
      else
      {
         DIA_TR_WRN( "No listener found" );
      }
   }

   DIA_TR_INF( "Validator \"%s\": result: %s", validator.getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

   return retCode;
}

//---------------------------------------------------------------------------------------------------------------------

/*
 * Validates the maximum length check for ReadDataByIdentifier (0x22).
 * The rule can be found in figure 20 of ISO 14229-1:2020(E)
 *
 * maximum length is 1 byte (SI) + 2*n bytes (DID(s))
 *
 * Hint: The part with '+ 2*n bytes (DID(s)' is currently not implemented,
 *       hence the check is only for 3 bytes maximum length !
 *
 * \todo Implement check for + 2*n bytes (DID(s)
 *       (This must be done using EcuCfg.)
 */
tDiaResult Validator::validateMaximumLength_0x22( Validator const& validator, MessageBuffer const& request )
{
   DIA_TR_SCOPE();

   uint8_t const svcId { request.u8GetServiceId() };

   if( DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER != svcId )
   {
      DIA_TR_WRN( "Wrong SID 0x%x is called for validator.", svcId );

      // Only SID 0x22 is validated in this validator, otherwise returns DIA_SUCCESS to not break the validation chain
      return DIA_SUCCESS;
   }

   tDiaResult retCode { DIA_SUCCESS };

   uint32_t const length { request.u32GetDataLength() };
   uint32_t       maxLength { 3U };

   if( ( length > maxLength ) )
   {
      // maximum check active and the message length is too short
      retCode = DIA_E_ACCESS_INVALID_FORMAT;
      DIA_TR_INF( "maximum length check failed! length(%u) > maxLength(%u)", length, maxLength );
   }

   DIA_TR_INF( "Validator \"%s\": result: %s", validator.getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

   return retCode;
}

//---------------------------------------------------------------------------------------------------------------------

/*
 * Validates length check for ClearDiagnosticInformation (0x14).
 * The rule can be found in figure 28 of ISO 14229-1:2020(E)
 */
tDiaResult Validator::validateTotalLength_0x14( Validator const& validator, MessageBuffer const& request )
{
   DIA_TR_SCOPE();

   uint8_t const svcId { request.u8GetServiceId() };

   if( DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO != svcId )
   {
      DIA_TR_WRN( "Wrong SID 0x%x is called for validator.", svcId );

      // Only SID 0x14 is validated in this validator, otherwise returns DIA_SUCCESS to not break the validation chain
      return DIA_SUCCESS;
   }

   tDiaResult retCode { DIA_SUCCESS };

   uint32_t const     length { request.u32GetDataLength() };
   constexpr uint32_t minimalMsgLen { 4U };
   constexpr uint32_t maximalMsgLen { 5U };

   // check if the message length is within the predefined range
   if( ( length < minimalMsgLen ) || ( length > maximalMsgLen ) )
   {
      retCode = DIA_E_ACCESS_INVALID_FORMAT;
      DIA_TR_ERR( "msg length out of range: min=%u len=%u max=%u", minimalMsgLen, length, maximalMsgLen );
   }

   DIA_TR_INF( "Validator \"%s\": result: %s", validator.getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

   return retCode;
}

//---------------------------------------------------------------------------------------------------------------------

tDiaResult Validator::validateSecurityAccessAllowedSubFunc( Validator const& validator, MessageBuffer const& /*msg*/ )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   auto pAccessInfo = Validator::getAccessInformationSubFuncLevel();

   if( pAccessInfo )
   {
      auto activeSecurityLevels = Validator::getActiveSecurityLevels();

      if( pAccessInfo->checkSecurityLevels( activeSecurityLevels ) )
      {
         DIA_TR_INF( "EngineConfiguration: SECURITY ACCESS ALLOWED !!" );
      }
      else
      {
         // The service is not allowed in this session.
         DIA_TR_ERR( "EngineConfiguration: SECURITY ACCESS DENIED !!" );
         retCode = DIA_E_ACCESS_REJECTED_BY_SECURITY_LEVEL;
      }
   }
   else
   {
      DIA_TR_WRN( "pAccessInfo is nullptr" );
   }
   DIA_TR_INF( "Validator \"%s\": result: %s", validator.getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

   return retCode;
}

//---------------------------------------------------------------------------------------------------------------------

tDiaResult Validator::validateSecurityAccessAllowedSID( Validator const& validator, MessageBuffer const& /*msg*/ )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   auto pAccessInfo = Validator::getAccessInformationServiceLevel();

   if( pAccessInfo )
   {
      auto activeSecurityLevels = Validator::getActiveSecurityLevels();

      if( pAccessInfo->checkSecurityLevels( activeSecurityLevels ) )
      {
         DIA_TR_INF( "EngineConfiguration: SECURITY ACCESS ALLOWED !!" );
      }
      else
      {
         // The service is not allowed in this session.
         DIA_TR_ERR( "EngineConfiguration: SECURITY ACCESS DENIED !!" );
         retCode = DIA_E_ACCESS_REJECTED_BY_SECURITY_LEVEL;
      }
   }
   else
   {
      DIA_TR_WRN( "pAccessInfo is nullptr" );
   }
   DIA_TR_INF( "Validator \"%s\": result: %s", validator.getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

   return retCode;
}

//---------------------------------------------------------------------------------------------------------------------

tDiaResult Validator::validateServiceSupported( Validator const& validator, MessageBuffer const& msg )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };
   auto       pAccessInfo = Validator::getAccessInformationServiceLevel();

   if( nullptr == pAccessInfo )
   {
      if( DIA_E_ACCESS_SERVICE_NOT_SUPPORTED_BY_SESSION == Validator::getErrorCodeAccessInfoServiceLevel() )
      {
         // no AccessInfo available but error code says ServiceNotSupportedBySession what means that the Service
         // in principal is supported but not in this session. This means that we return DIA_SUCCESS (!) even
         // when the AccessInfo is not available. The Support in ActiveSession will be made in another validation
         // process.
         DIA_TR_INF( "Service 0x%02X in principal supported but not in this session.", msg.u8GetServiceId() );
      }
      else
      {
         DIA_TR_WRN( "Service 0x%02X not supported (ErrorCode: 0x%08x)", msg.u8GetServiceId(), Validator::getErrorCodeAccessInfoServiceLevel() );
         retCode = DIA_E_ACCESS_SERVICE_NOT_SUPPORTED;
      }
   }
   DIA_TR_INF( "Validator \"%s\": result: %s", validator.getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

   return retCode;
}

//---------------------------------------------------------------------------------------------------------------------

tDiaResult Validator::validateServiceSupportedInActiveSession( Validator const& validator, MessageBuffer const& msg )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };
   auto       pAccessInfo = Validator::getAccessInformationServiceLevel();

   if( nullptr != pAccessInfo )
   {
      if( !( pAccessInfo->checkSession( static_cast<unsigned char>( Validator::getActiveSession() ) ) ) )
      {
//         if( !(pAccessInfo->getSupportMode() == DIA_C_U8_UDS_SERVICE_SUPPORTED_SELECTIVELY) )
//         {
         DIA_TR_INF( "Service Not Supported in Active Session (sid=%d, session=0x%02X)", msg.u8GetServiceId(), Validator::getActiveSession() );
         retCode = DIA_E_ACCESS_SERVICE_NOT_SUPPORTED_BY_SESSION;
//         }
      }
   }
   else
   {
      if( DIA_E_ACCESS_SERVICE_NOT_SUPPORTED_BY_SESSION == Validator::getErrorCodeAccessInfoServiceLevel() )
      {
         DIA_TR_INF( "Service Not Supported in Active Session (sid=%d, session=0x%02X)", msg.u8GetServiceId(), Validator::getActiveSession() );
         retCode = DIA_E_ACCESS_SERVICE_NOT_SUPPORTED_BY_SESSION;
      }
   }

   DIA_TR_INF( "Validator \"%s\": result: %s", validator.getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

   return retCode;
}

//---------------------------------------------------------------------------------------------------------------------

tDiaResult Validator::validateSubFunctionSupported( Validator const& validator, MessageBuffer const& msg )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   if( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED == Validator::getErrorCodeAccessInfoSubFuncLevel() )
   {
      retCode = DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED;

      DIA_TR_ERR( "ServiceId 0x%02x: Subfunction 0x%02x is not supported", msg.u8GetServiceId(), msg.u8GetSubServiceId() );

      switch( msg.u8GetServiceId() )
      {
         case DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER:
         case DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER:
         case DIA_C_U8_UDS_SID_IOCONTROL_BY_IDENTIFIER:
         case DIA_C_U8_UDS_SID_ROUTINE_CONTROL:
         case DIA_C_U8_UDS_SID_READ_MEMORY_BY_ADDRESS:
         case DIA_C_U8_UDS_SID_WRITE_MEMORY_BY_ADDRESS:
            retCode = DIA_E_ACCESS_DID_NOT_SUPPORTED;
            break;

         default:
            break;
      }
   }
   else
   {
      if( DIA_C_U8_UDS_SID_ROUTINE_CONTROL == msg.u8GetServiceId() )
      {
         uint8_t const subFunction { msg.u8GetSubServiceId( true ) }; // mask out the SPR bit
         auto          accessInfo_p = Validator::getAccessInformationSubFuncLevel();

         if( nullptr == accessInfo_p )
         {
            DIA_TR_ERR( "accessInfo_p is nullptr" );
            retCode = DIA_FAILED;
         }
         else
         {
            if( !accessInfo_p->supportsSubfunction( subFunction ) )
            {
               retCode = DIA_E_SUBFUNCTION_NOT_SUPPORTED;
            }
         }
      }
   }

   DIA_TR_INF( "Validator \"%s\": result: %s", validator.getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

   return retCode;
}

//---------------------------------------------------------------------------------------------------------------------

tDiaResult Validator::validateSubFunctionSupportedInActiveSession( Validator const& validator, MessageBuffer const& msg )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   /* \todo maybe determine SID and SubFuncId when initialize the Validator.
    * Then LookupKey is not necessary here.
    * Hint: There is a special case for DIA_C_U8_UDS_SID_ROUTINE_CONTROL for SubfuncionId.
    */
   LookupKey  key( msg );
   auto const accessInformationSubFunctionLevel = getAccessInformationSubFuncLevel();

   if( nullptr == accessInformationSubFunctionLevel )
   {
      if( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_SESSION == getErrorCodeAccessInfoSubFuncLevel() )
      {
         // The subfunction or DID is not allowed in the active session.
         DIA_TR_INF( "ACCESS DENIED IN SESSION 0x%02x", getActiveSession() );
         retCode = DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_SESSION;

         switch( key.getSID() )
         {
            case DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER:
            case DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER:
            case DIA_C_U8_UDS_SID_IOCONTROL_BY_IDENTIFIER:
            case DIA_C_U8_UDS_SID_ROUTINE_CONTROL:
            case DIA_C_U8_UDS_SID_READ_MEMORY_BY_ADDRESS:
            case DIA_C_U8_UDS_SID_WRITE_MEMORY_BY_ADDRESS:
               retCode = DIA_E_ACCESS_DID_NOT_SUPPORTED_BY_SESSION;
               break;

            default:
               break;
         }
      }
   }
   else
   {
      DIA_TR_INF( "Access allowed in session 0x%02x", getActiveSession() );
   }
   DIA_TR_INF( "Validator \"%s\": result: %s", validator.getName().c_str(), ( DIA_SUCCESS == retCode ) ? "ok" : "nok" );

   return retCode;
}

} // namespace dia

} // namespace engine
