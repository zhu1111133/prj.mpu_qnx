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
#ifndef DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_SECURITY_ACCESS_H_INCLUDED
#define DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_SECURITY_ACCESS_H_INCLUDED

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
   }

   ~ServiceHandlerGenericSecurityAccess() override
   {
   }
};

} // namespace security

} // namespace dia

#endif // DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_SECURITY_ACCESS_H_INCLUDED
