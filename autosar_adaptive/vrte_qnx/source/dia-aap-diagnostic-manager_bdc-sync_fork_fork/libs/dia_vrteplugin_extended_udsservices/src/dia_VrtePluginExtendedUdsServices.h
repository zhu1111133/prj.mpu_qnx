//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef DIA_VRTEPLUGIN_EXTENDED_UDSSERVICES_PLUGIN_H_
#define DIA_VRTEPLUGIN_EXTENDED_UDSSERVICES_PLUGIN_H_

#include <dia_Plugin.h>
#include <src/dia_TesterPresentListener.h>

namespace dia {

namespace vrteplugin {

namespace extended {

namespace udsservices {

class VrtePluginExtendedUdsServices
   : public ukernel::Plugin
{
public:
   VrtePluginExtendedUdsServices();

   ~VrtePluginExtendedUdsServices() override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;

protected:
   dia::vrteplugin::extended::udsservices::TesterPresentListener mObjTesterPresentListener;
   tDiaResult factoryMethodInstall( UID f_uid ) override;
   tDiaResult factoryMethodDeinstall( UID f_uid ) override;
};

} // namespace udsservices

} // namespace extended

} // namespace vrteplugin

}    // namespace dia

#endif // DIA_VRTEPLUGIN_EXTENDED_UDSSERVICES_PLUGIN_H_
