/*!
 * \file
 *
 * \brief      Core Plugin: Service Handlers Internal
 *
 * \details    Core Plugin: Service Handlers Internal
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_srvhdl_internal
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_SRVHDL_INTERNAL_DIA_CORE_PLUGIN_SERVICE_HANDLER_INTERNAL_H_INCLUDED
#define DIA_COREPLUGIN_SRVHDL_INTERNAL_DIA_CORE_PLUGIN_SERVICE_HANDLER_INTERNAL_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_Plugin.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace srvhdl_internal {

class CorePluginServiceHandlersInternal
   : public ukernel::Plugin
{
public:
   CorePluginServiceHandlersInternal( std::string const f_name );

   ~CorePluginServiceHandlersInternal() override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;
};

} // namespace srvhdl_internal

} // namesapce dia
#endif // DIA_COREPLUGIN_SRVHDL_INTERNAL_DIA_CORE_PLUGIN_SERVICE_HANDLER_INTERNAL_H_INCLUDED
