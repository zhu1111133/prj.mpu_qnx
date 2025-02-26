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
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_INTERNAL_CONTEXT_UPDATE_TRIGGER_H_INCLUDED
#define DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_INTERNAL_CONTEXT_UPDATE_TRIGGER_H_INCLUDED

#include <dia_ServiceHandlerUDS.h>
#include <dia_defsUds.h>

namespace dia {

namespace srvhdl_internal {

class ServiceHandlerInternalContextUpdateTrigger
   : public engine::ServiceHandlerUDS
{
public:
   ServiceHandlerInternalContextUpdateTrigger()
      : ServiceHandlerUDS( "ServiceHandlerInternalContextUpdateTrigger",
                           dia::engine::defsUds::DIA_C_U8_UDS_SID_DIAG_COMMAND_CONTEXT_UPDATE_TRIGGER )
   {
   }

   virtual ~ServiceHandlerInternalContextUpdateTrigger()
   {
   }
};

} // namespace srvhdl_internal

} // namespace dia

#endif // DIA_VRTE_MOCK_DIA_SERVICE_HANDLER_INTERNAL_CONTEXT_UPDATE_TRIGGER_H_INCLUDED
