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
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_DYNAMIC_LOADER_DIA_DYNAMIC_LOADER_MODULE_H_INCLUDED
#define DIA_COREPLUGIN_DYNAMIC_LOADER_DIA_DYNAMIC_LOADER_MODULE_H_INCLUDED

#include <dia_core.h>
#include <dia_ObjectWithUID.h>
#include <dia_PluginManifest.h>
#include <dia_APIPosix.h>

namespace dia {

namespace dynamic_loader {

class DynamicLoaderModule
   : public ukernel::ObjectWithUID
{
public:
   //! constructor without implementation
   DynamicLoaderModule() = delete;

   //! Constructor
   //!
   //! \param[in] f_ModuleName -- Name of the Library for this Module
   //!
   DynamicLoaderModule( std::string const& f_ModuleLibraryName );

   //! \brief Constructor that passes the manifest object
   //!
   //! \param[in] f_Manifest --
   //! \Note: not tested
   DynamicLoaderModule( std::unique_ptr<ukernel::PluginEntryObject> f_Manifest );

   //! destructor
   ~DynamicLoaderModule() override;

   //! Will dlopen the library
   //!
   //! \param f_Path[in] f_Path -- Path and Name of the library which will be open via dlopen
   //!
   //! \return tDiaResult
   virtual tDiaResult open( std::string const& f_Path = "" );
   virtual tDiaResult close();

   virtual void* loadSymbol( char const* f_SymbolName );

   template<typename _T>
   tDiaResult loadSymbol( char const* f_SymbolName, _T* f_pFunction );

   bool isOpen() const
   {
      return m_IsOpen;
   }

protected:
   //! manifest information to be used for this module
   std::unique_ptr<ukernel::PluginEntryObject> m_upManifest { nullptr };
   //! handle for the dynamic library
   void* m_pModuleHandle { nullptr };
   //! flag used to indicate if the module is opened
   bool m_IsOpen { false };
};

// ----------------------------------------------------------------------------------------------------------------- //

template<typename _T>
tDiaResult DynamicLoaderModule::loadSymbol( char const* f_SymbolName, _T* f_pFunction )
{
   DIA_TR_SCOPE();

   // check module handler
   if( nullptr == m_pModuleHandle )
   {
      DIA_TR_WRN( "m_pModuleHandle is a nullptr" );

      return DIA_E_DYNLOAD_INVALID_HANDLE;
   }

   // symbol will be returned via this parameter
   // \TODO: shouldn't this be !=
   if( nullptr == f_pFunction )
   {
      DIA_TR_WRN( "f_pFunction is a nullptr" );

      return DIA_E_DYNLOAD_INVALID_POINTER;
   }

   DIA_TR_INF( "DIA_DYNLOAD: LOADING SYMBOL ('%s') ...", f_SymbolName );

   void* pSymbol { ukernel::dlsym( m_pModuleHandle, f_SymbolName ) };

   if( nullptr == pSymbol )
   {
      DIA_TR_ERR( "DIA_DYNLOAD: LOADING FAILED !" );
      DIA_TR_ERR( "'%s')", ukernel::dlerror() );

      return DIA_E_DYNLOAD_INVALID_SYMBOL;
   }

   *f_pFunction = ( _T ) /*static_cast<_T>*/ ( pSymbol );

   return DIA_SUCCESS;
}

} // namespace dynamic_loader

} // namespace dia

#endif // DIA_COREPLUGIN_DYNAMIC_LOADER_DIA_DYNAMIC_LOADER_MODULE_H_INCLUDED
