/*!
 * \file
 *
 * \brief      Routines Base Class
 *
 * \details    Routines Base Class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines
 *
 * \copyright  (c) 2018-2020 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <dia_RoutineCtrlManager.h>
#include "dia_CorePluginRoutines.h"
#include <dia_InterfaceManager.h>
#include <dia_ContextManager.h>

// 3rd library headers

// C++ standard library headers

namespace dia {

namespace routines {

CorePluginRoutines::CorePluginRoutines( std::string const f_name )
   : ukernel::Object(),
     ukernel::Plugin( f_name ),
     mpRoutineMgr( nullptr )
{
}

CorePluginRoutines::~CorePluginRoutines()
{
}

tDiaResult CorePluginRoutines::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult CorePluginRoutines::shutdown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginRoutines::factoryMethodInstall( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (install) with ctxtId 0x%08X", getName(), f_ctxtId );

   DIA_TR_INF( "Creating and Installing RoutineControlManager !!" );

   mpRoutineMgr = getInstanceOfRoutineControlManager();

   if( nullptr == mpRoutineMgr )
   {
      DIA_TR_ERR( "RoutineControlManager Creation Failed !!" );

      return DIA_FAILED;
   }

   //   mpPropMgr->loadProperties(aCommonPropData, (uint16_t)getCommonPropDataSize());
   //
   //   DIA_TR_INF("Creating and Installing PropertyBagRAM !!");
   //
   //   mpPropMgr->addPropertyBag(new PropertyBagRAM);

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult CorePluginRoutines::factoryMethodActivate( UID f_ctxtId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "%s factory method (activate) with ctxtId 0x%08X", getName(), f_ctxtId );

   tDiaResult retCode { DIA_E_INVALID_POINTER };

   ukernel::InterfaceManager* pIFManager = ukernel::getInstanceOfInterfaceManager();

   if( ( nullptr != mpRoutineMgr ) && ( nullptr != pIFManager ) )
   {
      retCode = pIFManager->setInterface<IRoutineControl>( mpRoutineMgr ); // set interface for Routine control

      if( DIA_SUCCESS != retCode )
      {
         DIA_TR_WRN( "setInterface<IRoutineControl>(mpRoutineMgr) failed. (%u)", retCode );
      }
      else
      {
         retCode = ukernel::assignNotifier<IRoutineControlListener, IRoutineControlNotifier>();

         if( DIA_SUCCESS != retCode )
         {
            DIA_TR_WRN( "assignNotifier<IRoutineControlListener, IRoutineControlNotifier>() failed. (%u)", retCode );
         }
      }
   }
   else
   {
      DIA_TR_WRN( "NullPtr  mpRoutineMgr or pIFManager" );
   }

   return retCode;
}

} // namespace routines

} // namespace dia
