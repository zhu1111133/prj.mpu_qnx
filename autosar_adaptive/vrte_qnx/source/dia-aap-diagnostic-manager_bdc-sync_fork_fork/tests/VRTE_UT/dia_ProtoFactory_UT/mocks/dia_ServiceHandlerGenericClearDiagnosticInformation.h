//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICCLEARDIAGNOSTICINFORMATION_H_INCLUDED
#define TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICCLEARDIAGNOSTICINFORMATION_H_INCLUDED

#include <dia_ServiceHandlerUDS.h>
#include <dia_defsUds.h>

namespace dia {

namespace dem_srvhdl {

class ServiceHandlerGenericClearDiagnosticInformation
   : public engine::ServiceHandlerUDS
{
public:
   ServiceHandlerGenericClearDiagnosticInformation()
      : ServiceHandlerUDS( "dia_ServiceHandlerGenericClearDiagnosticInformation",
                           dia::engine::defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO )
   {
      m_instance_p.reset( this );
   }

   virtual ~ServiceHandlerGenericClearDiagnosticInformation()
   {
   }

   void static deleteInstance();

   static std::unique_ptr<ServiceHandlerGenericClearDiagnosticInformation> m_instance_p;
};

} // namespace dem_srvhdl

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICCLEARDIAGNOSTICINFORMATION_H_INCLUDED
