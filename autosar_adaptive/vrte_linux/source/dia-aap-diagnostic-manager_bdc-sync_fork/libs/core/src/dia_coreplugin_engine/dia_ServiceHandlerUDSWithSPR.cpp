/*!
 * \file
 *
 * \brief   This file contains the definition of the base class for all kinds of
 *          service handlers using the UDS protocol with SPR (SuppressPositiveResponse)
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>
#include "dia_defsUds.h"
#include "dia_ServiceHandlerUDSWithSPR.h"
#include "dia_EngineUds.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace engine {

using namespace engine::defsUds;

//-----------------------------------------------------------------------------

void ServiceHandlerUDSWithSPR::vPreProcessRequest()
{
   DIA_TR_SCOPE();
   evaluateSuppressPositiveResponse();
}

//-----------------------------------------------------------------------------

/*!
 * evaluate Bit7 of SubServiceId (SuppressPositiveResponseBit). If the bit is set to true, mark in MsgBuffer that the
 * positive response should be suppressed.
 */
void ServiceHandlerUDSWithSPR::evaluateSuppressPositiveResponse()
{
   DIA_TR_SCOPE();
   const bool bSuppressPositiveResponse { ( ( oDiagMsgBuffer().u8GetSubServiceId() & DIA_C_U8_UDS_SUPPRESS_POS_RESPONSE_MASK ) == DIA_C_U8_UDS_SUPPRESS_POS_RESPONSE_MASK ) };

   DIA_TR_INF( "Suppress positive response = %u", bSuppressPositiveResponse );
   oDiagMsgBuffer().suppressPosResponse( bSuppressPositiveResponse );
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
