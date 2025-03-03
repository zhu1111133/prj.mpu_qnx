//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef DIA_DYN_VRTEPLUGIN_EXTENDED_UDSSERVICES_H_INCLUDED
#define DIA_DYN_VRTEPLUGIN_EXTENDED_UDSSERVICES_H_INCLUDED


#include <dia_core.h>
#include <dia_PluginManifest.h>

// header of the Plugin which shall be loaded
#include <src/dia_VrtePluginExtendedUdsServices.h>


namespace dia {

namespace vrteplugin {

namespace extended {

namespace udsservices {

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

//! This method will be used for handling the init of this plugin during loading
//!
//! \attention The name of this entry function MUST be unique
//!
//! \return pointer to the manifest of this plugin
std::shared_ptr<dia::ukernel::PluginEntryObject> dia_vrteplugin_extended_udsservices_makeEntryObject();

//! This method will provide configuration information to the plugin loader
//!
//! \attention The name of this entry function MUST be unique
//!
//! \return pointer to the configuration of this plugin
std::shared_ptr<dia::ukernel::PluginManifest> dia_vrteplugin_extended_udsservices_makeManifest();

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

//! Wrapper used for automation registration of the Plugin
class Dyn_Plugin
{
public:
   //! Constructor
   //! Will register this plugin <b>during library loading</b> into global maps handled by our dia::ukernel
   Dyn_Plugin();

   virtual ~Dyn_Plugin();
};

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

} // namespace udsservices

} // namespace extended

} // namespace vrteplugin

} // namespace dia


#endif // DIA_DYN_VRTEPLUGIN_EXTENDED_UDSSERVICES_H_INCLUDED
