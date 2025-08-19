/*!
 * \file
 *
 * \brief      Dynamic Plugin Entry Wrapper -- VRTE DCM plugin Base Wrapper
 *
 * \details    Dynamic Plugin Entry Wrapper -- VRTE DCM plugin Base Wrapper
 *
 * \ingroup    dia_vrteplugin_dcm
 *
 * \copyright  (c) 2020 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#include "dia_dyn_VRTEPluginDcm.h"
// header of the Plugin which shall be loaded
#include <dia_VRTEPluginDcm.h>

// PluginManager to get access to global variables
#include <dia_PluginManager.h>

namespace dia {

//! This object is only used for automated registration of this plugin. Inside the constructor of this object we
//! will add this plugin into the global factory array (entryObject and manifest handler)
Dyn_Plugin_VRTEPluginDCM o_Proxy_DCM;

//! Name of the Library which will be registered during loading this library if we link this library or for DynamicLoader-Plugin
//! \attention The name of the Plugin MUST be unique
constexpr char g_VRTEPluginDcmName[]{ "VRTEPluginDcm" };

//! Filenames of the Library
constexpr char g_LibVRTEPluginDcmName[]{ "librb-dm-dcm-vrte.so" };

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

std::shared_ptr<dia::ukernel::PluginEntryObject> g_LibVRTEPluginDcmEntryObjPtr{ nullptr };
std::shared_ptr<dia::ukernel::PluginManifest>    g_LibVRTEPluginDcmManifestPtr{ nullptr };

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

std::shared_ptr<dia::ukernel::PluginManifest> dia_customplugin_VRTEPluginDCM_makeManifest( )
{
   DIA_TR_SCOPE( );

   if ( nullptr == dia::g_LibVRTEPluginDcmManifestPtr )
   {
      std::vector<std::string> const plugin_libName{ dia::g_LibVRTEPluginDcmName };
      std::string const              plugin_version{ "0.0.1" };
      std::vector<std::string> const plugin_dependencies{};

      // create Manifest for Plugin
      dia::g_LibVRTEPluginDcmManifestPtr =
         std::make_shared<dia::ukernel::PluginManifest>( dia::g_VRTEPluginDcmName, plugin_libName, plugin_version, plugin_dependencies );

      if ( nullptr != dia::g_LibVRTEPluginDcmManifestPtr )
      {
         // dia::g_LibVRTEPluginDcmManifestPtr->key = 12;
      }
   }
   else
   {
      DIA_TR_WRN( "dia::g_LibVRTEPluginDcmManifestPtr is not a nullptr!" );
   }

   return dia::g_LibVRTEPluginDcmManifestPtr;
}

// -------------------------------------------------------------------------------------------------------------------------------------------- //

std::shared_ptr<dia::ukernel::PluginEntryObject> dia_customplugin_VRTEPluginDCM_makeEntryObject( )
{
   DIA_TR_SCOPE( );

   if ( nullptr == dia::g_LibVRTEPluginDcmEntryObjPtr )
   {
      dia::g_LibVRTEPluginDcmEntryObjPtr = std::make_shared<dia::ukernel::PluginEntryObject>( dia::g_LibVRTEPluginDcmName );

      if ( nullptr == dia::g_LibVRTEPluginDcmEntryObjPtr )
      {
         DIA_TR_WRN( "std::make_shared failed for dia::g_LibVRTEPluginDcmEntryObjPtr!" );
      }
      else
      {
         DIA_TR_INF( "dia::g_LibVRTEPluginDcmEntryObjPtr created." );
         dia::g_LibVRTEPluginDcmEntryObjPtr->m_pPlugin = std::make_unique<dia::VrtePluginDcm>( );
      }
   }
   else
   {
      DIA_TR_WRN( "dia::g_LibVRTEPluginDcmEntryObjPtr is not a nullptr!" );
   }

   return dia::g_LibVRTEPluginDcmEntryObjPtr;
}


// ----------------------------------------------------------------------------------------------------------------------------------------------- //

Dyn_Plugin_VRTEPluginDCM::Dyn_Plugin_VRTEPluginDCM( )
{
   DIA_TR_SCOPE( );
   DIA_TR_INF( "g_VRTEPluginDcmName: %s ", g_VRTEPluginDcmName );

   dia::ukernel::PluginManager* p_PluginMgr = dia::ukernel::getInstanceOfPluginManager( );

   if ( nullptr != p_PluginMgr )
   {
      // register manifest function for this Plugin during loading this library
      //   we add this Plugin into the global manifest std::map handled by ukernel
      p_PluginMgr->registerPlugin( g_VRTEPluginDcmName, dia::dia_customplugin_VRTEPluginDCM_makeManifest,
                                   dia::dia_customplugin_VRTEPluginDCM_makeEntryObject );
   }
   else
   {
      DIA_TR_WRN( "dia::ukernel::getInstanceOfPluginManager() returned a nullptr." );
   }
}

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

Dyn_Plugin_VRTEPluginDCM::~Dyn_Plugin_VRTEPluginDCM( ) noexcept
{
}

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

} // namespace dia
