//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_DCM_DIA_VRTEPLUGINDCM_H_INCLUDED
#define LIBS_DIA_VRTEPLUGIN_DCM_DIA_VRTEPLUGINDCM_H_INCLUDED

#include <dia_core.h>
#include <dia_Plugin.h>
namespace dia {

class VrtePluginDcm
   : public ukernel::Plugin
{
public:
   VrtePluginDcm();

   ~VrtePluginDcm() override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;
};

} // namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_DCM_DIA_VRTEPLUGINDCM_H_INCLUDED
