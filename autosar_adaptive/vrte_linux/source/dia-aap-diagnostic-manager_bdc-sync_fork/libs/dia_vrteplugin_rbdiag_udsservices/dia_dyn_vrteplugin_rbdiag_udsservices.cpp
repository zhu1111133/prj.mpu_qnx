/*!
 * \brief      Dynamic Plugin Entry Wrapper -- Dynamic Loader Base Wrapper
 *
 * \details    Dynamic Plugin Entry Wrapper -- Dynamic Loader Base Wrapper
 *
 * \copyright  (c) 2020 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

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

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

std::shared_ptr<dia::ukernel::PluginEntryObject> g_LibdiaggExtensionsPluginEntryObjPtr = nullptr;
std::shared_ptr<dia::ukernel::PluginManifest>    g_LibdiaggExtensionsPluginManifestPtr = nullptr;

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

std::shared_ptr<dia::ukernel::PluginManifest> dia_vrteplugin_rbdiag_udsservices_makeManifest()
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

std::shared_ptr<dia::ukernel::PluginEntryObject> dia_vrteplugin_rbdiag_udsservices_makeEntryObject()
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
         DIA_TR_INF( "dia::vrteplugin::rbdiag::udsservices::g_LibdiaggExtensionsPluginEntryObjPtr created." );
         g_LibdiaggExtensionsPluginEntryObjPtr->m_pPlugin = std::make_unique<dia::vrteplugin::rbdiag::udsservices::VrtePluginRbDiagUdsServices>();
      }
   }
   else
   {
      DIA_TR_WRN( "dia::vrteplugin::rbdiag::udsservices::g_LibdiaggExtensionsPluginEntryObjPtr is not a nullptr!" );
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
      p_PluginMgr->registerPlugin( g_PluginName, dia_vrteplugin_rbdiag_udsservices_makeManifest, dia_vrteplugin_rbdiag_udsservices_makeEntryObject );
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

}

}

}

}    // end namespace dia::vrteplugin::rbdiag::udsservices
