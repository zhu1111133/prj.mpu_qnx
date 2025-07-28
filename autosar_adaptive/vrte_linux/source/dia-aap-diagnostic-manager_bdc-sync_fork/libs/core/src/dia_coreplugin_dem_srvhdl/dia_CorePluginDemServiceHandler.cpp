/*!
 * \file
 *
 * \brief      Core Plugin: Service Handlers DEM
 *
 * \details    Core Plugin: Service Handlers DEM
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_srvhdl
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_CorePluginDemServiceHandler.h"
#include <dia_ContextManager.h>

namespace dia {

namespace dem_srvhdl {

// ----------------------------------------------------------------------------------------------------------------- //

CorePluginDemServiceHandler::CorePluginDemServiceHandler()
   : ukernel::Object(),
     Plugin( "dia_coreplugin_dem_srvhdl" )
{
}

// ----------------------------------------------------------------------------------------------------------------- //

CorePluginDemServiceHandler::~CorePluginDemServiceHandler()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult CorePluginDemServiceHandler::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult CorePluginDemServiceHandler::shutdown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult CorePluginDemServiceHandler::factoryMethodInstall( UID f_uid )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (install) with uid %u", getName(), f_uid );

   DIA_TR_INF( "Creating and Installing Generic Service Handlers !!" );

   //   mpSecurityMgr = getInstanceOfSecurityManager();
   //   if ( !mpSecurityMgr )
   //   {
   //      DIA_TR_ERR("SecurityManager Creation Failed !!");
   //      return DIA_FAILED;
   //   }

   //   mpPropMgr->loadProperties(aCommonPropData, (uint16_t)dia::getCommonPropDataSize());
   //
   //   DIA_TR_LAMBDA_INF("Creating and Installing PropertyBagRAM !!");
   //
   //   mpPropMgr->addPropertyBag(new PropertyBagRAM);

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace dem_srvhdl

} // namespace dia
