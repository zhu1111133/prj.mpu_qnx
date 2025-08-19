/*!
 * \file
 *
 * \brief      ServiceHandler for Internal Diagnostic Service Request to set the trace context
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_srvhdl_internal
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_ServiceHandlerInternalLogAndTrace.h"
#include <dia_defsUds.h>
#include <dia_ServiceHandlerUDS.h>
#include <dia_Factory.h>
#include <dia_InterfaceManager.h>
#include <dia_MicroCore.h>
#include <dia_utilities.h>
#include <dia_Logger.h>
#include <dia_ThreadMonitor.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace srvhdl_internal {

constexpr uint8_t TRACEREQ_BYTEPOS_SUB_FUNC_ID { 1U };     //!< Subfunction position in the Message buffer
constexpr uint8_t TRACEREQ_BYTEPOS_MODE { 2U };            //!< The third byte can hold ON/OFF , LogMode or the LogLevel info
constexpr uint8_t TRACEREQ_BYTEPOS_OPTIONAL { 3U };        //!< The Optional 4th Byte holds the Context or the fileName in case of File LogMode

constexpr uint16_t DEFAULT_CONTEXT_ID { 0U };
constexpr uint16_t MAX_TRACE_LEVELS { 14U };

/*  Trace service Msg syntax : Sid + SubFunc + TraceMode/TraceLevel + ContextName/Filename  LenInfo is not present anymore*/
constexpr uint8_t TRACE_REQUEST_LENGTH_MIN { 3U }; //!< The Optional 4th Byte holds the Context name or the fileName in case of File LogMode

using namespace engine::defsUds;

//-------------------------------------------------------------------------------------------------

ServiceHandlerInternalLogAndTrace::ServiceHandlerInternalLogAndTrace()
   : ukernel::Object(),
     ServiceHandlerUDS( "ServiceHandlerInternalLogAndTrace", DIA_C_U8_UDS_SID_DIAG_COMMAND_TRACE )
{
   DIA_TR_SCOPE();
}

//-------------------------------------------------------------------------------------------------

ServiceHandlerInternalLogAndTrace::~ServiceHandlerInternalLogAndTrace()
{
}

//-------------------------------------------------------------------------------------------------

void ServiceHandlerInternalLogAndTrace::vProcessRequest( const std::vector<tArgsType>& /*vecArgs*/ )
{
   DIA_TR_SCOPE();

   const uint32_t dataLength { oDiagMsgBuffer().u32GetDataLength() };

   if( TRACE_REQUEST_LENGTH_MIN > dataLength )
   {
      // Sending back the Negative answer
      DIA_TR_ERR( "DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT !!" );
      vSendErrorCodeAsNRC( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );

      return;
   }
   const uint8_t traceSubFunc { oDiagMsgBuffer().u8GetData( TRACEREQ_BYTEPOS_SUB_FUNC_ID ) };
   const uint8_t traceMode { oDiagMsgBuffer().u8GetData( TRACEREQ_BYTEPOS_MODE ) };
   uint16_t      contextID { DEFAULT_CONTEXT_ID };

   DIA_TR_INF( "dataLength:  %u SubFunc:%u  traceMode:%u ", dataLength, traceSubFunc, traceMode );
   switch( traceSubFunc )
   {
      case SERVICE_SUB_FUNC_LOG_STATE_ONOFF:
      {
         DIA_TR_INF( "Set Trace mode ...");

         if( TRACE_REQUEST_LENGTH_MIN < dataLength )
         {
            contextID = getContextId();

            if( DEFAULT_CONTEXT_ID != contextID )
            {
               if( TRACE_MODE_ON == traceMode )
               {
                  ukernel::Logger::setLoggerModeContext( contextID, true );
                  vSendPositiveResponse( 2U );
               }
               else if( TRACE_MODE_OFF == traceMode )
               {
                  ukernel::Logger::setLoggerModeContext( contextID, false );
                  vSendPositiveResponse( 2U );
               }
               else // invalid trace mode
               {
                  DIA_TR_ERR( "Wrong trace mode value for this subfunction!!" );
                  vSendErrorCodeAsNRC( DIA_E_CONDITIONS_NOT_CORRECT );
               }
            }
            else
            {
               DIA_TR_ERR( "Invalid Context Name !!" );
               vSendErrorCodeAsNRC( DIA_E_CONDITIONS_NOT_CORRECT );
            }
         }
         else if( TRACE_REQUEST_LENGTH_MIN == dataLength ) // If the request is 3 bytes long, then the context information is ignored
         {
            // Activate or deactivate the global trace
            ukernel::Logger::setLoggerMode( (bool) traceMode );
            vSendPositiveResponse( 2U );
         }
      }
      break;

      case SERVICE_SUB_FUNC_LOG_LEVEL_SET:
      {
         DIA_TR_INF( "Set Trace Level ...");

         if( TRACE_REQUEST_LENGTH_MIN < dataLength )
         {
            contextID = getContextId();

            if( DEFAULT_CONTEXT_ID != contextID )
            {
               // enable the context and set the level for this context
               if( MAX_TRACE_LEVELS > traceMode )
               {
                  ukernel::Logger::setLoggerModeAndLevelContext( contextID, true, (ukernel::LogLevel) traceMode );
                  vSendPositiveResponse( 2U );
               }
               else
               {
                  DIA_TR_ERR( "Invalid LogLevel !!" );
                  vSendErrorCodeAsNRC( DIA_E_OUT_OF_RANGE );
               }
            }
            else
            {
               DIA_TR_ERR( "Invalid Context Name found in the 4th parameter !!" );
               vSendErrorCodeAsNRC( DIA_E_CONDITIONS_NOT_CORRECT );
            }
         }
         else if( TRACE_REQUEST_LENGTH_MIN == dataLength ) // If the request is 4 bytes long, then the context information is ignored
         {
            if( MAX_TRACE_LEVELS > traceMode )
            {
               // Activate or deactivate only the valid trace level
               ukernel::Logger::setLogLevel( (ukernel::LogLevel) traceMode );
               vSendPositiveResponse( 2U );
            }
            else
            {
               DIA_TR_ERR( "Invalid LogLevel !!" );
               vSendErrorCodeAsNRC( DIA_E_OUT_OF_RANGE );
            }
         }
      }
      break;

      case SERVICE_SUB_FUNC_LOG_LEVEL_GET:
      {
         DIA_TR_MIN( "Get Trace Level" );
         ukernel::LogLevel    l_actLogLevel { ukernel::Logger::getLogLevel() };
         std::vector<uint8_t> dataToAppend;
         dataToAppend.push_back( static_cast<uint8_t>( l_actLogLevel ) );
         vSendPositiveResponse( 3U, &dataToAppend );
      }
      break;

      case SERVICE_SUB_FUNC_LOG_MODE_SET:
         DIA_TR_ERR( "Set Trace Mode:%u ", traceMode );
         // TODO: This functionality is not yet defined. For future use, till then send subfunction not supported
         vSendErrorCodeAsNRC( DIA_E_SUBFUNCTION_NOT_SUPPORTED ); // NRC 0x12 for unsupported Subfunction
         break;

      case SERVICE_SUB_FUNC_LOG_THREADINFO_SHOW:
         DIA_TR_INF( "LogThreadInfo " );
         ukernel::logThreadInfo();
         vSendPositiveResponse( 2U );
         break;

      case SERVICE_SUB_FUNC_LOG_TAG_ADD:
      {
         uint8_t* msgData_p { oDiagMsgBuffer().u8GetBuffer() };

         if( ( nullptr != msgData_p ) && ( oDiagMsgBuffer().u32GetDataLength() > 2U ) )
         {
            std::string strTag;

            for( uint32_t index { 2U }; index < oDiagMsgBuffer().u32GetDataLength(); ++index )
            {
               strTag.push_back( msgData_p[index] );
            }

            // whatever was passed as ascii data is just pushed to the log output (use case could be to pass tag and timestamp from external tool)
            DIA_TR_INF1( "\n\n%s\n", strTag.c_str() );
            vSendPositiveResponse( 2U );
         }
         else
         {
            vSendErrorCodeAsNRC( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
         }
      }
      break;

      default:
         DIA_TR_ERR( "Unknown trace subfunction:%u ", traceSubFunc );
         vSendErrorCodeAsNRC( DIA_E_SUBFUNCTION_NOT_SUPPORTED ); // NRC 0x12 for unsupported Subfunction
         break;
   } // end of switch case
}

// ----------------------------------------------------------------------------------------------------------------- //

uint16_t ServiceHandlerInternalLogAndTrace::getContextId()
{
   uint32_t const dataLen { oDiagMsgBuffer().u32GetDataLength() };
   uint16_t       contextID { DEFAULT_CONTEXT_ID };
   std::string    contextName;
   // extract the data from the received message
   const uint8_t* pMessageBuffer { oDiagMsgBuffer().u8GetBuffer() };

   if( nullptr != pMessageBuffer )
   {
      std::vector<uint8_t> requestDataContextName;
      requestDataContextName.reserve( dataLen - TRACEREQ_BYTEPOS_OPTIONAL );
      std::copy( &pMessageBuffer[TRACEREQ_BYTEPOS_OPTIONAL], &pMessageBuffer[dataLen], std::back_inserter( requestDataContextName ) );
      contextName = ukernel::utils::vector2string( requestDataContextName );
      contextID   = ukernel::Logger::queryContextIDByContextName( contextName );
   }

   DIA_TR_INF( "sGetContextIDFromContextName: ContextName:%s ContextID:%u ", contextName, contextID );

   return contextID;
}

//--------------------------------------------------------

} // namespace srvhdl_internal

} // namespace dia
