//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERTESTERPRESENT_H_INCLUDED
#define TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERTESTERPRESENT_H_INCLUDED

#include <dia_core.h>
#include <dia_ServiceHandlerUDSWithSPR.h>

namespace dia {

namespace engine {

class ServiceHandlerTesterPresent
   : public ServiceHandlerUDSWithSPR
{
public:
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerTesterPresent );

   //! class constructor
   ServiceHandlerTesterPresent()
      : ServiceHandlerUDSWithSPR( "ServiceHandlerTesterPresent",
                                  dia::engine::defsUds::DIA_C_U8_UDS_SID_TESTER_PRESENT )
   {
      m_instance_p.reset( this );
   }

   //! class destructor
   ~ServiceHandlerTesterPresent() override
   {
   }

   void static deleteInstance();

   static std::unique_ptr<ServiceHandlerTesterPresent> m_instance_p;
};

} // namespace engine

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERTESTERPRESENT_H_INCLUDED
