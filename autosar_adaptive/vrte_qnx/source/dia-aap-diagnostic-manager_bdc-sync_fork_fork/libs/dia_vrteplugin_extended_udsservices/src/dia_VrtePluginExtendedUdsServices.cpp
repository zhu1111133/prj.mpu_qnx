//! @copyright 2024 ETAS GmbH. All rights reserved.

// project headers
#include "dia_VrtePluginExtendedUdsServices.h"

// C++ standard library headers
namespace dia {

namespace vrteplugin {

namespace extended {

namespace udsservices {

VrtePluginExtendedUdsServices::VrtePluginExtendedUdsServices()
   : ukernel::Object(),
     ukernel::Plugin( "dia_vrteplugin_extended_udsservices" )
{
}

VrtePluginExtendedUdsServices::~VrtePluginExtendedUdsServices()
{
}

tDiaResult VrtePluginExtendedUdsServices::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult VrtePluginExtendedUdsServices::shutdown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult VrtePluginExtendedUdsServices::factoryMethodInstall( UID f_uid )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (install) with uid %u", getName(), f_uid );
   tDiaResult result = DIA_SUCCESS;

   mObjTesterPresentListener.initializeAndRegisterInterface();

   return result;
}

tDiaResult VrtePluginExtendedUdsServices::factoryMethodDeinstall( UID f_uid )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "%s factory method (deinstall) with uid %u", getName(), f_uid );

   mObjTesterPresentListener.deInitializeAndDeRegisterInterface();

   return DIA_SUCCESS;
}

} // namespace udsservices

} // namespace extended

} // namespace vrteplugin

} // namespace dia
