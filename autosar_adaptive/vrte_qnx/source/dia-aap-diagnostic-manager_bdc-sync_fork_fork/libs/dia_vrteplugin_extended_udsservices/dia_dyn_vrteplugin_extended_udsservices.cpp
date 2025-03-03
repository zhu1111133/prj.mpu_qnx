//! @copyright 2024 ETAS GmbH. All rights reserved.

#include "dia_dyn_vrteplugin_extended_udsservices.h"

// PluginManager to get access to PluginManager
#include <dia_PluginManager.h>

namespace dia {

namespace vrteplugin {

namespace extended {

namespace udsservices {

//! This object is only used for automated registration of this plugin. Inside the constructor of this object we
//! will add this plugin into the global factory array (configuration and manifest handler)
Dyn_Plugin o_Proxy;

//! Name of the Library which will be registered during loading this library if we link this library or for DynamicLoader-Plugin
//! \attention The name of the Plugin MUST be unique
constexpr char g_PluginName[] { "dia_vrteplugin_extended_udsservices" };
//! Filename of the Library
constexpr char g_LibdiaggExtensionsName[] { "librb-dm-extended-udsservices-vrte.so" };

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

std::shared_ptr<dia::ukernel::PluginEntryObject> g_LibdiaggExtensionsPluginEntryObjPtr = nullptr;
std::shared_ptr<dia::ukernel::PluginManifest>    g_LibdiaggExtensionsPluginManifestPtr = nullptr;

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

std::shared_ptr<dia::ukernel::PluginManifest> dia_vrteplugin_extended_udsservices_makeManifest()
{
   DIA_TR_SCOPE();

   if( nullptr == g_LibdiaggExtensionsPluginManifestPtr )
   {
      std::vector<std::string> const plugin_libName { g_LibdiaggExtensionsName };
      std::string const              plugin_version = "0.0.1";

      g_LibdiaggExtensionsPluginManifestPtr =
         std::make_shared<dia::ukernel::PluginManifest>( g_PluginName, plugin_libName, plugin_version );

      if( nullptr != g_LibdiaggExtensionsPluginManifestPtr )
      {
         // here we can modify ManifestPtr and add values
      }
   }
   else
   {
      DIA_TR_WRN( "g_LibdiaggExtensionsPluginManifestPtr is not a nullptr!" );
   }

   return g_LibdiaggExtensionsPluginManifestPtr;
}

// -------------------------------------------------------------------------------------------------------------------------------------------- //

std::shared_ptr<dia::ukernel::PluginEntryObject> dia_vrteplugin_extended_udsservices_makeEntryObject()
{
   DIA_TR_SCOPE();

   if( nullptr == g_LibdiaggExtensionsPluginEntryObjPtr )
   {
      g_LibdiaggExtensionsPluginEntryObjPtr = std::make_shared<dia::ukernel::PluginEntryObject>( g_LibdiaggExtensionsName );

      if( nullptr == g_LibdiaggExtensionsPluginEntryObjPtr )
      {
         DIA_TR_WRN( "std::make_shared failed for gLibdiaggExtensionsConfigurationPtr!" );
      }
      else
      {
         DIA_TR_INF( "dia::vrteplugin::extended::udsservices::g_LibdiaggExtensionsPluginEntryObjPtr created." );
         g_LibdiaggExtensionsPluginEntryObjPtr->m_pPlugin = std::make_unique<dia::vrteplugin::extended::udsservices::VrtePluginExtendedUdsServices>();
      }
   }
   else
   {
      DIA_TR_WRN( "dia::vrteplugin::extended::udsservices::g_LibdiaggExtensionsPluginEntryObjPtr is not a nullptr!" );
   }

   return g_LibdiaggExtensionsPluginEntryObjPtr;
}

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

Dyn_Plugin::Dyn_Plugin()
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "g_PluginName: %s ", g_PluginName );

   dia::ukernel::PluginManager* p_PluginMgr { dia::ukernel::getInstanceOfPluginManager() };

   if( nullptr != p_PluginMgr )
   {
      // register manifest function for this Plugin during loading this library
      //   we add this Plugin into the global manifest std::map handled by ukernel
      p_PluginMgr->registerPlugin( g_PluginName, dia_vrteplugin_extended_udsservices_makeManifest, dia_vrteplugin_extended_udsservices_makeEntryObject );
   }
   else
   {
      DIA_TR_WRN( "dia::ukernel::getInstanceOfPluginManager() returned a nullptr." );
   }
}

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

Dyn_Plugin::~Dyn_Plugin() noexcept
{
}

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

DIA_IMPL_TRACE_CONTEXT( "udsservices" );

} // namespace udsservices

DIA_IMPL_TRACE_CONTEXT( "extended" );

} // namespace extended

DIA_IMPL_TRACE_CONTEXT( "vrteplugin" );

} // namespace vrteplugin

} // namespace dia
