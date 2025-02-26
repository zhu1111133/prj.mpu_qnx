//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICECURESET_H_INCLUDED
#define TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICECURESET_H_INCLUDED

#include <dia_ServiceHandlerUDSWithSPR.h>
#include <dia_defsUds.h>

namespace dia {

namespace ecureset {

class ServiceHandlerGenericECUReset
   : public engine::ServiceHandlerUDSWithSPR
{
public:
   ServiceHandlerGenericECUReset()
      : engine::ServiceHandlerUDSWithSPR( "dia_ServiceHandlerGenericECUReset",
                                          dia::engine::defsUds::DIA_C_U8_UDS_SID_ECU_RESET )
   {
      m_instance_p.reset( this );
   }

   virtual ~ServiceHandlerGenericECUReset()
   {
   }

   void static deleteInstance();

   static std::unique_ptr<ServiceHandlerGenericECUReset> m_instance_p;
};

} // namespace ecureset

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICECURESET_H_INCLUDED
