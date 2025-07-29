/*!
 * \file
 *
 * \brief      ECU Reset Base Class
 *
 * \details    ECU Reset Base Class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

// project headers
#include "dia_CorePluginEcuReset.h"
#include "dia_IEcuResetManager.h"
#include <dia_InterfaceManager.h>
#include <dia_ContextManager.h>

// 3rd library headers

// C++ standard library headers
namespace dia {

namespace ecureset {

CorePluginEcuReset::CorePluginEcuReset()
   : ukernel::Object(),
     Plugin( "CorePluginEcuReset" )
{
}

CorePluginEcuReset::~CorePluginEcuReset()
{
}

tDiaResult CorePluginEcuReset::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult CorePluginEcuReset::shutdown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginEcuReset::factoryMethodInstall( UID f_uid )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (install) with uid %u", getName(), f_uid );

   // overall return code
   tDiaResult retCode = DIA_SUCCESS;

   mpResetMgr = getInstanceOfEcuResetManager();

   if( nullptr == mpResetMgr )
   {
      DIA_TR_WRN( "Calling getInstanceOfEcuResetManager failed!" );
      retCode = DIA_E_INVALID_POINTER;
   }

   return retCode;
}

tDiaResult CorePluginEcuReset::factoryMethodDeinstall( UID f_uid )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (deinstall) with uid %u", getName(), f_uid );

   // remove ECU Reset Manager
   releaseInstanceOfEcuResetManager();
   mpResetMgr = nullptr;

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginEcuReset::factoryMethodActivate( UID f_uid )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (activate) with uid %u", getName(), f_uid );

   tDiaResult const resultOpMgr = ukernel::assignInterfaceAndNotifier<IEcuResetManager, IEcuResetListener, IEcuResetNotifier>( mpResetMgr );

   if( DIA_SUCCESS != resultOpMgr )
   {
      DIA_TR_WRN( "assignInterfaceAndNotifier<IEcuResetManager,IEcuResetListener,IEcuResetNotifier> (mpResetMgr) failed. (%u)", resultOpMgr );
   }

   return resultOpMgr;
}

} // namespace ecureset

} // namespace dia
