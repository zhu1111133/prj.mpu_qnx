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
#ifndef DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_ECU_RESET_H_INCLUDED
#define DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_ECU_RESET_H_INCLUDED

#include <dia_ServiceHandlerUDSWithSPR.h>
#include <dia_defsUds.h>

namespace dia {
namespace ecureset {

class ServiceHandlerGenericECUReset : public engine::ServiceHandlerUDSWithSPR
{
public:
    ServiceHandlerGenericECUReset() : engine::ServiceHandlerUDSWithSPR("dia_ServiceHandlerGenericECUReset",
            dia::engine::defsUds::DIA_C_U8_UDS_SID_ECU_RESET) {}
    virtual ~ServiceHandlerGenericECUReset() {}
};

} // namespace ecureset
} // namespace dia

#endif // DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_ECU_RESET_H_INCLUDED
