/**
 * \file
 *
 * \brief      This file contains the definition of the ServiceHandlerInternalContextUpdateTrigger class,
 *             which provides a generic service handler to address the internal diagnostic Request to trigger the context update
 *
 * \details
 *
 * \component  diagnostics
 *
 * \ingroup    dia_coreplugin_srvhdl_internal
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_SRVHDL_INTERNAL_DIA_SRC_HANDLER_INTERNAL_CONTEXT_UPDATE_TRIGGER_H_INCLUDED
#define DIA_COREPLUGIN_SRVHDL_INTERNAL_DIA_SRC_HANDLER_INTERNAL_CONTEXT_UPDATE_TRIGGER_H_INCLUDED

#include <dia_core.h>
#include <dia_ServiceHandlerUDSWithSPR.h>

namespace dia {

namespace srvhdl_internal {

class ServiceHandlerInternalContextUpdateTrigger
   : public engine::ServiceHandlerUDSWithSPR
{
public:
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerInternalContextUpdateTrigger );

   //! class constructor
   ServiceHandlerInternalContextUpdateTrigger();

   //! class destructor
   ~ServiceHandlerInternalContextUpdateTrigger() override;

   //! process the received request
   void vProcessRequest( std::vector<tArgsType> const& f_VecArgs ) override;
};

} // namespace srvhdl_internal

} // namespace dia
#endif // DIA_COREPLUGIN_SRVHDL_INTERNAL_DIA_SRC_HANDLER_INTERNAL_CONTEXT_UPDATE_TRIGGER_H_INCLUDED
