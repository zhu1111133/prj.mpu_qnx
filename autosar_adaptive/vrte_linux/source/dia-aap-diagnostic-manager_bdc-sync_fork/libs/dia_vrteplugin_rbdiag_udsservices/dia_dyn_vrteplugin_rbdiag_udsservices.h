/*!
 * \brief   VRTE plugin that forwards UDS requests to applications using the
 *          rb-diag library
 *
 * \details
 *
 * \copyright  (c) 2020 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef DIA_DYN_VRTEPLUGIN_RBDIAG_UDSSERVICES_H_INCLUDED
#define DIA_DYN_VRTEPLUGIN_RBDIAG_UDSSERVICES_H_INCLUDED

#include <dia_core.h>
#include <dia_PluginManifest.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

//! This method will be used for handling the init of this plugin during loading
//!
//! \attention The name of this entry function MUST be unique
//!
//! \return pointer to the manifest of this plugin
std::shared_ptr<dia::ukernel::PluginEntryObject> dia_vrteplugin_rbdiag_udsservices_makeEntryObject();

//! This method will provide configuration information to the plugin loader
//!
//! \attention The name of this entry function MUST be unique
//!
//! \return pointer to the configuration of this plugin
std::shared_ptr<dia::ukernel::PluginManifest> dia_vrteplugin_rbdiag_udsservices_makeManifest();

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

}

}

}

}    // end namespace dia::vrteplugin::rbdiag::udsservices

#endif // DIA_DYN_VRTEPLUGIN_RBDIAG_UDSSERVICES_H_INCLUDED
