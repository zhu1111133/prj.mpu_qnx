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
#ifndef DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_READ_FAULT_MEMORY_H_INCLUDED
#define DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_READ_FAULT_MEMORY_H_INCLUDED

#include <dia_ServiceHandlerUDSWithSPR.h>
#include <dia_defsUds.h>

namespace dia {
namespace dem_srvhdl {

class ServiceHandlerGenericReadFaultMemory : public engine::ServiceHandlerUDSWithSPR
{
public:
    ServiceHandlerGenericReadFaultMemory(const uint8_t u8DID) : ServiceHandlerUDSWithSPR( "dia_ServiceHandlerGenericReadFaultMemory",
            dia::engine::defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO, u8DID) {}
    virtual ~ServiceHandlerGenericReadFaultMemory() {}
};

} // namespace dem_srvhdl
} // namespace dia

#endif // DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_READ_FAULT_MEMORY_H_INCLUDED
