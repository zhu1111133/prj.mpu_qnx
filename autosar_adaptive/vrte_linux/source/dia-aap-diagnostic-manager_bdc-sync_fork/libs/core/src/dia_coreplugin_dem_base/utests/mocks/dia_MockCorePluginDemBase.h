/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_COREPLUGIN_DEM_BASE_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_COREPLUGIN_DEM_BASE_H_INCLUDED

#include <dia_core.h>
#include <dia_Plugin.h>
#include "dia_CorePluginDemBase.h"

namespace dia {

namespace dem {

class DemEngine;

class MockCorePluginDemBase
   : public CorePluginDemBase
{
public:
   MockCorePluginDemBase()
   {
   }

   ~MockCorePluginDemBase() override
   {
   }

   void mock_setDemEngine( DemEngine* f_demEngine_p )
   {
      m_demEngine_p = f_demEngine_p;
   }

   void mock_setDemEngineManager( DemEngineManager* f_demEngineManager_p )
   {
      m_demEngineMgr_p = f_demEngineManager_p;
   }

   tDiaResult factoryMethodInstall( UID f_uid ) override
   {
      return CorePluginDemBase::factoryMethodInstall( f_uid );
   }

   tDiaResult factoryMethodActivate( UID f_uid ) override
   {
      return CorePluginDemBase::factoryMethodActivate( f_uid );
   }

   tDiaResult factoryMethodDeactivate( UID f_uid ) override
   {
      return CorePluginDemBase::factoryMethodDeactivate( f_uid );
   }

   tDiaResult factoryMethodDeinstall( UID f_uid ) override
   {
      return CorePluginDemBase::factoryMethodDeinstall( f_uid );
   }
};

} // namespace dem

} // namespace dia
#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_COREPLUGIN_DEM_BASE_H_INCLUDED
