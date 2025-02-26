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

#ifndef LIB_DIA_VRTEPLUGIN_DCM_DYN_VRTE_APP_STATE_MANAGEMENT_ADAPTER_H_INCLUDED
#define LIB_DIA_VRTEPLUGIN_DCM_DYN_VRTE_APP_STATE_MANAGEMENT_ADAPTER_H_INCLUDED

//#include <dia_AdapterLoggerDefault.h>
//#include <dia_Logger.h>
#include <dia_core.h>

#include <dia_VrteAppStateManagementAdapter.h>

namespace dia {

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

//! Wrapper used for automation registration of the Adapter
class Dyn_AppStateManagement_Adapter
{
public:
   //! Constructor
   //! Will setup, install and activate this adapter <b>during library
   //! loading</b> into TODO.
   Dyn_AppStateManagement_Adapter();

   virtual ~Dyn_AppStateManagement_Adapter() noexcept;

private:
   //! This will hold this ApplicationStateManagement object
   std::shared_ptr<ukernel::Adapter> m_AdapterAppStateManagement;
};

} // namespace dia

#endif // LIB_DIA_VRTEPLUGIN_DCM_DYN_VRTE_APP_STATE_MANAGEMENT_ADAPTER_H_INCLUDED
