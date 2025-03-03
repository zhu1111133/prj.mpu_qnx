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

#ifndef DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_PLUGIN_H_
#define DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_PLUGIN_H_

#include <dia_Plugin.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class VrtePluginRbDiagUdsServices
   : public ukernel::Plugin
{
public:
   VrtePluginRbDiagUdsServices()
      : ukernel::Plugin( "dia_vrteplugin_rbdiag_udsservices" )
   {
   };
   ~VrtePluginRbDiagUdsServices() override
   {
   }

   tDiaResult setup() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult setupPlugin() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult shutdown() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult shutdownPlugin() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult install() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult installPlugin() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult deinstall() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult deinstallPlugin() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult activate() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult activatePlugin() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult deactivate() override
   {
      return DIA_SUCCESS;
   }

   tDiaResult deactivatePlugin() override
   {
      return DIA_SUCCESS;
   }
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
