//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGETACTIVEDIAGNOSTICSESSION_H_INCLUDED
#define TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGETACTIVEDIAGNOSTICSESSION_H_INCLUDED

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
      m_instance_p.reset( this );
   }

   ~ServiceHandlerGetActiveDiagnosticSession() override
   {
   }

   void static deleteInstance();

   static std::unique_ptr<ServiceHandlerGetActiveDiagnosticSession> m_instance_p;
};

} // namespace engine

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGETACTIVEDIAGNOSTICSESSION_H_INCLUDED
