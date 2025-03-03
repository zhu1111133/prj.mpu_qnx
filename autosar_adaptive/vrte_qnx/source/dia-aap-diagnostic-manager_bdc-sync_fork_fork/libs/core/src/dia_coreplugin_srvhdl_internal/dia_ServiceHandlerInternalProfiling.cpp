/*!
 * \file
 *
 * \brief      ServiceHandler for internal diagnostic service requests used to adjust the profiling behavior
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
#include <dia_ServiceHandlerInternalProfiling.h>
#include <dia_defsUds.h>
#include <dia_Profiler.h>

// 3rd library headers

// C++ standard library headers

namespace dia {

namespace srvhdl_internal {

constexpr uint8_t PROFILING_REQ_BYTEPOS_SUB_FUNC_ID { 1U };     //!< Subfunction position in the Message buffer
constexpr uint8_t PROFILING_REQ_BYTEPOS_MODE { 2U };            //!< The third byte can hold ON/OFF

// profiling service msg syntax : Sid + SubFunc + data (at least one byte)
constexpr uint8_t PROFILING_REQ_LENGTH_MIN { 3U };

constexpr uint8_t PROFILING_RESPONSE_LENGTH { 2U };

using namespace engine::defsUds;

//-------------------------------------------------------------------------------------------------

ServiceHandlerInternalProfiling::ServiceHandlerInternalProfiling()
   : ukernel::Object(),
     ServiceHandlerUDS( "ServiceHandlerInternalProfiling", DIA_C_U8_UDS_SID_DIAG_COMMAND_PROFILING )
{
   DIA_TR_SCOPE();
}

//-------------------------------------------------------------------------------------------------

ServiceHandlerInternalProfiling::~ServiceHandlerInternalProfiling()
{
}

//-------------------------------------------------------------------------------------------------

void ServiceHandlerInternalProfiling::vProcessRequest( const std::vector<tArgsType>& /*vecArgs*/ )
{
   DIA_TR_SCOPE();

   const uint32_t dataLength { oDiagMsgBuffer().u32GetDataLength() };

   if( PROFILING_REQ_LENGTH_MIN > dataLength )
   {
      // Sending back the Negative answer
      DIA_TR_ERR( "DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT !!" );
      vSendErrorCodeAsNRC( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );

      return;
   }
   const uint8_t subFunc { oDiagMsgBuffer().u8GetData( PROFILING_REQ_BYTEPOS_SUB_FUNC_ID ) };
   const uint8_t profMode { oDiagMsgBuffer().u8GetData( PROFILING_REQ_BYTEPOS_MODE ) };

   DIA_TR_INF( "dataLength:  %lu SubFunc:%u  ProfilingMode:%u ", dataLength, subFunc, profMode );
   switch( subFunc )
   {
      case SERVICE_SUB_FUNC_PROFILING_MODE:
         // Activate or deactivate the profiling
         ukernel::Profiler::setProfilingMode( static_cast<bool>( profMode ) );
         vSendPositiveResponse( PROFILING_RESPONSE_LENGTH );
         break;

      default:
         DIA_TR_ERR( "Unknown profiling subfunction:%u ", subFunc );
         vSendErrorCodeAsNRC( DIA_E_SUBFUNCTION_NOT_SUPPORTED ); // NRC 0x12 for unsupported Subfunction
         break;
   } // end of switch case
}

} // namespace srvhdl_internal

} // namespace dia
