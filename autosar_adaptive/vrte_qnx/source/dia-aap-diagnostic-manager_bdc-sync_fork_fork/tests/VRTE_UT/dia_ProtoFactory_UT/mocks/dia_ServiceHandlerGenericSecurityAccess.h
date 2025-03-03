//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICSECURITYACCESS_H_INCLUDED
#define TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICSECURITYACCESS_H_INCLUDED

#include <dia_ServiceHandlerUDSWithSPR.h>
#include <dia_defsUds.h>

namespace dia {

namespace security {

class ServiceHandlerGenericSecurityAccess
   : public engine::ServiceHandlerUDSWithSPR
{
public:
   ServiceHandlerGenericSecurityAccess()
      : engine::ServiceHandlerUDSWithSPR( "dia_ServiceHandlerGenericSecurityAccess",
                                          dia::engine::defsUds::DIA_C_U8_UDS_SID_SECURITY_ACCESS )
   {
      m_instance_p.reset( this );
   }

   ~ServiceHandlerGenericSecurityAccess() override
   {
   }

   void static deleteInstance();

   static std::unique_ptr<ServiceHandlerGenericSecurityAccess> m_instance_p;
};

} // namespace security

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICSECURITYACCESS_H_INCLUDED
