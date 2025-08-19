/*!
 * \file
 *
 * \brief      Core Plugin: Service Handlers DEM
 *
 * \details    Core Plugin: Service Handlers DEM
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_srvhdl
 *
 * \copyright  (c) 2020-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_SRVHDL_DIA_COREPLUGIN_DEM_SERVICE_HANDLER_H_INCLUDED
#define DIA_COREPLUGIN_DEM_SRVHDL_DIA_COREPLUGIN_DEM_SERVICE_HANDLER_H_INCLUDED

#include <dia_core.h>
#include <dia_Plugin.h>

namespace dia {

namespace dem_srvhdl {

class CorePluginDemServiceHandler
   : public ukernel::Plugin
{
public:
   CorePluginDemServiceHandler();

   ~CorePluginDemServiceHandler() override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;

protected:
   tDiaResult factoryMethodInstall( UID f_uid ) override;
};

} // namespace dem_srvhdl

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_SRVHDL_DIA_COREPLUGIN_DEM_SERVICE_HANDLER_H_INCLUDED
