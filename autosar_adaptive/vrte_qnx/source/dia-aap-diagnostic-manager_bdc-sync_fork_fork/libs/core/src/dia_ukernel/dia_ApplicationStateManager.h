/*!
 * \file
 *
 * \brief      Application State Manager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_APPLICATION_STATE_MANAGER_H_INCLUDED
#define DIA_UCORE_APPLICATION_STATE_MANAGER_H_INCLUDED
// project headers
#include <dia_ApplicationState.h>
#include <dia_IApplicationStateListener.h>
#include <dia_Singleton.h>

// 3rd library headers

// C++ standard library headers
#include <memory> // for shared pointer
#include <map>


namespace dia {

namespace ukernel {

class ApplicationStateManagementAdapter;

//! \startuml
//!   !include dia_ukernel/docs/model/ApplicationState/static_structure_application_state_manager.plantuml!0
//! \enduml
//! \startuml
//!   !include dia_ukernel/docs/model/ApplicationState/static_structure_application_state_overview.plantuml!0
//! \enduml
class ApplicationStateManager
   : public IApplicationStateListener,
     public Singleton<ApplicationStateManager>
{
   //! Singleton can create this Manager
   friend Singleton;

public:
   ~ApplicationStateManager() noexcept override;

   // IApplicationStateListener
   void onApplicationStateEntered( UID f_stateUid ) override;
   void onApplicationStateEnteringFailed( UID f_stateUid, tDiaResult f_errCode ) override;

   void onApplicationStateExited( UID f_stateUid ) override;
   void onApplicationStateExitingFailed( UID f_stateUid, tDiaResult f_errCode ) override;

   void onApplicationStateChanged( UID f_newStateUID, UID f_oldStateUID ) override;
   void onApplicationStateChangeFailure( UID f_stateUid, tDiaResult f_errCode ) override;

   virtual tDiaResult requestApplicationStateChange( std::string const& f_reqStateName );
   virtual tDiaResult setAdapter( std::unique_ptr<ApplicationStateManagementAdapter> f_adapter_up );

   virtual tDiaResult queryApplicationState( UID f_stateUid, std::shared_ptr<ApplicationState>& f_spAppState );

   virtual const std::shared_ptr<ApplicationState> getCurrentApplicationState()
   {
      return m_currentState_sp;
   }

   virtual const std::shared_ptr<ApplicationState> getRequestedApplicationState()
   {
      return m_requestedState_sp;
   }

   virtual void start();
   virtual void stop();

protected:
   ApplicationStateManager();

private:
   tDiaResult setupSingleton() override;
   tDiaResult tearDownSingleton() override;

protected:
   static std::unique_ptr<ApplicationStateManagementAdapter>         s_appManagementAdapter_up;
   std::unique_ptr<std::map<UID, std::shared_ptr<ApplicationState>>> m_appStateRepo_up;
   std::shared_ptr<ApplicationState>                                 m_currentState_sp;
   std::shared_ptr<ApplicationState>                                 m_requestedState_sp;
};

ApplicationStateManager* getInstanceOfApplicationStateManager();
void releaseInstanceOfApplicationStateManager();

using t_GetInstanceOfApplicationStateManagerFP     = ApplicationStateManager * ( * ) ();
using t_ReleaseInstanceOfApplicationStateManagerFP = void ( * ) ();

extern t_GetInstanceOfApplicationStateManagerFP     g_getInstanceOfApplicationStateManagerFP;
extern t_ReleaseInstanceOfApplicationStateManagerFP g_releaseInstanceOfApplicationStateManagerFP;

void setApplicationStateManagerFunctionPointers(
   t_GetInstanceOfApplicationStateManagerFP     getInstanceOfApplicationStateManager,
   t_ReleaseInstanceOfApplicationStateManagerFP releaseInstanceOfApplicationStateManager
   );

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_APPLICATION_STATE_MANAGER_H_INCLUDED
