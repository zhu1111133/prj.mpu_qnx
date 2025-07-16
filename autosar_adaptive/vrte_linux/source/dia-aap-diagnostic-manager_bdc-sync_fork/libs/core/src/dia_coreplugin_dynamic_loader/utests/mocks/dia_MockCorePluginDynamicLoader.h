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

#include <dia_core.h>
#include <dia_Plugin.h>
#include "dia_CorePluginDynamicLoader.h"

namespace dia {

namespace dynamic_loader {

class MockCorePluginDynamicLoader
   : public CorePluginDynamicLoader
{
public:
   MockCorePluginDynamicLoader()
   {
   }

   ~MockCorePluginDynamicLoader() override
   {
   }

   tDiaResult factoryMethodInstall( UID f_uid ) override
   {
      return CorePluginDynamicLoader::factoryMethodInstall( f_uid );
   }

   tDiaResult factoryMethodActivate( UID f_uid ) override
   {
      return CorePluginDynamicLoader::factoryMethodActivate( f_uid );
   }

   tDiaResult factoryMethodDeactivate( UID f_uid ) override
   {
      return CorePluginDynamicLoader::factoryMethodDeactivate( f_uid );
   }

   tDiaResult factoryMethodDeinstall( UID f_uid ) override
   {
      return CorePluginDynamicLoader::factoryMethodDeinstall( f_uid );
   }
};

} // namespace dynamic_loader

} // namespace dia

#endif // DIA_COREPLUGIN_DYNAMIC_LOADER_UTESTS_MOCK_DIA_MOCK_DYNAMIC_LOADER_H_INCLUDED
