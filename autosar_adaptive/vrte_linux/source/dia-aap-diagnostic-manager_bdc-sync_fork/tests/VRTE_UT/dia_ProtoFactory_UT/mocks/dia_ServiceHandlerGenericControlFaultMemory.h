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
#ifndef DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_CONTROL_FAULT_MEMORY_H_INCLUDED
#define DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_CONTROL_FAULT_MEMORY_H_INCLUDED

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
   }

   virtual ~ServiceHandlerGenericControlFaultMemory()
   {
   }
};

} // namespace dem_srvhdl

} // namespace dia

#endif // DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_CONTROL_FAULT_MEMORY_H_INCLUDED
