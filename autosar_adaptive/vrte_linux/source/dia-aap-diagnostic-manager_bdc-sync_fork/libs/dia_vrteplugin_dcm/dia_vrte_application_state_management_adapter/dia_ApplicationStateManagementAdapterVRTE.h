/*!
 * \file
 *
 * \brief      Application State Manager Adapter: VRTE Implementation
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreadapter_app_state_managemenet
 *
 * \copyright  (c) 2021 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef LIB_DIA_VRTEPLUGIN_DCM_APPLICATION_STATE_MANAGEMENT_ADAPTER_VRTE_H_INCLUDED
#define LIB_DIA_VRTEPLUGIN_DCM_APPLICATION_STATE_MANAGEMENT_ADAPTER_VRTE_H_INCLUDED

#include <dia_core.h>
#include <dia_ApplicationStateManagementAdapter.h>

namespace dia {

namespace ukernel {

class ApplicationState;

class ApplicationStateManagementAdapterVRTE
   : public ApplicationStateManagementAdapter
{
public:
   ApplicationStateManagementAdapterVRTE();

   ~ApplicationStateManagementAdapterVRTE() noexcept override;

   static void handleSignal( int signum );
   static void onRunningStateEntered();
   static void onShutdownStateEntered();

   std::unique_ptr<std::map<UID, std::shared_ptr<ApplicationState>>> makeApplicationStates() override;
   tDiaResult start() override;  //&&

   //! Needs improvement
   tDiaResult stop() override;  //&&
};

} // namespace ukernel

} // namespace dia

#endif // LIB_DIA_VRTEPLUGIN_DCM_APPLICATION_STATE_MANAGEMENT_ADAPTER_VRTE_H_INCLUDED
