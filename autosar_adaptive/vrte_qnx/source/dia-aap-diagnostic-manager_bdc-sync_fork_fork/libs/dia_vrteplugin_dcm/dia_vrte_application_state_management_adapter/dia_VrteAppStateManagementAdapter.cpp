/*!
 * \file
 *
 * \brief      VRTE ApplicationStateManaegement - Adapter
 *
 * \details    VRTE ApplicationStateManaegement - Adapter
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreadapter_app_state_management
 *
 * \copyright  (c) 2021 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#include "dia_VrteAppStateManagementAdapter.h"
#include <dia_ApplicationStateManagementAdapterVRTE.h>
#include <dia_MicroCore.h>

namespace dia {

dia_VrteAppStateManagementAdapter::dia_VrteAppStateManagementAdapter()
   : ukernel::Object(),
     Adapter( "dia_VrteAppStateMangementAdapter" )
{
   DIA_TR_SCOPE();
}

tDiaResult dia_VrteAppStateManagementAdapter::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult dia_VrteAppStateManagementAdapter::shutdown()
{
   return DIA_SUCCESS;
}

tDiaResult dia_VrteAppStateManagementAdapter::install()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

tDiaResult dia_VrteAppStateManagementAdapter::deinstall()
{
   return DIA_SUCCESS;
}

tDiaResult dia_VrteAppStateManagementAdapter::activate()
{
   DIA_TR_SCOPE();

   tDiaResult ret = dia::ukernel::MicroCore::setAppStateAdapter( std::move( std::make_unique<dia::ukernel::ApplicationStateManagementAdapterVRTE>() ) );

   if( DIA_SUCCESS == ret )
   {
      DIA_TR_MIN( "ApplicationStateManagementAdapterVRTE activated." );
   }
   else
   {
      DIA_TR_ERR( "ApplicationStateManagementAdapterVRTE failed." );
   }

   return ret;
}

tDiaResult dia_VrteAppStateManagementAdapter::deactivate()
{
   return DIA_SUCCESS;
}

} // namespace dia
