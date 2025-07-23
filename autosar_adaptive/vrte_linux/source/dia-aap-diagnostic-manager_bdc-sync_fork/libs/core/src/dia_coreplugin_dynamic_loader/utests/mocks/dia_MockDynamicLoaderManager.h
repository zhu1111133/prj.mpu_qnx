/*!
 * \file
 *
 * \brief      Mock for Dynamic Loader Manager Class
 *
 * \details    Mock for Dynamic Loader Manager Class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dynamic_loader_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_DYNAMIC_LOADER_UTESTS_MOCK_DIA_MOCK_DYNAMIC_LOADER_MANAGER_H_INCLUDED
#define DIA_COREPLUGIN_DYNAMIC_LOADER_UTESTS_MOCK_DIA_MOCK_DYNAMIC_LOADER_MANAGER_H_INCLUDED

#include <dia_DynamicLoaderManager.h>

#include <gmock/gmock.h> // Brings in Google Mock.

namespace dia {

namespace dynamic_loader {

class MockDynamicLoaderManager
   : public DynamicLoaderManager
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockDynamicLoaderManager );

public:
   static bool preventSingletonCreation;
   static bool useMockSingleton;

public:
   MockDynamicLoaderManager()
   {
   }

   ~MockDynamicLoaderManager() override
   {
   }

   MOCK_METHOD1( scanFolderForModules, tDiaResult( std::string const& ) );
   MOCK_METHOD1( scanFolderForModulesAndInstall, tDiaResult( std::string const& ) );
   MOCK_METHOD1( makeDynamicLoaderModule, std::shared_ptr<DynamicLoaderModule>( std::string const& f_Name ) );

   //This overload function is used for the calling of makeDynamicLoaderModule in source code.
   template<typename Type>
   std::shared_ptr<DynamicLoaderModule> makeDynamicLoaderModule( std::string const& f_Name, Type&& )
   {
      return DynamicLoaderManager::makeDynamicLoaderModule( f_Name );
   }

   tDiaResult mock_setup()
   {
      return setup();
   }

   std::list<std::shared_ptr<DynamicLoaderModule>>& mock_getScannedModulesRepo()
   {
      return m_spModuleRep;
   }

   std::list<std::shared_ptr<DynamicLoaderModule>>& mock_getLoadedModulesRepo()
   {
      return m_spModuleRepLoaded;
   }
};

DynamicLoaderManager* UTgetInstanceOfDynamicLoaderManager();
void UTreleaseInstanceOfDynamicLoaderManager();

} // namespace dynamic_loader

} // namespace dia

#endif // DIA_COREPLUGIN_DYNAMIC_LOADER_UTESTS_MOCK_DIA_MOCK_DYNAMIC_LOADER_MANAGER_H_INCLUDED
