/*!
 * \file
 *
 * \brief      Security Plugin Base Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */

// project headers
#include "dia_CorePluginSecurity.h"
#include "dia_ISecurityManager.h"
#include <dia_InterfaceManager.h>
#include <dia_IValidationResultListener.h>
#include <dia_ContextManager.h>

// 3rd library headers

// C++ standard library headers
namespace dia {

namespace security {

CorePluginSecurity::CorePluginSecurity()
   : ukernel::Object(),
     Plugin( "CorePluginSecurity" )
{
}

CorePluginSecurity::~CorePluginSecurity()
{
}

tDiaResult CorePluginSecurity::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult CorePluginSecurity::shutdown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginSecurity::factoryMethodInstall( UID f_uid )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (install) with uid %u", getName(), f_uid );

   DIA_TR_INF( "Creating and Installing SecurityManager !!" );

   mpSecurityMgr = getInstanceOfSecurityManager();

   // we have to assignInterfaceAndNotifier during Installation process to ensure other Plugins can use it during activation.
   tDiaResult retCode = DIA_E_INVALID_POINTER;

   if( nullptr == mpSecurityMgr )
   {
      DIA_TR_ERR( "getInstanceOfSecurityManager() failed !!" );
   }
   else
   {
      retCode = ukernel::assignInterfaceAndNotifier<ISecurityManager, ISecurityManagerListener, ISecurityManagerNotifier>( mpSecurityMgr );

      if( DIA_SUCCESS != retCode )
      {
         DIA_TR_WRN(
            "assignInterfaceAndNotifier<ISecurityManager, ISecurityManagerListener, ISecurityManagerNotifier>( mpSecurityMgr ) failed. " );
      }

      tDiaResult const resultValidationListener {
         ukernel::assignInterfaceAndNotifier<ISecurityManager, dia::engine::IValidationResultListener, dia::engine::IValidationResultNotifier>( mpSecurityMgr )
      };

      if( DIA_SUCCESS != resultValidationListener )
      {
         DIA_TR_WRN(
            "assignInterfaceAndNotifier<ISecurityManager, IValidationResultListener, IValidationResultNotifier> (mpSecurityMgr) failed. (%u)",
            resultValidationListener );
         retCode = resultValidationListener;
      }
   }

   //   mpPropMgr->loadProperties(aCommonPropData, (uint16_t)dia::getCommonPropDataSize());
   //
   //   DIA_TR_INF("Creating and Installing PropertyBagRAM !!");
   //
   //   mpPropMgr->addPropertyBag(new PropertyBagRAM);

   return retCode;
}

tDiaResult CorePluginSecurity::factoryMethodDeinstall( UID f_uid )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (deinstall) with uid %u", getName(), f_uid );

   // remove Security Manager
   releaseInstanceOfSecurityManager();
   mpSecurityMgr = nullptr;

   return DIA_SUCCESS;
}

} // namespace security

} // namespace dia
