/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_VRTE_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GET_ACTIVE_DIAGNOSTIC_SESSION_H_INCLUDED
#define DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GET_ACTIVE_DIAGNOSTIC_SESSION_H_INCLUDED

#include <dia_ServiceHandlerUDS.h>
#include <dia_defsUds.h>

constexpr uint16_t DIA_C_U16_DID_RBCM_DIAGNOSIS_SESSION_ACTIVE = 0xD100U;

namespace dia {

namespace engine {

class ServiceHandlerGetActiveDiagnosticSession
   : public engine::ServiceHandlerUDS
{
public:
   ServiceHandlerGetActiveDiagnosticSession()
      : ServiceHandlerUDS( "ServiceHandlerGetActiveDiagnosticSession",
                           dia::engine::defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER, DIA_C_U16_DID_RBCM_DIAGNOSIS_SESSION_ACTIVE )
   {
   }

   ~ServiceHandlerGetActiveDiagnosticSession() override
   {
   }
};

} // namespace engine

} // namespace dia

#endif // DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GET_ACTIVE_DIAGNOSTIC_SESSION_H_INCLUDED
