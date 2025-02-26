//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "dia_dyn_vrteplugin_rbdiag_udsservices.h"

// header of the Plugin which shall be loaded
#include <dia/vrteplugin/rbdiag/udsservices/VrtePluginRbDiagUdsServices.h>

// PluginManager to get access to PluginManager
#include <dia_PluginManager.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

//! This object is only used for automated registration of this plugin. Inside the constructor of this object we
//! will add this plugin into the global factory array (configuration and manifest handler)
Dyn_Plugin o_Proxy;

//! Name of the Library which will be registered during loading this library if we link this library or for DynamicLoader-Plugin
//! \attention The name of the Plugin MUST be unique
constexpr char g_PluginName[] { "dia_vrteplugin_rbdiag_udsservices" };
//! Filename of the Library
constexpr char g_LibdiaggExtensionsName[] { "librb-dm-rbdiag-udsservices-vrte.so" };

std::shared_ptr<dia::ukernel::PluginEntryObject> g_LibdiaggExtensionsPluginEntryObjPtr = nullptr;
std::shared_ptr<dia::ukernel::PluginManifest>    g_LibdiaggExtensionsPluginManifestPtr = nullptr;

std::shared_ptr<dia::ukernel::PluginManifest> dia_vrteplugin_rbdiag_udsservices_makeManifest()
{
   DIA_TR_SCOPE();

   if( nullptr == g_LibdiaggExtensionsPluginManifestPtr )
   {
      std::vector<std::string> const plugin_libName { g_LibdiaggExtensionsName };
      std::string const              plugin_version { "0.0.1" };
      std::vector<std::string> const plugin_dependencies { "dia_coreplugin_engine" };

      g_LibdiaggExtensionsPluginManifestPtr = std::make_shared<dia::ukernel::PluginManifest>( g_PluginName, plugin_libName, plugin_version, plugin_dependencies );
   }
   else
   {
      DIA_TR_WRN( "dia::vrteplugin::rbdiag::udsservices::g_LibdiaggExtensionsPluginManifestPtr is not a nullptr!" );
   }

   return g_LibdiaggExtensionsPluginManifestPtr;
}

std::shared_ptr<dia::ukernel::PluginEntryObject> dia_vrteplugin_rbdiag_udsservices_makeEntryObject()
{
   DIA_TR_SCOPE();

   if( nullptr == g_LibdiaggExtensionsPluginEntryObjPtr )
   {
      g_LibdiaggExtensionsPluginEntryObjPtr = std::make_shared<dia::ukernel::PluginEntryObject>( g_LibdiaggExtensionsName );
      DIA_TR_INF( "dia::vrteplugin::rbdiag::udsservices::g_LibdiaggExtensionsPluginEntryObjPtr created." );
      g_LibdiaggExtensionsPluginEntryObjPtr->m_pPlugin = std::make_unique<dia::vrteplugin::rbdiag::udsservices::VrtePluginRbDiagUdsServices>();
   }
   else
   {
      DIA_TR_WRN( "dia::vrteplugin::rbdiag::udsservices::g_LibdiaggExtensionsPluginEntryObjPtr is not a nullptr!" );
   }

   return g_LibdiaggExtensionsPluginEntryObjPtr;
}

Dyn_Plugin::Dyn_Plugin()
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "g_PluginName: %s ", g_PluginName );

   dia::ukernel::PluginManager* p_PluginMgr { dia::ukernel::getInstanceOfPluginManager() };

   if( nullptr != p_PluginMgr )
   {
      // register manifest function for this Plugin during loading this library
      //   we add this Plugin into the global manifest std::map handled by ukernel
      p_PluginMgr->registerPlugin( g_PluginName, dia_vrteplugin_rbdiag_udsservices_makeManifest, dia_vrteplugin_rbdiag_udsservices_makeEntryObject );
   }
   else
   {
      DIA_TR_WRN( "dia::ukernel::getInstanceOfPluginManager() returned a nullptr." );
   }
}

Dyn_Plugin::~Dyn_Plugin() noexcept = default;

// implementation of the plugin specific function getTraceContext used to retrieve the context id derived from the namespace name,
DIA_IMPL_TRACE_CONTEXT( "udsservices" )

namespace authentication {

DIA_IMPL_TRACE_CONTEXT( "authentication" )

} // namespace authentication

} // namespace udsservices

// implementation of the plugin specific function getTraceContext used to retrieve the context id derived from the namespace name,
DIA_IMPL_TRACE_CONTEXT( "rbdiag" )

} // namespace rbdiag

// implementation of the plugin specific function getTraceContext used to retrieve the context id derived from the namespace name,
DIA_IMPL_TRACE_CONTEXT( "vrteplugin" )

} // namespace vrteplugin

} // namespace dia
