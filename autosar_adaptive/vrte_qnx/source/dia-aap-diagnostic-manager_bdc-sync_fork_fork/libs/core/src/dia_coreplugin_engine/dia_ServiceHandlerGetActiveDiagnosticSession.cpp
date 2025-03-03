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
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <dia_ServiceHandlerGetActiveDiagnosticSession.h>
#include "dia_defsUds.h"
#include "dia_EngineDefs.h"
#include "dia_EngineManager.h"
#include "dia_EngineServer.h"
#include "dia_Session.h"

#include <dia_MicroCore.h>
#include <dia_Factory.h>

namespace dia {

using namespace engine::defsUds;
namespace engine {

constexpr uint32_t DATA_START                                  = 3U;
constexpr uint32_t DATA_LENGTH                                 = 1U;
constexpr uint16_t DIA_C_U16_DID_RBCM_DIAGNOSIS_SESSION_ACTIVE = 0xD100U;

//-----------------------------------------------------------------------------

ServiceHandlerGetActiveDiagnosticSession::ServiceHandlerGetActiveDiagnosticSession( void )
   : ukernel::Object(),
     ServiceHandlerUDS( "ServiceHandlerGetActiveDiagnosticSession",
                        DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER,
                        DIA_C_U16_DID_RBCM_DIAGNOSIS_SESSION_ACTIVE
                        )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

ServiceHandlerGetActiveDiagnosticSession::~ServiceHandlerGetActiveDiagnosticSession( void )
{
}

//-------------------------------------------------------------------------------

void ServiceHandlerGetActiveDiagnosticSession::vProcessRequest( const std::vector<tArgsType>& /*vecArgs*/ )
{
   DIA_TR_SCOPE_MIN();

   engine::EngineServer* engine_p { nullptr };

   if( ( DIA_SUCCESS == engine::getInstanceOfEngineManager()->queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engine_p ) ) && ( nullptr != engine_p ) )
   {
      const auto activeSession_p = engine_p->getActiveSession();

      if( nullptr != activeSession_p )
      {
         const uint8_t activeSession = activeSession_p->getID();
         DIA_TR_INF( " --- ACTIVE DIAGNOSTIC SESSION IS 0x%02x ", activeSession );
         oDiagMsgBuffer().vSetPosResp();
         oDiagMsgBuffer().vSetDataLength( DATA_START + DATA_LENGTH );
         (void) oDiagMsgBuffer().vSetDataU8( DATA_START, activeSession );
         vResReadyAndQuit();
      }
      else
      {
         DIA_TR_ERR( "activeSession_p points to nullptr" );
         vSendNegativeResponse( DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
      }
   }
   else
   {
      DIA_TR_ERR( "FAILED TO GET ACTIVE DIAGNOSTIC SESSION !" );
      vSendNegativeResponse( DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
   }
}

} // namespace engine

} // namespace dia
