/**
 * \file
 *
 * \brief      This file contains the definition of the ServiceHandlerTesterPresent class.
 *
 * \details
 *
 * \component  diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_ENGINE_DIA_SRC_HANDLER_TESTER_PRESENT_H_INCLUDED
#define DIA_COREPLUGIN_ENGINE_DIA_SRC_HANDLER_TESTER_PRESENT_H_INCLUDED

#include <dia_core.h>
#include <dia_ServiceHandlerUDSWithSPR.h>

namespace dia {

namespace engine {

class ServiceHandlerTesterPresent
   : public ServiceHandlerUDSWithSPR
{
public:
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerTesterPresent );

   //! class constructor
   ServiceHandlerTesterPresent()
      : ServiceHandlerUDSWithSPR( "ServiceHandlerTesterPresent",
                                  dia::engine::defsUds::DIA_C_U8_UDS_SID_TESTER_PRESENT )
   {
   };

   //! class destructor
   ~ServiceHandlerTesterPresent() override
   {
   };
};

} // namespace engine

} // namespace dia
#endif // DIA_COREPLUGIN_ENGINE_DIA_SRC_HANDLER_TESTER_PRESENT_H_INCLUDED
