/*!
 * \file
 *
 * \brief      Core Plugin: UDD
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include "dia_CorePluginUdd.h"
#include <dia_ContextManager.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace udd {

CorePluginUdd::CorePluginUdd( std::string const f_name )
   : ukernel::Object(),
     ukernel::Plugin( f_name )
{
}

CorePluginUdd::~CorePluginUdd()
{
}

tDiaResult CorePluginUdd::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult CorePluginUdd::shutdown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

} // namespace udd

} // namespace dia
