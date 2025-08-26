/*!
 * \file
 *
 * \brief      Application State Manager Adapter: Default Implementation
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_APPLICATION_STATE_MANAGEMENT_ADAPTER_DEFAULT_H_INCLUDED
#define DIA_UCORE_APPLICATION_STATE_MANAGEMENT_ADAPTER_DEFAULT_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_ApplicationStateManagementAdapter.h>

// 3rd library headers

// C++ standard library headers
#include <memory> // for shared pointer


namespace dia {

namespace ukernel {

// fwd
class ApplicationState;

class ApplicationStateManagementAdapterDefault
   : public ApplicationStateManagementAdapter
{
public:
   ApplicationStateManagementAdapterDefault();

   ~ApplicationStateManagementAdapterDefault() noexcept override = default;

   //! Handle a given signal
   //!
   //! \param[in] f_signum - Signal which shall be handled
   static void handleSignal( int f_signum );
   static void onRunningStateEntered();
   static void onShutdownStateEntered();

   static bool isRestartRequested()
   {
      return s_bIsRestartRequested;
   }

   static void setRestartMode( bool f_restartMode )
   {
      s_bIsRestartRequested = f_restartMode;
   }

   std::unique_ptr<std::map<UID, std::shared_ptr<ApplicationState>>> makeApplicationStates() override;
   tDiaResult start() override;  //&&

   //! Needs improvement
   tDiaResult stop() override;  //&&

private:
   static bool s_bIsRestartRequested;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_APPLICATION_STATE_MANAGEMENT_ADAPTER_DEFAULT_H_INCLUDED
