/*!
 * \file
 *
 * \brief      Application State Manager Adapter: Default Implementation
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_adapter_app_state_management
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_ADAPTER_APP_STATE_MANAGEMENT_APPLICATION_STATE_MANAGEMENT_ADAPTER_DEFAULT_H_INCLUDED
#define DIA_ADAPTER_APP_STATE_MANAGEMENT_APPLICATION_STATE_MANAGEMENT_ADAPTER_DEFAULT_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_ApplicationStateManagementAdapter.h>

// 3rd library headers

// C++ standard library headers
#include <memory> // for shared pointer


namespace dia {

namespace ukernel {

class ApplicationState;

} // namespace ukernel

namespace adapter_app_state_management {

class ApplicationStateManagementAdapterImpl
   : public dia::ukernel::ApplicationStateManagementAdapter
{
public:
   ApplicationStateManagementAdapterImpl();

   ~ApplicationStateManagementAdapterImpl() noexcept override;

   static void handleSignal( int f_signum );

   static void onRunningStateEntered();

   static void onShutdownStateEntered();

   static bool isRestartRequested()
   {
      return m_isRestartRequested;
   }

   static void setRestartMode( bool f_restartMode )
   {
      m_isRestartRequested = f_restartMode;
   }

   std::unique_ptr<std::map<UID, std::shared_ptr<ukernel::ApplicationState>>> makeApplicationStates() override;

   tDiaResult start() override; //&&

   //! Needs improvement
   tDiaResult stop() override; //&&

private:
   static bool m_isRestartRequested;
};

} // namespace adapter_app_state_management

} // namespace dia

#endif // DIA_ADAPTER_APP_STATE_MANAGEMENT_APPLICATION_STATE_MANAGEMENT_ADAPTER_DEFAULT_H_INCLUDED
