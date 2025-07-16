/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreadapter_app_state_management
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include "dia_CoreAdapter_AppStateManagement.h"
#include "dia_ApplicationStateManagementAdapterImpl.h"
#include <dia_MicroCore.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace adapter_app_state_management {

//-----------------------------------------------------------------------------

CoreAdapter_AppStateManagement::CoreAdapter_AppStateManagement( std::string const f_name )
   : Adapter( f_name )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

CoreAdapter_AppStateManagement::~CoreAdapter_AppStateManagement()
{
}

//-----------------------------------------------------------------------------

tDiaResult CoreAdapter_AppStateManagement::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult CoreAdapter_AppStateManagement::shutdown()
{
   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult CoreAdapter_AppStateManagement::install()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult CoreAdapter_AppStateManagement::deinstall()
{
   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult CoreAdapter_AppStateManagement::activate()
{
   DIA_TR_SCOPE();

   // generating adapter_app_state_management::ApplicationStateManagementAdapterImpl
   tDiaResult ret = dia::ukernel::MicroCore::setAppStateAdapter( std::move( std::make_unique<ApplicationStateManagementAdapterImpl>() ) );

   if( DIA_SUCCESS == ret )
   {
      DIA_TR_INF( "adapter_app_state_management::ApplicationStateManagementAdapterImpl generated" );
   }
   else
   {
      DIA_TR_ERR( "adapter_app_state_management::ApplicationStateManagementAdapterImpl failed" );
   }

   return ret;
}

//-----------------------------------------------------------------------------

tDiaResult CoreAdapter_AppStateManagement::deactivate()
{
   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

} // namespace adapter_app_state_management

} // namespace dia
