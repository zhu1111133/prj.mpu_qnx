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
// project headers
#include <dia_core.h>
#include <dia_Plugin.h>
#include "dia_CorePluginDemBase.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace dem {

class DemEngine;

class MockCorePluginDemBase
   : public CorePluginDemBase
{
public:
   MockCorePluginDemBase()
      : CorePluginDemBase( "dia_coreplugin_dem_base_UT_mocks" )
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

   tDiaResult factoryMethodInstall( UID f_ctxtId ) override
   {
      return CorePluginDemBase::factoryMethodInstall( f_ctxtId );
   }

   tDiaResult factoryMethodActivate( UID f_ctxtId ) override
   {
      return CorePluginDemBase::factoryMethodActivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeactivate( UID f_ctxtId ) override
   {
      return CorePluginDemBase::factoryMethodDeactivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override
   {
      return CorePluginDemBase::factoryMethodDeinstall( f_ctxtId );
   }
};

} // namespace dem

} // namespace dia
#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_COREPLUGIN_DEM_BASE_H_INCLUDED
