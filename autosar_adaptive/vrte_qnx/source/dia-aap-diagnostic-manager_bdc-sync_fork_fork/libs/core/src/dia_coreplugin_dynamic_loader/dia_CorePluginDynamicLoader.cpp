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
// project headers
#include "dia_CorePluginDynamicLoader.h"

#include <dia_ContextManager.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace dynamic_loader {

CorePluginDynamicLoader::CorePluginDynamicLoader( std::string const f_name )
   : ukernel::Object(),
     ukernel::Plugin( f_name )
{
   DIA_TR_SCOPE();
}

// ------------------------------------------------------------------------------------------------

CorePluginDynamicLoader::~CorePluginDynamicLoader() noexcept
{
}

// ------------------------------------------------------------------------------------------------

tDiaResult CorePluginDynamicLoader::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult CorePluginDynamicLoader::shutdown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult CorePluginDynamicLoader::factoryMethodInstall( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (install) with ctxtId 0x%08X", getName(), f_ctxtId );

   // overall return code
   tDiaResult retCode { DIA_SUCCESS };

   // get Singleton of Dynamic Loader Manager
   m_pDynamicLoaderMgr = getInstanceOfDynamicLoaderManager();

   if( nullptr == m_pDynamicLoaderMgr )
   {
      DIA_TR_WRN( "Calling getInstanceOfDynamicLoaderManager failed!" );
      retCode = DIA_E_INVALID_POINTER;
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

tDiaResult CorePluginDynamicLoader::factoryMethodDeinstall( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (deinstall) with ctxtId 0x%08X", getName(), f_ctxtId );

   // remove Dynamic Load Manager
   releaseInstanceOfDynamicLoaderManager();
   m_pDynamicLoaderMgr = nullptr;

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

} // namespace dynamic_loader

} // namespace dia
