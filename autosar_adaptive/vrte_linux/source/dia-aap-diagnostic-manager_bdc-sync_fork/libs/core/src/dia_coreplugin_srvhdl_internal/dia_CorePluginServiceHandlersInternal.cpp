/*!
 * \file
 *
 * \brief      Service Handler Internal Class
 *
 * \details    Service Handler Internal Class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_srvhdl_internal
 *
 * \copyright  (c) 2018-2020 Robert Bosch GmbH. All rights reserved.
 */

// project headers
#include "dia_CorePluginServiceHandlersInternal.h"
#include <dia_ContextManager.h>

// 3rd library headers

// C++ standard library headers
namespace dia {

namespace srvhdl_internal {

// ----------------------------------------------------------------------------------------------------------------- //

CorePluginServiceHandlersInternal::CorePluginServiceHandlersInternal()
   : ukernel::Object(),
     Plugin( "CorePluginServiceHandlersInternal" ) //, mpSecurityMgr(0)
{
}

// ----------------------------------------------------------------------------------------------------------------- //

CorePluginServiceHandlersInternal::~CorePluginServiceHandlersInternal()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult CorePluginServiceHandlersInternal::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult CorePluginServiceHandlersInternal::shutdown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace srvhdl_internal

} // namespace dia
