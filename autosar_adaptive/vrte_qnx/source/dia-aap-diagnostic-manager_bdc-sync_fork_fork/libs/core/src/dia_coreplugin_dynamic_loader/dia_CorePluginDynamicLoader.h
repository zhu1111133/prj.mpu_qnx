/*!
 * \file
 *
 * \brief      Dynamic Loader Base Class
 *
 * \details    Dynamic Loader Base Class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dynamic_loader
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DYNAMIC_LOADER_DIA_COREPLUGIN_DYNAMIC_LOADER_H_INCLUDED
#define DIA_COREPLUGIN_DYNAMIC_LOADER_DIA_COREPLUGIN_DYNAMIC_LOADER_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_Plugin.h>

#include "dia_DynamicLoaderManager.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace dynamic_loader {

class CorePluginDynamicLoader
   : public ukernel::Plugin
{
public:
   CorePluginDynamicLoader( std::string const f_name );

   ~CorePluginDynamicLoader() noexcept override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;

   tDiaResult install() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult deinstall() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult activate() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult deactivate() override
   {
      return DIA_SUCCESS;
   }

protected:
   tDiaResult factoryMethodInstall( UID f_ctxtId ) override;
   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override;

private:
   DynamicLoaderManager* m_pDynamicLoaderMgr { nullptr };
};

} // namespace dynamic_loader

} // namespace dia

#endif // DIA_COREPLUGIN_DYNAMIC_LOADER_DIA_COREPLUGIN_DYNAMIC_LOADER_H_INCLUDED
