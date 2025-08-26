/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dynamic_loader_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_DYNAMIC_LOADER_UTESTS_MOCK_DIA_MOCK_DYNAMIC_LOADER_H_INCLUDED
#define DIA_COREPLUGIN_DYNAMIC_LOADER_UTESTS_MOCK_DIA_MOCK_DYNAMIC_LOADER_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_Plugin.h>
#include "dia_CorePluginDynamicLoader.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace dynamic_loader {

class MockCorePluginDynamicLoader
   : public CorePluginDynamicLoader
{
public:
   MockCorePluginDynamicLoader()
      : CorePluginDynamicLoader( "dia_coreplugin_dynamic_loader_UT_mocks" )
   {
   }

   ~MockCorePluginDynamicLoader() override
   {
   }

   tDiaResult factoryMethodInstall( UID f_ctxtId ) override
   {
      return CorePluginDynamicLoader::factoryMethodInstall( f_ctxtId );
   }

   tDiaResult factoryMethodActivate( UID f_ctxtId ) override
   {
      return CorePluginDynamicLoader::factoryMethodActivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeactivate( UID f_ctxtId ) override
   {
      return CorePluginDynamicLoader::factoryMethodDeactivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override
   {
      return CorePluginDynamicLoader::factoryMethodDeinstall( f_ctxtId );
   }
};

} // namespace dynamic_loader

} // namespace dia

#endif // DIA_COREPLUGIN_DYNAMIC_LOADER_UTESTS_MOCK_DIA_MOCK_DYNAMIC_LOADER_H_INCLUDED
