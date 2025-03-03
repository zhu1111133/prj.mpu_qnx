//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef DIA_VRTEPLUGIN_EXTENDED_UDSSERVICES_PLUGIN_H_
#define DIA_VRTEPLUGIN_EXTENDED_UDSSERVICES_PLUGIN_H_

#include <dia_core.h>
#include <dia_Plugin.h>
#include <map>
#include <vector>

namespace dia {

namespace vrteplugin {

namespace extended {

namespace udsservices {

class VrtePluginExtendedUdsServices
   : public ukernel::Plugin
{
public:
   VrtePluginExtendedUdsServices();

   ~VrtePluginExtendedUdsServices() override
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

} // namespace extended

} // namespace vrteplugin

} // namespace dia

#endif /* DIA_VRTEPLUGIN_EXTENDED_UDSSERVICES_PLUGIN_H_ */
