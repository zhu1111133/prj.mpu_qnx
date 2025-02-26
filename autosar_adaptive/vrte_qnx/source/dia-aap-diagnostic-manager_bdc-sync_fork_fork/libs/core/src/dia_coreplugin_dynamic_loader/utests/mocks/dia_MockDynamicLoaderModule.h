/*!
 * \file
 *
 * \brief      Dynamic Loader Module Mock
 *
 * \details    Dynamic Loader Module Mock
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dynamic_loader
 *
 * \copyright  (c) 2015-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_DYNAMIC_LOADER_UTESTS_MOCK_DIA_MOCK_DYNAMIC_LOADER_MODULE_H_INCLUDED
#define DIA_COREPLUGIN_DYNAMIC_LOADER_UTESTS_MOCK_DIA_MOCK_DYNAMIC_LOADER_MODULE_H_INCLUDED

#include <dia_DynamicLoaderModule.h>

#include <gmock/gmock.h> // Brings in Google Mock.

namespace dia {

namespace dynamic_loader {

class MockDynamicLoaderModule
   : public DynamicLoaderModule
{
public:
   MockDynamicLoaderModule( std::string const& f_ModuleLibraryName )
      : DynamicLoaderModule( f_ModuleLibraryName )
   {
   }

   ~MockDynamicLoaderModule() override
   {
   }

   MOCK_METHOD1( open, tDiaResult( std::string const& f_Path ) );
   MOCK_METHOD0( close, tDiaResult() );
   MOCK_METHOD1( loadSymbol, void* ( char const* f_SymbolName ) );
};

} // namespace dynamic_loader

} // namespace dia

#endif // DIA_COREPLUGIN_DYNAMIC_LOADER_UTESTS_MOCK_DIA_MOCK_DYNAMIC_LOADER_MODULE_H_INCLUDED
