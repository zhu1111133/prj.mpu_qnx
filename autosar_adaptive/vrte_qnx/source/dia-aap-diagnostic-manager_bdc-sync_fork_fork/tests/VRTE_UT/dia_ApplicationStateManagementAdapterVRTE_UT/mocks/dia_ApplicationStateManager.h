/*!
 * \file
 *
 * \brief      MOCK for Application State Manager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mock
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_APPLICATIONSTATEMANAGER_MOCK_H_INCLUDED
#define DIA_APPLICATIONSTATEMANAGER_MOCK_H_INCLUDED

#include <gmock/gmock.h>

#include <dia_ApplicationState.h>
#include <dia_IApplicationStateListener.h>
#include <map>

typedef uint32_t tDiaResult;

namespace dia {

namespace ukernel {

class ApplicationStateManagementAdapter;

class ApplicationStateManager
   : public IApplicationStateListener
{
public:
   ApplicationStateManager()
   {
   }

   ~ApplicationStateManager() noexcept override
   {
   }

   // IApplicationStateListener
   void onApplicationStateEntered( UID ) override
   {
   }

   void onApplicationStateEnteringFailed( UID, tDiaResult ) override
   {
   }

   void onApplicationStateExited( UID ) override
   {
   }

   void onApplicationStateExitingFailed( UID, tDiaResult ) override
   {
   }

   void onApplicationStateChanged( UID, UID ) override
   {
   }

   void onApplicationStateChangeFailure( UID, tDiaResult ) override
   {
   }

   MOCK_METHOD1( requestApplicationStateChange, tDiaResult( std::string const& reqStateName ) );

   tDiaResult setAdapter( std::unique_ptr<ApplicationStateManagementAdapter> )
   {
      return DIA_SUCCESS;
   }

   tDiaResult queryApplicationState( UID, std::shared_ptr<ApplicationState>& )
   {
      return DIA_SUCCESS;
   }

   const std::shared_ptr<ApplicationState> getCurrentApplicationState()
   {
      return m_pCurrentState;
   }

   const std::shared_ptr<ApplicationState> getRequestedApplicationState()
   {
      return m_pRequestedState;
   }

   void start()
   {
   }

   void stop()
   {
   }

protected:
   //static std::unique_ptr<ApplicationStateManagementAdapter>         m_pAppManagementAdapter;
   std::unique_ptr<std::map<UID, std::shared_ptr<ApplicationState>>> m_pAppStateRepo;
   std::shared_ptr<ApplicationState>                                 m_pCurrentState;
   std::shared_ptr<ApplicationState>                                 m_pRequestedState;
};

ApplicationStateManager* getInstanceOfApplicationStateManager();
void releaseInstanceOfApplicationStateManager();

} // namespace ukernel

} // namespace dia

#endif // DIA_APPLICATIONSTATEMANAGER_MOCK_H_INCLUDED
