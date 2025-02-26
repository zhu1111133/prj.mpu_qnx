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
#ifndef DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_CLEAR_DIAGNOSTIC_INFORMATION_H_INCLUDED
#define DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_CLEAR_DIAGNOSTIC_INFORMATION_H_INCLUDED

#include <dia_ServiceHandlerUDS.h>
#include <dia_defsUds.h>

namespace dia {

namespace dem_srvhdl {

class ServiceHandlerGenericClearDiagnosticInformation
   : public engine::ServiceHandlerUDS
{
public:
   ServiceHandlerGenericClearDiagnosticInformation()
      : ServiceHandlerUDS( "dia_ServiceHandlerGenericClearDiagnosticInformation",
                           dia::engine::defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO )
   {
   }

   virtual ~ServiceHandlerGenericClearDiagnosticInformation()
   {
   }
};

} // namespace dem_srvhdl

} // namespace dia

#endif // DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_CLEAR_DIAGNOSTIC_INFORMATION_H_INCLUDED
