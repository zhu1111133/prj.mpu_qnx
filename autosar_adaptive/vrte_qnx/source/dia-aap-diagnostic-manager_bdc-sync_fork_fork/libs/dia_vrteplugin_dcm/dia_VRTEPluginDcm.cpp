//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "dia_VRTEPluginDcm.h"


namespace dia {

VrtePluginDcm::VrtePluginDcm( void )
   : ukernel::Object(),
     ukernel::Plugin( "VrtePluginDcm" )
{
}

VrtePluginDcm::~VrtePluginDcm( void )
{
}

tDiaResult VrtePluginDcm::setup( void )
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult VrtePluginDcm::shutdown( void )
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

} // namespace dia
