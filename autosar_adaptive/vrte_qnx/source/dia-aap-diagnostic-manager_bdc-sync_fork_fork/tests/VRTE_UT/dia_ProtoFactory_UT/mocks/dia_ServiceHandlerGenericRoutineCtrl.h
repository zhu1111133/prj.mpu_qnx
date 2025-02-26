//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICROUTINECTRL_H_INCLUDED
#define TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICROUTINECTRL_H_INCLUDED

#include <dia_ServiceHandlerUDSWithSPR.h>
#include <dia_defsUds.h>

namespace dia {

namespace routines {

class ServiceHandlerGenericRoutineCtrl
   : public engine::ServiceHandlerUDSWithSPR
{
public:
   ServiceHandlerGenericRoutineCtrl()
      : engine::ServiceHandlerUDSWithSPR( "dia_ServiceHandlerGenericRoutineCtrl",
                                          dia::engine::defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL )
   {
      m_instance_p.reset( this );
   }

   ~ServiceHandlerGenericRoutineCtrl() override
   {
   }

   void static deleteInstance();

   static std::unique_ptr<ServiceHandlerGenericRoutineCtrl> m_instance_p;
};

} // namespace routines

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICROUTINECTRL_H_INCLUDED
