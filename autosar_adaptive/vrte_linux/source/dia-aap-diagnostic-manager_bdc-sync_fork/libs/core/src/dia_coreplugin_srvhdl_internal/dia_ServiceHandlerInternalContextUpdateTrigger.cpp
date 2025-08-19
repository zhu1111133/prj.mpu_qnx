/*!
 * \file
 *
 * \brief      ServiceHandler for Internal Diagnostic Service Request to trigger the context update
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_srvhdl_internal
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_ServiceHandlerInternalContextUpdateTrigger.h>
#include <dia_defsUds.h>
#include <dia_ServiceHandlerUDS.h>
#include <dia_Factory.h>
#include <dia_InterfaceManager.h>
#include <dia_MicroCore.h>
#include <dia_utilities.h>
#include <dia_Logger.h>
#include <dia_ThreadMonitor.h>

namespace dia {

namespace srvhdl_internal {

constexpr uint8_t REQ_BYTEPOS_SUB_FUNC_ID { 1U };            // Subfunction position in the Message buffer

constexpr uint8_t SUB_FUNC_CONTEXT_UPDATE_TRIGGER { 0x01U }; // SubfunctionID for Context Update Trigger in the Message buffer

/*  Context update trigger service message syntax : Sid + SubFunc */
constexpr uint8_t REQUEST_LENGTH { 2U };

using namespace engine::defsUds;

// ----------------------------------------------------------------------------------------------------------------- //

ServiceHandlerInternalContextUpdateTrigger::ServiceHandlerInternalContextUpdateTrigger()
   : ukernel::Object(),
     ServiceHandlerUDSWithSPR( "ServiceHandlerInternalContextUpdateTrigger", DIA_C_U8_UDS_SID_DIAG_COMMAND_CONTEXT_UPDATE_TRIGGER )
{
   DIA_TR_SCOPE();
}

// ----------------------------------------------------------------------------------------------------------------- //

ServiceHandlerInternalContextUpdateTrigger::~ServiceHandlerInternalContextUpdateTrigger()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

void ServiceHandlerInternalContextUpdateTrigger::vProcessRequest( std::vector<tArgsType> const& /*vecArgs*/ )
{
   DIA_TR_SCOPE();

   uint32_t const dataLength { oDiagMsgBuffer().u32GetDataLength() };

   if( REQUEST_LENGTH != dataLength )
   {
      // Sending back the Negative answer
      DIA_TR_ERR( "DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT !!" );
      vSendErrorCodeAsNRC( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );

      return;
   }
   uint8_t const subFunc { oDiagMsgBuffer().u8GetData( REQ_BYTEPOS_SUB_FUNC_ID ) };

   DIA_TR_INF( "dataLength:  %u SubFunc:%u ", dataLength, subFunc );
   switch( subFunc )
   {
      case SUB_FUNC_CONTEXT_UPDATE_TRIGGER:
      {
         /* TODO : Once the context management interface implemented,
                   Use the interface and remove the error message */
         DIA_TR_ERR( "Context Update Trigger not implemented!!" );
         vSendPositiveResponse( 2U );
      }
      break;

      default:
         DIA_TR_ERR( "Unknown subfunction:%u ", subFunc );
         vSendErrorCodeAsNRC( DIA_E_SUBFUNCTION_NOT_SUPPORTED ); // NRC 0x12 for unsupported Subfunction
         break;
   } // end of switch case
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace srvhdl_internal

} // namespace dia
