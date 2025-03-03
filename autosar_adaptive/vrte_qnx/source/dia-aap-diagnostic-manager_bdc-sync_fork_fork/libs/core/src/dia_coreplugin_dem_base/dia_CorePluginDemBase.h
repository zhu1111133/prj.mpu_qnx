/*!
 * \file
 *
 * \brief      Core Plugin: Diagnostic Event Management (DEM)
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DEM_PLUGIN_DEM_BASE_H_INCLUDED
#define DIA_PLUGIN_DEM_PLUGIN_DEM_BASE_H_INCLUDED
// project headers
#include "dia_DemOperationCycleManager.h"
#include <dia_DemEngine.h>
#include <dia_DemEngineManager.h>
//- uCore
#include <dia_core.h>
#include <dia_Plugin.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace dem {

class DemEngine;
class DemOperationCycleManager;

class CorePluginDemBase
   : public ukernel::Plugin
{
public:
   CorePluginDemBase( std::string const f_name );

   ~CorePluginDemBase() override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;
   tDiaResult install() override;
   tDiaResult deinstall() override;

protected:
   tDiaResult factoryMethodInstall( UID f_ctxtId ) override;
   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override;
   tDiaResult factoryMethodDeactivate( UID f_ctxtId ) override;

   DemEngine*                        m_demEngine_p { nullptr };
   std::shared_ptr<DemEngineFactory> m_factory_sp { nullptr };
   DemEngineManager*                 m_demEngineMgr_p { nullptr };
   DemOperationCycleManager*         m_opMgr_p { nullptr };
};

} // namespace dem

} // namespace dia

#endif // DIA_PLUGIN_DEM_PLUGIN_DEM_BASE_H_INCLUDED
