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
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_ENGINES_H_INCLUDED
#define DIA_PLUGIN_ENGINE_ENGINES_H_INCLUDED

// project headers
#include <dia_core.h>
#include <dia_Plugin.h>
#include <dia_EcuResetHandler.h>
#include <dia_MultipleReadDataByIDHandler.h>
#include <dia_EngineUds.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace engine {

class EngineManager;

class CorePluginEngines
   : public ukernel::Plugin
{
public:
   CorePluginEngines();

   ~CorePluginEngines() override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;

   tDiaResult install() override;

protected:
   // The following method is used in UTs to ensure that m_engineUds_p is initialized
   void initializeEngineUds();

   tDiaResult factoryMethodInstall( UID f_uid ) override;
   tDiaResult factoryMethodActivate( UID f_uid ) override;
   tDiaResult factoryMethodDeactivate( UID f_uid ) override;
   tDiaResult factoryMethodDeinstall( UID f_uid ) override;

   // make this a protected function to be able to unit test it separately
   tDiaResult initHandlersAndListeners();

private:
   EngineManager* m_engineMgr_p { nullptr };
   EngineUds*     m_engineUds_p { nullptr };

   std::shared_ptr<EcuResetHandler>             m_ecuResetHandler_sp { nullptr };
   std::shared_ptr<MultipleReadDataByIDHandler> m_multiDidHandler_sp { nullptr };
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_ENGINES_H_INCLUDED
