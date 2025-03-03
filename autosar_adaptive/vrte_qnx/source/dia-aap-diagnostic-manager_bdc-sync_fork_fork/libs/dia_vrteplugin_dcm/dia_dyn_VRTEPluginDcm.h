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

#ifndef DIA_VRTEPLUGINDCM_PLUGIN_VRTE_PLUGIN_DCM_DYN_H_INCLUDED
#define DIA_VRTEPLUGINDCM_PLUGIN_VRTE_PLUGIN_DCM_DYN_H_INCLUDED

#include <dia_core.h>
#include <dia_PluginManifest.h>

namespace dia {

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

//! This method can be used for handling the init of this plugin during loading
//!
//! \attention The name of this entry function MUST be unique
//!
//! \return pointer to the entry object of this plugin
std::shared_ptr<ukernel::PluginEntryObject> dia_customplugin_VRTEPluginDCM_makeEntryObject( );

//! This method will provide manifest information to the plugin loader
//!
//! \attention The name of this entry function MUST be unique
//!
//! \return pointer to the manifest of this plugin
std::shared_ptr<ukernel::PluginManifest> dia_customplugin_VRTEPluginDCM_makeManifest( );

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

//! Wrapper used for automation registration of the Plugin
class Dyn_Plugin_VRTEPluginDCM
{
public:
   //! Constructor
   //! Will register this plugin <b>during library loading</b> into global maps handled by our dia::ukernel
   Dyn_Plugin_VRTEPluginDCM( );
   virtual ~Dyn_Plugin_VRTEPluginDCM( ) noexcept;
};


} // namespace dia

#endif // DIA_VRTEPLUGINDCM_PLUGIN_VRTE_PLUGIN_DCM_DYN_H_INCLUDED