/*!
 * \file
 *
 * \brief      Dynamic Adapter Entry Wrapper -- VRTE ApplicationStateManaegement
 *
 * \details    Dynamic Adapter Entry Wrapper -- VRTE ApplicationStateManaegement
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

#include "dia_dyn_VrteAppStateManagementAdapter.h"

namespace dia {

//! This object is only used for automated registration of this adapter. Inside
//! the constructor of this object we will setup, install and activate this
//! adapter to replace default functionality inside the uCore.
Dyn_AppStateManagement_Adapter o_AppStateManagementAdapterProxy;

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

Dyn_AppStateManagement_Adapter::Dyn_AppStateManagement_Adapter()
{
   DIA_TR_SCOPE();

   m_AdapterAppStateManagement = std::make_shared<dia_VrteAppStateManagementAdapter>();
   // we only do this for the AppStateManagement Adapter because we want AdapterAppStateManagement as fast as possible.
   // This steps normally will be performed by uCore
   // \TODO: could be changed in near future
   m_AdapterAppStateManagement->setup();
   m_AdapterAppStateManagement->install();
   m_AdapterAppStateManagement->activate();

   DIA_TR_INF( "Adapter: dia_Vrte_AdapterAppStateManagement loaded." );
}

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

Dyn_AppStateManagement_Adapter::~Dyn_AppStateManagement_Adapter() noexcept
{
   m_AdapterAppStateManagement->deactivate();
   m_AdapterAppStateManagement->deinstall();
   m_AdapterAppStateManagement->shutdown();
}

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

} // namespace dia
