//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICCONTROLFAULTMEMORY_H_INCLUDED
#define TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICCONTROLFAULTMEMORY_H_INCLUDED

#include <dia_ServiceHandlerUDSWithSPR.h>

namespace dia {

namespace dem_srvhdl {

class ServiceHandlerGenericControlFaultMemory
   : public engine::ServiceHandlerUDSWithSPR
{
public:
   ServiceHandlerGenericControlFaultMemory( const char* f_Name, uint8_t f_SID, uint8_t f_SubFunc )
      : ServiceHandlerUDSWithSPR( f_Name, f_SID, uint8_t( f_SubFunc ) )
   {
      m_instance_p.reset( this );
   }

   virtual ~ServiceHandlerGenericControlFaultMemory()
   {
   }

   void static deleteInstance();

   static std::unique_ptr<ServiceHandlerGenericControlFaultMemory> m_instance_p;
};

} // namespace dem_srvhdl

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_SERVICEHANDLERGENERICCONTROLFAULTMEMORY_H_INCLUDED
