/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2013-2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_ENGINE_DIA_SERVICE_HANDLER_GET_ACTIVE_DIAGNOSTIC_SESSION_H_INCLUDED
#define DIA_COREPLUGIN_ENGINE_DIA_SERVICE_HANDLER_GET_ACTIVE_DIAGNOSTIC_SESSION_H_INCLUDED

#include <dia_core.h>
#include <dia_ServiceHandlerUDS.h>
#include <vector>

namespace dia {

namespace engine {

class ServiceHandlerGetActiveDiagnosticSession
   : public engine::ServiceHandlerUDS
{
   DECL_DEFAULT_CONSTRUCTOR_AND_DESTRUCTOR( ServiceHandlerGetActiveDiagnosticSession );
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerGetActiveDiagnosticSession );

public:
   void vProcessRequest( const std::vector<tArgsType>& vecArgs ) override;
};

} // namespace engine

} // namespace dia

#endif // DIA_COREPLUGIN_ENGINE_DIA_SERVICE_HANDLER_GET_ACTIVE_DIAGNOSTIC_SESSION_H_INCLUDED
