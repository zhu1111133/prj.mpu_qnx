/*!
 * \file
 *
 * \brief      Dynamic Loader Manager
 *
 * \details    Manager will handle dynamic loading of Plugins
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dynamic_loader
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DYNAMIC_LOADER_DIA_DYNAMIC_LOADER_MANAGER_H_INCLUDED
#define DIA_COREPLUGIN_DYNAMIC_LOADER_DIA_DYNAMIC_LOADER_MANAGER_H_INCLUDED

#include <dia_core.h>

#include "dia_IDynamicLoaderManager.h"
#include "dia_DynamicLoaderModule.h"

#include <dia_Manager.h>
#include <dia_Plugin.h>
#include <dia_PluginManager.h>

namespace dia {

namespace dynamic_loader {

class DynamicLoaderManager
   : public ukernel::Manager<ukernel::Plugin, UID>,
     public IDynamicLoaderManager
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR_WITH_SETUP_AND_TEARDOWN( DynamicLoaderManager );

public:
   //! Overridden function.
   //! \Attention: In case of failures during open of the libraries, we still return a success.
   //!
   //! \param f_folderName -- Place where we're looking for a loadable Plugin.
   //!
   //! \return tDiaResult -- we will return a failure if the folder does not exists or we cannot read from the folder. If loading of a library failed,
   //! we will return SUCCESS
   //!
   tDiaResult scanFolderForModules( std::string const& f_folderName ) override;

   //! Overridden function.
   //! Scan provided folder for Plugins ( scanFolderForModules() ) and notify ukernel after loading to install all Plugins.
   //!
   //! \param f_folderName
   //!
   //! \return tDiaResult -- return code of scanFolderForModules()
   //!
   tDiaResult scanFolderForModulesAndInstall( std::string const& f_folderName ) override;

protected:
   //! default class constructor
   DynamicLoaderManager();

   //! class destructor
   ~DynamicLoaderManager() noexcept override;

   virtual std::shared_ptr<DynamicLoaderModule> makeDynamicLoaderModule( std::string const& f_Name );

private:
   ukernel::PluginManager* m_pPluginManager { nullptr };

protected:
   std::list<std::shared_ptr<DynamicLoaderModule>> m_spModuleRep;       //! Repo of all libraries from scanned folder
   std::list<std::shared_ptr<DynamicLoaderModule>> m_spModuleRepLoaded; //! Repo of all loaded libraries from scanned folder (dlopen)
};

DynamicLoaderManager* getInstanceOfDynamicLoaderManager();
void releaseInstanceOfDynamicLoaderManager();

using t_DynamicLoaderManagerFP = DynamicLoaderManager * ( * ) ();
using t_voidFP                 = void ( * ) ();

extern t_DynamicLoaderManagerFP g_getInstanceOfDynamicLoaderManagerFP;
extern t_voidFP                 g_releaseInstanceOfDynamicLoaderManagerFP;

void setDynamicLoaderManagerFunctionPointers( t_DynamicLoaderManagerFP getInstanceOfDynamicLoaderManager,
                                              t_voidFP                 releaseInstanceOfDynamicLoaderManager );

} // namespace dynamic_loader

} // namespace dia

#endif // DIA_COREPLUGIN_DYNAMIC_LOADER_DIA_DYNAMIC_LOADER_MANAGER_H_INCLUDED
