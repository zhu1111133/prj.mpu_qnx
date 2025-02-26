//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICREADFAULTMEMORY_H_INCLUDED
#define TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICREADFAULTMEMORY_H_INCLUDED

#include <dia_ServiceHandlerUDSWithSPR.h>
#include <dia_defsUds.h>

namespace dia {

namespace dem_srvhdl {

class ServiceHandlerGenericReadFaultMemory
   : public engine::ServiceHandlerUDSWithSPR
{
public:
   ServiceHandlerGenericReadFaultMemory( const uint8_t u8DID )
      : ServiceHandlerUDSWithSPR( "dia_ServiceHandlerGenericReadFaultMemory",
                                  dia::engine::defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO, u8DID )
   {
      m_instance_p.reset( this );
   }

   virtual ~ServiceHandlerGenericReadFaultMemory()
   {
   }

   void static deleteInstance();

   static std::unique_ptr<ServiceHandlerGenericReadFaultMemory> m_instance_p;
};

} // namespace dem_srvhdl

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICREADFAULTMEMORY_H_INCLUDED
