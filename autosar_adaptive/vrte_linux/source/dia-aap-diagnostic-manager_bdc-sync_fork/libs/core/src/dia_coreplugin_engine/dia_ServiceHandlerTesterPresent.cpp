/*!
 * \file
 *
 * \brief      ServiceHandler for TesterPresent messages.
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_ServiceHandlerTesterPresent.h>
#include <dia_defsUds.h>

namespace dia {

namespace engine {

using namespace engine::defsUds;

// ----------------------------------------------------------------------------------------------------------------- //

ServiceHandlerTesterPresent::ServiceHandlerTesterPresent()
   : ukernel::Object(),
     ServiceHandlerUDSWithSPR( "ServiceHandlerTesterPresent", DIA_C_U8_UDS_SID_TESTER_PRESENT )
{
   DIA_TR_SCOPE();
}

// ----------------------------------------------------------------------------------------------------------------- //

ServiceHandlerTesterPresent::~ServiceHandlerTesterPresent()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

void ServiceHandlerTesterPresent::vProcessRequest( const std::vector<tArgsType>& /*vecArgs*/ )
{
   DIA_TR_SCOPE_MIN();

   uint32_t const dataLength { oDiagMsgBuffer().u32GetDataLength() };

   if( dataLength == TP_REQUEST_LENGTH )
   {
      uint8_t const subFunction { oDiagMsgBuffer().u8GetData( TP_BYTEPOS_SUB_FUNC_ID, DIA_C_U8_UDS_SUBID_MASK ) }; // mask out the SPR bit

      if( ( 0x00u == subFunction ) || ( 0x80u == subFunction ) )
      {
         vSendPositiveResponse( 2u );
      }
      else
      {
         vSendErrorCodeAsNRC( DIA_E_SUBFUNCTION_NOT_SUPPORTED ); // NRC 0x12 for unsupported Subfunction
      }
   }
   else
   {
      vSendErrorCodeAsNRC( DIA_E_ACCESS_INVALID_FORMAT ); // NRC 0x13 for invalid message length or format
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace engine

} // namespace dia
