//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICSESSIONCONTROL_H_INCLUDED
#define TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICSESSIONCONTROL_H_INCLUDED

#include <dia_ServiceHandlerUDSWithSPR.h>
#include <dia_defsUds.h>

namespace dia {

namespace engine {

class ServiceHandlerGenericSessionControl
   : public engine::ServiceHandlerUDSWithSPR
{
public:
   ServiceHandlerGenericSessionControl()
      : ServiceHandlerUDSWithSPR( "dia_ServiceHandlerGenericSessionControl",
                                  dia::engine::defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL )
   {
      m_instance_p.reset( this );
   }

   ~ServiceHandlerGenericSessionControl() override
   {
   }

   void static deleteInstance();

   static std::unique_ptr<ServiceHandlerGenericSessionControl> m_instance_p;
};

} // namespace engine

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICSESSIONCONTROL_H_INCLUDED
