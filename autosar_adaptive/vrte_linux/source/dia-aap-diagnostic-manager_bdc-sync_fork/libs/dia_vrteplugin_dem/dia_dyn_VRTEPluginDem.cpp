/*!
 * \file
 *
 * \brief      Dynamic Plugin Entry Wrapper -- VRTE Plugin DEM Base Wrapper
 *
 * \details    Dynamic Plugin Entry Wrapper -- VRTE Plugin DEM Base Wrapper
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dynamic_loader
 *
 * \copyright  (c) 2020 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#include "dia_dyn_VRTEPluginDem.h"
// header of the Plugin which shall be loaded
#include <dia_VRTEPluginDem.h>

// PluginManager to get access to global variables
#include <dia_PluginManager.h>

namespace dia {

//! This object is only used for automated registration of this plugin. Inside the constructor of this object we
//! will add this plugin into the global factory array (entryObject and manifest handler)
Dyn_Plugin_VRTE_DEM o_Proxy_DEM;

//! Name of the Library which will be registered during loading this library if we link this library or for DynamicLoader-Plugin
//! \attention The name of the Plugin MUST be unique
constexpr char g_PluginName[] { "VrtePluginDem" };

//! Filenames of the Library
constexpr char g_LibDiagExtensionsName[] { "librb-dm-dem-vrte.so" };

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

std::shared_ptr<dia::ukernel::PluginEntryObject> g_LibDiagExtensionsPluginEntryObjPtr { nullptr };
std::shared_ptr<dia::ukernel::PluginManifest>    g_LibDiagExtensionsPluginManifestPtr { nullptr };

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

std::shared_ptr<dia::ukernel::PluginManifest> dia_vrteplugin_dem_makeManifest()
{
   DIA_TR_SCOPE();

   if( nullptr == dia::g_LibDiagExtensionsPluginManifestPtr )
   {
      std::vector<std::string> const plugin_libName { dia::g_LibDiagExtensionsName };
      std::string const              plugin_version { "0.0.1" };
      std::vector<std::string> const plugin_dependencies { "dia_coreplugin_dem_base" };

      // create Manifest for Plugin
      dia::g_LibDiagExtensionsPluginManifestPtr =
         std::make_shared<dia::ukernel::PluginManifest>( dia::g_PluginName, plugin_libName, plugin_version, plugin_dependencies );

      if( nullptr != dia::g_LibDiagExtensionsPluginManifestPtr )
      {
         // dia::g_LibDiagExtensionsPluginManifestPtr->key = 12;
      }
   }
   else
   {
      DIA_TR_WRN( "dia::g_LibDiagExtensionsPluginManifestPtr is not a nullptr!" );
   }

   return dia::g_LibDiagExtensionsPluginManifestPtr;
}

// -------------------------------------------------------------------------------------------------------------------------------------------- //

std::shared_ptr<dia::ukernel::PluginEntryObject> dia_vrteplugin_dem_makeEntryObject()
{
   DIA_TR_SCOPE();

   if( nullptr == dia::g_LibDiagExtensionsPluginEntryObjPtr )
   {
      dia::g_LibDiagExtensionsPluginEntryObjPtr = std::make_shared<dia::ukernel::PluginEntryObject>( dia::g_LibDiagExtensionsName );

      if( nullptr == dia::g_LibDiagExtensionsPluginEntryObjPtr )
      {
         DIA_TR_WRN( "std::make_shared failed for dia::g_LibDiagExtensionsPluginEntryObjPtr!" );
      }
      else
      {
         DIA_TR_INF( "dia::g_LibDiagExtensionsPluginEntryObjPtr created." );
         dia::g_LibDiagExtensionsPluginEntryObjPtr->m_pPlugin = std::make_unique<dia::VrtePluginDem>();
      }
   }
   else
   {
      DIA_TR_WRN( "dia::g_LibDiagExtensionsPluginEntryObjPtr is not a nullptr!" );
   }

   return dia::g_LibDiagExtensionsPluginEntryObjPtr;
}

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

Dyn_Plugin_VRTE_DEM::Dyn_Plugin_VRTE_DEM()
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "g_PluginName: %s ", g_PluginName );

   dia::ukernel::PluginManager* p_PluginMgr { dia::ukernel::getInstanceOfPluginManager() };

   if( nullptr != p_PluginMgr )
   {
      // register manifest function for this Plugin during loading this library
      //   we add this Plugin into the global manifest std::map handled by ukernel
      p_PluginMgr->registerPlugin( g_PluginName, dia::dia_vrteplugin_dem_makeManifest, dia::dia_vrteplugin_dem_makeEntryObject );
   }
   else
   {
      DIA_TR_WRN( "dia::ukernel::getInstanceOfPluginManager() returned a nullptr." );
   }
}

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

Dyn_Plugin_VRTE_DEM::~Dyn_Plugin_VRTE_DEM() noexcept
{
}

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

} // namespace dia
