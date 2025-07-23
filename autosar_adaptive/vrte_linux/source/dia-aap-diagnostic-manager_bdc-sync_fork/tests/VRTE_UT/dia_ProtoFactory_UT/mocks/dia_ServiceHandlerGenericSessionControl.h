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
#ifndef DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_SESSION_CONTROL_H_INCLUDED
#define DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_SESSION_CONTROL_H_INCLUDED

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
   }

   ~ServiceHandlerGenericSessionControl() override
   {
   }
};

} // namespace engine

} // namespace dia

#endif // DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_GENERIC_SESSION_CONTROL_H_INCLUDED
