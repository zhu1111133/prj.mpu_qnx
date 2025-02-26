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

#include "dia_DynamicLoaderModule.h"

namespace dia {

namespace dynamic_loader {

// ----------------------------------------------------------------------------------------------------------------- //

DynamicLoaderModule::DynamicLoaderModule( std::string const& f_ModuleLibraryName )
   : ukernel::Object(),
     ObjectWithUID{ f_ModuleLibraryName }
{
   DIA_TR_SCOPE();
}

// ----------------------------------------------------------------------------------------------------------------- //

DynamicLoaderModule::DynamicLoaderModule( std::unique_ptr<dia::ukernel::PluginEntryObject> f_Manifest )
   : ukernel::Object(),
     ObjectWithUID{ f_Manifest->getFileName() },
     m_upManifest{ std::move( f_Manifest ) }
{
   DIA_TR_SCOPE();
}

// ----------------------------------------------------------------------------------------------------------------- //

DynamicLoaderModule::~DynamicLoaderModule()
{
   DIA_TR_SCOPE();

   m_upManifest = nullptr;

   if( nullptr != m_pModuleHandle )
   {
      (void) DynamicLoaderModule::close();
   }
   m_pModuleHandle = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

// will use filename and path to open the library for this module
tDiaResult DynamicLoaderModule::open( std::string const& f_Path )
{
   DIA_TR_SCOPE();

   // loader flags we will pass to dlopen()
   int loaderFlags { 0 };

   std::string       fileName { getName() };
   std::string const pathName { ( f_Path.empty() ) ? "." : f_Path };

   if( nullptr != m_upManifest )
   {
      DIA_TR_INF( "Use Manifest Information for loading." );
      uint32_t const manifestFlags { m_upManifest->getLoaderFlags() };

      if( manifestFlags & DIA_C_U32_DYNLOAD_LAZY )
      {
         loaderFlags |= ukernel::RTLD_LAZY;
      }

      if( manifestFlags & DIA_C_U32_DYNLOAD_NOW )
      {
         loaderFlags |= ukernel::RTLD_NOW;
      }

      if( manifestFlags & DIA_C_U32_DYNLOAD_GLOBAL )
      {
         loaderFlags |= ukernel::RTLD_GLOBAL;
      }

      if( manifestFlags & DIA_C_U32_DYNLOAD_LOCAL )
      {
         loaderFlags |= ukernel::RTLD_LOCAL;
      }

      if( manifestFlags & DIA_C_U32_DYNLOAD_NO_DELETE )
      {
         loaderFlags |= ukernel::RTLD_NODELETE;
      }

      if( manifestFlags & DIA_C_U32_DYNLOAD_NO_LOAD )
      {
         loaderFlags |= ukernel::RTLD_NOLOAD;
      }
// TODO: QNX do not support this FLAG
#if !defined( __QNXNTO__ )
      if( manifestFlags & DIA_C_U32_DYNLOAD_DEEPBIND )
      {
         loaderFlags |= ukernel::RTLD_DEEPBIND;
      }
#endif
      fileName = m_upManifest->getFileName();
   }
   else
   {
      DIA_TR_INF( "Use RTLD_NOW for loading." );
      loaderFlags = ukernel::RTLD_NOW;
   }

   std::string const fileNameWithPath { pathName + "/" + fileName };
   DIA_TR_INF( "DIA_DYNLOAD: OPEN('%s') ...", fileNameWithPath.c_str() );

   m_pModuleHandle = ukernel::dlopen( fileNameWithPath.c_str(), loaderFlags );

   if( nullptr == m_pModuleHandle )
   {
      DIA_TR_ERR( "DIA_DYNLOAD: OPEN FAILED, for %s", fileNameWithPath.c_str() );
      DIA_TR_ERR( "'%s'", ukernel::dlerror() );

      return DIA_E_DYNLOAD_OPEN_FAILED;
   }
   else
   {
      DIA_TR_INF( "DIA_DYNLOAD: OPEN done" );
   }

   m_IsOpen = true;

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult DynamicLoaderModule::close()
{
   DIA_TR_SCOPE();

   if( nullptr == m_pModuleHandle )
   {
      DIA_TR_WRN( "m_pModuleHandle is a nullptr." );

      return DIA_E_DYNLOAD_INVALID_HANDLE;
   }

   // check if the module is open right now
   if( !m_IsOpen )
   {
      DIA_TR_INF( "Nothing is open ... so we can't close anything." );

      return DIA_SUCCESS;
   }

   DIA_TR_INF( "Closing dynamic library ('%s') ...", getName() );

   if( 0 == ukernel::dlclose( m_pModuleHandle ) )
   {
      m_pModuleHandle = nullptr;
      DIA_TR_INF( "closed!" );
   }
   else
   {
      DIA_TR_ERR( "DIA_DYNLOAD: CLOSE FAILED, RETCODE = DIA_E_DYNLOAD_CLOSE_FAILED" );
      DIA_TR_ERR( "'%s')", ukernel::dlerror() );

      return DIA_E_DYNLOAD_CLOSE_FAILED;
   }

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

void* DynamicLoaderModule::loadSymbol( char const* f_SymbolName )
{
   DIA_TR_SCOPE();

   if( nullptr == m_pModuleHandle )
   {
      DIA_TR_WRN( "m_pModuleHandle is a nullptr." );

      return nullptr; // DIA_E_DYNLOAD_INVALID_HANDLE;
   }

   DIA_TR_INF( "DIA_DYNLOAD: LOADING SYMBOL ('%s') ...", f_SymbolName );

   void* pSymbol { ukernel::dlsym( m_pModuleHandle, f_SymbolName ) };

   if( nullptr == pSymbol )
   {
      DIA_TR_ERR( "DIA_DYNLOAD: LOADING FAILED !" );
      DIA_TR_ERR( "'%s')", ukernel::dlerror() );

      return nullptr;
   }

   return pSymbol;
}

} // namespace dynamic_loader

} // namespace dia
