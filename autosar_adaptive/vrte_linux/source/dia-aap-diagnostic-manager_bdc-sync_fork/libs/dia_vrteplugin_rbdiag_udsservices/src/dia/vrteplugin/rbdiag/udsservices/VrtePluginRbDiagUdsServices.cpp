/*!
 * \file       VrtePluginRbDiagUdsServices.cpp
 *
 * \brief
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

// project headers
#include "VrtePluginRbDiagUdsServices.h"

// 3rd library headers
#include <dia_ConfigurationManager.h>
#include <dia_ContextManager.h>
#include <dia/vrteplugin/rbdiag/udsservices/AraComUdsServiceFactory.h>

// C++ standard library headers
namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

VrtePluginRbDiagUdsServices::VrtePluginRbDiagUdsServices()
   : ukernel::Object(),
     ukernel::Plugin( "dia_vrteplugin_rbdiag_udsservices" )
{
}

VrtePluginRbDiagUdsServices::~VrtePluginRbDiagUdsServices()
{
}

tDiaResult VrtePluginRbDiagUdsServices::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult VrtePluginRbDiagUdsServices::shutdown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult VrtePluginRbDiagUdsServices::factoryMethodInstall( UID f_uid )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (install) with uid %u", getName(), f_uid );

   tDiaResult result                = DIA_FAILED;
   const auto configuration_manager = ukernel::getInstanceOfConfigurationManager();

   if( nullptr != configuration_manager )
   {
      AraComUdsServiceFactory service_factory;
      result = serviceCreator.createServices( *configuration_manager, service_factory );
   }
   else
   {
      DIA_TR_ERR( "VrtePluginRbDiagUdsServices::install::Nullptr Exception." );
   }

   return result;
}

tDiaResult VrtePluginRbDiagUdsServices::factoryMethodActivate( UID f_uid )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (activate) with uid %u", getName(), f_uid );
   serviceCreator.activateServices();

   return DIA_SUCCESS;
}

tDiaResult VrtePluginRbDiagUdsServices::factoryMethodDeactivate( UID f_uid )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (deactivate) with uid %u", getName(), f_uid );

   serviceCreator.deactivateServices();

   return DIA_SUCCESS;
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
